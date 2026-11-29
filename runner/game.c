/* Worms (Team17, 1995): what the runner needs to know about it. */
#include "game.h"

/* What WORMS.BAT and the installer's sound settings leave in the
 * environment. */
static const char *const environment[] = {
    "COMSPEC=C:\\COMMAND.COM", "PATH=C:\\", "DOS4G=quiet",
    "WORMSCFG=C:\\WORMS.CFG", "WORMSCD=D:", "BLASTER=A220 I7 D1 H5 T6", NULL,
};

game_t game = {
    .name = "Worms",
    .env_prefix = "WORMS",
    .lua_name = "worms",
    .default_dir = "../game",
    .exe = "BIN/WRMS.EXE",
    .program_path = "C:\\BIN\\WRMS.EXE",
    .environment = environment,
    .load_delta = 0x100000,
    .ext_bytes = 32u << 20,
    .sb = { 0x220, 7, 1, 4, 5 },
    .cd_sheet = "WORMS.DAT",
    .cd_dir = "cd",
    .mouse = 1,
};
