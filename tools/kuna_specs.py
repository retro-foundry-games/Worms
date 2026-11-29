#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-2.0-or-later
"""Make out/kuna-specs: the processor specs inside the installed kuna, plus a
Watcom compiler spec for x86:LE:32. It is generated, not stored: the specs are
Ghidra's.

    python3 tools/kuna_specs.py       # prints the directory for --sleighpath
"""
import os
import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
OUT = REPO / "out" / "kuna-specs"
LANG = Path("Ghidra/Processors/x86/data/languages")
KEPT = "".join(f'<register name="{r}"/>' for r in ("ESP", "EBP", "ESI", "EDI", "EBX", "ECX", "EDX"))
# __watcall: EAX, EDX, EBX, ECX, then the stack. Every register is listed as
# preserved: compiled code never reads one a callee clobbered. __cdecl is for
# the variadic runtime calls.
DEFAULT = f"""<default_proto>
    <prototype name="__watcall" extrapop="unknown" stackshift="4">
      <input>
        {"".join(f'<pentry minsize="1" maxsize="4"><register name="{r}"/></pentry>' for r in ("EAX", "EDX", "EBX", "ECX"))}
        <pentry minsize="1" maxsize="500" align="4"><addr offset="4" space="stack"/></pentry>
      </input>
      <output killedbycall="true"><pentry minsize="1" maxsize="4"><register name="EAX"/></pentry></output>
      <unaffected>{KEPT}</unaffected>
    </prototype>
  </default_proto>"""
CDECL = f"""<prototype name="__cdecl" extrapop="4" stackshift="4">
    <input><pentry minsize="1" maxsize="500" align="4"><addr offset="4" space="stack"/></pentry></input>
    <output><pentry minsize="1" maxsize="4"><register name="EAX"/></pentry></output>
    <unaffected>{KEPT}</unaffected>
  </prototype>"""


def build():
    version = subprocess.run(["kuna", "--version"], capture_output=True, text=True, check=True).stdout.strip()
    stamp = OUT / "kuna-version"
    if stamp.exists() and stamp.read_text() == version and stamp.stat().st_mtime >= Path(__file__).stat().st_mtime:
        return
    OUT.parent.mkdir(exist_ok=True)
    with tempfile.TemporaryDirectory(dir=OUT.parent, prefix="kuna-cache") as cache:
        # With a cache of its own, kuna unpacks the specs it carries into it.
        blob = Path(cache) / "ret.bin"
        blob.write_bytes(b"\xc3")
        subprocess.run(["kuna", "decompile", str(blob), "0x1000", "--addr", "--raw-image", "--target",
                        "x86:LE:32:default", "--base", "0x1000"], env=dict(os.environ, XDG_CACHE_HOME=cache),
                       capture_output=True, check=True)
        found = list(Path(cache).rglob("x86gcc.cspec"))
        if len(found) != 1:
            sys.exit(f"expected one x86gcc.cspec in kuna's unpacked specs, found {len(found)}")
        root = found[0].parents[len(LANG.parts)]
        new = Path(cache) / "new"
        shutil.copytree(root, new)
        spec = (new / LANG / "x86gcc.cspec").read_text()
        spec, n = re.subn(r"<default_proto>.*?</default_proto>", lambda m: DEFAULT, spec, flags=re.S)
        spec, c = re.subn(r'<prototype name="__cdecl".*?</prototype>', lambda m: CDECL, spec, flags=re.S)
        if n != 1:
            sys.exit("x86gcc.cspec has no single default prototype")
        if not c:
            spec = spec.replace("</default_proto>", "</default_proto>\n  " + CDECL)
        (new / LANG / "x86watcom.cspec").write_text(spec)
        ldefs = new / LANG / "x86.ldefs"
        text, n = re.subn(r'(id="x86:LE:32:default">\s*<description>.*?</description>)',
                          r'\1\n    <compiler name="Watcom" spec="x86watcom.cspec" id="watcom"/>',
                          ldefs.read_text(), count=1, flags=re.S)
        if n != 1:
            sys.exit("x86.ldefs: x86:LE:32:default not found")
        ldefs.write_text(text)
        shutil.rmtree(OUT, ignore_errors=True)
        new.rename(OUT)
    stamp.write_text(version)


if __name__ == "__main__":
    build()
    print(OUT)
