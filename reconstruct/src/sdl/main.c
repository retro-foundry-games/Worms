/* SPDX-License-Identifier: GPL-2.0-or-later */
/* The SDL port's entry: loads the game's data, runs game_main on its own
 * thread and serves the window, the timer and the input on this one.
 *
 *   WORMS_DIR       the game's directory (default: game)
 *   WORMS_HEADLESS  no window
 *   WORMS_STOP      seconds to run for
 *   WORMS_SHOT      a PPM of the last frame, written on stopping
 *   WORMS_READONLY  files the game writes are thrown away
 *   WORMS_NOINTRO   start at the game, not at WORMS.BAT's four films
 *   WORMS_INPUT     a file of "SECONDS COMMAND" lines in time order:
 *                   pos X Y, click, key SCANCODE, shot FILE
 */
#include <pthread.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>

#include <SDL3/SDL.h>

#include "port.h"

void game_main(void);
char *__real_getenv(const char *name);

/* The assembly units store into their own instructions. */
static void text_writable(void)
{
    extern char __executable_start[], etext[];
    uintptr_t page = sysconf(_SC_PAGESIZE);
    uintptr_t from = (uintptr_t)__executable_start & ~(page - 1);
    uintptr_t to = ((uintptr_t)etext + page - 1) & ~(page - 1);

    if (mprotect((void *)from, to - from, PROT_READ | PROT_WRITE | PROT_EXEC)) {
        perror("mprotect");
        exit(1);
    }
}

static void *game_thread(void *unused)
{
    (void)unused;
    if (!__real_getenv("WORMS_NOINTRO")) {
        static const char *const intro[] = { "LOGO2", "LOGO1", "CINADD", "ARMUP" };
        for (int i = 0; i < 4; i++) {
            char path[32];
            snprintf(path, sizeof path, "D:\\FMV\\%s.AVI", intro[i]);
            film_play(path);
        }
    }
    game_main();
    exit(0);
}

