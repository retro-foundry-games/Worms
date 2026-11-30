/* WRMS.EXE (Worms, Team17, 1995), code object, 0x13b968-0x13c46d: the code for
 * the CD drive's audio: requests to the CD-ROM device driver,
 * sent through MSCDEX (interrupt 0x2f, 0x1510) as a real-mode interrupt (DPMI
 * function 0x300). 0x13c019 ends in a jump into 0x13be2c's end (0x13be86). No
 * jump was found between this code and the sound driver ahead of it (unit_139915.c). */
/* wcc-flags: -zq -ox -s -5r */
#include <i86.h>
#include <stdint.h>
#include <string.h>

#include "worms.h"

#pragma intrinsic(memcpy)

/* 0x37bc70: the registers of the real-mode interrupt. */
extern dpmiregs_t dat_37bc70;
extern union REGS dat_37bca4;
extern struct SREGS dat_37bcc0;

/* 0x37bd36, 0x37bd38, 0x37bd3c: the track 0x13bd68 asked about last, its first
 * frame and its control bits. */
extern uint16_t dat_37bd36;
extern int32_t dat_37bd38;
extern uint8_t dat_37bd3c;
/* 0x37bd3d to 0x37bd42: the disc's first and last tracks, the minute, second
 * and frame where its lead-out starts, and that in frames. 0x37bd4d: the 6
 * bytes of the driver's answer they come from. */
extern uint8_t dat_37bd3d, dat_37bd3e, dat_37bd3f, dat_37bd40, dat_37bd41;
extern int32_t dat_37bd42;
extern uint8_t dat_37bd4d[6];
/* 0x37bccc, 0x37bd00, 0x37bd1c: the same as 0x37bc70, 0x37bca4 and 0x37bcc0,
 * for 0x13bf70. */
extern dpmiregs_t dat_37bccc;
extern union REGS dat_37bd00;
extern struct SREGS dat_37bd1c;
/* 0x37bd28: set when 0x13c121 has made the requests and buffers. */
extern int32_t dat_37bd28;
/* 0x37bd34, 0x37bd35: how many CD drives there are and the first one's. */
extern uint8_t dat_37bd34, dat_37bd35;
/* 0x37bd94, 0x37bd98: set while a track plays, and while it is paused
 * (inferred). 0x37bd9c: the frame where playing ends. */
extern int32_t dat_37bd94, dat_37bd98;
extern int32_t dat_37bd9c;
/* 0x1727a8, 0x1727ac: where the head was at the pause, and where the track
 * starts. */
extern uint32_t dat_1727a8;
extern int32_t dat_1727ac;

/* 0x13b968: gives the request at request, in DOS memory, to the driver of
 * drive dat_37bd90, again until the driver marks it done. */
void sub_13b968(void *request)
{
    dpmiregs_t __far *registers;

    dat_37bc70.eax = 0x1510;
    dat_37bc70.ecx = dat_37bd90;
    dat_37bca4.w.ax = 0x300;
    dat_37bca4.w.cx = 0;
    dat_37bc70.ebx = (uint32_t)request & 0xf;
    dat_37bc70.es = (int)request >> 4;
    dat_37bca4.h.bl = 0x2f;
    dat_37bca4.h.bh = 0;
    registers = &dat_37bc70;
    dat_37bcc0.es = FP_SEG(registers);
    dat_37bca4.x.edi = FP_OFF(registers);
    do {
        int386x(0x31, &dat_37bca4, &dat_37bca4, &dat_37bcc0);
    } while (!(((cdreq_t *)request)->status & 0x100));
}

/* 0x13ba01: splits an address of the disc, a minute, second and frame in bits
 * 16, 8 and 0 on. */
void sub_13ba01(uint32_t address, uint8_t *minute, uint8_t *second,
                uint8_t *frame)
{
    *frame = address;
    *second = (address & 0xff00) >> 8;
    *minute = (address & 0xff0000) >> 16;
}

/* 0x13ba27: such an address in frames, less the 150 ahead of the first.
 * Differs: ours places minute and the other two in other stack slots, loads and
 * multiplies in other registers and takes the 150 off at another point. */
int sub_13ba27(uint32_t address)
{
    uint8_t minute, second, frame;

    sub_13ba01(address, &minute, &second, &frame);
    return minute * 4500 + second * 75 + frame - 150;
}

/* 0x13ba82: the real-mode segment and offset of an address below 1 MB. */
uint32_t sub_13ba82(const void *address)
{
    return (((int)address >> 4) << 16) + ((int)address & 0xf);
}

