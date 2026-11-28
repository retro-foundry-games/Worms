/*
 * The guest's world, as the runner sees it.
 *
 * NOT a transcription. This is the boundary the port chose: the original
 * ran as a DOS/4GW program, and everything it reached through `int 21h`,
 * `int 31h`, the BIOS and the ports is answered here. Its own code is not
 * in this directory at all - it is WRMS.EXE's, mapped into this process at
 * the addresses the loader gives it and run as it is.
 *
 * Guest memory is this process's memory. The runner is a 32-bit program so
 * that a pointer the game holds is a pointer here: linear address N is
 * `(void *)N`, whichever CPU backend is executing the game.
 */
#ifndef GUEST_H
#define GUEST_H

#include <stdint.h>
#include <stddef.h>

/* Where things are. The objects go at their LE base plus LOAD_DELTA - see
 * docs/executable.md; the rest is what a real machine had
 * below 1 MB, minus the first 64 KB, which a process cannot map. */
#define LOAD_DELTA      0x100000u
#define LOW_BASE        0x010000u       /* conventional memory the runner owns */
#define LOW_END         0x110000u       /* up to the first object */
#define VGA_A000        0x0A0000u
#define VGA_A000_END    0x0B0000u
#define ROM_GDT         0x0FE000u       /* the descriptor table, under Unicorn */
#define ROM_STUBS       0x0F1000u       /* the default interrupt handlers */
#define STUB_INT08      (ROM_STUBS + 0x80)
#define STUB_IRET       (ROM_STUBS + 0x90)
#define EXT_SIZE        (32u << 20)     /* extended memory DPMI hands out */

/* The PSP and the environment, in paragraphs. Above 64 KB, unlike DOS's
 * usual 0x100, because the runner cannot map lower. */
#define PSP_SEG         0x1000u
#define ENV_SEG         0x1010u
#define ARENA_SEG       0x1100u
#define ARENA_TOP       0x9FFFu

/* The selectors the program starts with. The Unicorn backend lays out a
 * GDT and uses 0x08/0x10/0x18/0x20; the native backend uses the process's
 * own code and data selectors and LDT entries for the PSP and environment.
 * Set by the backend before anything reads them. */
extern uint16_t g_sel_code, g_sel_data, g_sel_psp, g_sel_env;
#define SEL_CODE        g_sel_code
#define SEL_DATA        g_sel_data
#define SEL_PSP         g_sel_psp
#define SEL_ENV         g_sel_env
#define SEL_FIRST_FREE  0x28

#define G8(a)   (*(uint8_t  *)(uintptr_t)(a))
#define G16(a)  (*(uint16_t *)(uintptr_t)(a))
#define G32(a)  (*(uint32_t *)(uintptr_t)(a))
#define GP(a)   ((void *)(uintptr_t)(a))

/* The CPU as the IO layer sees it at a trap: a snapshot the backend fills
 * before calling in and writes back after. */
typedef struct {
    uint32_t eax, ebx, ecx, edx, esi, edi, ebp, esp, eip, eflags;
    uint16_t cs, ds, es, fs, gs, ss;
} regs_t;

extern regs_t R;

#define CF_SET()    (R.eflags |= 1u)
#define CF_CLR()    (R.eflags &= ~1u)
#define AL          (R.eax & 0xFF)
#define AH          ((R.eax >> 8) & 0xFF)
#define AX          (R.eax & 0xFFFF)
#define BX          (R.ebx & 0xFFFF)
#define CX          (R.ecx & 0xFFFF)
#define DX          (R.edx & 0xFFFF)
#define SET_AX(v)   (R.eax = (R.eax & 0xFFFF0000u) | ((v) & 0xFFFF))
#define SET_BX(v)   (R.ebx = (R.ebx & 0xFFFF0000u) | ((v) & 0xFFFF))
#define SET_CX(v)   (R.ecx = (R.ecx & 0xFFFF0000u) | ((v) & 0xFFFF))
#define SET_DX(v)   (R.edx = (R.edx & 0xFFFF0000u) | ((v) & 0xFFFF))
#define SET_SI(v)   (R.esi = (R.esi & 0xFFFF0000u) | ((v) & 0xFFFF))
#define SET_DI(v)   (R.edi = (R.edi & 0xFFFF0000u) | ((v) & 0xFFFF))
#define SET_AL(v)   (R.eax = (R.eax & 0xFFFFFF00u) | ((v) & 0xFF))

/* What the backend provides. */
typedef struct {
    uint32_t base, limit;       /* limit in bytes */
    uint8_t  access, flags;     /* the descriptor's, flags = G|D nibble */
} desc_t;

int      cpu_desc_alloc(int count);                 /* first selector, or -1 */
void     cpu_desc_set(uint16_t sel, const desc_t *d);
void     cpu_desc_get(uint16_t sel, desc_t *d);
uint32_t cpu_desc_base(uint16_t sel);
void     cpu_stop(void);                            /* stop the current slice */

/* Linear 0..0xFFFF, which a process cannot map: the vector table and the BIOS
 * data area. */
extern uint8_t g_low64k[0x10000];

/* Guest time. */
double   now_seconds(void);

/* Logging: `note` is chatter, `fop` always prints. */
void     note(const char *fmt, ...);
void     fop(const char *fmt, ...);
void     die(const char *fmt, ...);

extern int g_verbose;
extern int g_finished;      /* the program has exited or faulted */

#endif