/* SDL's scan codes to the keyboard's set 1; 0x100 marks an E0 prefix. */
static int set1(SDL_Scancode s)
{
    static const uint16_t codes[SDL_SCANCODE_COUNT] = {
        [SDL_SCANCODE_ESCAPE] = 0x01, [SDL_SCANCODE_1] = 0x02, [SDL_SCANCODE_2] = 0x03,
        [SDL_SCANCODE_3] = 0x04, [SDL_SCANCODE_4] = 0x05, [SDL_SCANCODE_5] = 0x06,
        [SDL_SCANCODE_6] = 0x07, [SDL_SCANCODE_7] = 0x08, [SDL_SCANCODE_8] = 0x09,
        [SDL_SCANCODE_9] = 0x0a, [SDL_SCANCODE_0] = 0x0b, [SDL_SCANCODE_MINUS] = 0x0c,
        [SDL_SCANCODE_EQUALS] = 0x0d, [SDL_SCANCODE_BACKSPACE] = 0x0e, [SDL_SCANCODE_TAB] = 0x0f,
        [SDL_SCANCODE_Q] = 0x10, [SDL_SCANCODE_W] = 0x11, [SDL_SCANCODE_E] = 0x12,
        [SDL_SCANCODE_R] = 0x13, [SDL_SCANCODE_T] = 0x14, [SDL_SCANCODE_Y] = 0x15,
        [SDL_SCANCODE_U] = 0x16, [SDL_SCANCODE_I] = 0x17, [SDL_SCANCODE_O] = 0x18,
        [SDL_SCANCODE_P] = 0x19, [SDL_SCANCODE_LEFTBRACKET] = 0x1a,
        [SDL_SCANCODE_RIGHTBRACKET] = 0x1b, [SDL_SCANCODE_RETURN] = 0x1c,
        [SDL_SCANCODE_LCTRL] = 0x1d, [SDL_SCANCODE_A] = 0x1e, [SDL_SCANCODE_S] = 0x1f,
        [SDL_SCANCODE_D] = 0x20, [SDL_SCANCODE_F] = 0x21, [SDL_SCANCODE_G] = 0x22,
        [SDL_SCANCODE_H] = 0x23, [SDL_SCANCODE_J] = 0x24, [SDL_SCANCODE_K] = 0x25,
        [SDL_SCANCODE_L] = 0x26, [SDL_SCANCODE_SEMICOLON] = 0x27,
        [SDL_SCANCODE_APOSTROPHE] = 0x28, [SDL_SCANCODE_GRAVE] = 0x29,
        [SDL_SCANCODE_LSHIFT] = 0x2a, [SDL_SCANCODE_BACKSLASH] = 0x2b, [SDL_SCANCODE_Z] = 0x2c,
        [SDL_SCANCODE_X] = 0x2d, [SDL_SCANCODE_C] = 0x2e, [SDL_SCANCODE_V] = 0x2f,
        [SDL_SCANCODE_B] = 0x30, [SDL_SCANCODE_N] = 0x31, [SDL_SCANCODE_M] = 0x32,
        [SDL_SCANCODE_COMMA] = 0x33, [SDL_SCANCODE_PERIOD] = 0x34, [SDL_SCANCODE_SLASH] = 0x35,
        [SDL_SCANCODE_RSHIFT] = 0x36, [SDL_SCANCODE_KP_MULTIPLY] = 0x37,
        [SDL_SCANCODE_LALT] = 0x38, [SDL_SCANCODE_SPACE] = 0x39, [SDL_SCANCODE_CAPSLOCK] = 0x3a,
        [SDL_SCANCODE_F1] = 0x3b, [SDL_SCANCODE_F2] = 0x3c, [SDL_SCANCODE_F3] = 0x3d,
        [SDL_SCANCODE_F4] = 0x3e, [SDL_SCANCODE_F5] = 0x3f, [SDL_SCANCODE_F6] = 0x40,
        [SDL_SCANCODE_F7] = 0x41, [SDL_SCANCODE_F8] = 0x42, [SDL_SCANCODE_F9] = 0x43,
        [SDL_SCANCODE_F10] = 0x44, [SDL_SCANCODE_F11] = 0x57, [SDL_SCANCODE_F12] = 0x58,
        [SDL_SCANCODE_KP_7] = 0x47, [SDL_SCANCODE_KP_8] = 0x48, [SDL_SCANCODE_KP_9] = 0x49,
        [SDL_SCANCODE_KP_MINUS] = 0x4a, [SDL_SCANCODE_KP_4] = 0x4b, [SDL_SCANCODE_KP_5] = 0x4c,
        [SDL_SCANCODE_KP_6] = 0x4d, [SDL_SCANCODE_KP_PLUS] = 0x4e, [SDL_SCANCODE_KP_1] = 0x4f,
        [SDL_SCANCODE_KP_2] = 0x50, [SDL_SCANCODE_KP_3] = 0x51, [SDL_SCANCODE_KP_0] = 0x52,
        [SDL_SCANCODE_KP_PERIOD] = 0x53,
        [SDL_SCANCODE_KP_ENTER] = 0x11c, [SDL_SCANCODE_RCTRL] = 0x11d,
        [SDL_SCANCODE_RALT] = 0x138, [SDL_SCANCODE_HOME] = 0x147, [SDL_SCANCODE_UP] = 0x148,
        [SDL_SCANCODE_PAGEUP] = 0x149, [SDL_SCANCODE_LEFT] = 0x14b, [SDL_SCANCODE_RIGHT] = 0x14d,
        [SDL_SCANCODE_END] = 0x14f, [SDL_SCANCODE_DOWN] = 0x150, [SDL_SCANCODE_PAGEDOWN] = 0x151,
        [SDL_SCANCODE_INSERT] = 0x152, [SDL_SCANCODE_DELETE] = 0x153,
    };
    return codes[s];
}

/* WORMS_INPUT's next line, and what a click or a key still holds down. */
static FILE *script;
static double script_at = -1, release_at = -1;
static char script_line[512];
static int release_key;

static void script_run(double now)
{
    if (release_at >= 0 && now >= release_at) {
        if (release_key)
            irq_key(release_key, 0, 0);
        else
            mouse_button(0, 0);
        release_at = -1;
    }
    while (script && release_at < 0) {
        char command[16], name[256];
        int x, y, used;

        if (script_at < 0) {
            if (!fgets(script_line, sizeof script_line, script)) {
                fclose(script);
                script = NULL;
                return;
            }
            if (sscanf(script_line, "%lf", &script_at) != 1)
                script_at = -1;
            continue;
        }
        if (now < script_at)
            return;
        script_at = -1;
        if (sscanf(script_line, "%*f %15s%n", command, &used) != 1)
            continue;
        const char *rest = script_line + used;
        if (!strcmp(command, "pos") && sscanf(rest, "%d %d", &x, &y) == 2) {
            mouse_place(x, y);
        } else if (!strcmp(command, "click")) {
            mouse_button(0, 1);
            release_key = 0;
            release_at = now + 0.1;
        } else if (!strcmp(command, "key") && sscanf(rest, "%i", &x) == 1) {
            irq_key(x, 0, 1);
            release_key = x;
            release_at = now + 0.1;
        } else if (!strcmp(command, "shot") && sscanf(rest, "%255s", name) == 1) {
            video_write_ppm(name);
        }
    }
}

