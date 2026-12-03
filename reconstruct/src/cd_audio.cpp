/* WRMS.EXE (Worms, Team17, 1995), code object, 0x13b968-0x13c46d: C++
 * (inferred), the code for the CD drive's audio: requests to the CD-ROM device
 * driver, sent through MSCDEX (interrupt 0x2f, 0x1510) as a real-mode
 * interrupt (DPMI function 0x300). 0x13c019 ends in a jump into 0x13be2c's end
 * (0x13be86). No jump was found between this code and the sound driver ahead
 * of it (sound.c). As C++ (WPP386), the chains of zeros through the
 * request pointers (0x13ba92, 0x13bb2a, 0x13bbd4, 0x13bd68) and 0x13c23d's
 * byte compares are the original's; as C they were not had. Its functions have
 * C linkage, as the other units call them. Another object than the sound
 * driver's, which ends after 0x13b7f1 and by 0x13bc7d; this file starts at
 * 0x13b968, as that routine uses this object's data, which is not shown. */
/* wcc-flags: -zq -ox -s -5r */
#include <i86.h>
#include <stdint.h>
#include <string.h>

extern "C" {
#include "worms.h"
#include "asm.h"

#pragma intrinsic(memcpy)

/* 0x37bc70: the registers of the real-mode interrupt. */
extern dpmiregs_t cd_request_regs;
extern union REGS cd_request_int_regs;
extern struct SREGS cd_request_sregs;

/* 0x37bd36, 0x37bd38, 0x37bd3c: the track 0x13bd68 asked about last, its first
 * frame and its control bits. */
extern uint16_t cd_info_track;
extern int32_t cd_info_track_start;
extern uint8_t cd_info_track_control;
/* 0x37bd3d to 0x37bd42: the disc's first and last tracks, the minute, second
 * and frame where its lead-out starts, and that in frames. 0x37bd4d: the 6
 * bytes of the driver's answer they come from. */
extern uint8_t cd_first_track, cd_last_track, cd_leadout_minute, cd_leadout_second, cd_leadout_frame;
extern int32_t cd_leadout_start;
extern uint8_t cd_disc_answer[6];
/* 0x37bccc, 0x37bd00, 0x37bd1c: the same as 0x37bc70, 0x37bca4 and 0x37bcc0,
 * for 0x13bf70. */
extern dpmiregs_t cd_detect_regs;
extern union REGS cd_detect_int_regs;
extern struct SREGS cd_detect_sregs;
/* 0x37bd28: set when 0x13c121 has made the requests and buffers. */
extern int32_t cd_buffers_made;
/* 0x37bd34, 0x37bd35: how many CD drives there are and the first one's. */
extern uint8_t cd_drive_count, cd_first_drive;
/* 0x37bd94, 0x37bd98: set while a track plays, and while it is paused
 * (inferred). 0x37bd9c: the frame where playing ends. */
extern int32_t cd_playing, cd_paused;
extern int32_t cd_play_end;
/* 0x1727a8, 0x1727ac: where the head was at the pause, and where the track
 * starts. */
extern uint32_t cd_pause_position;
extern int32_t cd_track_start;

/* 0x13b968: gives the request at request, in DOS memory, to the driver of
 * drive cd_drive, again until the driver marks it done. */
void cd_send_request(void *request)
{
    dpmiregs_t __far *registers;

    cd_request_regs.eax = 0x1510;
    cd_request_regs.ecx = cd_drive;
    cd_request_int_regs.w.ax = 0x300;
    cd_request_int_regs.w.cx = 0;
    cd_request_regs.ebx = (uint32_t)request & 0xf;
    cd_request_regs.es = (int)request >> 4;
    cd_request_int_regs.h.bl = 0x2f;
    cd_request_int_regs.h.bh = 0;
    registers = &cd_request_regs;
    cd_request_sregs.es = FP_SEG(registers);
    cd_request_int_regs.x.edi = FP_OFF(registers);
    do {
        int386x(0x31, &cd_request_int_regs, &cd_request_int_regs, &cd_request_sregs);
    } while (!(((cdreq_t *)request)->status & 0x100));
}

/* 0x13ba01: splits an address of the disc, a minute, second and frame in bits
 * 16, 8 and 0 on. */
void cd_split_msf(uint32_t address, uint8_t *minute, uint8_t *second,
                uint8_t *frame)
{
    *frame = address;
    *second = (address & 0xff00) >> 8;
    *minute = (address & 0xff0000) >> 16;
}

/* 0x13ba27: such an address in frames, less the 150 ahead of the first.
 * The products are written as the original's shifts and adds; the pins put
 * minute in EDX, the running sum in EAX and the second's products in EBX. */
int cd_msf_to_frames(uint32_t address)
{
    uint8_t minute, second, frame;
    int sum, m, s, s5, s5b;

    cd_split_msf(address, &minute, &second, &frame);
    m = asm_pass_edx(minute);
    sum = (m << 5) - m;
    sum = (sum << 2) + m;
    sum = asm_pass_eax(sum);
    sum <<= 2;
    sum *= 9;
    s = asm_pass_ebx(second);
    s5 = (s << 2) + s;
    s5b = asm_pass_ebx(s5);
    sum += (s5 << 4) - s5b;
    sum += frame - 150;
    return sum;
}

/* 0x13ba82: the real-mode segment and offset of an address below 1 MB. */
uint32_t cd_real_mode_ptr(const void *address)
{
    return (((int)address >> 4) << 16) + ((int)address & 0xf);
}

/* 0x13ba92: asks where the drive's head is (IOCTL input, code 1) and returns
 * the answer's address. */
uint32_t cd_head_position(void)
{
    cd_ioctl_request->length = 0x1e;
    cd_ioctl_request->unit = cd_unit;
    cd_ioctl_request->command = 3;
    cd_ioctl_request->media = cd_ioctl_request->sector = cd_ioctl_request->volume = 0;
    cd_ioctl_request->address = cd_real_mode_ptr(cd_head_block);
    cd_ioctl_request->bytes = 6;
    cd_head_block[0] = 1;
    cd_head_block[1] = 0;
    cd_send_request(cd_ioctl_request);
    cd_status = cd_ioctl_request->status;
    return *(uint32_t *)(cd_head_block + 2);
}

/* 0x13bb2a: reads the audio channels' settings (IOCTL input, code 4), 9 bytes,
 * to to. */
void cd_read_audio_channels(uint8_t *to)
{
    cd_channel_block[0] = 4;
    cd_ioctl_request->length = 0x1e;
    cd_ioctl_request->unit = cd_unit;
    cd_ioctl_request->command = 3;
    cd_ioctl_request->media = cd_ioctl_request->sector = cd_ioctl_request->volume = 0;
    cd_ioctl_request->address = cd_real_mode_ptr(cd_channel_block);
    cd_ioctl_request->bytes = 9;
    cd_send_request(cd_ioctl_request);
    cd_status = cd_ioctl_request->status;
    memcpy(to, cd_channel_block, 9);
}

/* 0x13bbd4: sets the audio channels from the 9 bytes at from (IOCTL output,
 * code 3). */
void cd_write_audio_channels(const uint8_t *from)
{
    memcpy(cd_channel_block, from, 9);
    cd_channel_block[0] = 3;
    cd_ioctl_request->length = 0x1e;
    cd_ioctl_request->unit = cd_unit;
    cd_ioctl_request->command = 0xc;
    cd_ioctl_request->media = cd_ioctl_request->sector = cd_ioctl_request->volume = 0;
    cd_ioctl_request->address = cd_real_mode_ptr(cd_channel_block);
    cd_ioctl_request->bytes = 9;
    cd_send_request(cd_ioctl_request);
    cd_status = cd_ioctl_request->status;
}

/* 0x13bc7d: asks for the disc's tracks and lead-out (IOCTL input, code
 * 0xa). */
void cd_read_disc_info(void)
{
    cd_disc_request->length = 0x1a;
    cd_disc_request->unit = cd_unit;
    cd_disc_request->command = 3;
    cd_disc_request->media = 0;
    cd_disc_request->sector = 0;
    cd_disc_request->volume = 0;
    cd_disc_request->address = cd_real_mode_ptr(cd_disc_block);
    cd_disc_request->bytes = 7;
    cd_disc_block[0] = 0xa;
    cd_send_request(cd_disc_request);
    memcpy(cd_disc_answer, cd_disc_block + 1, 6);
    cd_first_track = cd_disc_block[1];
    cd_last_track = cd_disc_block[2];
    cd_split_msf(*(uint32_t *)(cd_disc_block + 3), &cd_leadout_minute, &cd_leadout_second,
               &cd_leadout_frame);
    cd_leadout_start = cd_msf_to_frames(*(uint32_t *)(cd_disc_block + 3));
    cd_status = cd_disc_request->status;
}

/* 0x13bd68: asks where track starts and for its control bits (IOCTL input,
 * code 0xb). It uses the request of 0x13ba92. 0x13c2a4 sign-extends track from
 * 16 bits for each call. */
void cd_read_track_info(int16_t track)
{
    cd_ioctl_request->length = 0x1e;
    cd_ioctl_request->unit = cd_unit;
    cd_ioctl_request->command = 3;
    cd_ioctl_request->media = 0;
    cd_ioctl_request->media = cd_ioctl_request->sector = cd_ioctl_request->volume = 0;
    cd_ioctl_request->address = cd_real_mode_ptr(cd_track_block);
    cd_ioctl_request->bytes = 7;
    cd_track_block[0] = 0xb;
    cd_track_block[1] = track;
    cd_send_request(cd_ioctl_request);
    cd_status = cd_ioctl_request->status;
    cd_info_track_start = cd_msf_to_frames(*(uint32_t *)(cd_track_block + 2));
    cd_info_track = track;
    cd_info_track_control = cd_track_block[6] & 0xd0;
}

/* 0x13be2c: moves the head to sector (command 0x83). */
void cd_seek(uint32_t sector)
{
    cd_seek_request->length = 0x18;
    cd_seek_request->unit = cd_unit;
    cd_seek_request->command = 0x83;
    cd_seek_request->mode = 0;
    cd_seek_request->address = 0;
    cd_seek_request->sectors = 0;
    cd_seek_request->start = sector;
    cd_send_request(cd_seek_request);
    cd_status = cd_seek_request->status;
}

/* 0x13be93: plays from frame start up to end (command 0x84). */
void cd_play_frames(uint32_t start, uint32_t end)
{
    cd_play_request->head.length = 0x16;
    cd_play_request->head.unit = cd_unit;
    cd_play_request->head.command = 0x84;
    cd_play_request->mode = 0;
    cd_play_request->start = start;
    cd_play_request->sectors = end - start;
    cd_send_request(cd_play_request);
    cd_status = cd_play_request->head.status;
}

/* 0x13bef2: stops the drive's audio (command 0x85). */
void cd_stop_audio(void)
{
    cd_stop_request->length = 0xd;
    cd_stop_request->unit = cd_unit;
    cd_stop_request->command = 0x85;
    cd_send_request(cd_stop_request);
    cd_status = cd_stop_request->status;
}

/* 0x13bf2d: stops until the status no longer has the busy bit. */
void cd_stop_until_idle(void)
{
    do {
        cd_stop_audio();
    } while (cd_status & 0x200);
}

/* 0x13bf45: seeks to start and plays up to end, until the status has the busy
 * bit. */
void cd_seek_and_play(uint32_t start, uint32_t end)
{
    do {
        cd_seek(start);
        cd_play_frames(start, end);
    } while (!(cd_status & 0x200));
}

/* 0x13bf70: asks MSCDEX for the CD drives (0x1500): 0 if there are none, else
 * takes the first, reads its disc and returns 1. */
int16_t cd_find_drives(void)
{
    dpmiregs_t __far *registers;

    cd_detect_regs.eax = 0x1500;
    cd_detect_regs.ebx = 0;
    cd_detect_int_regs.w.ax = 0x300;
    cd_detect_int_regs.w.cx = 0;
    cd_detect_int_regs.h.bl = 0x2f;
    cd_detect_int_regs.h.bh = 0;
    registers = &cd_detect_regs;
    cd_detect_sregs.es = FP_SEG(registers);
    cd_detect_int_regs.x.edi = FP_OFF(registers);
    int386x(0x31, &cd_detect_int_regs, &cd_detect_int_regs, &cd_detect_sregs);
    if (!(cd_detect_regs.ebx & 0xffff)) {
        return 0;
    }
    cd_drive_count = cd_detect_regs.ebx;
    cd_first_drive = cd_detect_regs.ecx;
    cd_drive = cd_first_drive;
    cd_read_disc_info();
    return 1;
}

/* 0x13c019: locks the drive's door, or unlocks it (IOCTL output, code 1). */
void cd_lock_door(uint8_t lock)
{
    cd_ioctl_request->length = 0x1e;
    cd_ioctl_request->unit = cd_unit;
    cd_ioctl_request->command = 0xc;
    cd_ioctl_request->media = 0;
    cd_ioctl_request->address = cd_real_mode_ptr(cd_lock_block);
    cd_ioctl_request->bytes = 2;
    cd_lock_block[0] = 1;
    cd_lock_block[1] = lock;
    cd_send_request(cd_ioctl_request);
    cd_status = cd_ioctl_request->status;
}

/* 0x13c087: reads the disc, up to 500 times while the status is 0x8102 (drive
 * not ready): 0 if it stayed so. A last track past 30 is taken as 35. */
int cd_wait_disc_info(void)
{
    int tries;

    tries = 0;
    do {
        cd_read_disc_info();
        tries++;
    } while (cd_status == 0x8102 && tries < 500);
    if (tries == 500) {
        return 0;
    }
    if (cd_last_track > 30) {
        cd_last_track = 35;
    }
    return 1;
}

/* 0x13c0cd: size bytes of DOS memory, cleared (DPMI function 0x100), or 0. */
void *cd_alloc_dos_memory(int size)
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
int cd_init(void)
{
    if (!cd_buffers_made) {
        cd_ioctl_request = (cdreq_t *)cd_alloc_dos_memory(0x1e);
        cd_head_block = (uint8_t *)cd_alloc_dos_memory(6);
        cd_spare_block_b = (uint8_t *)cd_alloc_dos_memory(0xb);
        cd_disc_request = (cdreq_t *)cd_alloc_dos_memory(0x1a);
        cd_disc_block = (uint8_t *)cd_alloc_dos_memory(7);
        cd_track_block = (uint8_t *)cd_alloc_dos_memory(7);
        cd_spare_block_c = (uint8_t *)cd_alloc_dos_memory(5);
        cd_lock_block = (uint8_t *)cd_alloc_dos_memory(2);
        cd_seek_request = (cdseek_t *)cd_alloc_dos_memory(0x18);
        cd_play_request = (cdplay_t *)cd_alloc_dos_memory(0x16);
        cd_stop_request = (cdhead_t *)cd_alloc_dos_memory(0xd);
        cd_spare_block_d = (uint8_t *)cd_alloc_dos_memory(1);
        cd_spare_block_a = (uint8_t *)cd_alloc_dos_memory(0xb);
        cd_channel_block = (uint8_t *)cd_alloc_dos_memory(9);
        cd_buffers_made = 1;
    }
    if (!cd_find_drives()) {
        return 0;
    }
    cd_playing = 0;
    cd_paused = 0;
    cd_stop_until_idle();
    return 1;
}

/* 0x13c237 */
int cd_is_playing(void)
{
    return cd_playing;
}

/* 0x13c23d: takes the drive of a letter, if it is one of the CD drives. */
int cd_select_drive_letter(char letter)
{
    int drive;

    if (letter >= 'a' && letter <= 'z') {
        drive = letter - 'a';
    } else if (letter >= 'A' && letter <= 'Z') {
        drive = letter - 'A';
    } else {
        return 0;
    }
    if (drive < cd_first_drive || drive >= cd_first_drive + cd_drive_count) {
        return 0;
    }
    cd_drive = drive;
    return 1;
}

/* 0x13c28d: sets the driver's unit, 0 to 9. */
int cd_set_unit(int unit)
{
    if (unit < 0 || unit >= 10) {
        return 0;
    }
    cd_unit = unit;
    return 1;
}

/* 0x13c2a4: plays track, if the disc has it and its control bits are not 0x40
 * (a data track): returns 1, else 0. */
int cd_play_track(int track)
{
    cd_stop_until_idle();
    cd_playing = 0;
    cd_paused = 0;
    if (!cd_wait_disc_info()) {
        return 0;
    }
    if (track < cd_first_track || track > cd_last_track) {
        return 0;
    }
    cd_read_track_info(track);
    if (cd_info_track_control == 0x40) {
        return 0;
    }
    cd_track_start = cd_info_track_start;
    if (track + 1 > cd_last_track) {
        cd_play_end = cd_leadout_start;
    } else {
        cd_read_track_info(track + 1);
        cd_play_end = cd_info_track_start;
        cd_read_track_info(track);
    }
    cd_read_track_info(track);
    cd_lock_door(1);
    cd_seek_and_play(cd_track_start, cd_play_end);
    cd_playing = 1;
    return 1;
}

/* 0x13c370: plays the last track again from its start, if there has been
 * one (0x1727ac is not negative). */
void cd_replay_track(void)
{
    if (cd_track_start >= 0) {
        cd_lock_door(1);
        cd_seek_and_play(cd_track_start, cd_play_end);
        cd_paused = 0;
        cd_playing = 1;
    }
}

/* 0x13c3ad: pauses. */
void cd_pause(void)
{
    if (cd_playing && !cd_paused) {
        cd_pause_position = cd_head_position();
        cd_stop_until_idle();
    }
    cd_paused = 1;
}

/* 0x13c3d9: resumes. */
void cd_resume(void)
{
    if (cd_playing && cd_paused) {
        cd_seek_and_play(cd_pause_position, cd_play_end);
    }
    cd_paused = 0;
}

/* 0x13c408: stops and unlocks the door. */
void cd_stop(void)
{
    cd_stop_until_idle();
    cd_lock_door(0);
    cd_playing = 0;
    cd_paused = 0;
}

/* 0x13c425: sets the volume of the first two channels, 0 to 255. */
void cd_set_volume(int volume)
{
    uint8_t settings[9];

    if (volume < 0) {
        volume = 0;
    }
    if (volume > 255) {
        volume = 255;
    }
    cd_read_audio_channels(settings);
    settings[2] = volume;
    settings[4] = volume;
    cd_write_audio_channels(settings);
}

/* 0x13c459: the first channel's volume. */
int cd_get_volume(void)
{
    uint8_t settings[9];

    cd_read_audio_channels(settings);
    return settings[2];
}

}
