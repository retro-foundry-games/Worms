/* WRMS.EXE (Worms, Team17, 1995), code object, 0x13c675-0x13fd79: one
 * translation unit. The serial port's driver for a game over a COM port or
 * modem (two rings of 1024 bytes, filled and emptied from the UART's
 * interrupt, and the packets of a netframe_t, 13 bytes, in them), and from
 * 0x13d102 the network game above it: the saved tick counts, the keys as one
 * dword, the table of the machines found, and IPX; from 0x13ded3 its settings
 * from the environment's NETINFO, a check that every machine has the same net
 * configuration file, the wait for the machines to be found, over IPX or the
 * serial port, the start and the end of the network game, the wait for the
 * others in step, the sides' machines, the messages they send, and a tick's
 * exchange of keys and mouse.
 *
 * 0x13c8d3 (puts a byte), 0x13c926 (takes one), 0x13caee (sends a packet)
 * and 0x13cc00 (takes one) save the flags around a cli and rotate a checksum
 * byte with asm.h's macros (docs/units.md). What ties it: functions as far as
 * 0x13f8b9 end in jumps into 0x13cc00's end (0x13cd60, 0x13cd63, 0x13cd64),
 * 0x13d526 and 0x13d566 into 0x13d062's (0x13d0fc), and 0x13da2b, 0x13daf9
 * and 0x13e7b1 into 0x13e372's (0x13e548, 0x13e54d). The object ends after
 * 0x13f8b9 and by 0x13fda5 (docs/units.md); 0x13fcba and 0x13fd6a, which use
 * its data, are kept in it, but that is not shown. */
/* wcc-flags: -zq -ox -s -5r */
#include <conio.h>
#include <dos.h>
#include <i86.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "asm.h"
#include "worms.h"


#pragma intrinsic(inp, outp)
#pragma intrinsic(memcpy, strlen)

/* 0x37f188: a received packet's bytes, and 0x37f198: one to send: which of
 * the 8 bytes of data are zero, a byte of the frame's number, and the others.
 * Their sizes are inferred from what follows each. */
extern uint8_t dat_37f188[16], dat_37f198[16];
/* 0x37f1a8, 0x37f5a8: the rings of bytes to send and received. */
extern uint8_t dat_37f1a8[0x400], dat_37f5a8[0x400];
/* 0x1727b0, 0x1727b4: where the next byte received goes and the next one is
 * taken from. 0x1727b8, 0x1727bc: the same of the ring to send. volatile: the
 * handler writes 0x1727b0, 0x1727b4 and 0x1727bc (0x13c675, 0x13c6e0) and
 * reads 0x1727b8, and 0x13cc00, 0x13c8d3, 0x13c926 and 0x13caee read or write
 * them with interrupts as the caller had them. */
extern volatile int32_t dat_1727b0, dat_1727b4;
/* 0x1727c0: where the last packet put in the ring to send starts. */
extern int32_t dat_1727c0;
/* 0x1727c4: the packets received whose checksum was wrong. */
extern int32_t dat_1727c4;
/* 0x37fcd0 to 0x37fce0: the IRQ, its interrupt controller's port and the
 * interrupt's number; the IRQ's bit in the controller's mask, and what that
 * bit was. */
extern int32_t dat_37fcd0, dat_37fcd4, dat_37fcd8, dat_37fcdc, dat_37fce0;
/* 0x37fce4: set for a 16550A. 0x37fce8: how many bytes the UART takes when its
 * transmitter is empty. 0x37fcec: how many of them it can still take.
 * 0x37fcf0: the UART's first port. */
extern int32_t dat_37fce4, dat_37fce8, dat_37fcec, dat_37fcf0;
/* 0x37fd00: the handler to install. 0x37fd06: the one it replaces. */
extern void (__interrupt __far *dat_37fd00)();
extern void (__interrupt __far *dat_37fd06)();
extern char dat_161a88[], dat_161aa0[], dat_161aaa[], dat_161ac1[];
extern char dat_161ad7[], dat_161ae7[], dat_161b06[], dat_161b09[];

/* 0x13c675: takes what the UART has received into the ring, the oldest byte
 * going when it is full, and enables the receiver's interrupt. */
void sub_13c675(void)
{
    while (inp(dat_37fcf0 + 5) & 1) {
        dat_37f5a8[dat_1727b0++] = inp(dat_37fcf0);
        dat_1727b0 &= 0x3ff;
        if (dat_1727b0 == dat_1727b4) {
            dat_1727b4 = (dat_1727b0 + 1) & 0x3ff;
        }
    }
    outp(dat_37fcf0 + 1, inp(dat_37fcf0 + 1) | 1);
}

/* 0x13c6e0: gives the UART what it can take of the ring to send, and enables
 * the transmitter's interrupt if something is left. Differs: the original
 * decrements 0x37fcec through EBP, among the instructions that load the port
 * for the loop's next pass, and jumps back past them; ours decrements it in
 * memory and jumps back to the loop's start. */
void sub_13c6e0(void)
{
    for (;;) {
        if (inp(dat_37fcf0 + 5) & 0x20) {
            dat_37fcec = dat_37fce8;
        }
        if (!dat_37fcec || dat_1727bc == dat_1727b8) {
            break;
        }
        outp(dat_37fcf0, dat_37f1a8[dat_1727bc++]);
        dat_1727bc &= 0x3ff;
        dat_37fcec--;
    }
    if (dat_1727bc != dat_1727b8) {
        outp(dat_37fcf0 + 1, inp(dat_37fcf0 + 1) | 2);
    }
}

/* 0x13c770: the UART's interrupt handler. */
void __interrupt __far sub_13c770(void)
{
    outp(dat_37fcf0 + 1, 0);
    while (!(inp(dat_37fcf0 + 2) & 1)) {
    }
    sub_13c675();
    sub_13c6e0();
    if (dat_37fcd4 == 0xa0) {
        outp(0xa0, 0x20);
    }
    outp(0x20, 0x20);
}

/* 0x13c7c4: installs the handler on irq and unmasks it. */
void sub_13c7c4(int irq)
{
    dat_37fcd0 = irq;
    if (irq > 7) {
        dat_37fcd8 = irq + 0x70;
        dat_37fcd4 = 0xa0;
    } else {
        dat_37fcd8 = irq + 8;
        dat_37fcd4 = 0x20;
    }
    dat_37fd00 = sub_13c770;
    dat_37fd06 = _dos_getvect(dat_37fcd8);
    _dos_setvect(dat_37fcd8, dat_37fd00);
    dat_37fcdc = 1 << (dat_37fcd0 & 7);
    dat_37fce0 = inp(dat_37fcd4 + 1) & dat_37fcdc;
    outp(dat_37fcd4 + 1, inp(dat_37fcd4 + 1) & ~dat_37fcdc);
}

/* 0x13c883: masks the IRQ, puts the old handler back and then the IRQ's bit as
 * it was. */
void sub_13c883(void)
{
    outp(dat_37fcd4 + 1, inp(dat_37fcd4 + 1) | dat_37fcdc);
    _dos_setvect(dat_37fcd8, dat_37fd06);
    outp(dat_37fcd4 + 1, inp(dat_37fcd4 + 1) | dat_37fce0);
}

/* 0x13c8d3: puts a byte in the ring to send, the oldest lost and -1 returned
 * when it is full, then gives the UART what it can take with interrupts
 * disabled. */
int sub_13c8d3(uint8_t byte)
{
    int result;

    result = 0;
    dat_37f1a8[dat_1727b8++] = byte;
    dat_1727b8 &= 0x3ff;
    if (dat_1727b8 == dat_1727bc) {
        dat_1727bc = (dat_1727b8 + 1) & 0x3ff;
        result = -1;
    }
    asm_pushf_cli();
    sub_13c6e0();
    asm_popf();
    return result;
}

/* 0x13c926: takes what the UART has received with interrupts disabled, then
 * the next byte of the ring received, -1 if there is none. */
int sub_13c926(void)
{
    uint8_t c;

    asm_pushf_cli();
    sub_13c675();
    asm_popf();
    if (dat_1727b4 != dat_1727b0) {
        c = dat_37f5a8[dat_1727b4++];
        dat_1727b4 &= 0x3ff;
        return c;
    }
    return -1;
}

/* 0x13c962: packs frame into 0x37f198, leaving out the bytes of data that are
 * zero, and returns the length. Of frame's number only the low byte goes. */
int sub_13c962(const netframe_t *frame)
{
    int i, length;

    dat_37f198[1] = frame->number;
    dat_37f198[2] = frame->data[0];
    dat_37f198[3] = frame->data[1];
    dat_37f198[4] = frame->data[2];
    dat_37f198[5] = frame->data[3];
    dat_37f198[6] = frame->data[4];
    dat_37f198[7] = frame->data[5];
    dat_37f198[8] = frame->data[6];
    dat_37f198[9] = (frame->bits[0] & 0x33) | ((frame->bits[1] & 0x33) << 2);
    length = 2;
    dat_37f198[0] = 0;
    for (i = 0; i < 8; i++) {
        if (dat_37f198[i + 2]) {
            dat_37f198[length++] = dat_37f198[i + 2];
        } else {
            dat_37f198[0] |= 1 << i;
        }
    }
    return length;
}

/* 0x13c9fb: unpacks the packet at 0x37f188 into frame and returns 13, a
 * frame's size. The number's other bytes are those of the last frame's
 * (0x37fb35), one 256 higher if the low byte is less than that one's. */
int sub_13c9fb(netframe_t *frame)
{
    unsigned int i;
    int j, k, packed;
    uint32_t number;

    number = dat_37fb28[1].number;
    packed = 10;
    for (i = 0; i < 8; i++) {
        if (dat_37f188[0] & (1 << i)) {
            packed--;
        }
    }
    for (j = 9, k = 7; k != -1; j--, k--) {
        if (dat_37f188[0] & (1 << k)) {
            dat_37f188[j] = 0;
        } else {
            dat_37f188[j] = dat_37f188[--packed];
        }
    }
    if (dat_37f188[1] < (number & 0xff)) {
        number += 0x100;
    }
    frame->number = (number & 0xffffff00) | dat_37f188[1];
    frame->data[0] = dat_37f188[2];
    frame->data[1] = dat_37f188[3];
    frame->data[2] = dat_37f188[4];
    frame->data[3] = dat_37f188[5];
    frame->data[4] = dat_37f188[6];
    frame->data[5] = dat_37f188[7];
    frame->data[6] = dat_37f188[8];
    frame->bits[0] = dat_37f188[9] & 0x33;
    frame->bits[1] = (dat_37f188[9] & 0xcc) >> 2;
    return sizeof(netframe_t);
}