int main(void)
{
    static uint32_t frame[320 * 200];
    const char *dir = __real_getenv("WORMS_DIR"), *stop = __real_getenv("WORMS_STOP");
    const char *shot = __real_getenv("WORMS_SHOT");
    int headless = __real_getenv("WORMS_HEADLESS") != NULL;
    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;
    SDL_Texture *texture = NULL;
    char exe[1024];
    pthread_t thread;
    int running = 1, grabbed = 0;

    if (dir)
        port_game_dir = dir;
    le_load(port_path("C:\\BIN\\WRMS.EXE", exe, sizeof exe));
    if (mmap((void *)VGA_BASE, VGA_SIZE, PROT_READ | PROT_WRITE,
             MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) != (void *)VGA_BASE) {
        perror("mapping the video memory");
        return 1;
    }
    text_writable();
    /* Headless, there is a sound device only if one is named. */
    if ((!headless || __real_getenv("SDL_AUDIO_DRIVER")) && !SDL_InitSubSystem(SDL_INIT_AUDIO))
        fprintf(stderr, "SDL: %s\n", SDL_GetError());
    if (!headless) {
        /* A fixed size: a tiling window manager floats such a window. */
        if (!SDL_InitSubSystem(SDL_INIT_VIDEO)
            || !SDL_CreateWindowAndRenderer("Worms", 960, 720, 0, &window, &renderer)
            || !(texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888,
                                             SDL_TEXTUREACCESS_STREAMING, 320, 200))) {
            fprintf(stderr, "SDL: %s\n", SDL_GetError());
            return 1;
        }
        SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST);
    }
    if (__real_getenv("WORMS_INPUT")
        && !(script = __real_fopen(__real_getenv("WORMS_INPUT"), "r"))) {
        perror("WORMS_INPUT");
        return 1;
    }
    signal(SIGINT, SIG_DFL);
    signal(SIGTERM, SIG_DFL);
    pthread_create(&thread, NULL, game_thread, NULL);

    uint64_t start = SDL_GetTicksNS(), last = start, drawn = 0;
    while (running) {
        uint64_t now = SDL_GetTicksNS();
        irq_timer_run(now - last);
        last = now;
        script_run((now - start) / 1e9);
        net_pump();

        SDL_Event e;
        while (!headless && SDL_PollEvent(&e)) {
            switch (e.type) {
            case SDL_EVENT_QUIT:
                running = 0;
                break;
            case SDL_EVENT_KEY_DOWN:
            case SDL_EVENT_KEY_UP: {
                int code = set1(e.key.scancode), down = e.type == SDL_EVENT_KEY_DOWN;
                /* Ctrl+Alt gives the mouse back */
                if (down && (e.key.mod & SDL_KMOD_CTRL) && (e.key.mod & SDL_KMOD_ALT) && grabbed) {
                    grabbed = 0;
                    SDL_SetWindowRelativeMouseMode(window, false);
                }
                if (code && !e.key.repeat)
                    irq_key(code & 0xff, code >> 8, down);
                break;
            }
            case SDL_EVENT_MOUSE_MOTION:
                if (grabbed)
                    mouse_motion(e.motion.xrel, e.motion.yrel);
                break;
            case SDL_EVENT_MOUSE_BUTTON_DOWN:
            case SDL_EVENT_MOUSE_BUTTON_UP:
                if (!grabbed) {
                    grabbed = 1;
                    SDL_SetWindowRelativeMouseMode(window, true);
                } else if (e.button.button == SDL_BUTTON_LEFT || e.button.button == SDL_BUTTON_RIGHT) {
                    mouse_button(e.button.button == SDL_BUTTON_RIGHT,
                                 e.type == SDL_EVENT_MOUSE_BUTTON_DOWN);
                }
                break;
            }
        }
        if (!headless && now - drawn > 14000000) {
            drawn = now;
            video_render(frame);
            SDL_UpdateTexture(texture, NULL, frame, 320 * 4);
            SDL_RenderClear(renderer);
            SDL_RenderTexture(renderer, texture, NULL, NULL);
            SDL_RenderPresent(renderer);
        }
        if (stop && now - start > strtod(stop, NULL) * 1e9)
            running = 0;
        SDL_DelayNS(500000);
    }
    if (shot)
        video_write_ppm(shot);
    fflush(NULL);
    _exit(0);                                /* the game's thread is still running */
}
