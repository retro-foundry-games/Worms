/* WRMS.EXE (Worms, Team17, 1995), code object, 0x11041d-0x110477. */
#include <stdint.h>

/* 6990 bytes copied whole: the original's copy is a struct assignment. */
typedef struct {
    uint8_t bytes[6990];
} block_t;

extern block_t dat_33551c;
extern block_t dat_33706a;
extern int32_t dat_338002[];
extern void sub_12a334(void);

/* 0x11041d */
void sub_11041d(void)
{
    dat_33551c = dat_33706a;
}

/* 0x110437 */
void sub_110437(void)
{
    dat_33706a = dat_33551c;
    sub_12a334();
}

/* 0x110456 */
void sub_110456(void)
{
    int i;

    for (i = 0; i < 4; i++) {
        dat_338002[i * 3] = 0;
        dat_338002[i * 3 + 1] = 0;
        dat_338002[i * 3 + 2] = 0;
    }
}
