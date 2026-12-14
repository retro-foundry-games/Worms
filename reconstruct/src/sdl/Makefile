# SPDX-License-Identifier: GPL-2.0-or-later
# The SDL port: the reconstructed units built by gcc for 32-bit x86, their DOS
# and hardware calls answered here. Needs SDL3 and libvorbisfile as 32-bit
# libraries; with FFmpeg's (libavformat, libavcodec) the films play.
CC      := /usr/bin/gcc
OBJ     := obj
# sound.c and cd_audio.cpp are replaced whole, network.c's transports by name.
UNITS   := challenge computer_player frontend landscape main network random system \
           view weapons worm
PORT    := asm cd dos film input le main video
# Replacements that use the units' declarations.
SHARED  := net sound

# -O0: the units wait on globals their interrupt handlers change.
UNIT_FLAGS := -m32 -std=gnu11 -O0 -g -fno-pic -fno-strict-aliasing -fwrapv -w \
              -Wno-error=implicit-function-declaration -Iinclude \
              -D__far= -D__interrupt= -D__cdecl= -D__loadds=
PORT_FLAGS := -m32 -std=gnu11 -O2 -g -fno-pic -Wall -Wextra -D_GNU_SOURCE

UNIT_OBJS := $(UNITS:%=$(OBJ)/unit_%.o) $(OBJ)/gfx.o
PORT_OBJS := $(PORT:%=$(OBJ)/%.o) $(SHARED:%=$(OBJ)/%.o)

# The vorbis libraries often have no 32-bit development symlink.
LIBS := -lSDL3 -l:libvorbisfile.so.3 -l:libvorbis.so.0 -l:libogg.so.0 -lm -lpthread
ifneq ($(wildcard /usr/lib/libavformat.so /usr/lib/i386-linux-gnu/libavformat.so),)
FILM_FLAGS := -DHAVE_FFMPEG $(addprefix -I,$(wildcard /usr/include/ffmpeg))
LIBS += -lavformat -lavcodec -lavutil
endif

# Replaced by the port: the units' own are made weak.
REPLACED := gfx_copy_view_planar gfx_copy_screen_planar gfx_copy_rows_planar gfx_set_mode_x \
            dpmi_real_int net_ipx_open_socket net_ipx_close_socket net_ipx_get_address \
            net_ipx_alloc_buffers net_ipx_free_buffers net_ipx_listen net_ipx_send_frame \
            net_serial_open net_serial_close net_serial_send_frame net_serial_recv_frame \
            net_modem_dial
# Called from C with the arguments in registers: reached through asm.c.
REGISTER := gfx_copy_view_linear gfx_copy_glyph8 gfx_blit_sprite gfx_overlay_msg_line \
            gfx_overlay_rows gfx_blit_glyph10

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

$(OBJ)/film.o: PORT_FLAGS += $(FILM_FLAGS)

$(SHARED:%=$(OBJ)/%.o): $(OBJ)/%.o: %.c port.h ../worms.h $(wildcard include/*.h) | $(OBJ)
	$(CC) $(PORT_FLAGS) -Iinclude -D__far= -D__interrupt= -D__cdecl= -D__loadds= -c -o $@ $<

$(OBJ)/symbols.ld $(OBJ)/funcs.c: gen.py ../../symbols.txt $(UNIT_OBJS) $(PORT_OBJS)
	python3 gen.py ../../symbols.txt $(OBJ)/symbols.ld $(OBJ)/funcs.c $(UNIT_OBJS) $(PORT_OBJS)

$(OBJ)/funcs.o: $(OBJ)/funcs.c port.h
	$(CC) $(PORT_FLAGS) -I. -c -o $@ $<

worms: $(UNIT_OBJS) $(PORT_OBJS) $(OBJ)/funcs.o $(OBJ)/symbols.ld
	$(CC) -m32 -no-pie -z noexecstack -Wl,--wrap=fopen -Wl,--wrap=getenv -Wl,--wrap=exit \
	    -o $@ $(UNIT_OBJS) $(PORT_OBJS) $(OBJ)/funcs.o $(OBJ)/symbols.ld $(LIBS)

clean:
	rm -rf $(OBJ) worms

.PHONY: all clean
