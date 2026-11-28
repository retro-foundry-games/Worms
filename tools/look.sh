#!/bin/sh
# look.sh "cmd" ... : send the commands to out/ctl.sock, then capture out/snaps/now.png
cd "$(dirname "$0")/.." || exit 1
python3 -I tools/drive.py out/ctl.sock "$@" "sleep 1" "snap" "sleep 1.5"
cp "$(ls -t debug/cap*_raw.png | head -1)" out/snaps/now.png
