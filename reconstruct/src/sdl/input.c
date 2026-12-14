/* SPDX-License-Identifier: GPL-2.0-or-later */
/* What the interrupt controller, the timer, the keyboard and the mouse driver
 * were. The game's handlers run on the host's main thread; a section the game
 * runs with interrupts off holds the same lock. */
#include <pthread.h>

#include "port.h"

static pthread_mutex_t irq_mutex = PTHREAD_RECURSIVE_MUTEX_INITIALIZER_NP;
static void (*vectors[256])(void);

void irq_lock(void) { pthread_mutex_lock(&irq_mutex); }
void irq_unlock(void) { pthread_mutex_unlock(&irq_mutex); }
void irq_set_vector(int vector, void (*handler)(void)) { vectors[vector & 255] = handler; }
void (*irq_vector(int vector))(void) { return vectors[vector & 255]; }

/* The timer: 1193182 Hz over the divisor, 0 for 65536. */
static uint32_t divisor = 65536;
static int divisor_byte, divisor_low;
static uint64_t timer_ns;

void irq_timer_divisor_write(int value)
{
    if (!divisor_byte) {
        divisor_low = value & 0xff;
    } else {
        divisor = divisor_low | (value & 0xff) << 8;
        if (!divisor)
            divisor = 65536;
    }
    divisor_byte ^= 1;
}

void irq_timer_run(uint64_t elapsed_ns)
{
    uint64_t period = (uint64_t)divisor * 1000000000u / 1193182u;
    timer_ns += elapsed_ns;
    if (timer_ns > 250000000u)
        timer_ns = 250000000u;
    for (; timer_ns >= period; timer_ns -= period) {
        irq_lock();
        if (vectors[8])
            vectors[8]();
        irq_unlock();
    }
}

/* The keyboard: one byte per interrupt, set 1 scan codes. */
static int key_byte;

int irq_key_read(void) { return key_byte; }

/* Keys pressed while no handler takes them, and presses that end a film. */
static int typed, presses, seen;

int input_kbhit(void) { return __atomic_load_n(&typed, __ATOMIC_SEQ_CST) > 0; }

int input_getch(void)
{
    if (!input_kbhit())
        return 0;
    __atomic_sub_fetch(&typed, 1, __ATOMIC_SEQ_CST);
    return ' ';
}

void input_skip_clear(void) { seen = __atomic_load_n(&presses, __ATOMIC_SEQ_CST); }
int input_skip_pressed(void) { return __atomic_load_n(&presses, __ATOMIC_SEQ_CST) != seen; }

static void key_send(int byte)
{
    irq_lock();
    key_byte = byte;
    if (vectors[9])
        vectors[9]();
    irq_unlock();
}

void irq_key(int scancode, int extended, int down)
{
    if (down) {
        __atomic_add_fetch(&presses, 1, __ATOMIC_SEQ_CST);
        if (!vectors[9])
            __atomic_add_fetch(&typed, 1, __ATOMIC_SEQ_CST);
    }
    if (extended)
        key_send(0xe0);
    key_send(down ? scancode : scancode | 0x80);
}

/* The mouse driver (INT 33h). */
static int mouse_x, mouse_y, mouse_buttons;
static int min_x, max_x = 639, min_y, max_y = 199;
static float rest_x, rest_y;

static int clamp(int v, int low, int high) { return v < low ? low : v > high ? high : v; }

void mouse_motion(float dx, float dy)
{
    irq_lock();
    rest_x += dx;
    rest_y += dy;
    mouse_x = clamp(mouse_x + (int)rest_x, min_x, max_x);
    mouse_y = clamp(mouse_y + (int)rest_y, min_y, max_y);
    rest_x -= (int)rest_x;
    rest_y -= (int)rest_y;
    irq_unlock();
}

void mouse_button(int button, int down)
{
    irq_lock();
    if (down) {
        mouse_buttons |= 1 << button;
        __atomic_add_fetch(&presses, 1, __ATOMIC_SEQ_CST);
    } else
        mouse_buttons &= ~(1 << button);
    irq_unlock();
}

void mouse_place(int x, int y)
{
    irq_lock();
    mouse_x = clamp(x, min_x, max_x);
    mouse_y = clamp(y, min_y, max_y);
    irq_unlock();
}

void mouse_service(uint16_t *ax, uint16_t *bx, uint16_t *cx, uint16_t *dx)
{
    irq_lock();
    switch (*ax) {
    case 0:                                 /* reset: present */
        *ax = 0xffff;
        *bx = 2;
        break;
    case 3:
        *bx = mouse_buttons;
        *cx = mouse_x;
        *dx = mouse_y;
        break;
    case 4:
        mouse_x = clamp((int16_t)*cx, min_x, max_x);
        mouse_y = clamp((int16_t)*dx, min_y, max_y);
        break;
    case 7:
        min_x = *cx;
        max_x = *dx;
        mouse_x = clamp(mouse_x, min_x, max_x);
        break;
    case 8:
        min_y = *cx;
        max_y = *dx;
        mouse_y = clamp(mouse_y, min_y, max_y);
        break;
    }
    irq_unlock();
}
