/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Loads the two objects of the player's WRMS.EXE, fixups applied. The data
 * object is the game's content; of the code object only the constants it holds
 * are used, so it is mapped without execute permission. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>

#include "port.h"

static uint32_t rd32(const uint8_t *p) { uint32_t v; memcpy(&v, p, 4); return v; }

static void fail(const char *why, const char *path)
{
    fprintf(stderr, "%s: %s\n", path, why);
    exit(1);
}

static void map_at(uint32_t at, uint32_t size)
{
    void *p = mmap((void *)(uintptr_t)at, size, PROT_READ | PROT_WRITE,
                   MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
    if (p != (void *)(uintptr_t)at) {
        fprintf(stderr, "cannot map %#x bytes at %#x\n", size, at);
        exit(1);
    }
}

void le_load(const char *path)
{
    FILE *f = __real_fopen(path, "rb");
    if (!f)
        fail("cannot open (set WORMS_DIR to the game's directory)", path);
    fseek(f, 0, SEEK_END);
    long length = ftell(f);
    rewind(f);
    uint8_t *file = malloc(length);
    if (!file || fread(file, 1, length, f) != (size_t)length)
        fail("cannot read", path);
    fclose(f);

    const uint8_t *le = file + rd32(file + 0x3c);
    if (length < 0x40 || memcmp(le, "LE", 2))
        fail("not an LE executable", path);
    uint32_t pages = rd32(le + 0x14), page_size = rd32(le + 0x28), last = rd32(le + 0x2c);
    const uint8_t *objects = le + rd32(le + 0x40), *page_map = le + rd32(le + 0x48);
    const uint8_t *fixup_pages = le + rd32(le + 0x68), *fixups = le + rd32(le + 0x6c);
    uint32_t data_pages = rd32(le + 0x80);
    if (rd32(le + 0x44) != 2)
        fail("not the expected two objects", path);

    map_at(CODE_BASE & ~0xfffu, (CODE_END - CODE_BASE + 0xfff) & ~0xfffu);
    map_at(DATA_BASE, (DATA_END - DATA_BASE + 0xfff) & ~0xfffu);

    uint32_t base[2];
    for (int i = 0; i < 2; i++) {
        const uint8_t *o = objects + i * 24;
        uint32_t vsize = rd32(o), index = rd32(o + 12), count = rd32(o + 16);
        base[i] = rd32(o + 4) + LOAD_DELTA;
        for (uint32_t k = 0; k < count; k++) {
            const uint8_t *entry = page_map + (index - 1 + k) * 4;
            uint32_t page = entry[0] << 16 | entry[1] << 8 | entry[2];
            uint32_t size = page == pages && last ? last : page_size;
            if (k * page_size + size > vsize)
                size = vsize - k * page_size;
            memcpy((void *)(uintptr_t)(base[i] + k * page_size),
                   file + data_pages + (page - 1) * page_size, size);
        }
    }

    for (int i = 0; i < 2; i++) {
        const uint8_t *o = objects + i * 24;
        uint32_t index = rd32(o + 12), count = rd32(o + 16);
        for (uint32_t k = 0; k < count; k++) {
            const uint8_t *p = fixups + rd32(fixup_pages + (index - 1 + k) * 4);
            const uint8_t *end = fixups + rd32(fixup_pages + (index + k) * 4);
            while (p < end) {
                int type = p[0] & 0x0f, list = p[0] & 0x20, flags = p[1], n = 1;
                int16_t source = 0;
                p += 2;
                if (list)
                    n = *p++;
                else {
                    memcpy(&source, p, 2);
                    p += 2;
                }
                int object = *p++;
                if (flags & 0x43)
                    fail("an unsupported fixup", path);
                uint32_t offset = 0;
                if (type != 2) {
                    int wide = flags & 0x10 ? 4 : 2;
                    memcpy(&offset, p, wide);
                    p += wide;
                }
                uint32_t target = base[object - 1] + offset;
                for (int j = 0; j < n; j++) {
                    if (list) {
                        memcpy(&source, p, 2);
                        p += 2;
                    }
                    if (type != 7)
                        continue;           /* the one 16-bit selector: unused here */
                    uint32_t value = target;
                    for (int m = 0; m < port_func_count; m++)
                        if (port_funcs[m].original == target) {
                            value = (uint32_t)(uintptr_t)port_funcs[m].built;
                            break;
                        }
                    int64_t at = (int64_t)base[i] + k * page_size + source;
                    memcpy((void *)(uintptr_t)at, &value, 4);
                }
            }
        }
    }
    free(file);
}
