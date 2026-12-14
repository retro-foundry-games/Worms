/* SPDX-License-Identifier: GPL-2.0-or-later */
/* The VGA the game drives: mode 13h, whose 64000 bytes are plain memory at
 * 0xa0000, and mode X, four planes held here and written by the three copies
 * below, which stand for the routines at 0x1471a7, 0x14744a and 0x14748d. */
#include <stdio.h>
#include <string.h>
#include <time.h>

#include "port.h"

static uint8_t planes[4][VGA_SIZE];
static uint8_t dac[256][3];
static int planar;
static int dac_index, dac_part;
static int crtc_index;
static uint32_t start_address;

void video_out(int port, int value)
{
    switch (port) {
    case 0x3c8:
        dac_index = value & 0xff;
        dac_part = 0;
        break;
    case 0x3c9:
        dac[dac_index][dac_part] = value & 0x3f;
        if (++dac_part == 3) {
            dac_part = 0;
            dac_index = (dac_index + 1) & 0xff;
        }
        break;
    case 0x3d4:
        crtc_index = value & 0xff;
        break;
    case 0x3d5:
        if (crtc_index == 0x0c)
            start_address = (start_address & 0x00ff) | (value & 0xff) << 8;
        else if (crtc_index == 0x0d)
            start_address = (start_address & 0xff00) | (value & 0xff);
        break;
    }
}

int video_in(int port)
{
    if (port == 0x3da) {                    /* bit 3: vertical retrace, at 70 Hz */
        struct timespec t;
        clock_gettime(CLOCK_MONOTONIC, &t);
        uint64_t ns = t.tv_sec * 1000000000ull + t.tv_nsec;
        return ns % 14268000 < 1100000 ? 9 : 0;
    }
    return 0;
}

void video_bios_mode(int mode)
{
    planar = 0;
    start_address = 0;
    if (mode == 0x13)
        memset((void *)(uintptr_t)VGA_BASE, 0, VGA_SIZE);
}

/* 0x11691b */
void gfx_set_mode_x(void)
{
    planar = 1;
    memset(planes, 0, sizeof planes);
}

static uint32_t plane_offset(const uint8_t *dst)
{
    return (uint32_t)((uintptr_t)dst - VGA_BASE) & (VGA_SIZE - 1);
}

/* 0x1471a7: 168 rows of 320 bytes, 80 bytes a plane a row. */
void gfx_copy_view_planar(const uint8_t *src, uint8_t *dst)
{
    uint32_t at = plane_offset(dst);
    for (int i = 0; i < 168 * 80; i++)
        for (int p = 0; p < 4; p++)
            planes[p][(at + i) & (VGA_SIZE - 1)] = src[4 * i + p];
}

/* 0x14748d: count groups of eight source bytes a plane. */
void gfx_copy_rows_planar(const uint8_t *src, uint8_t *dst, int count)
{
    uint32_t at = plane_offset(dst);
    for (int i = 0; i < 2 * count; i++)
        for (int p = 0; p < 4; p++)
            planes[p][(at + i) & (VGA_SIZE - 1)] = src[4 * i + p];
}

/* 0x14744a: 64000 bytes, plane p taking every fourth pixel. */
void gfx_copy_screen_planar(const uint8_t *src, uint8_t *dst)
{
    gfx_copy_rows_planar(src, dst, 8000);
}

/* The films are another program's mode 13h: the game's mode, page and palette
 * are as they were afterwards. */
static int film_planar;
static uint32_t film_start;
static uint8_t film_dac[256][3];

void video_film_begin(void)
{
    film_planar = planar;
    film_start = start_address;
    memcpy(film_dac, dac, sizeof dac);
    memset(dac, 0, sizeof dac);
    video_bios_mode(0x13);
}

void video_film_end(void)
{
    memset((void *)(uintptr_t)VGA_BASE, 0, VGA_SIZE);
    memcpy(dac, film_dac, sizeof dac);
    planar = film_planar;
    start_address = film_start;
}

void video_render(uint32_t *out)
{
    uint32_t colour[256];
    const uint8_t *linear = (const uint8_t *)(uintptr_t)VGA_BASE;

    for (int i = 0; i < 256; i++) {
        uint32_t r = dac[i][0], g = dac[i][1], b = dac[i][2];
        colour[i] = 0xff000000u | (r << 2 | r >> 4) << 16 | (g << 2 | g >> 4) << 8 | (b << 2 | b >> 4);
    }
    for (int y = 0; y < 200; y++)
        for (int x = 0; x < 320; x++) {
            int i = planar ? planes[x & 3][(start_address + y * 80 + x / 4) & (VGA_SIZE - 1)]
                           : linear[y * 320 + x];
            out[y * 320 + x] = colour[i];
        }
}

int video_write_ppm(const char *path)
{
    static uint32_t frame[320 * 200];
    FILE *f = __real_fopen(path, "wb");
    if (!f)
        return -1;
    video_render(frame);
    fprintf(f, "P6\n320 200\n255\n");
    for (int i = 0; i < 320 * 200; i++) {
        uint8_t rgb[3] = { frame[i] >> 16, frame[i] >> 8, frame[i] };
        fwrite(rgb, 1, 3, f);
    }
    return fclose(f);
}