/* 0x13caee: puts frame in the ring to send as a packet: a byte of 0x80 and
 * the checksum's two nibbles xored, the checksum (each byte xored into it
 * rotated left once), and the bytes sub_13c962 packs. If none of the last
 * packet has been given to the UART yet, this one takes its place. Then gives
 * the UART what it can take; interrupts are disabled around both accesses of
 * the positions the handler moves. */
void sub_13caee(const netframe_t *frame)
{
    unsigned int length, i;
    unsigned int sum;
    int head;
    unsigned int since;

    length = sub_13c962(frame);
    sum = 0;
    for (i = 0; i < length; i++) {
        sum = asm_rolb(sum);
        sum ^= dat_37f198[i];
    }
    head = ((sum & 0xf) | 0x80) ^ ((sum >> 4) & 0xf);
    asm_pushf_cli();
    since = (dat_1727b8 - dat_1727c0) & 0x3ff;
    if (((dat_1727b8 - dat_1727bc) & 0x3ff) > since) {
        dat_1727b8 = dat_1727c0;
    }
    dat_1727c0 = dat_1727b8;
    asm_popf();
    for (i = 0; i < length + 2; i++) {
        switch (i) {
        case 0:
            dat_37f1a8[dat_1727b8++] = head;
            break;
        case 1:
            dat_37f1a8[dat_1727b8++] = sum;
            break;
        default:
            dat_37f1a8[dat_1727b8++] = dat_37f198[i - 2];
            break;
        }
        dat_1727b8 &= 0x3ff;
        if (dat_1727b8 == dat_1727bc) {
            dat_1727bc = (dat_1727b8 + 1) & 0x3ff;
        }
    }
    asm_pushf_cli();
    sub_13c6e0();
    asm_popf();
}

/* 0x13cc00: takes what the UART has received with interrupts disabled, then
 * looks in the ring received for a packet: a byte of 0x80 and two nibbles, the
 * checksum and as many bytes as the third says are not zero. One whose
 * checksum agrees is taken out and unpacked into frame, and 1 returned. A
 * wrong checksum is counted in 0x1727c4; past it, or a first byte that is
 * not a packet's, one byte is passed over and the search goes on. 0 when
 * what is left is not a whole packet. The first
 * byte's test reads (low nibble == the checksum's low nibble) ^ its high
 * nibble, as C's precedence gives it. Differs in one byte: the original
 * compares the first byte's nibble with the checksum's, ours the other way
 * round. */
int sub_13cc00(netframe_t *frame)
{
    unsigned int avail, check, bits, packed, sum, i;
    int first;

    asm_pushf_cli();
    sub_13c675();
    asm_popf();
    for (;;) {
        avail = (dat_1727b0 - dat_1727b4) & 0x3ff;
        if (avail < 4) {
            break;
        }
        first = dat_37f5a8[dat_1727b4 & 0x3ff];
        check = dat_37f5a8[(dat_1727b4 + 1) & 0x3ff];
        if ((first & 0xf0) == 0x80 && (check & 0xf) == (first & 0xf) ^ ((check >> 4) & 0xf)) {
            bits = dat_37f5a8[(dat_1727b4 + 2) & 0x3ff];
            packed = 10;
            for (i = 0; i < 8; i++) {
                if (bits & (1 << i)) {
                    packed--;
                }
            }
            if (packed + 2 > avail) {
                break;
            }
            sum = 0;
            for (i = 0; i < packed; i++) {
                sum = asm_rolb(sum);
                sum ^= dat_37f5a8[(dat_1727b4 + i + 2) & 0x3ff];
            }
            if (check == sum) {
                for (i = 0; i < packed; i++) {
                    dat_37f188[i] = dat_37f5a8[(dat_1727b4 + i + 2) & 0x3ff];
                }
                dat_1727b4 = (dat_1727b4 + packed + 2) & 0x3ff;
                sub_13c9fb(frame);
                return 1;
            }
            dat_1727c4++;
        }
        dat_1727b4 = (dat_1727b4 + 1) & 0x3ff;
    }
    return 0;
}

/* 0x13cd7d: sets up the UART at port: bits of data (5 to 8, else 8), stop bits
 * (1 or 2), parity ('NONE', 'ODD' or 'EVEN'), baud from clock, and the FIFO's
 * threshold fifo (1, 4, 8 or 14 bytes, or 0 for none); installs the handler on
 * irq. Returns 0, or -1 without a port, a UART or an IRQ. Differs: the
 * original keeps bits in a frame slot and baud in EBP, and shifts the stop
 * bits' field ahead of the parity's switch; ours keeps bits in EBP, shifts
 * both after it, and the other registers follow. */
int sub_13cd7d(int port, int bits, int stop_bits, uint32_t parity,
               uint32_t baud, uint32_t clock, int irq, int fifo)
{
    int failed, length, stops, kind;
    int control;
    uint32_t divisor;

    if (!port) {
        printf(dat_161a88);
        return -1;
    }
    dat_37fcf0 = port;
    outp(dat_37fcf0 + 1, 0);
    outp(dat_37fcf0 + 4, 0);
    outp(dat_37fcf0 + 4, 0x1f);
    outp(dat_37fcf0 + 4, 0);
    outp(dat_37fcf0 + 4, 0x10);
    failed = inp(dat_37fcf0 + 6);
    outp(dat_37fcf0 + 4, 0x1f);
    failed = (failed & 0xf0) | ((inp(dat_37fcf0 + 6) & 0xf0) != 0xf0);
    outp(dat_37fcf0 + 4, 0);
    if (failed) {
        printf(dat_161aa0);
        return -1;
    }
    if (!irq) {
        printf(dat_161aaa);
        return -1;
    }
    switch (bits) {
    case 5:
        length = 0;
        break;
    case 6:
        length = 1;
        break;
    case 7:
        length = 2;
        break;
    case 8:
    default:
        length = 3;
        break;
    }
    switch (stop_bits) {
    case 1:
        stops = 0;
        break;
    case 2:
        stops = 1;
        break;
    default:
        stops = 0;
        break;
    }
    switch (parity) {
    case 'ODD':
        kind = 1;
        break;
    case 'EVEN':
        kind = 3;
        break;
    case 'NONE':
        kind = 0;
        break;
    default:
        kind = 0;
        break;
    }
    control = (stops << 2) | (kind << 3) | length;
    outp(dat_37fcf0 + 3, control);
    outp(dat_37fcf0 + 1, 0);
    divisor = clock / (baud << 4);
    outp(dat_37fcf0 + 3, 0x80);
    outp(dat_37fcf0, divisor & 0xff);
    outp(dat_37fcf0 + 1, (divisor >> 8) & 0xff);
    outp(dat_37fcf0 + 3, control);
    switch (fifo) {
    case 0:
        outp(dat_37fcf0 + 2, 0);
        break;
    case 1:
        outp(dat_37fcf0 + 2, 7);
        break;
    case 4:
        outp(dat_37fcf0 + 2, 0x47);
        break;
    case 8:
        outp(dat_37fcf0 + 2, 0x87);
        break;
    case 14:
        outp(dat_37fcf0 + 2, 0xc7);
        break;
    }
    if ((inp(dat_37fcf0 + 2) & 0xc0) == 0xc0 && fifo) {
        dat_37fce4 = 1;
        dat_37fcec = 0;
        dat_37fce8 = 16;
    } else {
        outp(dat_37fcf0 + 2, 0);
        dat_37fce4 = 0;
        dat_37fcec = 0;
        dat_37fce8 = 1;
    }
    if (dat_37fce4) {
        printf(dat_161ac1);
    } else {
        printf(dat_161ad7);
    }
    inp(dat_37fcf0 + 6);
    outp(dat_37fcf0 + 4, 0xb);
    inp(dat_37fcf0 + 5);
    sub_13c7c4(irq);
    printf(dat_161ae7, dat_37fcf0, dat_37fcd8, dat_37fcd0);
    outp(dat_37fcf0 + 1, 1);
    return 0;
}

/* 0x13d03c: turns the UART's interrupts, FIFO and modem lines off and removes
 * the handler. */
void sub_13d03c(void)
{
    outp(dat_37fcf0 + 1, 0);
    outp(dat_37fcf0 + 2, 0);
    outp(dat_37fcf0 + 4, 0);
    sub_13c883();
}

/* 0x13d062: prints the UART's first 7 registers, with the divisor's latch
 * both ways. No call of it was found. */
void sub_13d062(void)
{
    unsigned int i;

    printf(dat_161b06);
    for (i = 0; i < 7; i++) {
        printf(dat_161b09, i, inp(dat_37fcf0 + i));
    }
    outp(dat_37fcf0 + 3, inp(dat_37fcf0 + 3) ^ 0x80);
    printf(dat_161b12);
    for (i = 0; i < 7; i++) {
        printf(dat_161b09, i, inp(dat_37fcf0 + i));
    }
    outp(dat_37fcf0 + 3, inp(dat_37fcf0 + 3) ^ 0x80);
    printf(dat_161b06);
}

/* 0x172800: how many tick counts are saved at 0x37efe8. */
extern int32_t dat_172800;
extern int32_t dat_37efe8[8];
/* 0x172808: the tick at which 0x13d4d3 sets 0x172804, 0 when it is not
 * waiting. */
extern int32_t dat_172804, dat_172808;
/* 0x37fcf8: the DOS memory of the buffers, as 0x1397f2 gave it. */
extern uint32_t dat_37fcf8;
extern char dat_161b14[], dat_161b2b[], dat_161b45[], dat_161b4f[];
extern char dat_161b5f[], dat_161b71[], dat_161b7a[], dat_161b8a[];
extern char dat_161ba6[], dat_161bbc[], dat_161bd4[], dat_161bed[];
extern char dat_161bfc[], dat_161c12[];

