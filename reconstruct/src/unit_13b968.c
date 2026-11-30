/* WRMS.EXE (Worms, Team17, 1995), code object, 0x13b968-0x13be93: the start of
 * the code for the CD drive's audio: requests to the CD-ROM device driver,
 * sent through MSCDEX (interrupt 0x2f, 0x1510) as a real-mode interrupt (DPMI
 * function 0x300). 0x13c019, after this file, ends in a jump into 0x13be2c's
 * end (0x13be86), so the two are one object. No jump was found between this
 * code and the sound driver ahead of it (unit_139915.c). */
/* wcc-flags: -zq -ox -s -5r */
#include <i86.h>
#include <stdint.h>
#include <string.h>

#include "worms.h"

#pragma intrinsic(memcpy)

/* 0x37bc70: the registers of the real-mode interrupt, as DPMI takes them. */
#pragma pack(1)
typedef struct {
    uint32_t edi, esi, ebp, reserved, ebx, edx, ecx, eax;
    uint16_t flags, es, ds, fs, gs, ip, cs, sp, ss;
} dpmiregs_t;
#pragma pack()
STATIC_ASSERT(dpmiregs_t_size, sizeof(dpmiregs_t) == 0x32);
STATIC_ASSERT(dpmiregs_t_es, offsetof(dpmiregs_t, es) == 0x22);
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
 * the answer's address. Differs: the original's last two stores of the chain
 * of zeros each read the value back from the field stored before (a word at
 * 0x16, then a byte at 0x14), through two copies of the pointer; ours reads
 * the field at 0x16 once and passes it on in a register. The registers around
 * the next call differ too. volatile on the request did not give it. */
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
 * bytes, to to. Differs as 0x13ba92 does. */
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
 * code 3). Differs as 0x13ba92 does. */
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
 * code 0xb). It uses the request of 0x13ba92. Differs as 0x13ba92 does, and
 * from the start: the original keeps track in EBX, ours in EDX. */
void sub_13bd68(int track)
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
