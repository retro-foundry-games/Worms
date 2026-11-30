/* WRMS.EXE (Worms, Team17, 1995), code object, 0x13c675-0x13ded3: the serial
 * port's driver for a game over a COM port or modem (two rings of 1024 bytes,
 * filled and emptied from the UART's interrupt, and the packets of a
 * netframe_t, 13 bytes, in them), and from 0x13d102 the start of the network
 * game above it: the saved tick counts, the keys as one dword, the table of
 * the machines found, and IPX.
 *
 * Left out, as their pushfd, cli and popfd are not C (docs/units.md): 0x13c8d3
 * (puts a byte), 0x13c926 (takes one), 0x13caee (sends a packet) and 0x13cc00
 * (takes one). 0x13c9fb ends in a jump into 0x13cc00's end (0x13cd63), and
 * 0x13d526 and 0x13d566 in jumps into 0x13d062's (0x13d0fc), so this is one
 * object. What jumps into 0x13cc00's end (0x13c9fb, 0x13d68f, 0x13dc93) cannot
 * match: those differ only there and say "Kept, not matched". 0x13da2b and
 * 0x13daf9 jump into 0x13e372's (0x13e54d), after this file, and differ
 * elsewhere too. */
/* wcc-flags: -zq -ox -s -5r */
#include <conio.h>
#include <dos.h>
#include <i86.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
 * reads 0x1727b8, and 0x13cc00, 0x13c8d3 and 0x13c926 read or write them with
 * interrupts as the caller had them. */
extern volatile int32_t dat_1727b0, dat_1727b4, dat_1727b8, dat_1727bc;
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
extern char dat_161b12[];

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
 * (0x37fb35), one 256 higher if the low byte is less than that one's.
 * Differs only in its end: the original jumps into 0x13cc00's end, which is
 * not in C; ours has its own pops. */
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
/* 0x37f108: the machines in the order of their addresses; 0x37f148: each
 * one's place in it. 0x37fbf8: their addresses, a network's 4 bytes and a
 * node's 6. 0x37fccc: how many there are. 0x37fcf4: set if machine 0 is first;
 * 0x37fcfc: which is. */
extern int32_t dat_37f108[16], dat_37f148[16];
extern uint8_t dat_37fbf8[16][10];
extern int32_t dat_37fccc, dat_37fcf4, dat_37fcfc;
/* 0x37fcf8: the DOS memory of the buffers, as 0x1397f2 gave it. */
extern uint32_t dat_37fcf8;
/* 0x1727e8: the socket. */
extern int32_t dat_1727e8;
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
 * place and who is first. Kept, not matched: it ends in a jump into
 * 0x13cc00's end. */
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
 * whose keys are not 0xd72b524d. Differs: the original ends in a jump into
 * 0x13e372's end. It also reads completion again for printf, where ours keeps
 * it in DH, and where the numbers are compared ours loads the one kept, the
 * original the packet's. */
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
 * than the one kept. Returns how many machines there are. Differs in its end
 * and completion as 0x13da2b does, and in the loop that copies the address,
 * which the original ends by comparing pointers. */
int sub_13daf9(void)
{
    unsigned int i, j;
    int found, k;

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
                        for (k = 0; k < 10; k++) {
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

/* 0x13dc93: asks IPX for this machine's address (function 9) and puts it
 * first in the table. Kept, not matched: it ends in a jump into 0x13cc00's
 * end. */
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