/* 0x13d102: saves the tick count. */
void sub_13d102(void)
{
    if (dat_172800 > 7) {
        printf(dat_161b14);
        exit(1);
    }
    dat_37efe8[dat_172800++] = dat_3435e4;
}

/* 0x13d13e: sets the tick count back to the last one saved. */
void sub_13d13e(void)
{
    if (dat_172800 == 0) {
        printf(dat_161b2b);
        exit(1);
    }
    dat_3435e4 = dat_37efe8[--dat_172800];
}

/* 0x13d17a: clears the keys and the two flags that come with them. */
void sub_13d17a(void)
{
    int i;

    for (i = 0; i < 0x100; i += 4) {
        *(uint32_t *)(dat_342bd8 + i) = 0;
    }
    dat_3354e0 = 0;
    dat_3354dc = 0;
}

/* 0x13d19d: sets the keys, by scan code, and the two flags, of the bits set in
 * keys. */
void sub_13d19d(uint32_t keys)
{
    if (keys & 1) {
        dat_342bd8[0x19] = 1;
    }
    if (keys & 2) {
        dat_342bd8[0x02] = 1;
    }
    if (keys & 4) {
        dat_342bd8[0x03] = 1;
    }
    if (keys & 8) {
        dat_342bd8[0x04] = 1;
    }
    if (keys & 0x10) {
        dat_342bd8[0x05] = 1;
    }
    if (keys & 0x20) {
        dat_342bd8[0x06] = 1;
    }
    if (keys & 0x40) {
        dat_342bd8[0x0c] = 1;
    }
    if (keys & 0x80) {
        dat_342bd8[0x0d] = 1;
    }
    if (keys & 0x100) {
        dat_342bd8[0x2a] = dat_342bd8[0x36] = 1;
    }
    if (keys & 0x200) {
        dat_342bd8[0x4b] = 1;
    }
    if (keys & 0x400) {
        dat_342bd8[0x4d] = 1;
    }
    if (keys & 0x800) {
        dat_342bd8[0x48] = 1;
    }
    if (keys & 0x1000) {
        dat_342bd8[0x50] = 1;
    }
    if (keys & 0x2000) {
        dat_342bd8[0x1c] = 1;
    }
    if (keys & 0x4000) {
        dat_342bd8[0x39] = 1;
    }
    if (keys & 0x8000) {
        dat_342bd8[0x3b] = 1;
    }
    if (keys & 0x10000) {
        dat_342bd8[0x3c] = 1;
    }
    if (keys & 0x20000) {
        dat_342bd8[0x3d] = 1;
    }
    if (keys & 0x40000) {
        dat_342bd8[0x3e] = 1;
    }
    if (keys & 0x80000) {
        dat_342bd8[0x3f] = 1;
    }
    if (keys & 0x100000) {
        dat_342bd8[0x40] = 1;
    }
    if (keys & 0x200000) {
        dat_342bd8[0x41] = 1;
    }
    if (keys & 0x400000) {
        dat_342bd8[0x42] = 1;
    }
    if (keys & 0x800000) {
        dat_342bd8[0x43] = 1;
    }
    if (keys & 0x1000000) {
        dat_342bd8[0x44] = 1;
    }
    if (keys & 0x2000000) {
        dat_342bd8[0x57] = 1;
    }
    if (keys & 0x4000000) {
        dat_342bd8[0x32] = 1;
    }
    if (keys & 0x8000000) {
        dat_342bd8[0x38] = 1;
    }
    if (keys & 0x10000000) {
        dat_342bd8[0x01] = 1;
    }
    if (keys & 0x20000000) {
        dat_3354e0 = 1;
    }
    if (keys & 0x40000000) {
        dat_3354dc = 1;
    }
}

/* 0x13d337: the keys and the two flags as 0x13d19d's bits. */
uint32_t sub_13d337(void)
{
    uint32_t keys;

    keys = 0;
    if (dat_342bd8[0x19]) {
        keys |= 1;
    }
    if (dat_342bd8[0x02]) {
        keys |= 2;
    }
    if (dat_342bd8[0x03]) {
        keys |= 4;
    }
    if (dat_342bd8[0x04]) {
        keys |= 8;
    }
    if (dat_342bd8[0x05]) {
        keys |= 0x10;
    }
    if (dat_342bd8[0x06]) {
        keys |= 0x20;
    }
    if (dat_342bd8[0x0c]) {
        keys |= 0x40;
    }
    if (dat_342bd8[0x0d]) {
        keys |= 0x80;
    }
    if (dat_342bd8[0x36] || dat_342bd8[0x2a]) {
        keys |= 0x100;
    }
    if (dat_342bd8[0x4b]) {
        keys |= 0x200;
    }
    if (dat_342bd8[0x4d]) {
        keys |= 0x400;
    }
    if (dat_342bd8[0x48]) {
        keys |= 0x800;
    }
    if (dat_342bd8[0x50]) {
        keys |= 0x1000;
    }
    if (dat_342bd8[0x1c]) {
        keys |= 0x2000;
    }
    if (dat_342bd8[0x39]) {
        keys |= 0x4000;
    }
    if (dat_342bd8[0x3b]) {
        keys |= 0x8000;
    }
    if (dat_342bd8[0x3c]) {
        keys |= 0x10000;
    }
    if (dat_342bd8[0x3d]) {
        keys |= 0x20000;
    }
    if (dat_342bd8[0x3e]) {
        keys |= 0x40000;
    }
    if (dat_342bd8[0x3f]) {
        keys |= 0x80000;
    }
    if (dat_342bd8[0x40]) {
        keys |= 0x100000;
    }
    if (dat_342bd8[0x41]) {
        keys |= 0x200000;
    }
    if (dat_342bd8[0x42]) {
        keys |= 0x400000;
    }
    if (dat_342bd8[0x43]) {
        keys |= 0x800000;
    }
    if (dat_342bd8[0x44]) {
        keys |= 0x1000000;
    }
    if (dat_342bd8[0x57]) {
        keys |= 0x2000000;
    }
    if (dat_342bd8[0x32]) {
        keys |= 0x4000000;
    }
    if (dat_342bd8[0x38]) {
        keys |= 0x8000000;
    }
    if (dat_342bd8[0x01]) {
        keys |= 0x10000000;
    }
    if (dat_3354e0) {
        keys |= 0x20000000;
    }
    if (dat_3354dc) {
        keys |= 0x40000000;
    }
    return keys;
}

/* 0x13d4d3: sets 0x172804 once 50 ticks have passed since the first call. Its
 * three parameters are not used: the callers pass (0, 63, 0) and (63, 0, 0),
 * which may be a colour. */
void sub_13d4d3(int a, int b, int c)
{
    if (dat_172808) {
        if (dat_172808 > dat_3435e4) {
            return;
        }
    } else {
        dat_172808 = dat_3435e4 + 50;
        return;
    }
    if (!dat_172804) {
        dat_172804 = 1;
    }
}

/* 0x13d509: ends that wait. */
void sub_13d509(void)
{
    dat_172808 = 0;
    if (dat_172804) {
        dat_172804 = 0;
    }
}

/* 0x13d526: the time of day in seconds. No call of it was found. It ends in a
 * jump into 0x13d062's end. */
int sub_13d526(void)
{
    struct dostime_t time;

    _dos_gettime(&time);
    return time.hour * 3600 + time.minute * 60 + time.second;
}

/* 0x13d566: the time of day in hundredths of a second. */
int sub_13d566(void)
{
    struct dostime_t time;

    _dos_gettime(&time);
    return time.hour * 360000 + time.minute * 6000 + time.second * 100
        + time.hsecond;
}

/* 0x13d5b0: calls real-mode interrupt number with the registers at real
 * (DPMI function 0x300, through intr). */
void sub_13d5b0(int number, dpmiregs_t *real)
{
    union REGPACK regs;
    struct SREGS segments;

    memset(&regs, 0, sizeof regs);
    segread(&segments);
    regs.x.eax = 0x300;
    regs.x.ebx = number;
    regs.x.ecx = 0;
    regs.x.es = segments.es;
    regs.x.edi = (uint32_t)real;
    intr(0x31, &regs);
}

/* 0x13d603: is machine's address the sender's of the packet in buffer? */
int sub_13d603(int buffer, int machine)
{
    long i;

    for (i = 0; i < 10; i++) {
        if (dat_37fbf8[machine][i] != dat_37faa8[buffer]->source[i]) {
            return 0;
        }
    }
    return 1;
}

/* 0x13d640: compares the addresses of two machines: -1, 0 or 1. */
int sub_13d640(int a, int b)
{
    long i;

    for (i = 0; i < 10; i++) {
        if (dat_37fbf8[a][i] < dat_37fbf8[b][i]) {
            return -1;
        }
        if (dat_37fbf8[a][i] > dat_37fbf8[b][i]) {
            return 1;
        }
    }
    return 0;
}

/* 0x13d68f: puts the machines in the order of their addresses, with each one's
 * place and who is first. */
void sub_13d68f(void)
{
    int i, j, swapped, machine;

    for (i = 0; i < 16; i++) {
        dat_37f108[i] = i;
    }
    swapped = 1;
    while (swapped) {
        swapped = 0;
        for (i = 1; i < dat_37fccc; i++) {
            if (sub_13d640(dat_37f108[i - 1], dat_37f108[i]) < 0) {
                machine = dat_37f108[i - 1];
                dat_37f108[i - 1] = dat_37f108[i];
                dat_37f108[i] = machine;
                swapped = 1;
            }
        }
    }
    for (i = 0; i < dat_37fccc; i++) {
        for (j = 0; j < dat_37fccc; j++) {
            if (i == dat_37f108[j]) {
                dat_37f148[i] = j;
            }
        }
    }
    dat_37fcfc = dat_37f108[0];
    dat_37fcf4 = dat_37f108[0] == 0;
}

/* 0x13d74d: sends frame to machine, or to all of them (a negative number),
 * from buffer 0; a number past the count sends nothing, the count itself does
 * send, to what the table holds there. Differs in registers: ours has EAX and
 * EDX the other way round in the loop over the node, and the buffer's pointer
 * in ESI after it, where the original has it in EDX. */
