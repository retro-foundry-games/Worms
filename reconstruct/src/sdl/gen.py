#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-2.0-or-later
"""gen.py SYMBOLS LD FUNCS OBJ...: from symbols.txt, a linker script that gives
every name the objects do not define its address in the loaded game, and the
table of the functions they do define by their original address."""
import subprocess
import sys

symbols_path, script_path, funcs_path, *objects = sys.argv[1:]
symbols = {}
for line in open(symbols_path):
    parts = line.split("#")[0].split()
    if len(parts) >= 2 and parts[1].startswith("0x"):
        symbols[parts[0]] = int(parts[1], 16)
functions = set()
for line in subprocess.run(["nm", "-g", "--defined-only", *objects], capture_output=True,
                           text=True, check=True).stdout.splitlines():
    parts = line.split()
    if len(parts) == 3 and parts[1] in "TW":
        functions.add(parts[2].removeprefix("native_"))
with open(script_path, "w") as out:
    for name, address in symbols.items():
        # 0x14a28a to the data object is the Watcom runtime: the host's library stands for it.
        if 0x14a28a <= address < 0x160000:
            continue
        out.write(f"PROVIDE({name} = {address:#x});\n")
built = sorted((symbols[n], n) for n in functions if n in symbols and symbols[n] < 0x160000)
with open(funcs_path, "w") as out:
    out.write('#include "port.h"\n')
    for _, name in built:
        out.write(f"extern void f_{name}(void) __asm__(\"{name}\");\n")
    out.write("const struct port_func port_funcs[] = {\n")
    for address, name in built:
        out.write(f"    {{ {address:#x}, f_{name} }},\n")
    out.write(f"}};\nconst int port_func_count = {len(built)};\n")