/* 0x13ba92: asks where the drive's head is (IOCTL input, code 1) and returns
 * the answer's address.
 * Differs: the original's last two stores of the chain of zeros each read the
 * value back from the field stored before, through two copies of the pointer;
 * ours reads the field at 0x16 once and passes it on in a register, and the
 * registers around the next call differ. Not matched in the repository: the
 * chain as written gives the original's bytes in a copy built by Watcom
 * 10.0a's C++ compiler (WPP386; docs/bytematching.md), where an assignment's
 * value is the object assigned. */
uint32_t sub_13ba92(void)
{
    dat_37bd5c->length = 0x1e;
    dat_37bd5c->unit = dat_37bd8c;
    dat_37bd5c->command = 3;
    dat_37bd5c->media = dat_37bd5c->sector = dat_37bd5c->volume = 0;
    dat_37bd5c->address = sub_13ba82(dat_37bd60);
    dat_37bd5c->bytes = 6;
    dat_37bd60[0] = 1;
    dat_37bd60[1] = 0;
    sub_13b968(dat_37bd5c);
    dat_37bd57 = dat_37bd5c->status;
    return *(uint32_t *)(dat_37bd60 + 2);
}

/* 0x13bb2a: reads the audio channels' settings (IOCTL input, code 4), 9
 * bytes, to to.
 * Differs as 0x13ba92 does, and matches in the same C++ copy. */
void sub_13bb2a(uint8_t *to)
{
    dat_37bd30[0] = 4;
    dat_37bd5c->length = 0x1e;
    dat_37bd5c->unit = dat_37bd8c;
    dat_37bd5c->command = 3;
    dat_37bd5c->media = dat_37bd5c->sector = dat_37bd5c->volume = 0;
    dat_37bd5c->address = sub_13ba82(dat_37bd30);
    dat_37bd5c->bytes = 9;
    sub_13b968(dat_37bd5c);
    dat_37bd57 = dat_37bd5c->status;
    memcpy(to, dat_37bd30, 9);
}

/* 0x13bbd4: sets the audio channels from the 9 bytes at from (IOCTL output,
 * code 3).
 * Differs as 0x13ba92 does, and matches in the same C++ copy. */
void sub_13bbd4(const uint8_t *from)
{
    memcpy(dat_37bd30, from, 9);
    dat_37bd30[0] = 3;
    dat_37bd5c->length = 0x1e;
    dat_37bd5c->unit = dat_37bd8c;
    dat_37bd5c->command = 0xc;
    dat_37bd5c->media = dat_37bd5c->sector = dat_37bd5c->volume = 0;
    dat_37bd5c->address = sub_13ba82(dat_37bd30);
    dat_37bd5c->bytes = 9;
    sub_13b968(dat_37bd5c);
    dat_37bd57 = dat_37bd5c->status;
}

/* 0x13bc7d: asks for the disc's tracks and lead-out (IOCTL input, code
 * 0xa). */
void sub_13bc7d(void)
{
    dat_37bd68->length = 0x1a;
    dat_37bd68->unit = dat_37bd8c;
    dat_37bd68->command = 3;
    dat_37bd68->media = 0;
    dat_37bd68->sector = 0;
    dat_37bd68->volume = 0;
    dat_37bd68->address = sub_13ba82(dat_37bd6c);
    dat_37bd68->bytes = 7;
    dat_37bd6c[0] = 0xa;
    sub_13b968(dat_37bd68);
    memcpy(dat_37bd4d, dat_37bd6c + 1, 6);
    dat_37bd3d = dat_37bd6c[1];
    dat_37bd3e = dat_37bd6c[2];
    sub_13ba01(*(uint32_t *)(dat_37bd6c + 3), &dat_37bd3f, &dat_37bd40,
               &dat_37bd41);
    dat_37bd42 = sub_13ba27(*(uint32_t *)(dat_37bd6c + 3));
    dat_37bd57 = dat_37bd68->status;
}

/* 0x13bd68: asks where track starts and for its control bits (IOCTL input,
 * code 0xb). It uses the request of 0x13ba92. 0x13c2a4 sign-extends track
 * from 16 bits for each call.
 * Differs as 0x13ba92 does, and matches in the same C++ copy. Ours also keeps
 * track in EDX from the start, the original in EBX. */
void sub_13bd68(int16_t track)
{
    dat_37bd5c->length = 0x1e;
    dat_37bd5c->unit = dat_37bd8c;
    dat_37bd5c->command = 3;
    dat_37bd5c->media = 0;
    dat_37bd5c->media = dat_37bd5c->sector = dat_37bd5c->volume = 0;
    dat_37bd5c->address = sub_13ba82(dat_37bd70);
    dat_37bd5c->bytes = 7;
    dat_37bd70[0] = 0xb;
    dat_37bd70[1] = track;
    sub_13b968(dat_37bd5c);
    dat_37bd57 = dat_37bd5c->status;
    dat_37bd38 = sub_13ba27(*(uint32_t *)(dat_37bd70 + 2));
    dat_37bd36 = track;
    dat_37bd3c = dat_37bd70[6] & 0xd0;
}