void sub_13d74d(int machine, netframe_t frame)
{
    dpmiregs_t real;
    netbuffer_t *packet;
    int buffer, i, j;

    if (machine < 0 || machine <= dat_37fccc) {
        buffer = 0;
        memset(&real, 0, sizeof real);
        real.es = (int)dat_37faa8[buffer] >> 4;
        real.esi = (int)dat_37faa8[buffer] & 0xf;
        real.ebx = 3;
        while (dat_37faa8[buffer]->in_use) {
        }
        if (dat_37faa8[buffer]->completion) {
            printf(dat_161b45, dat_37faa8[buffer]->completion);
            exit(1);
        }
        memset(dat_37faa8[buffer], 0, sizeof(netbuffer_t));
        for (i = 0; i < 4; i++) {
            dat_37faa8[buffer]->source[i] =
                dat_37faa8[buffer]->destination[i] = dat_37fbf8[0][i];
        }
        for (j = 0; j < 6; j++) {
            dat_37faa8[buffer]->source[4 + j] = dat_37fbf8[0][4 + j];
            if (machine < 0) {
                dat_37faa8[buffer]->immediate[j] =
                    dat_37faa8[buffer]->destination[4 + j] = 0xff;
            } else {
                dat_37faa8[buffer]->immediate[j] =
                    dat_37faa8[buffer]->destination[4 + j] =
                        dat_37fbf8[machine][4 + j];
            }
        }
        packet = dat_37faa8[buffer];
        packet->type = 4;
        packet->socket = dat_1727e8;
        packet->fragment_segment = (int)&packet->checksum >> 4;
        packet->fragment_offset = (int)&dat_37faa8[buffer]->checksum & 0xf;
        packet->fragment_size = 0x2b;
        packet->fragments = 1;
        packet->destination_socket = packet->source_socket = dat_1727e8;
        packet->frame = frame;
        sub_13d5b0(0x7a, &real);
        if (real.eax & 0xff) {
            printf(dat_161b4f, real.eax & 0xff);
            exit(1);
        }
    }
}

/* 0x13d8f9: gives buffer to the driver to receive a packet into. Differs in
 * order: ours stores fragment_size and fragments ahead of
 * fragment_offset. */
void sub_13d8f9(int buffer)
{
    dpmiregs_t real;
    netbuffer_t *packet;

    memset(dat_37faa8[buffer], 0, sizeof(netbuffer_t));
    packet = dat_37faa8[buffer];
    packet->type = 4;
    packet->socket = dat_1727e8;
    packet->fragment_segment = (int)&packet->checksum >> 4;
    packet->fragment_offset = (int)&dat_37faa8[buffer]->checksum & 0xf;
    packet->fragment_size = 0x2b;
    packet->fragments = 1;
    memset(&real, 0, sizeof real);
    real.es = (int)dat_37faa8[buffer] >> 4;
    real.ebx = 4;
    real.esi = (int)dat_37faa8[buffer] & 0xf;
    sub_13d5b0(0x7a, &real);
    if (real.eax & 0xff) {
        printf(dat_161b5f, real.eax & 0xff);
        exit(1);
    }
}

/* 0x13d9c1: takes the frames that have come over the serial port, keeping the
 * newest that is not 0x13d9f9's. */
void sub_13d9c1(void)
{
    netframe_t frame;

    while (sub_13cc00(&frame)) {
        if (frame.keys != 0xd72b524d && frame.number >= dat_37fb28[1].number) {
            dat_37fb28[1] = frame;
        }
    }
}

/* 0x13d9f9: takes the same frames, keeping those whose keys are 0xd72b524d,
 * and says whether one came. */
int sub_13d9f9(void)
{
    netframe_t frame;
    int found;

    found = 0;
    while (sub_13cc00(&frame)) {
        if (frame.keys == 0xd72b524d) {
            dat_37fb28[1] = frame;
            found = 1;
        }
    }
    return found;
}

/* 0x13da2b: takes the packets received, keeping each machine's newest frame
 * whose keys are not 0xd72b524d. */
void sub_13da2b(void)
{
    unsigned int i, j;

    for (i = 1; i < 32; i++) {
        if (!dat_37faa8[i]->in_use) {
            if (dat_37faa8[i]->completion) {
                printf(dat_161b71, dat_37faa8[i]->completion);
                exit(1);
            }
            if (dat_37faa8[i]->frame.keys != 0xd72b524d) {
                for (j = 1; j < dat_37fccc; j++) {
                    if (sub_13d603(i, j)
                        && dat_37faa8[i]->frame.number
                            >= dat_37fb28[j].number) {
                        dat_37fb28[j] = dat_37faa8[i]->frame;
                    }
                }
            }
            sub_13d8f9(i);
        }
    }
}

/* 0x13daf9: takes the packets received while machines are looked for: of
 * those whose keys are 0xd72b524d, a new sender is added to the table, and a
 * known one's frame, but not machine 0's, is replaced if its field_8 is less
 * than the one kept. Returns how many machines there are. */
int sub_13daf9(void)
{
    unsigned int i, j;
    int found;
    long k;

    for (i = 1; i < 32; i++) {
        if (!dat_37faa8[i]->in_use) {
            if (dat_37faa8[i]->completion) {
                printf(dat_161b71, dat_37faa8[i]->completion);
                exit(1);
            }
            if (dat_37faa8[i]->frame.keys == 0xd72b524d) {
                found = 0;
                for (j = 0; j < dat_37fccc; j++) {
                    if (sub_13d603(i, j)) {
                        if (j && dat_37fb28[j].field_8
                                > dat_37faa8[i]->frame.field_8) {
                            dat_37fb28[j] = dat_37faa8[i]->frame;
                        }
                        found = 1;
                    }
                }
                if (!found) {
                    if (dat_37fccc < 16) {
                        k = 0;
                        for (; k < 10; k++) {
                            dat_37fbf8[dat_37fccc][k] =
                                dat_37faa8[i]->source[k];
                        }
                        dat_37fb28[dat_37fccc] = dat_37faa8[i]->frame;
                        dat_37fccc++;
                    } else {
                        printf(dat_161b7a);
                    }
                }
            }
            sub_13d8f9(i);
        }
    }
    return dat_37fccc;
}

/* 0x13dc31: makes the 32 buffers in DOS memory and has all but the first
 * receive. */
void sub_13dc31(void)
{
    netbuffer_t *buffers;
    int i;

    dat_37fcf8 = sub_1397f2(32 * sizeof(netbuffer_t));
    buffers = (netbuffer_t *)((dat_37fcf8 & 0xffff) << 4);
    memset(buffers, 0, 32 * sizeof(netbuffer_t));
    for (i = 0; i < 32; i++) {
        dat_37faa8[i] = &buffers[i];
    }
    for (i = 1; i < 32; i++) {
        sub_13d8f9(i);
    }
}

/* 0x13dc89: frees them. */
int sub_13dc89(void)
{
    return sub_139873(dat_37fcf8);
}

/* 0x13dc93: asks IPX for this machine's address (function 9) and puts it first
 * in the table. */
void sub_13dc93(void)
{
    dpmiregs_t real;
    uint32_t block;

    block = sub_1397f2(0x20);
    if (!block) {
        printf(dat_161b8a);
        exit(1);
    } else {
        printf(dat_161ba6);
    }
    memset(&real, 0, sizeof real);
    real.ebx = 9;
    real.es = block;
    real.esi = 0;
    sub_13d5b0(0x7a, &real);
    memcpy(dat_37fbf8[0], (void *)((block & 0xffff) << 4),
           sizeof dat_37fbf8[0]);
    if (sub_139873(block)) {
        printf(dat_161bbc);
        exit(1);
    } else {
        printf(dat_161bd4);
    }
}

/* 0x13dd67: opens the socket (function 0). */
void sub_13dd67(void)
{
    dpmiregs_t real;

    memset(&real, 0, sizeof real);
    real.eax = 0;
    real.ebx = 0;
    real.edx = dat_1727e8;
    sub_13d5b0(0x7a, &real);
    switch (real.eax & 0xff) {
    case 0:
        break;
    case 0xfe:
        printf(dat_161bed);
        exit(1);
        break;
    case 0xff:
        printf(dat_161bfc);
        exit(1);
        break;
    default:
        printf(dat_161c12, real.eax & 0xff);
        exit(1);
        break;
    }
}

/* 0x13ddf7: closes it (function 1). It ends in a jump into 0x13dd67's
 * end. */
void sub_13ddf7(void)
{
    dpmiregs_t real;

    memset(&real, 0, sizeof real);
    real.ebx = 1;
    real.edx = dat_1727e8;
    sub_13d5b0(0x7a, &real);
}

/* 0x13de2a: clears the machines' frames. */
void sub_13de2a(void)
{
    int i;

    for (i = 0; i < 16; i++) {
        dat_37fb28[i].number = 0;
        dat_37fb28[i].keys = 0;
        dat_37fb28[i].field_8 = 0;
        dat_37fb28[i].field_9 = 0;
        dat_37fb28[i].field_a = 0;
        dat_37fb28[i].field_b = 0;
    }
}

/* 0x13de64: a copy, from malloc, of what follows key in text up to a space,
 * or 0 if key is not there or ends the text. */
char *sub_13de64(const char *text, const char *key)
{
    int length;
    int i;
    char *at, *copy;

    at = strstr(text, key);
    if (!at) {
        return 0;
    }
    at += strlen(key);
    length = strlen(at);
    if (!length) {
        return 0;
    }
    for (i = 0; i < length && at[i] != ' '; i++) {
    }
    length = i;
    copy = malloc(length + 1);
    for (i = 0; i < length; i++) {
        copy[i] = at[i];
    }
    copy[i] = '\0';
    return copy;
}


