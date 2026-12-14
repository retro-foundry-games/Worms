# SPDX-License-Identifier: GPL-2.0-or-later
# The SDL port: the reconstructed units built by gcc for 32-bit x86, their DOS
# and hardware calls answered here. Needs SDL3 as a 32-bit library.
CC      := /usr/bin/gcc
OBJ     := obj
UNITS   := challenge computer_player frontend landscape main network random sound system \
           view weapons worm
PORT    := asm cd dos input le main video

# -O0: the units wait on globals their interrupt handlers change.
UNIT_FLAGS := -m32 -std=gnu11 -O0 -g -fno-pic -fno-strict-aliasing -fwrapv -w \
              -Wno-error=implicit-function-declaration -Iinclude \
              -D__far= -D__interrupt= -D__cdecl= -D__loadds=
PORT_FLAGS := -m32 -std=gnu11 -O2 -g -fno-pic -Wall -Wextra -D_GNU_SOURCE

UNIT_OBJS := $(UNITS:%=$(OBJ)/unit_%.o) $(OBJ)/gfx.o $(OBJ)/sound_mixers.o
PORT_OBJS := $(PORT:%=$(OBJ)/%.o)

# Replaced by the port: the units' own are made weak.
REPLACED := gfx_copy_view_planar gfx_copy_screen_planar gfx_copy_rows_planar gfx_set_mode_x
# Called from C with the arguments in registers: reached through asm.c.
REGISTER := gfx_copy_view_linear gfx_copy_glyph8 gfx_blit_sprite gfx_overlay_msg_line \
            gfx_overlay_rows gfx_blit_glyph10 snd_mix_voice_stereo snd_mix_voice_mono

all: worms

$(OBJ):
	mkdir -p $@

$(OBJ)/unit_%.o: ../%.c ../worms.h ../asm.h $(wildcard include/*.h) | $(OBJ)
	$(CC) $(UNIT_FLAGS) -c -o $@ $<
	objcopy $(REPLACED:%=--weaken-symbol=%) $@

$(OBJ)/%.o: ../%.S | $(OBJ)
	$(CC) -m32 -c -o $@ $<
	objcopy $(REPLACED:%=--weaken-symbol=%) $(foreach s,$(REGISTER),--redefine-sym $(s)=native_$(s)) $@

$(OBJ)/%.o: %.c port.h | $(OBJ)
	$(CC) $(PORT_FLAGS) -Iinclude -c -o $@ $<

$(OBJ)/symbols.ld $(OBJ)/funcs.c: gen.py ../../symbols.txt $(UNIT_OBJS) $(PORT_OBJS)
	python3 gen.py ../../symbols.txt $(OBJ)/symbols.ld $(OBJ)/funcs.c $(UNIT_OBJS) $(PORT_OBJS)

$(OBJ)/funcs.o: $(OBJ)/funcs.c port.h
	$(CC) $(PORT_FLAGS) -I. -c -o $@ $<

worms: $(UNIT_OBJS) $(PORT_OBJS) $(OBJ)/funcs.o $(OBJ)/symbols.ld
	$(CC) -m32 -no-pie -z noexecstack -Wl,--wrap=fopen -Wl,--wrap=getenv -Wl,--wrap=exit \
	    -o $@ $(UNIT_OBJS) $(PORT_OBJS) $(OBJ)/funcs.o $(OBJ)/symbols.ld -lSDL3 -lm -lpthread

clean:
	rm -rf $(OBJ) worms

.PHONY: all clean
