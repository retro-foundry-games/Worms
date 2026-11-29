# Worms as a native program: `worms` (the CPU is Unicorn) and `wormsn` (the
# CPU is this one). The runner is third_party/dos_emulator/runner; game.c is
# what it needs to know about this game.
NAME       := worms
GAME_SRC   := game.c
DOS_RUNNER := ../third_party/dos_emulator/runner
LUA_DIR    := ../third_party/lua
WITH_CD    := 1
include $(DOS_RUNNER)/runner.mk
