#ifndef RM_H
#define RM_H
#include <stdint.h>
/* The DPMI real-mode call structure at ES:EDI. */
typedef struct rmcall {
    uint32_t edi, esi, ebp, res, ebx, edx, ecx, eax;
    uint16_t flags, es, ds, fs, gs, ip, cs, sp, ss;
} __attribute__((packed)) rmcall_t;
#endif
