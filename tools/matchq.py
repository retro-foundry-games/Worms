#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-2.0-or-later
"""The queue of reconstructed units for the one byte matcher.

    python3 tools/matchq.py add UNIT.c      # queue every function in a unit
    python3 tools/matchq.py worker          # Kimi as the matcher; runs until `stop`
    python3 tools/matchq.py take            # an agent as the matcher: the next job's brief
    python3 tools/matchq.py finish          # ...and its result, judged and reported
    python3 tools/matchq.py status
    python3 tools/matchq.py stop            # after the job in hand

A queued unit belongs to the matcher until its job is reported done: edit it
before that and one of you loses the work. The matcher does not commit; whoever
commits verifies first. One matcher only: `take` refuses while the Kimi worker
runs or a taken job is unfinished (`take` then repeats its brief). An agent
watches its own quota: nothing here can see its context.

Quotas on the matcher's context, in tokens. SOFT: a job starts a fresh Kimi
session unless the old one has room for a whole job under it. HARD: the running
job is killed.

State is in out/matchq/. Events are one line each: the worker prints them, and
`take` and `finish` also append them to out/matchq/events.log.
"""
import fcntl
import hashlib
import json
import os
import re
import signal
import subprocess
import sys
import time
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
STATE = REPO / "out" / "matchq"
QUEUE, DONE, SESSION = STATE / "queue.jsonl", STATE / "done.jsonl", STATE / "session.json"
STOP, LOCK = STATE / "stop", STATE / "worker.lock"
TAKEN, EVENTS = STATE / "taken.json", STATE / "events.log"
KIMI = Path(os.environ.get("KIMI", "~/.kimi-code/bin/kimi")).expanduser()
KIMI_HOME = Path("~/.kimi-code").expanduser()
SOFT, HARD = 400_000, 600_000
JOB_GROWTH = 120_000          # what one job has added to a context, at most
JOB_SECONDS = 3600

# What a job may not change: the judge, its compiler, and everything that is not
# reconstruction. The matcher may edit its unit, reconstruct/symbols.txt and
# docs/bytematching.md; others write new units and docs meanwhile.
GUARDED = ("tools", "reconstruct/include", "hybrid", "third_party", "CLAUDE.md", "STATUS.md",
           "README.md", ".gitignore", ".clang-format")


def say(text):
    print(f"{time.strftime('%H:%M:%S')} {text}", flush=True)


def lines(path):
    return [json.loads(l) for l in path.read_text().splitlines() if l.strip()] if path.exists() else []


def append(path, record):
    STATE.mkdir(parents=True, exist_ok=True)
    with open(path, "a") as f:
        fcntl.flock(f, fcntl.LOCK_EX)
        f.write(json.dumps(record) + "\n")


def pending():
    done = {r["id"] for r in lines(DONE)}
    return [j for j in lines(QUEUE) if j["id"] not in done]


def judge(unit):
    r = subprocess.run(["uv", "run", "python", "tools/bytematch.py", unit, "--json"],
                       cwd=REPO, capture_output=True, text=True, timeout=900)
    try:
        return json.loads(r.stdout[r.stdout.index("["):])
    except ValueError:
        return [{"name": "*", "status": "ERROR", "why": (r.stdout + r.stderr)[-2000:]}]


def tally(results):
    counts = {}
    for r in results:
        counts[r["status"]] = counts.get(r["status"], 0) + 1
    return " ".join(f"{k} {v}" for k, v in sorted(counts.items()))


def snapshot():
    paths = []
    for entry in GUARDED:
        p = REPO / entry
        paths += [q for q in p.rglob("*") if q.is_file() and "__pycache__" not in q.parts] if p.is_dir() else [p]
    head = subprocess.run(["git", "rev-parse", "HEAD"], cwd=REPO, capture_output=True, text=True).stdout.strip()
    return head, {str(p.relative_to(REPO)): hashlib.sha256(p.read_bytes()).hexdigest()
                  for p in paths if p.exists()}


def session_dir(session, since):
    """The session's directory; before its id is known, the newest one for this
    repository made since `since`."""
    index = KIMI_HOME / "session_index.jsonl"
    for r in reversed(lines(index)):
        if session and r.get("sessionId") == session:
            return Path(r["sessionDir"])
        if not session and r.get("workDir") == str(REPO) and Path(r["sessionDir"]).exists() \
                and Path(r["sessionDir"]).stat().st_mtime >= since:
            return Path(r["sessionDir"])
    return None