/* The settings, by NETINFO's letters. 0x1727c8: -C, the net configuration
 * file's name (inferred from its messages), 0 for none. 0x1727cc: -W, the
 * seconds to wait for machines. 0x1727d0: -T, 0x1727d4: -P, 0x1727e8: -S, the
 * socket. The -M_ ones are the serial port's: 0x1727e0: -M_P, 0x1727dc: -M_I,
 * 0x1727d8: -M_B, 0x1727e4: -M_T; any of the four sets 0x1727fc. 0x37f008:
 * -M_D's text in capitals; its size is inferred from what follows it. */
extern char *dat_1727c8;
extern int32_t dat_1727cc, dat_1727d0, dat_1727d4, dat_1727d8, dat_1727dc;
extern int32_t dat_1727e0, dat_1727e4;
extern char dat_37f008[256];
/* 0x37fcc8: the number in the first machine's frame ("Netseed"). */
extern int32_t dat_37fcc8;
extern char dat_161c25[], dat_161c2e[], dat_161c35[], dat_161c4e[];
extern char dat_161c77[], dat_161c7f[], dat_161c82[], dat_161c85[];
extern char dat_161c88[], dat_161c8b[], dat_161c8e[], dat_161c93[];
extern char dat_161c98[], dat_161c9d[], dat_161ca2[], dat_161ca7[];
extern char dat_161cc9[], dat_161ce1[], dat_161cf3[], dat_161d25[];
extern char dat_161d40[], dat_161d5d[], dat_161d6c[], dat_161d6f[];
extern char dat_161d80[], dat_161d99[], dat_161da7[], dat_161db4[];
extern char dat_161db6[], dat_161db8[], dat_161dbc[], dat_161dbf[];
extern char dat_161dc1[], dat_161dc3[], dat_161ded[], dat_161e17[];
extern char dat_161e1b[], dat_161e39[], dat_161e57[], dat_161e73[];
extern char dat_161e7c[], dat_161e89[], dat_161e92[], dat_161ea1[];
extern char dat_161eb6[], dat_161ec5[], dat_161ed5[], dat_161ee8[];
extern char dat_161efc[], dat_161f08[], dat_161f15[], dat_161f17[];
extern char dat_161f30[], dat_161f53[], dat_161f60[], dat_161f77[];
/* 0x37efe0: over the serial port, the two machines' numbers, a byte each. */
extern uint32_t dat_37efe0[2];
/* 0x17280c, 0x1727ec, 0x1727f0, 0x1727c4: counts that 0x13ed16 prints as O, R,
 * C and E, R and E also as percentages of C. 0x13cc00, which is not in C,
 * counts in 0x1727c4. */
extern int32_t dat_17280c, dat_1727ec, dat_1727f0;
extern char dat_161f88[];
/* 0x37f9a8: a text printed as it stands when the game ends; its size is
 * inferred from what follows it. */
extern char dat_37f9a8[256];
/* 0x172810: set outside what 0x13efe5 does on the 10th screen of dat_171d1d.
 * 0x172814: how many more of that screen's calls it takes. 0x172818: the
 * machines whose keys and mouse 0x13f8b9 adds up, a bit each. */
extern int32_t dat_172810, dat_172814, dat_172818;
/* 0x17281c: for each of 4 teams, the machine that takes it. */
extern int32_t dat_17281c[4];
/* 0x37efa0: for each machine, a bit for each team it chose. 0x37fcc4:
 * dat_3590a4 as 0x13efe5 last saw it. */
extern uint32_t dat_37efa0[16], dat_37fcc4;
/* 0x1728dc: the characters a message may have. */
extern char dat_1728dc[53];
extern char dat_172882[], dat_1728ab[];
/* 0x172915: how much of the message at 0x37fd0c has come. 0x172919 and
 * 0x17291d: the two of the sender's slots that 0x13f225 compares with this
 * machine's place. 0x172921: set while a message comes in. 0x172925: set
 * until the one that came is shown as the weapon's name again. */
extern int32_t dat_172915, dat_172919, dat_17291d, dat_172921, dat_172925;
extern char dat_37fd0c[41];
/* 0x17292d: dat_33706a.field_1b1a when the strip was last drawn. */
extern uint32_t dat_17292d;
/* The message being typed. 0x17282c: how far it is (the cases of 0x13f3e3).
 * 0x172830: the line, the team's name and then up to column 40 what is typed;
 * 0x1728d4: where the next character goes. 0x1728d8: the team it is for, 4
 * for all. 0x37fc98: the bytes 0x1163e2 is given, one a call, 0x172911 how
 * many of them it has had. */
extern uint32_t dat_17282c;
extern char dat_172830[41];
extern int32_t dat_1728d4, dat_1728d8, dat_172911;
extern uint8_t dat_37fc98[44];
extern char dat_172859[41];
extern char dat_161f96[], dat_161fbf[], dat_161fe8[];
/* 0x172931: the first machine's number as 0x13fcba last took its frame.
 * 0x1727f4: the keys of that frame. */
extern int32_t dat_172931;
extern uint32_t dat_1727f4;

/* 0x13ded3: prints the settings. */
void sub_13ded3(void)
{
    if (!dat_1727c8) {
        printf(dat_161c25);
    } else {
        printf(dat_161c2e, dat_1727c8);
    }
    printf(dat_161c35, dat_1727cc, dat_1727e8, dat_1727d0, dat_1727d4);
    if (dat_1727fc) {
        printf(dat_161c4e, dat_1727e0, dat_1727dc, dat_1727d8, dat_1727e4,
               dat_37f008);
    }
}

/* 0x13df69: takes the settings from NETINFO and prints them; 0 if there is no
 * such variable. */
int sub_13df69(void)
{
    char *value;
    int i;

    dat_37f008[0] = '\0';
    if (!getenv(dat_161c77)) {
        return 0;
    }
    dat_1727c8 = sub_13de64(getenv(dat_161c77), dat_161c7f);
    value = sub_13de64(getenv(dat_161c77), dat_161c82);
    if (value) {
        dat_1727cc = strtol(value, 0, 10);
        free(value);
    }
    value = sub_13de64(getenv(dat_161c77), dat_161c85);
    if (value) {
        dat_1727e8 = strtol(value, 0, 16);
        free(value);
    }
    value = sub_13de64(getenv(dat_161c77), dat_161c88);
    if (value) {
        dat_1727d0 = strtol(value, 0, 10);
        free(value);
    }
    value = sub_13de64(getenv(dat_161c77), dat_161c8b);
    if (value) {
        dat_1727d4 = strtol(value, 0, 10);
        free(value);
    }
    value = sub_13de64(getenv(dat_161c77), dat_161c8e);
    if (value) {
        dat_1727e0 = strtol(value, 0, 16);
        free(value);
        dat_1727fc = 1;
    }
    value = sub_13de64(getenv(dat_161c77), dat_161c93);
    if (value) {
        dat_1727dc = strtol(value, 0, 10);
        free(value);
        dat_1727fc = 1;
    }
    value = sub_13de64(getenv(dat_161c77), dat_161c98);
    if (value) {
        dat_1727d8 = strtol(value, 0, 10);
        free(value);
        dat_1727fc = 1;
    }
    value = sub_13de64(getenv(dat_161c77), dat_161c9d);
    if (value) {
        dat_1727e4 = strtol(value, 0, 10);
        free(value);
        dat_1727fc = 1;
    }
    value = sub_13de64(getenv(dat_161c77), dat_161ca2);
    if (value) {
        i = 0;
        do {
            dat_37f008[i] = value[i];
            if (dat_37f008[i] >= 'a' && dat_37f008[i] <= 'z') {
                dat_37f008[i] -= 'a' - 'A';
            }
        } while (value[i++]);
        free(value);
        dat_1727fc = 1;
    }
    sub_13ded3();
    return 1;
}

/* 0x13e1ca: a check byte of the net configuration file: 0 when none is named
 * or there is no memory for it, 1 when it cannot be opened, else 2 or more. */
int sub_13e1ca(void)
{
    uint8_t *data;
    int i, size, crc;

    crc = 0;
    if (dat_1727c8) {
        if (sub_122f40(dat_1727c8)) {
            size = sub_11650a(dat_1727c8);
            data = malloc(size);
            if (!data) {
                printf(dat_161ca7);
                dat_1727c8 = 0;
            } else {
                printf(dat_161cc9);
                sub_11666b(dat_1727c8, data);
                crc = 0;
                for (i = 0; i < size; i++) {
                    crc = ((crc & 1) ? (crc >> 1) | 0x80 : crc >> 1) ^ data[i];
                }
                free(data);
                if (crc < 2) {
                    crc += 2;
                }
            }
        } else {
            crc = 1;
        }
    } else {
        printf(dat_161ce1);
    }
    return crc;
}

/* 0x13e283: compares the machines' check bytes (field_9 of their frames) and
 * drops the configuration file if one differs from machine 0's. */
void sub_13e283(void)
{
    int i;

    for (i = 1; i < dat_37fccc; i++) {
        if (dat_37fb28[i].field_9 != dat_37fb28[0].field_9) {
            dat_1727c8 = 0;
            printf(dat_161cf3, dat_37fb28[0].field_9);
            return;
        }
    }
    if (!dat_37fb28[0].field_9) {
        printf(dat_161d25, dat_37fb28[0].field_9);
    } else {
        printf(dat_161d40, dat_37fb28[0].field_9);
    }
}

/* 0x13e2fd: prints a machine's address, a hex digit at a time, and its place
 * in the order. */
void sub_13e2fd(int machine)
{
    int i;

    printf(dat_161d5d, machine);
    for (i = 0; i < 10; i++) {
        printf(dat_161d6c, dat_37fbf8[machine][i] >> 4);
        printf(dat_161d6c, dat_37fbf8[machine][i] & 0xf);
    }
    printf(dat_161d6f, dat_37f148[machine]);
}

/* 0x13e372: sends and takes frames with the keys 0xd72b524d until -W's seconds
 * are over. Each carries a random number in number, the seconds left in
 * field_8 and the configuration file's check byte in field_9; the least
 * seconds heard are taken, and a key pressed leaves 1. Then orders the
 * machines, takes the first one's number as the seed and compares the check
 * bytes. */
