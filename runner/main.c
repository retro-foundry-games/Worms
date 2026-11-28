/*
 * Worms, run from its own executable with this runner as its machine. NOT a
 * transcription: the entry point of the port.
 *
 * No command line: the game's directory is `../game`, or $WORMS_DIR.
 * Developer switches are environment variables, kept out of the way of a game
 * that never had a command line:
 *
 *   WORMS_HEADLESS=1       no window, no audio device
 *   WORMS_STOP=SECONDS     stop after that long
 *   WORMS_SCRIPT=file.lua  run a Lua script against the game
 *   WORMS_LUA=path         serve a Lua shell on a Unix socket at path
 *   WORMS_WAV=PATH         every byte the sound card plays, raw 8-bit
 *   WORMS_VERBOSE=1        log file and sound traffic
 */
#define _GNU_SOURCE
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "guest.h"
#include "io.h"
#include "le.h"
#include "vga.h"
#include "hw.h"
#include "sb.h"
#include "cd.h"
#include "backend.h"
#include "sdl.h"
#include "script.h"

#define PROGRAM_PATH "C:\\BIN\\WRMS.EXE"

/* What WORMS.BAT and the installer's sound settings leave in the
 * environment. */
static const char *const environment[] = {
    "COMSPEC=C:\\COMMAND.COM", "PATH=C:\\", "DOS4G=quiet",
    "WORMSCFG=C:\\WORMS.CFG", "WORMSCD=D:", "BLASTER=A220 I7 D1 H5 T6",
};

static void leave(int sig)
{
    (void)sig;
    script_unlink();
    _exit(0);
}

static void psp_setup(void)
{
    uint8_t *psp = GP(PSP_SEG * 16);
    memset(psp, 0, 0x100);
    psp[0] = 0xCD; psp[1] = 0x20;
    G16(PSP_SEG * 16 + 0x02) = 0x9000;
    G16(PSP_SEG * 16 + 0x2C) = SEL_ENV;
    psp[0x80] = 0; psp[0x81] = 0x0D;
    char *env = GP(ENV_SEG * 16);
    size_t n = 0;
    for (size_t i = 0; i < sizeof environment / sizeof environment[0]; i++) {
        memcpy(env + n, environment[i], strlen(environment[i]) + 1);
        n += strlen(environment[i]) + 1;
    }
    env[n++] = 0;
    env[n++] = 1; env[n++] = 0;
    memcpy(env + n, PROGRAM_PATH, sizeof PROGRAM_PATH);
}

int main(void)
{
    signal(SIGINT, leave);
    signal(SIGTERM, leave);
    signal(SIGHUP, leave);
    const char *dir = getenv("WORMS_DIR") ? getenv("WORMS_DIR") : "../game";
    /* File-by-file logging is opt-in: it comes from the guest thread's
     * handlers, and enough of it fills a pipe and blocks the thread, and its
     * timer with it. */
    g_verbose = getenv("WORMS_VERBOSE") != NULL;
    int headless = getenv("WORMS_HEADLESS") != NULL;
    double stop_at = getenv("WORMS_STOP") ? atof(getenv("WORMS_STOP")) : 0;

    char path[1100];
    snprintf(path, sizeof path, "%s/BIN/WRMS.EXE", dir);
    le_t le;
    le_load(&le, path);
    io_init(dir, le.image_end);
    snprintf(path, sizeof path, "%s/WORMS.DAT", dir);
    cd_open(path);
    sb_init(0x220, 7, 1, 4, 5);
    if (getenv("WORMS_WAV"))
        sb_dump_open(getenv("WORMS_WAV"));
    backend_init(&le);
    psp_setup();                /* names the selectors the backend chose */
    if (!headless)
        sdl_open();

    script_open(getenv("WORMS_SCRIPT"), getenv("WORMS_LUA"));

    long frames = 0;
    double next_frame = 0, start = now_seconds();
    while (backend_run(1000)) {
        double t = now_seconds() - start;
        if (!script_poll())
            break;
        if (t >= next_frame) {
            next_frame = t + 1.0 / 70;
            frames++;
            if (!headless) {
                if (!sdl_pump())
                    break;
                backend_before_frame();
                sdl_present();
            }
        }
        if (stop_at && t >= stop_at)
            break;
    }
    fop("stopped after %ld display updates, %.1fs, pc %#x IF=%d pic_isr=%02x pic_mask=%02x sb_irq_pending=%d",
        frames, now_seconds() - start, backend_pc(), cpu_if(), pic_isr, pic_mask, sb_irq_pending);
    if (sb_unacked)
        fop("[audio] %u blocks the card ran past unacknowledged", sb_unacked);
    backend_stats();
    io_report();
    return script_close();
}
