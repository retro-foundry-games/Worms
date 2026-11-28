#!/bin/sh
# Drive a reference already on the main menu (listening on out/ctl.sock) into
# a two-team match. The team screen recentres the pointer on (512,512) every
# pass and takes the offset as motion, so one write of the position is a move.
cd "$(dirname "$0")/.." || exit 1
d() { python3 -I tools/drive.py out/ctl.sock "$@" >/dev/null; }
click() { d "click down 0" "sleep 0.6" "click up 0" "sleep $1"; }
move() { d "click up 0 $1 $2" "sleep 5"; }
click 12           # PLAY GAME
move 252 414       # from EXIT onto a team
click 5
move 512 523       # the second
click 5
move 680 597       # START, which appears once two are picked
click "${1:-40}"