void sub_13e372(void)
{
    int last_seconds;
    int seconds;
    int send;
    int i;
    int players;
    uint32_t second;
    int last_players;

    last_seconds = last_players = -1;
    sub_13de2a();
    dat_37fb28[0].keys = 0xd72b524d;
    dat_37fb28[0].field_9 = sub_13e1ca();
    dat_37fb28[0].number = sub_13d566() * 0xb731137b;
    dat_3435e4 = 0;
    second = dat_3435e4;
    dat_37fccc = 1;
    seconds = dat_1727cc;
    send = dat_3435e4 + 10;
    while (seconds > 0) {
        if (send <= dat_3435e4) {
            dat_37fb28[0].field_8 = seconds;
            if (dat_1727fc) {
                sub_13caee(&dat_37fb28[0]);
            } else {
                sub_13d74d(-1, dat_37fb28[0]);
            }
            send = dat_3435e4 + 10;
        }
        while (second <= dat_3435e4) {
            seconds--;
            second += 50;
        }
        players = sub_13daf9();
        for (i = 1; i < dat_37fccc; i++) {
            if (dat_37fb28[i].field_8 < seconds) {
                second = dat_3435e4 + 50;
                seconds = dat_37fb28[i].field_8;
            }
        }
        if (seconds > 1 && kbhit()) {
            while (kbhit()) {
                getch();
            }
            seconds = 1;
            second = dat_3435e4 + 50;
        }
        if (seconds < 0) {
            seconds = 0;
        }
        if (seconds != last_seconds || players != last_players) {
            printf(dat_161d80, dat_37fccc, seconds);
        }
        last_players = players;
        last_seconds = seconds;
        fflush(stdout);
    }
    sub_13d68f();
    printf(dat_161b12);
    for (i = 0; i < dat_37fccc; i++) {
        sub_13e2fd(i);
    }
    printf(dat_161d99);
    sub_13e2fd(dat_37fcfc);
    dat_37fcc8 = dat_37fb28[dat_37fcfc].number;
    printf(dat_161da7, dat_37fcc8);
    sub_13e283();
    sub_13de2a();
}

/* 0x13e555: sends -M_D's text, if any, by the serial port, printing it, then
 * waits for the ring to send to empty. A backslash starts a command: '.'
 * prints a message; '0' turns a spinner until a key is pressed and prints what
 * has come in; '1' to '9' wait that many seconds, or until a key, and print
 * what has come in; '\\', 'E', 'N' and 'R' send a backslash, '=', a line feed
 * and a carriage return. */
void sub_13e555(void)
{
    int i, c, until, received;

    if (!dat_37f008[0]) {
        return;
    }
    while (kbhit()) {
        getch();
    }
    i = 0;
    while (dat_37f008[i]) {
        c = dat_37f008[i++];
        if (c == '\\') {
            if (dat_37f008[i]) {
                c = dat_37f008[i++];
                if (c == '.') {
                    printf(dat_161db4);
                }
                if (c == '0') {
                    while (dat_1727b8 != dat_1727bc) {
                    }
                    printf(dat_161db6);
                    while (!kbhit()) {
                        switch (c) {
                        case '|':
                            c = '/';
                            break;
                        case '/':
                            c = '-';
                            break;
                        case '-':
                            c = '\\';
                            break;
                        default:
                            c = '|';
                            break;
                        }
                        printf(dat_161db8, c);
                        fflush(stdout);
                    }
                    while ((c = sub_13c926()) >= 0) {
                        printf(dat_161dbc, c);
                    }
                    while (kbhit()) {
                        getch();
                    }
                }
                if (c == '\\') {
                    sub_13c8d3('\\');
                    printf(dat_161dbf);
                }
                if (c == 'E') {
                    sub_13c8d3('=');
                    printf(dat_161dc1);
                }
                if (c == 'N') {
                    sub_13c8d3('\n');
                    printf(dat_161dc3);
                }
                if (c == 'R') {
                    sub_13c8d3('\r');
                    printf(dat_161ded);
                }
                if (c >= '1' && c <= '9') {
                    while (dat_1727b8 != dat_1727bc) {
                    }
                    c = (c - '0') * 50;
                    printf(dat_161db6);
                    until = dat_3435e4 + c;
                    while (until > dat_3435e4) {
                        if (kbhit()) {
                            until = dat_3435e4;
                        }
                        printf(dat_161e17, (until - dat_3435e4) / 50);
                        fflush(stdout);
                    }
                    while ((received = sub_13c926()) >= 0) {
                        printf(dat_161dbc, received);
                    }
                    while (kbhit()) {
                        getch();
                    }
                }
            }
        } else {
            sub_13c8d3(c);
            printf(dat_161dbc, c);
        }
    }
    while (dat_1727b8 != dat_1727bc) {
    }
    printf(dat_161b12);
}

/* 0x13e7b1: 0x13e372's wait over the serial port, with one other machine. Each
 * takes a number of a byte, again if the other's frame has the same one; the
 * higher comes first, and the seed is made from both frames' numbers. players,
 * which the count printed is redrawn for, is set only when a frame with
 * another number comes: until then the original compares what EDI holds. */
void sub_13e7b1(void)
{
    int send;
    int last_players;
    int i;
    int last_seconds;
    int seconds;
    uint32_t second;
    int players;

    last_seconds = last_players = -1;
    while (kbhit()) {
        getch();
    }
    sub_13de2a();
    dat_37fb28[0].keys = 0xd72b524d;
    dat_37fb28[0].field_9 = sub_13e1ca();
    dat_37fb28[0].number = dat_37efe0[0] =
        (sub_13d566() * 0xb731137b) & 0xff;
    dat_3435e4 = 0;
    second = dat_3435e4;
    dat_37fccc = 1;
    seconds = dat_1727cc;
    send = dat_3435e4 + 10;
    while (seconds > 0) {
        if (send <= dat_3435e4) {
            dat_37fb28[0].field_8 = seconds;
            sub_13caee(&dat_37fb28[0]);
            send = dat_3435e4 + 5;
        }
        while (second <= dat_3435e4) {
            seconds--;
            second += 50;
        }
        if (sub_13d9f9()) {
            if (dat_37efe0[0] != dat_37fb28[1].number) {
                dat_37fccc = 2;
                players = 2;
                dat_37efe0[1] = dat_37fb28[1].number & 0xff;
            } else {
                dat_37fb28[0].number = dat_37efe0[0] =
                    (sub_13d566() * 0xb731137b) & 0xff;
            }
        }
        for (i = 1; i < dat_37fccc; i++) {
            if (dat_37fb28[i].field_8 < seconds) {
                second = dat_3435e4 + 50;
                seconds = dat_37fb28[i].field_8;
            }
        }
        if (seconds > 1 && kbhit()) {
            while (kbhit()) {
                getch();
            }
            seconds = 1;
            second = dat_3435e4 + 50;
        }
        if (seconds < 0) {
            seconds = 0;
        }
        if (seconds != last_seconds || players != last_players) {
            printf(dat_161d80, dat_37fccc, seconds);
        }
        last_players = players;
        last_seconds = seconds;
        fflush(stdout);
    }
    if (dat_37efe0[0] > dat_37efe0[1]) {
        dat_37f108[0] = 0;
        dat_37f108[1] = 1;
        dat_37f148[0] = 0;
        dat_37f148[1] = 1;
    } else {
        dat_37f108[0] = 1;
        dat_37f108[1] = 0;
        dat_37f148[0] = 1;
        dat_37f148[1] = 0;
    }
    dat_37fcfc = dat_37f108[0];
    dat_37fcf4 = dat_37fcfc == 0;
    printf(dat_161b12);
    for (i = 0; i < dat_37fccc; i++) {
        printf(dat_161e1b, i, dat_37efe0[i]);
    }
    printf(dat_161d99);
    printf(dat_161e39, dat_37fcfc, dat_37efe0[dat_37fcfc]);
    dat_37fcc8 = dat_37fb28[0].number * dat_37fb28[1].number * 0xb731137b;
    printf(dat_161da7, dat_37fcc8);
    sub_13e283();
    if (dat_37efe0[0] == dat_37efe0[1]) {
        printf(dat_161e57);
        dat_37fccc = 1;
    }
    sub_13de2a();
}

/* 0x13ea65: starts the network game, over the serial port if NETINFO has a
 * setting of it, else over IPX. 0x1727f8 is left set while it is open. With
 * machines found, the file of settings becomes the net configuration file.
 * Differs: the original sets 0x1727f8 from ECX, ours from ESI, which it then
 * passes as sub_13cd7d's 1; the arguments of that call are loaded in other
 * registers; and where the serial port or IPX fails the original clears
 * through EAX and both paths share the store of 0x1727f8, ours does not. 693
 * bytes against 689. */
void sub_13ea65(void)
{
    dpmiregs_t real;
    const uint8_t *version;
    int i;

    dat_1727f8 = 0;
    dat_1727fc = 0;
    dat_171f73 = getenv(dat_161e73);
    if (!sub_13df69()) {
        printf(dat_161e7c);
        return;
    }
    dat_37fcf4 = 0;
    dat_1727f8 = 1;
    if (dat_1727fc) {
        if (sub_13cd7d(dat_1727e0, 8, 1, 0x4e4f4e45, dat_1727d8, 0x1c2000,
                       dat_1727dc, dat_1727e4)) {
            printf(dat_161e89);
            dat_1727fc = 0;
            dat_1727f8 = 0;
            return;
        }
        sub_116a7f(3);
        printf(dat_161e92);
        printf(dat_161ea1);
        sub_13e555();
        sub_13e7b1();
    } else {
        sub_116a7f(3);
        printf(dat_161ea1);
        memset(&real, 0, sizeof real);
        real.eax = 0x7a00;
        sub_13d5b0(0x2f, &real);
        if ((real.eax & 0xff) != 0xff) {
            printf(dat_161ee8);
            dat_1727f8 = 0;
            return;
        }
        printf(dat_161eb6);
        printf(dat_161ec5, (real.es << 4) + real.edi);
        version = (const uint8_t *)((real.es << 4) + real.ebx);
        printf(dat_161ed5, version[0], version[1]);
        sub_13dd67();
        sub_13dc93();
        printf(dat_161efc, dat_1727e8);
        printf(dat_161f08);
        for (i = 0; i < 4; i++) {
            printf(dat_161d6c, (dat_37fbf8[0][i] >> 4) & 0xf);
            printf(dat_161d6c, dat_37fbf8[0][i] & 0xf);
        }
        printf(dat_161f15);
        for (i = 4; i < 10; i++) {
            printf(dat_161d6c, (dat_37fbf8[0][i] >> 4) & 0xf);
            printf(dat_161d6c, dat_37fbf8[0][i] & 0xf);
        }
        printf(dat_161b12);
        sub_13dc31();
        sub_13e372();
    }
    dat_3435e4 = 0;
    dat_37fb28[0].number = dat_33706a.field_1b1a = dat_3435e4;
    if (dat_37fccc > 1) {
        dat_171f73 = dat_1727c8;
    } else {
        printf(dat_161f17);
        sub_13ed16();
    }
}

