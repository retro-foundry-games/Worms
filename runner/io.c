/*
 * The IO layer's front door: which service answers what. NOT a transcription.
 */
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "guest.h"
#include "io.h"
#include "vga.h"
#include "hw.h"
#include "sb.h"
#include "cd.h"

regs_t R;
uint8_t g_low64k[0x10000];
uint16_t g_sel_code, g_sel_data, g_sel_psp, g_sel_env;
int g_verbose;
int g_finished;
int g_int_counts[256];
static double t0;

double now_seconds(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    double t = ts.tv_sec + ts.tv_nsec / 1e9;
    if (t0 == 0) t0 = t;
    return t - t0;
}

void note(const char *fmt, ...)
{
    if (!g_verbose) return;
    va_list ap; va_start(ap, fmt);
    printf("    "); vprintf(fmt, ap); printf("\n");
    va_end(ap);
}

void fop(const char *fmt, ...)
{
    va_list ap; va_start(ap, fmt);
    printf("  "); vprintf(fmt, ap); printf("\n");
    va_end(ap);
    fflush(stdout);
}

void die(const char *fmt, ...)
{
    va_list ap; va_start(ap, fmt);
    fprintf(stderr, "fatal: "); vfprintf(stderr, fmt, ap); fprintf(stderr, "\n");
    va_end(ap);
    exit(1);
}

/* The BIOS data area as a program may read it: the equipment word, the
 * memory size, the CRTC's base port. */
static void bios_data_init(void)
{
    uint16_t v;
    v = 0x0021; memcpy(g_low64k + 0x410, &v, 2);
    v = 640;    memcpy(g_low64k + 0x413, &v, 2);
    v = 0x3D4;  memcpy(g_low64k + 0x463, &v, 2);
}

void io_init(const char *game_dir, uint32_t image_end)
{
    bios_data_init();
    dos_init(game_dir);
    dpmi_init(image_end);
    vga_init();
    hw_init();
    now_seconds();
}

void io_int(uint8_t n)
{
    g_int_counts[n]++;
    switch (n) {
    case 0x21: dos_int21(); return;
    case 0x31: dpmi_int31(); return;
    case 0x10: bios_int10(); return;
    case 0x16: bios_int16(); return;
    case 0x33: bios_int33(); return;
    case 0x20: fop("INT 20h: program ended"); g_finished = 1; cpu_stop(); return;
    }
    fop("UNHANDLED INT %02xh AX=%04x at %#x", n, AX, R.eip);
}

uint32_t g_port_in_counts[0x400];

uint32_t io_in(uint16_t port, int size)
{
    if (port < 0x400) g_port_in_counts[port]++;
    if (size == 2) return io_in(port, 1) | io_in(port + 1, 1) << 8;
    if (size == 4) return io_in(port, 2) | io_in(port + 2, 2) << 16;
    if (sb_owns(port)) return sb_in(port);
    if (hw_owns(port)) return hw_in(port);
    if (port >= 0x3C0 && port <= 0x3DF) return vga_in(port);
    return 0xFF;
}

void io_out(uint16_t port, int size, uint32_t value)
{
    if (size == 2) { io_out(port, 1, value & 0xFF); io_out(port + 1, 1, value >> 8 & 0xFF); return; }
    if (size == 4) { io_out(port, 2, value & 0xFFFF); io_out(port + 2, 2, value >> 16); return; }
    uint8_t v = value & 0xFF;
    if (sb_owns(port)) { sb_out(port, v); return; }
    if (hw_owns(port)) { hw_out(port, v); return; }
    if (port >= 0x3C0 && port <= 0x3DF) { vga_out(port, v); return; }
}

/* Between slices, under the Unicorn backend: the card's interrupt, the timer
 * and the keys. The card itself is clocked by whoever consumes its samples. */
void io_service(void)
{
    if (sb_irq_pending && pic_may_deliver(sb_irq) && cpu_if()) {
        if (cpu_deliver(0x08 + sb_irq)) {
            sb_irq_pending = 0;
            pic_isr |= 1 << sb_irq;
        }
    }
    hw_service();
}

void io_report(void)
{
    extern void dpmi_report(void);
    printf("=== interrupts used ===\n");
    for (int i = 0; i < 256; i++)
        if (g_int_counts[i]) printf("  INT %02xh x%d\n", i, g_int_counts[i]);
    printf("=== INT 21h functions used ===\n");
    for (int i = 0; i < 256; i++)
        if (g_dos_counts[i]) printf("  AH=%02xh x%d\n", i, g_dos_counts[i]);
    dpmi_report();
    printf("=== port reads ===\n");
    for (int i = 0; i < 0x400; i++)
        if (g_port_in_counts[i]) printf("  IN %#05x x%u\n", i, g_port_in_counts[i]);
    printf("=== timer ticks %u, sb blocks %u bytes %u, DAC writes %d ===\n",
           g_timer_ticks, sb_blocks, sb_bytes, vga.dac_writes);
    cd_report();
}
