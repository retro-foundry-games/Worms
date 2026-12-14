/* SPDX-License-Identifier: GPL-2.0-or-later */
#ifndef SDL_PORT_H
#define SDL_PORT_H

#include <stdint.h>
#include <stdio.h>

/* The host's own, past the wrappers that give the game DOS paths. */
FILE *__real_fopen(const char *path, const char *mode);

/* Where the two objects of WRMS.EXE sit: LE base plus 0x100000. */
#define CODE_BASE 0x110000u
#define CODE_END  0x153907u
#define DATA_BASE 0x160000u
#define DATA_END  0x381200u
#define VGA_BASE  0xa0000u
#define VGA_SIZE  0x10000u
#define LOAD_DELTA 0x100000u

/* A function of the original and the one built here: data that holds the
   first is given the second. */
struct port_func { uint32_t original; void (*built)(void); };
extern const struct port_func port_funcs[];
extern const int port_func_count;

void le_load(const char *path);

/* dos.c */
extern const char *port_game_dir;
const char *port_path(const char *dos, char *out, unsigned size);

/* video.c */
void video_out(int port, int value);
int video_in(int port);
void video_bios_mode(int mode);
void video_render(uint32_t *out);             /* 320 by 200, ARGB */
int video_write_ppm(const char *path);

/* input.c */
void irq_lock(void);
void irq_unlock(void);
void irq_set_vector(int vector, void (*handler)(void));
void (*irq_vector(int vector))(void);
void irq_timer_divisor_write(int value);
void irq_timer_run(uint64_t elapsed_ns);
void irq_key(int scancode, int extended, int down);
int irq_key_read(void);
void mouse_motion(float dx, float dy);
void mouse_button(int button, int down);
void mouse_place(int x, int y);
void mouse_service(uint16_t *ax, uint16_t *bx, uint16_t *cx, uint16_t *dx);

/* input.c: keys for a program with no keyboard handler, and for the films */
int input_kbhit(void);
int input_getch(void);
void input_skip_clear(void);
int input_skip_pressed(void);

/* video.c */
void video_film_begin(void);
void video_film_end(void);

void film_play(const char *path);
void net_pump(void);

#endif
