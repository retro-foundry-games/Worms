#!/bin/sh
# One headless reference run: tools/ref.sh LOG SHOTS EVERY [extra args]
log=$1; shots=$2; every=$3; shift 3
cd "$(dirname "$0")/.." || exit 1
rm -rf out/shots; 
exec timeout -k 5 600 uv run python tools/run.py game/BIN/WRMS.EXE --game-dir game --blaster \
    --shots "$shots" --shot-every "$every" --shot-dir out/shots --ips 0 "$@" > "$log" 2>&1