def context_tokens(directory):
    """The size of the main agent's context at its last model call."""
    if not directory:
        return 0
    last = 0
    wire = directory / "agents" / "main" / "wire.jsonl"
    if wire.exists():
        for line in wire.read_text(errors="replace").splitlines():
            if '"usage.record"' in line:
                try:
                    u = json.loads(line)["usage"]
                except (ValueError, KeyError):
                    continue
                last = sum(u.get(k, 0) for k in ("inputOther", "inputCacheRead", "inputCacheCreation", "output"))
    return last


def prompt_for(job, before, fresh):
    intro = ("You are the byte matcher for this repository. Read docs/bytematching.md first and follow it. "
             "You must not commit, stage, or run any git command.\n\n" if fresh else "")
    todo = "\n".join(f"  {r.get('address', 0):#x} {r['name']}: {r['status']}"
                     + (f" ({r['why'][:600]})" if r.get("why") else "") for r in before)
    return (f"{intro}Job {job['id']}: byte-match every function in {job['unit']} that is not MATCH.\n"
            "Re-read docs/bytematching.md first. Type the structs and globals you work on as its Types section says.\n"
            f"Now:\n{todo}\n\n"
            f"Check with: uv run python tools/bytematch.py {job['unit']} --diff\n"
            "Edit only that unit, reconstruct/symbols.txt and docs/bytematching.md (what you learned about "
            "the compiler). Before you reply, undo in every function that is not MATCH any rewrite you tried only "
            "for its bytes (docs/bytematching.md, Rules). Then reply with one line per function: matched, or what "
            "still differs.")


def run_job(job):
    before = judge(job["unit"])
    if all(r["status"] == "MATCH" for r in before):
        return {"result": tally(before), "note": "already matched: not sent to Kimi"}
    saved = json.loads(SESSION.read_text()) if SESSION.exists() else {}
    session = saved.get("session")
    if session and saved.get("context", 0) + JOB_GROWTH >= SOFT:
        say(f"context {saved['context'] // 1000}k leaves no room for a job under the soft quota: new session")
        session = None
    head, files = snapshot()
    log = STATE / "logs" / f"job-{job['id']}.log"
    log.parent.mkdir(parents=True, exist_ok=True)
    command = [str(KIMI)] + (["-S", session] if session else []) + ["-p", prompt_for(job, before, not session)]
    # git finds no repository: the matcher cannot commit.
    env = dict(os.environ, GIT_DIR="/nonexistent")
    started, killed = time.time(), None
    with open(log, "w") as out:
        proc = subprocess.Popen(command, cwd=REPO, env=env, stdout=out, stderr=subprocess.STDOUT,
                                stdin=subprocess.DEVNULL, start_new_session=True)
        directory = None
        while proc.poll() is None:
            time.sleep(15)
            directory = directory or session_dir(session, started - 5)
            used = context_tokens(directory)
            if used >= HARD:
                killed = f"hard quota: context {used // 1000}k"
            elif time.time() - started > JOB_SECONDS:
                killed = f"ran past {JOB_SECONDS} s"
            if killed:
                os.killpg(proc.pid, signal.SIGTERM)
                proc.wait(timeout=30)
    found = re.findall(r"session_[0-9a-f-]{36}", log.read_text(errors="replace"))
    session = found[-1] if found else session
    used = context_tokens(session_dir(session, started - 5) if session else directory)
    if killed and killed.startswith("hard"):
        SESSION.unlink(missing_ok=True)
    elif session:
        SESSION.write_text(json.dumps({"session": session, "context": used}))
    head_after, files_after = snapshot()
    changed = sorted(k for k in set(files) | set(files_after) if files.get(k) != files_after.get(k))
    alarms = (["HEAD moved"] if head_after != head else []) + ([f"guarded files changed: {changed}"] if changed else [])
    return {"result": tally(judge(job["unit"])), "exit": proc.returncode, "context": used,
            "seconds": int(time.time() - started), "killed": killed, "alarms": alarms,
            "log": str(log.relative_to(REPO))}


def report(text):
    """An event of an agent's job: to the log the worker's events go to."""
    with open(EVENTS, "a") as f:
        f.write(f"{time.strftime('%H:%M:%S')} {text}\n")


