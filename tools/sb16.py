#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-2.0-or-later
"""The SB16's DMA commands on top of dos_emulator's Sound Blaster.

Commands B0h-BFh (16-bit) and C0h-CFh (8-bit) take a mode byte and a 16-bit
length in samples less one. Command bit 3 is input, bit 2 auto-init, bit 1
the FIFO; mode bit 5 is stereo, bit 4 signed. Only 8-bit output is played;
a 16-bit command is reported, not guessed at.

Nothing here knows about a particular game; it is written to move upstream.
"""
from dos_emulator.sb import SoundBlaster


class SoundBlaster16(SoundBlaster):
    channels = 1
    signed = False

    def _dsp_command_byte(self, v):
        if self.pending_cmd is not None and 0xB0 <= self.pending_cmd <= 0xCF:
            self.pending_args.append(v)
            if len(self.pending_args) == 3:
                cmd, args = self.pending_cmd, self.pending_args
                self.pending_cmd, self.pending_args = None, []
                self._sb16_dma(cmd, args)
            return
        if self.pending_cmd is None and 0xB0 <= v <= 0xCF:
            self.pending_cmd, self.pending_args = v, []
            return
        super()._dsp_command_byte(v)

    def _sb16_dma(self, cmd, args):
        self.cmd_counts[cmd] += 1
        mode, lo, hi = args
        if cmd < 0xC0 or cmd & 0x08:
            self.note(f"!! unmodelled DSP command {cmd:#04x} mode {mode:#04x}")
            return
        self.channels = 2 if mode & 0x20 else 1
        self.signed = bool(mode & 0x10)
        self.block_size = ((hi << 8) | lo) + 1
        if self.cmd_counts[cmd] == 1:
            self.note(f"command {cmd:#04x} mode {mode:#04x} samples {self.block_size}")
        self._start_dma(autoinit=bool(cmd & 0x04))

    def _dma_write(self, port, v):
        # An 8237 loads its current address and count along with the base ones.
        done = super()._dma_write(port, v)
        ch = self.dma_channel
        if self.dma_active and port in (ch * 2, ch * 2 + 1) and self.dma_flipflop == 0:
            if port == ch * 2:
                self.cur_addr = (self.dma_page << 16) | self.dma_addr
            else:
                self.dma_len = self.cur_remaining = self.dma_count + 1
        return done

    def tick(self, uc, dt):
        # The base class counts bytes; stereo takes two a sample frame.
        return super().tick(uc, dt * self.channels)
