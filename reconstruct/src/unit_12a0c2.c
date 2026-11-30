/* WRMS.EXE (Worms, Team17, 1995), code object, 0x12a0c2: a routine of
 * unit_129dd7.c's object, compiled apart from it because its C does not yet
 * match and, built there, changes where 0x1345ae's jumps into another
 * function's exit land. It goes back at its address once it matches there. */
/* wcc-flags: -zq -ox -s -5r */
#include <stdint.h>

#include "worms.h"

/* 0x12a0c2: takes entry `bit`'s picture out of the cell map, if it is in it:
 * clears the bit in every cell under the 16x16 square at its place, clipped to
 * the landscape. Differs: the original keeps x on the stack and the height in
 * EAX, ours the height on the stack, and the cell loops' registers follow;
 * apart from its object it keeps its own exit, where the original jumps into
 * 0x12a1eb's. */
void sub_12a0c2(int bit)
{
    int i, j, x, y, width, height;
    uint16_t mask;

    if (dat_1fce90[bit].used != 0) {
        x = dat_1fce90[bit].x;
        dat_1fce90[bit].used = 0;
        mask = (1 << bit) ^ 0xffff;
        y = dat_1fce90[bit].y;
        height = 16;
        if (y < 0) {
            height += y;
            y = 0;
        }
        if (y + height > 400)
            height -= y + height - 400;
        width = 16;
        if (x + 16 > 960)
            width = 16 - (x - 944);
        if (x < 0) {
            width += x;
            x = 0;
        }
        for (j = y / 2; j < (y + height - 1) / 2 + 1; j++) {
            for (i = x / 2; i < (x + width - 1) / 2 + 1; i++)
                dat_196350[j][i] &= mask;
        }
    }
}