def worker_running():
    STATE.mkdir(parents=True, exist_ok=True)
    with open(LOCK, "a") as lock:
        try:
            fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
        except OSError:
            return True
    return False


def take():
    if worker_running():
        sys.exit("the Kimi worker is running")
    if TAKEN.exists():
        print(json.loads(TAKEN.read_text())["brief"])
        return
    for job in pending():
        before = judge(job["unit"])
        if all(r["status"] == "MATCH" for r in before):
            append(DONE, {**job, "result": tally(before), "note": "already matched", "finished": time.time()})
            report(f"JOB {job['id']} done {job['unit']}: {tally(before)} note=already matched")
            continue
        head, files = snapshot()
        brief = prompt_for(job, before, True)
        TAKEN.write_text(json.dumps({"job": job, "head": head, "files": files, "started": time.time(),
                                     "brief": brief}))
        report(f"JOB {job['id']} start {job['unit']}")
        print(brief)
        return
    print("queue empty")


def finish():
    if not TAKEN.exists():
        sys.exit("no job is taken")
    taken = json.loads(TAKEN.read_text())
    job, files = taken["job"], taken["files"]
    head_after, files_after = snapshot()
    changed = sorted(k for k in set(files) | set(files_after) if files.get(k) != files_after.get(k))
    alarms = (["HEAD moved"] if head_after != taken["head"] else []) \
        + ([f"guarded files changed: {changed}"] if changed else [])
    outcome = {"result": tally(judge(job["unit"])), "seconds": int(time.time() - taken["started"]),
               "alarms": alarms, "by": "agent"}
    append(DONE, {**job, **outcome, "finished": time.time()})
    TAKEN.unlink()
    line = f"JOB {job['id']} done {job['unit']}: {outcome['result']} seconds={outcome['seconds']}" \
        + (f" alarms={alarms}" if alarms else "")
    report(line)
    print(line)


def worker():
    STATE.mkdir(parents=True, exist_ok=True)
    lock = open(LOCK, "w")
    try:
        fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
    except OSError:
        sys.exit("a matcher is already running")
    if TAKEN.exists():
        sys.exit("an agent has a job taken")
    STOP.unlink(missing_ok=True)
    say("matcher up")
    while not STOP.exists():
        jobs = pending()
        if not jobs:
            time.sleep(10)
            continue
        job = jobs[0]
        say(f"JOB {job['id']} start {job['unit']}")
        try:
            outcome = run_job(job)
        except Exception as e:                # the queue outlives a bad job
            outcome = {"result": "ERROR", "note": f"{type(e).__name__}: {e}"}
        append(DONE, {**job, **outcome, "finished": time.time()})
        extra = " ".join(f"{k}={outcome[k]}" for k in ("exit", "seconds", "context", "killed", "alarms", "note")
                         if outcome.get(k))
        say(f"JOB {job['id']} done {job['unit']}: {outcome['result']} {extra}")
        if outcome.get("exit") and not outcome.get("killed"):
            say("kimi failed: pausing 5 minutes")
            time.sleep(300)
    say("matcher down")


def main(argv):
    if argv[:1] == ["add"] and len(argv) == 2:
        unit = os.path.relpath(Path(argv[1]).resolve(), REPO)
        if not (REPO / unit).is_file():
            sys.exit(f"{unit}: no such unit")
        if any(j["unit"] == unit for j in pending()):
            sys.exit(f"{unit} is already queued")
        STATE.mkdir(parents=True, exist_ok=True)
        with open(STATE / "add.lock", "w") as lock:
            fcntl.flock(lock, fcntl.LOCK_EX)
            job = {"id": len(lines(QUEUE)) + 1, "unit": unit, "queued": time.time()}
            append(QUEUE, job)
        print(f"queued job {job['id']}: {unit}")
    elif argv == ["worker"]:
        worker()
    elif argv == ["take"]:
        take()
    elif argv == ["finish"]:
        finish()
    elif argv == ["status"]:
        for r in lines(DONE):
            print(f"done    {r['id']:3} {r['unit']:44} {r['result']} {r.get('alarms') or ''}")
        for j in pending():
            print(f"pending {j['id']:3} {j['unit']}")
        if SESSION.exists():
            print("session", SESSION.read_text())
    elif argv == ["stop"]:
        STATE.mkdir(parents=True, exist_ok=True)
        STOP.touch()
    else:
        print(__doc__.strip())
        return 2
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
