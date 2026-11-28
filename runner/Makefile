# Worms as a native program: WRMS.EXE's own code, run as it is, with this
# runner as its machine. Two builds share the IO layer:
#
#   worms     the CPU is Unicorn - slow, and every access can be watched
#   wormsn    the CPU is this one; INT and port instructions fault into the
#             IO layer, and interrupts are signals
#
# 32-bit, because the guest's pointers are 32-bit and its image is mapped at
# its own addresses. The libraries are the 32-bit ones; there is no 32-bit
# vorbisfile.pc or development symlink, hence -l:.
# The system's own compiler where there is one, whatever the environment's CC
# says: another one links against its own C library, which cannot load the
# system's 32-bit libraries. `make CC=...` overrides. SDL3 is named directly:
# the 32-bit sdl3.pc wants the .pc file of everything SDL itself links.
CC      := $(firstword $(wildcard /usr/bin/gcc) gcc)
CFLAGS  := -m32 -O2 -g -std=gnu11 -Wall -Wextra -Wshadow -Wno-unused-parameter
# -B: the system compiler takes its own linker, not the first `ld` in PATH.
LDFLAGS := -m32 -no-pie $(if $(wildcard /usr/bin/ld),-B/usr/bin)
LDLIBS  := -lSDL3 -l:libvorbisfile.so.3 -l:libvorbis.so.0 -l:libogg.so.0 -lpthread -lm

COMMON  := main le io dos dpmi bios vga hw sb cd sdl script
HEADERS := $(wildcard *.h)

# Lua, vendored: the library without its two programs.
LUA_DIR := ../third_party/lua
LUA_OBJ := $(patsubst $(LUA_DIR)/%.c,obj/lua/%.o,\
           $(filter-out %/lua.c %/luac.c,$(wildcard $(LUA_DIR)/*.c)))

all: worms wormsn

worms: $(COMMON:%=obj/%.o) obj/backend_uc.o $(LUA_OBJ)
	$(CC) $(LDFLAGS) -o $@ $^ -lunicorn $(LDLIBS)

wormsn: $(COMMON:%=obj/%.o) obj/backend_native.o $(LUA_OBJ)
	$(CC) $(LDFLAGS) -o $@ $^ -lrt $(LDLIBS)

# The native backend's signal handlers run on a stack the compiler's canary
# does not describe.
obj/backend_native.o: CFLAGS += -fno-stack-protector

obj/script.o: CFLAGS += -I$(LUA_DIR)

obj/lua/%.o: $(LUA_DIR)/%.c $(wildcard $(LUA_DIR)/*.h) | obj/lua
	$(CC) -m32 -O2 -g -std=gnu99 -DLUA_USE_POSIX -c -o $@ $<

obj/lua:
	mkdir -p $@

obj/%.o: %.c $(HEADERS) | obj
	$(CC) $(CFLAGS) -c -o $@ $<

obj:
	mkdir -p $@

clean:
	rm -rf obj worms wormsn

.PHONY: all clean