/* 0x13ed16: ends the network game, if one is open, and prints its counts. */
void sub_13ed16(void)
{
    if (dat_1727f8) {
        if (dat_1727fc) {
            sub_13d03c();
            if (dat_1727f0) {
                printf(dat_161f30, dat_17280c, dat_1727ec, dat_1727f0,
                       dat_1727ec * 100 / dat_1727f0, dat_1727c4,
                       dat_1727c4 * 100 / dat_1727f0);
            }
            printf(dat_161f53);
        } else {
            sub_13ddf7();
            sub_13dc89();
            if (dat_1727f0) {
                printf(dat_161f60, dat_17280c, dat_1727ec, dat_1727f0,
                       dat_1727ec * 100 / dat_1727f0);
            }
            printf(dat_161f77);
        }
    }
    dat_1727f8 = 0;
}

/* 0x13ee11: takes what has come and returns the least number in the others'
 * frames. */
uint32_t sub_13ee11(void)
{
    uint32_t i, least;

    least = 0xffffffff;
    if (dat_1727fc) {
        sub_13d9c1();
    } else {
        sub_13da2b();
    }
    for (i = 1; i < dat_37fccc; i++) {
        if (least > dat_37fb28[i].number) {
            least = dat_37fb28[i].number;
        }
    }
    return least;
}

/* 0x13ee5d: with the keys at 0x342d10 and 0x342ceb (Alt and R) down, leaves
 * the game. It runs on into 0x13ee81, and returns through 0x13ee11's end. */
void sub_13ee5d(void)
{
    if (dat_342cd8[0x38] && dat_342cd8[0x13]) {
        sprintf(dat_37f9a8, dat_161f88);
        sub_13ee81();
    }
}

/* 0x13ee81: shuts the game down, prints the text at 0x37f9a8 and exits. */
void sub_13ee81(void)
{
    sub_116a7f(3);
    sub_1164ee();
    sub_11630c();
    sub_13b093();
    sub_110010(sub_13c459(), 0);
    sub_13c408();
    sub_13ed16();
    printf(dat_37f9a8);
    exit(1);
}

/* 0x13eeca: on the first machine, waits until every other's number has reached
 * its own, sending its frame again every -T ticks. The tick count is set back
 * if more than 50 have passed. */
void sub_13eeca(void)
{
    uint32_t send, start;

    if (!dat_37fcf4) {
        return;
    }
    send = dat_3435e4 + dat_1727d0;
    start = dat_3435e4;
    while (sub_13ee11() < dat_37fb28[0].number) {
        sub_13d4d3(0, 0x3f, 0);
        if (send <= dat_3435e4) {
            if (dat_1727fc) {
                sub_13caee(&dat_37fb28[0]);
            } else {
                sub_13d74d(-1, dat_37fb28[0]);
            }
            dat_1727ec++;
            send = dat_3435e4 + dat_1727d0;
        }
        sub_13ee5d();
    }
    sub_13d509();
    if (start + 50 < dat_3435e4) {
        dat_3435e4 = start;
    }
    dat_1727f0++;
}

/* 0x13ef86: sets one of the four nibbles of a machine's field_b. */
void sub_13ef86(int machine, int slot, int team)
{
    dat_37fb28[machine].field_b =
        (dat_37fb28[machine].field_b & ~(0xf << (slot * 4)))
        | ((team & 0xf) << (slot * 4));
}

/* 0x13efc4: reads one. */
int sub_13efc4(int machine, int slot)
{
    return (dat_37fb28[machine].field_b >> (slot * 4)) & 0xf;
}

/* 0x13efe5: on the first machine, sets 0x172818. On the 10th screen, for
 * 0x172814 calls it also notes which machine chose each team (a bit of
 * dat_3590a4), and gives the machines' places for the first four chosen in
 * machine 0's field_b. The second test of dat_171d1d is the original's. With
 * more than 4 bits set in dat_3590a4, the original writes past the four of
 * 0x17281c, as this does. The last loop counts in team. */
void sub_13efe5(void)
{
    uint32_t changed;
    int i;
    int team;
    int chosen;

    if (!dat_37fcf4) {
        return;
    }
    dat_172818 = 0xffffffff;
    if (!dat_16dcc3 && !dat_17278c) {
        if (dat_16dccb) {
            dat_172818 = (1 << dat_17281c[0]) | (1 << dat_17281c[1])
                | (1 << dat_17281c[2]) | (1 << dat_17281c[3]);
        } else {
            dat_172818 = 1 << dat_17281c[dat_33706a.field_1876 / 4];
        }
        dat_172810 = 1;
        if (!dat_1727d4) {
            dat_172818 = 0xffffffff;
        }
    } else if (!dat_16dcc3 || dat_171d1d != 10) {
        dat_172810 = 1;
    } else if (dat_172814) {
        dat_172814--;
        if (dat_172810 && dat_171d1d == 10) {
            for (i = 0; i < dat_37fccc; i++) {
                dat_37efa0[i] = 0;
            }
            dat_37fcc4 = 0;
        }
        changed = dat_37fcc4 ^ dat_3590a4;
        if (changed) {
            if (changed & dat_3590a4) {
                dat_37efa0[dat_172814] |= changed;
            } else {
                changed = ~changed;
                for (i = 0; i < dat_37fccc; i++) {
                    dat_37efa0[i] &= changed;
                }
            }
        }
        dat_37fcc4 = dat_3590a4;
        for (i = 0; i < 4;) {
            dat_17281c[i++] = 31;
        }
        chosen = 0;
        team = 0;
        while (team < 16) {
            if ((1 << team) & dat_3590a4) {
                for (i = 0; i < dat_37fccc; i++) {
                    if (dat_37efa0[i] & (1 << team)) {
                        dat_17281c[chosen] = i;
                    }
                }
                chosen++;
            }
            team++;
        }
        for (team = 0; team < 4; team++) {
            sub_13ef86(0, team, dat_37f148[dat_17281c[team]]);
        }
        dat_172810 = 0;
    }
}

/* 0x13f201: whether a message may have this character. */
int sub_13f201(char c)
{
    unsigned int i;

    if (c) {
        for (i = 0; i < sizeof dat_1728dc; i++) {
            if (c == dat_1728dc[i]) {
                return 1;
            }
        }
    }
    return 0;
}

/* 0x13f225: takes what 0x11634e returns into the message. A byte from 0xf0 on
 * starts one and names a slot; up to 40 characters follow, with bit 7 set, and
 * one of 0x80 to 0x84 names a second slot and fills the rest with spaces. The
 * message is shown if either slot holds this machine's place, or the first is
 * 4. */
void sub_13f225(void)
{
    uint8_t c;
    const char *text;

    if (dat_16dcc3 || dat_16dccb) {
        return;
    }
    c = sub_11634e();
    if (c & 0x80) {
        if ((c & 0xf0) == 0xf0) {
            dat_172915 = 0;
            dat_172919 = c & 0xf;
            dat_172921 = 1;
        } else if (dat_172921) {
            if ((c & 0x7f) < 5) {
                dat_17291d = c & 3;
                while (dat_172915 < 40) {
                    dat_37fd0c[dat_172915++] = ' ';
                }
            }
            if (dat_172915 < 40) {
                dat_37fd0c[dat_172915++] = c & 0x7f;
            } else {
                dat_37fd0c[39] = ' ';
                dat_37fd0c[40] = '\0';
                if (sub_13efc4(dat_37fcfc, dat_17291d) == dat_37f148[0]) {
                    text = dat_1728ab;
                } else if (dat_172919 == 4) {
                    text = dat_37fd0c;
                } else if (sub_13efc4(dat_37fcfc, dat_172919)
                           == dat_37f148[0]) {
                    text = dat_37fd0c;
                } else {
                    text = dat_172882;
                }
                sub_11a326(text);
                dat_172925 = 1;
                dat_172921 = 0;
            }
        }
    }
    if (dat_172925 && dat_3354e4 == 2) {
        sub_11a30c(dat_33706a.field_1982, 0, -1);
        dat_172925 = 0;
    }
}

/* 0x13f38f: draws 40 characters into the strip and shows it from its start. */
void sub_13f38f(const char *text)
{
    int i;
    int c;

    for (i = 0; i < 40; i++) {
        c = (uint8_t)text[i];
        if (c == 0)
            c = ' ';
        sub_14a122(dat_26def0 + (c - 32) * 8, dat_37bda0 + 0x1900 + i * 8);
    }
    dat_172929 = dat_37bda0;
    dat_17292d = dat_33706a.field_1b1a;
}

/* 0x13f3e3: scrolls the strip, a row a tick, up to where the text is, and runs
 * the message being typed: T when it is this machine's turn, the team it is
 * for (1 to 4, or A for all), the text, Enter to send and Esc to give up. i
 * and n each also count loops, three of each: the bytes need that sharing. */