/* 0x13be2c: moves the head to sector (command 0x83). */
void sub_13be2c(uint32_t sector)
{
    dat_37bd7c->length = 0x18;
    dat_37bd7c->unit = dat_37bd8c;
    dat_37bd7c->command = 0x83;
    dat_37bd7c->mode = 0;
    dat_37bd7c->address = 0;
    dat_37bd7c->sectors = 0;
    dat_37bd7c->start = sector;
    sub_13b968(dat_37bd7c);
    dat_37bd57 = dat_37bd7c->status;
}

/* 0x13be93: plays from frame start up to end (command 0x84). */
void sub_13be93(uint32_t start, uint32_t end)
{
    dat_37bd80->head.length = 0x16;
    dat_37bd80->head.unit = dat_37bd8c;
    dat_37bd80->head.command = 0x84;
    dat_37bd80->mode = 0;
    dat_37bd80->start = start;
    dat_37bd80->sectors = end - start;
    sub_13b968(dat_37bd80);
    dat_37bd57 = dat_37bd80->head.status;
}

/* 0x13bef2: stops the drive's audio (command 0x85). */
void sub_13bef2(void)
{
    dat_37bd84->length = 0xd;
    dat_37bd84->unit = dat_37bd8c;
    dat_37bd84->command = 0x85;
    sub_13b968(dat_37bd84);
    dat_37bd57 = dat_37bd84->status;
}

/* 0x13bf2d: stops until the status no longer has the busy bit. */
void sub_13bf2d(void)
{
    do {
        sub_13bef2();
    } while (dat_37bd57 & 0x200);
}

/* 0x13bf45: seeks to start and plays up to end, until the status has the busy
 * bit. */
void sub_13bf45(uint32_t start, uint32_t end)
{
    do {
        sub_13be2c(start);
        sub_13be93(start, end);
    } while (!(dat_37bd57 & 0x200));
}

/* 0x13bf70: asks MSCDEX for the CD drives (0x1500): 0 if there are none, else
 * takes the first, reads its disc and returns 1. */
int16_t sub_13bf70(void)
{
    dpmiregs_t __far *registers;

    dat_37bccc.eax = 0x1500;
    dat_37bccc.ebx = 0;
    dat_37bd00.w.ax = 0x300;
    dat_37bd00.w.cx = 0;
    dat_37bd00.h.bl = 0x2f;
    dat_37bd00.h.bh = 0;
    registers = &dat_37bccc;
    dat_37bd1c.es = FP_SEG(registers);
    dat_37bd00.x.edi = FP_OFF(registers);
    int386x(0x31, &dat_37bd00, &dat_37bd00, &dat_37bd1c);
    if (!(dat_37bccc.ebx & 0xffff)) {
        return 0;
    }
    dat_37bd34 = dat_37bccc.ebx;
    dat_37bd35 = dat_37bccc.ecx;
    dat_37bd90 = dat_37bd35;
    sub_13bc7d();
    return 1;
}

/* 0x13c019: locks the drive's door, or unlocks it (IOCTL output, code 1). */
void sub_13c019(uint8_t lock)
{
    dat_37bd5c->length = 0x1e;
    dat_37bd5c->unit = dat_37bd8c;
    dat_37bd5c->command = 0xc;
    dat_37bd5c->media = 0;
    dat_37bd5c->address = sub_13ba82(dat_37bd78);
    dat_37bd5c->bytes = 2;
    dat_37bd78[0] = 1;
    dat_37bd78[1] = lock;
    sub_13b968(dat_37bd5c);
    dat_37bd57 = dat_37bd5c->status;
}

/* 0x13c087: reads the disc, up to 500 times while the status is 0x8102 (drive
 * not ready): 0 if it stayed so. A last track past 30 is taken as 35. */
int sub_13c087(void)
{
    int tries;

    tries = 0;
    do {
        sub_13bc7d();
        tries++;
    } while (dat_37bd57 == 0x8102 && tries < 500);
    if (tries == 500) {
        return 0;
    }
    if (dat_37bd3e > 30) {
        dat_37bd3e = 35;
    }
    return 1;
}

/* 0x13c0cd: size bytes of DOS memory, cleared (DPMI function 0x100), or 0. */
void *sub_13c0cd(int size)
{
    union REGS regs;
    void *memory;

    regs.x.eax = 0x100;
    regs.x.ebx = (size + 15) >> 4;
    int386(0x31, &regs, &regs);
    if (regs.x.cflag) {
        return 0;
    }
    memory = (void *)((regs.x.eax & 0xffff) << 4);
    memset(memory, 0, size);
    return memory;
}

