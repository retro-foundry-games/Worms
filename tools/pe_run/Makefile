# 32-bit host loader for Watcom's Windows executables. Needs win32_layer built
# (`make` there).
LAYER ?= $(HOME)/git/win32_layer
OUT   ?= ../../out/pe_run

# The system's g++ and ld: another toolchain first in PATH cannot link the
# system's 32-bit libraries.
CXX     := $(firstword $(wildcard /usr/bin/g++) g++)
LDFLAGS := -m32 $(if $(wildcard /usr/bin/ld),-B/usr/bin)

$(OUT)/pe_run: pe_run.cpp $(LAYER)/build/libwin32_layer.a
	mkdir -p $(OUT)
	$(CXX) $(LDFLAGS) -O1 -g -isystem $(LAYER)/include -include callconv.h -I$(LAYER)/src $< $(LAYER)/build/libwin32_layer.a -lSDL3 -lpthread -lm -o $@