void sub_13f3e3(void)
{
    int i;
    int n;
    uint8_t *shown;

    if (dat_172929 && dat_172929 != dat_37bda0 + 0x1900) {
        i = dat_33706a.field_1b1a - dat_17292d;
        dat_17292d = dat_33706a.field_1b1a;
        if (dat_172929 < dat_37bda0 + 0x1900) {
            dat_172929 += i * 640;
        }
        if (dat_172929 > dat_37bda0 + 0x1900) {
            dat_172929 = dat_37bda0 + 0x1900;
        }
    }
    if (dat_16dcc3 || dat_16dccb || !dat_33706a.field_1872
        || !dat_33706a.field_18ce) {
        dat_172929 = 0;
        dat_17282c = 0;
        return;
    }
    switch (dat_17282c) {
    case 0:
        if (sub_13efc4(dat_37fcfc, (dat_33706a.field_1876 / 4) & 3)
                == dat_37f148[0]
            && dat_342bd8[0x14]) {
            for (n = 0; n < 0x3200; n += 4) {
                *(uint32_t *)&dat_37bda0[n] = 0x80808080;
            }
            dat_17282c = 10;
        }
        break;
    case 10:
        dat_172859[22] = dat_3590a0 + '0';
        sub_13f38f(dat_172859);
        dat_17282c = 20;
        break;
    case 20:
        if (dat_342bd8[1]) {
            dat_17282c = 70;
        } else {
            for (i = 0; i < dat_3590a0; i++) {
                if (sub_13efc4(dat_37fcfc, i) != dat_37f148[0]
                    && dat_342bd8[2 + i]) {
                    dat_1728d8 = i;
                    dat_17282c = 30;
                }
            }
            if (dat_342bd8[0x1e]) {
                dat_1728d8 = 4;
                dat_17282c = 30;
            }
        }
        break;
    case 30:
        dat_1728d4 = 9;
        for (n = 9; n < 40; n++) {
            dat_172830[n] = ' ';
        }
        if (dat_1728d8 < 4) {
            for (i = 0; i < 8; i++) {
                dat_172830[i] = dat_16e03b[dat_1728d8][i];
            }
        } else {
            dat_172830[0] = 'A';
            dat_172830[1] = 'L';
            dat_172830[2] = 'L';
            dat_172830[3] = ' ';
            dat_172830[4] = ' ';
            dat_172830[5] = ' ';
            dat_172830[6] = ' ';
            dat_172830[7] = ' ';
        }
        sub_13f38f(dat_172830);
        dat_17282c = 40;
        break;
    case 40:
        dat_172830[dat_1728d4] = ' ';
        n = sub_1163b7();
        if (dat_342bd8[0x2a] || dat_342bd8[0x36]) {
            switch (n) {
            case ';':
                n = ':';
                break;
            case '1':
                n = '!';
                break;
            case '5':
                n = '%';
                break;
            case '8':
                n = '*';
                break;
            case '9':
                n = '(';
                break;
            case '0':
                n = ')';
                break;
            }
        }
        if (sub_13f201(n) && dat_1728d4 < 39) {
            dat_172830[dat_1728d4++] = n;
        }
        if (n == '\b' && dat_1728d4 > 9) {
            dat_172830[--dat_1728d4] = ' ';
        }
        if (n == '\n') {
            dat_17282c = 60;
        }
        if (n == 1 || dat_342bd8[1]) {
            dat_17282c = 70;
        }
        if (dat_3435e4 & 0x10) {
            dat_172830[dat_1728d4] = '.';
        }
        shown = dat_172929;
        sub_13f38f(dat_172830);
        dat_172929 = shown;
        break;
    case 60:
        if (!sub_13d337()) {
            dat_172830[dat_1728d4] = ' ';
            for (n = 0; n < 8; n++) {
                dat_37fc98[2 + n] =
                    dat_16e03b[dat_33706a.field_1876 / 4][n] | 0x80;
            }
            for (i = 8; i < 40; i++) {
                dat_37fc98[2 + i] = dat_172830[i] | 0x80;
            }
            dat_37fc98[0] = dat_37fc98[1] = dat_1728d8 | 0xf0;
            dat_37fc98[41] = dat_37fc98[42] = dat_37fc98[43] =
                (dat_33706a.field_1876 / 4) | 0x80;
            dat_172911 = 0;
            sub_13f38f(dat_161f96);
            dat_17282c = 80;
        }
        break;
    case 70:
        if (!sub_13d337()) {
            sub_13f38f(dat_161fbf);
            dat_17282c = 80;
        }
        break;
    case 80:
        if (dat_17292d + 50 <= dat_33706a.field_1b1a) {
            dat_17282c = 0;
        }
        break;
    default:
        dat_17282c = 0;
        break;
    }
    if (dat_17282c) {
        sub_13d17a();
    } else {
        if (dat_172911 < 44) {
            sub_1163e2(dat_37fc98[dat_172911++]);
        }
        dat_172929 = 0;
    }
}

/* 0x13f8b9: a tick of the network game. With none open it only hands the keys
 * queued on. The first machine waits for the others, adds up the keys and the
 * mouse's movement of those 0x172818 has a bit for, and sends the sum in its
 * frame, with one key typed; bit 29 or 30 of a machine's keys (those that set
 * dat_3354e0 and dat_3354dc) has 0x13efe5 take more calls. The others send
 * theirs to it until its next frame comes. */
void sub_13f8b9(void)
{
    int dy;
    uint32_t time;
    int dx;
    int key;
    uint32_t send;
    uint32_t keys;
    uint32_t i;

    dx = dat_3354f4 - dat_335504;
    dy = dat_3354f0 - dat_335508;
    if (!dat_1727f8) {
        while ((keys = sub_1163b7()) != 0) {
            sub_116379(keys);
        }
        return;
    }
    if (dat_33706a.field_1b1a > dat_37fb28[dat_37fcfc].number) {
        sprintf(dat_37f9a8, dat_161fe8);
        sub_13ee81();
    }
    sub_13efe5();
    sub_13f3e3();
    if (dat_1727fc) {
        sub_13d9c1();
    } else {
        sub_13da2b();
    }
    keys = sub_13d337();
    if (dat_37fcf4) {
        sub_13eeca();
        while (dat_33706a.field_1b1a == dat_3435e4) {
            if (dat_1727fc) {
                sub_13d9c1();
            } else {
                sub_13da2b();
            }
        }
        if (!(dat_172818 & 1)) {
            dy = dx = keys = 0;
        }
        dat_172814 = (keys & 0x60000000) != 0;
        for (i = 1; i < dat_37fccc; i++) {
            sub_1163e2(dat_37fb28[i].field_a);
            if (dat_172818 & (1 << i)) {
                keys |= dat_37fb28[i].keys;
                dx += dat_37fb28[i].field_8;
                dy += dat_37fb28[i].field_9;
            }
            dat_37fb28[i].field_8 = 0;
            dat_37fb28[i].field_9 = 0;
            dat_37fb28[i].field_a = 0;
            if (dat_37fb28[i].keys & 0x60000000) {
                dat_172814 = i + 1;
            }
        }
        if (dat_17282c == 40) {
            key = 0;
        } else {
            key = sub_1163b7();
        }
        if (dx > 127) {
            dx = 127;
        }
        if (dx < -128) {
            dx = -128;
        }
        if (dy > 127) {
            dy = 127;
        }
        if (dy < -128) {
            dy = -128;
        }
        time = dat_3435e4;
        if (time > dat_37fb28[0].number + 255) {
            time = dat_37fb28[0].number + 255;
            dat_3435e4 = time;
            dat_17280c++;
        }
        dat_37fb28[0].number = time;
        dat_37fb28[0].field_8 = dx;
        dat_37fb28[0].field_9 = dy;
        dat_37fb28[0].field_a = key;
        dat_37fb28[0].keys = keys;
        if (dat_1727fc) {
            sub_13caee(&dat_37fb28[0]);
        } else {
            sub_13d74d(-1, dat_37fb28[0]);
        }
    } else {
        send = dat_3435e4 + dat_1727d0;
        while (dat_33706a.field_1b1a == dat_37fb28[dat_37fcfc].number) {
            sub_13d4d3(0x3f, 0, 0);
            if (send <= dat_3435e4) {
                if (dat_1727fc) {
                    sub_13caee(&dat_37fb28[0]);
                } else {
                    sub_13d74d(dat_37fcfc, dat_37fb28[0]);
                }
                dat_1727ec++;
                send = dat_3435e4 + dat_1727d0;
            }
            sub_13ee5d();
            if (dat_1727fc) {
                sub_13d9c1();
            } else {
                sub_13da2b();
            }
        }
        dat_1727f0++;
        sub_13d509();
        if (dx > 127) {
            dx = 127;
        }
        if (dx < -128) {
            dx = -128;
        }
        if (dy > 127) {
            dy = 127;
        }
        if (dy < -128) {
            dy = -128;
        }
        dat_3435e4 = dat_37fb28[0].number = dat_37fb28[dat_37fcfc].number;
        if (dat_17282c == 40) {
            dat_37fb28[0].field_a = 0;
        } else {
            dat_37fb28[0].field_a = sub_1163b7();
        }
        dat_37fb28[0].keys = keys;
        dat_37fb28[0].field_8 = dx;
        dat_37fb28[0].field_9 = dy;
        if (dat_1727fc) {
            sub_13caee(&dat_37fb28[0]);
        } else {
            sub_13d74d(dat_37fcfc, dat_37fb28[0]);
        }
    }
}

/* 0x13fcba: with a network game open, takes the first machine's frame once its
 * number is due: its keys, its key typed and its mouse's movement. Both of the
 * mouse's positions are set from dat_335504, as the original sets them. The
 * test of the tick against 0x172931 is signed. */
void sub_13fcba(void)
{
    int dx, dy;

    dx = 0;
    dy = 0;
    if (dat_1727f8) {
        if ((int32_t)dat_33706a.field_1b1a >= dat_172931) {
            dat_172931 = dat_37fb28[dat_37fcfc].number;
            dat_1727f4 = dat_37fb28[dat_37fcfc].keys;
            sub_116379(dat_37fb28[dat_37fcfc].field_a);
            dx = dat_37fb28[dat_37fcfc].field_8;
            dy = dat_37fb28[dat_37fcfc].field_9;
        }
        sub_13d17a();
        sub_13d19d(dat_1727f4);
        dat_3354f4 = dat_335504 + dx;
        dat_3354f0 = dat_335504 + dy;
        sub_13f225();
    }
}

/* 0x13fd6a: the network game's seed if one is open, else value. */
int sub_13fd6a(int value)
{
    if (dat_1727f8) {
        value = dat_37fcc8;
    }
    return value;
}