/* 0x13c121: makes the requests and buffers, once, and looks for a drive. */
int sub_13c121(void)
{
    if (!dat_37bd28) {
        dat_37bd5c = sub_13c0cd(0x1e);
        dat_37bd60 = sub_13c0cd(6);
        dat_37bd64 = sub_13c0cd(0xb);
        dat_37bd68 = sub_13c0cd(0x1a);
        dat_37bd6c = sub_13c0cd(7);
        dat_37bd70 = sub_13c0cd(7);
        dat_37bd74 = sub_13c0cd(5);
        dat_37bd78 = sub_13c0cd(2);
        dat_37bd7c = sub_13c0cd(0x18);
        dat_37bd80 = sub_13c0cd(0x16);
        dat_37bd84 = sub_13c0cd(0xd);
        dat_37bd88 = sub_13c0cd(1);
        dat_37bd2c = sub_13c0cd(0xb);
        dat_37bd30 = sub_13c0cd(9);
        dat_37bd28 = 1;
    }
    if (!sub_13bf70()) {
        return 0;
    }
    dat_37bd94 = 0;
    dat_37bd98 = 0;
    sub_13bf2d();
    return 1;
}

/* 0x13c237 */
int sub_13c237(void)
{
    return dat_37bd94;
}

/* 0x13c23d: takes the drive of a letter, if it is one of the CD drives.
 * Differs: the original compares the letter as an unsigned byte and has the
 * return of 0 ahead of the capitals' arm; ours widens it before each pair of
 * signed comparisons and returns at the end. In the C++ copy it matches with
 * letter a char, there and in worms.h, and the range test turned round into an
 * early return of 0. */
int sub_13c23d(uint8_t letter)
{
    int drive;

    if (letter >= 'a' && letter <= 'z') {
        drive = letter - 'a';
    } else if (letter >= 'A' && letter <= 'Z') {
        drive = letter - 'A';
    } else {
        return 0;
    }
    if (drive >= dat_37bd35 && drive < dat_37bd35 + dat_37bd34) {
        dat_37bd90 = drive;
        return 1;
    }
    return 0;
}

/* 0x13c28d: sets the driver's unit, 0 to 9. */
int sub_13c28d(int unit)
{
    if (unit < 0 || unit >= 10) {
        return 0;
    }
    dat_37bd8c = unit;
    return 1;
}

/* 0x13c2a4: plays track, if the disc has it and its control bits are not 0x40
 * (a data track): returns 1, else 0. */
int sub_13c2a4(int track)
{
    sub_13bf2d();
    dat_37bd94 = 0;
    dat_37bd98 = 0;
    if (!sub_13c087()) {
        return 0;
    }
    if (track < dat_37bd3d || track > dat_37bd3e) {
        return 0;
    }
    sub_13bd68(track);
    if (dat_37bd3c == 0x40) {
        return 0;
    }
    dat_1727ac = dat_37bd38;
    if (track + 1 > dat_37bd3e) {
        dat_37bd9c = dat_37bd42;
    } else {
        sub_13bd68(track + 1);
        dat_37bd9c = dat_37bd38;
        sub_13bd68(track);
    }
    sub_13bd68(track);
    sub_13c019(1);
    sub_13bf45(dat_1727ac, dat_37bd9c);
    dat_37bd94 = 1;
    return 1;
}

/* 0x13c370: plays the last track again from its start, if there has been
 * one (0x1727ac is not negative). */
void sub_13c370(void)
{
    if (dat_1727ac >= 0) {
        sub_13c019(1);
        sub_13bf45(dat_1727ac, dat_37bd9c);
        dat_37bd98 = 0;
        dat_37bd94 = 1;
    }
}

/* 0x13c3ad: pauses. */
void sub_13c3ad(void)
{
    if (dat_37bd94 && !dat_37bd98) {
        dat_1727a8 = sub_13ba92();
        sub_13bf2d();
    }
    dat_37bd98 = 1;
}

/* 0x13c3d9: resumes. */
void sub_13c3d9(void)
{
    if (dat_37bd94 && dat_37bd98) {
        sub_13bf45(dat_1727a8, dat_37bd9c);
    }
    dat_37bd98 = 0;
}

/* 0x13c408: stops and unlocks the door. */
void sub_13c408(void)
{
    sub_13bf2d();
    sub_13c019(0);
    dat_37bd94 = 0;
    dat_37bd98 = 0;
}

/* 0x13c425: sets the volume of the first two channels, 0 to 255. */
void sub_13c425(int volume)
{
    uint8_t settings[9];

    if (volume < 0) {
        volume = 0;
    }
    if (volume > 255) {
        volume = 255;
    }
    sub_13bb2a(settings);
    settings[2] = volume;
    settings[4] = volume;
    sub_13bbd4(settings);
}

/* 0x13c459: the first channel's volume. */
int sub_13c459(void)
{
    uint8_t settings[9];

    sub_13bb2a(settings);
    return settings[2];
}
