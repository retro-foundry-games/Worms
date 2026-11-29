#!/bin/sh
# SPDX-License-Identifier: GPL-2.0-or-later
# Kuna on WRMS.EXE's code. Kuna has no LE loader, so it gets the code object of
# the flat image as a headerless blob at its linear address: data references
# show as addresses. Its compiler spec is ours (tools/kuna_specs.py).
#
#   tools/kuna.sh 0x110437 [more kuna options]
set -e
repo=$(cd "$(dirname "$0")/.." && pwd)
blob="$repo/out/code.bin"
[ -f "$repo/out/WRMS.img" ] || (cd "$repo" && uv run python -c 'import sys; sys.path.insert(0,"tools"); import worms; worms.image()')
[ -f "$blob" ] || dd if="$repo/out/WRMS.img" of="$blob" bs=1 skip=$((0x110000)) count=$((0x153907 - 0x110000)) status=none
specs=$(python3 "$repo/tools/kuna_specs.py")
addr=$1; shift
exec kuna decompile "$blob" "$addr" --addr --raw-image --target x86:LE:32:default:watcom --base 0x110000 --sleighpath "$specs" "$@"
