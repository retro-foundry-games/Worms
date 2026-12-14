/* SPDX-License-Identifier: GPL-2.0-or-later */
/* DOS, its interrupts, the ports and the C runtime's names, as the units call
 * them. */
#include <ctype.h>
#include <dirent.h>
#include <fnmatch.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

#include <conio.h>
#include <dos.h>

#include "port.h"

const char *port_game_dir = "game";

/* A DOS path on the host: C: is the game's directory, D: its cd directory,
 * names match in any case. */
const char *port_path(const char *dos, char *out, unsigned size)
{
    unsigned n;

    if (dos[0] && dos[1] == ':') {
        n = snprintf(out, size, "%s%s", port_game_dir, toupper((unsigned char)dos[0]) == 'D' ? "/cd" : "");
        dos += 2;
    } else {
        n = snprintf(out, size, "%s", port_game_dir);
    }
    while (*dos && n + 2 < size) {
        char part[256];
        unsigned len = 0;

        while (*dos == '\\' || *dos == '/')
            dos++;
        while (*dos && *dos != '\\' && *dos != '/' && len + 1 < sizeof part)
            part[len++] = *dos++;
        part[len] = 0;
        if (!len)
            break;
        DIR *dir = opendir(out);
        if (dir) {
            struct dirent *e;
            while ((e = readdir(dir)))
                if (!strcasecmp(e->d_name, part)) {
                    snprintf(part, sizeof part, "%s", e->d_name);
                    break;
                }
            closedir(dir);
        }
        n += snprintf(out + n, size - n, "/%s", part);
    }
    return out;
}

/* The game writes into its directory; with WORMS_READONLY what it writes is
 * thrown away. */
FILE *__real_fopen(const char *path, const char *mode);
char *__real_getenv(const char *name);
FILE *__wrap_fopen(const char *path, const char *mode)
{
    char host[1024];

    if (!path)                              /* no net configuration file named */
        return NULL;
    if (strpbrk(mode, "wa+") && __real_getenv("WORMS_READONLY"))
        return tmpfile();
    return __real_fopen(port_path(path, host, sizeof host), mode);
}

/* The environment WORMS.BAT set up, and the game's own NETINFO: the host's,
 * with a serial port added when WORMS_SERIAL names the other end. */
char *__wrap_getenv(const char *name)
{
    static char cd[] = "D:", config[] = "C:\\WORMS.CFG", netinfo[512];

    if (!strcmp(name, "WORMSCD"))
        return cd;
    if (!strcmp(name, "WORMSCFG"))
        return config;
    if (!strcmp(name, "NETINFO")) {
        const char *given = __real_getenv("NETINFO");
        int serial = __real_getenv("WORMS_SERIAL") != NULL && !(given && strstr(given, "-M_"));

        if (!given && !serial)
            return NULL;
        snprintf(netinfo, sizeof netinfo, "%s%s", given ? given : "",
                 serial ? " -M_P3F8 -M_I4" : "");
        return netinfo;
    }
    return NULL;
}

char *strupr(char *s)
{
    for (char *p = s; *p; p++)
        *p = toupper((unsigned char)*p);
    return s;
}

/* _dos_findfirst: the matches of the last pattern. */
static DIR *find_dir;
static char find_pattern[64], find_in[1024];

unsigned _dos_findnext(struct find_t *found)
{
    struct dirent *e;

    while (find_dir && (e = readdir(find_dir))) {
        char path[1400];
        struct stat st;

        if (strlen(e->d_name) >= sizeof found->name
            || fnmatch(find_pattern, e->d_name, FNM_CASEFOLD))
            continue;
        snprintf(path, sizeof path, "%s/%s", find_in, e->d_name);
        if (stat(path, &st) || !S_ISREG(st.st_mode))
            continue;
        strcpy(found->name, e->d_name);
        strupr(found->name);
        found->size = st.st_size;
        return 0;
    }
    return 1;
}

unsigned _dos_findfirst(const char *path, unsigned attributes, struct find_t *found)
{
    const char *slash = strrchr(path, '\\');
    char directory[512];

    (void)attributes;
    snprintf(directory, sizeof directory, "%.*s", slash ? (int)(slash - path) : 0, path);
    snprintf(find_pattern, sizeof find_pattern, "%s", slash ? slash + 1 : path);
    port_path(directory, find_in, sizeof find_in);
    if (find_dir)
        closedir(find_dir);
    find_dir = opendir(find_in);
    return _dos_findnext(found);
}

unsigned _dos_findclose(struct find_t *found)
{
    (void)found;
    if (find_dir)
        closedir(find_dir);
    find_dir = NULL;
    return 0;
}

void _dos_gettime(struct dostime_t *out)
{
    struct timespec t;
    struct tm tm;

    clock_gettime(CLOCK_REALTIME, &t);
    localtime_r(&t.tv_sec, &tm);
    out->hour = tm.tm_hour;
    out->minute = tm.tm_min;
    out->second = tm.tm_sec;
    out->hsecond = t.tv_nsec / 10000000;
}

/* Interrupts. */
void (*_dos_getvect(unsigned vector))(void) { return irq_vector(vector); }
void _dos_setvect(unsigned vector, void (*handler)(void)) { irq_set_vector(vector, handler); }
void _chain_intr(void (*handler)(void)) { (void)handler; }      /* the BIOS's: nothing */

/* A section with interrupts off holds the lock the handlers run under. */
static __thread int interrupts_off;

void _disable(void)
{
    if (!interrupts_off) {
        irq_lock();
        interrupts_off = 1;
    }
}

void _enable(void)
{
    if (interrupts_off) {
        interrupts_off = 0;
        irq_unlock();
    }
}

static __thread int saved_flags[16], saved_depth;

void asm_pushf_cli(void)
{
    saved_flags[saved_depth++ & 15] = interrupts_off;
    _disable();
}

void asm_popf(void)
{
    if (saved_depth && !saved_flags[--saved_depth & 15])
        _enable();
}

int int386(int vector, union REGS *in, union REGS *out)
{
    union REGS r = *in;

    r.x.cflag = 0;
    switch (vector) {
    case 0x10:
        if (r.h.ah == 0)
            video_bios_mode(r.h.al);
        break;
    case 0x33:
        mouse_service(&r.w.ax, &r.w.bx, &r.w.cx, &r.w.dx);
        break;
    case 0x31:                              /* DPMI: locking succeeds, no DOS memory */
        if (r.w.ax != 0x600)
            r.x.cflag = 1;
        break;
    default:
        r.x.cflag = 1;
        break;
    }
    *out = r;
    return out->x.eax;
}

int int386x(int vector, union REGS *in, union REGS *out, struct SREGS *sregs)
{
    (void)sregs;
    return int386(vector, in, out);
}

void segread(struct SREGS *sregs) { memset(sregs, 0, sizeof *sregs); }
void intr(int vector, union REGPACK *regs) { (void)vector; regs->x.flags |= 1; }

/* Ports. */
int inp(int port)
{
    if (port == 0x60)
        return irq_key_read();
    return video_in(port);
}

int outp(int port, int value)
{
    if (port == 0x40)
        irq_timer_divisor_write(value);
    else
        video_out(port, value);
    return value;
}

unsigned int inpw(int port) { return inp(port) | inp(port + 1) << 8; }

unsigned int outpw(int port, unsigned int value)
{
    outp(port, value & 0xff);
    outp(port + 1, value >> 8);
    return value;
}

int kbhit(void) { return input_kbhit(); }
int getch(void) { return input_getch(); }

void delay(unsigned int milliseconds) { usleep(milliseconds * 1000); }

/* The one program the game starts is the disc's film player, the film last. */
int spawnlp(int mode, const char *path, const char *arg0, ...)
{
    const char *last = arg0, *next;
    va_list ap;

    (void)mode;
    (void)path;
    va_start(ap, arg0);
    while ((next = va_arg(ap, const char *)))
        last = next;
    va_end(ap);
    film_play(last);
    return 0;
}

/* The game leaves from its own thread while the window's is still running: no
 * exit handlers. */
__attribute__((noreturn)) void __wrap_exit(int status)
{
    fflush(NULL);
    _exit(status);
}

/* The names the units give the runtime's routines. */
void rt_exit(int status) { exit(status); }
char *rt_getenv(const char *name) { return __wrap_getenv(name); }
int rt_strcmp(const char *a, const char *b) { return strcmp(a, b); }
void rt_harderr(int (*handler)(unsigned)) { (void)handler; }

int rt_time(int *timer)
{
    int now = time(NULL);

    if (timer)
        *timer = now;
    return now;
}

int rt_printf(const char *format, ...)
{
    va_list ap;

    va_start(ap, format);
    int n = vprintf(format, ap);
    va_end(ap);
    return n;
}

int rt_sprintf(char *out, const char *format, ...)
{
    va_list ap;

    va_start(ap, format);
    int n = vsprintf(out, format, ap);
    va_end(ap);
    return n;
}

#undef stricmp
int stricmp(const char *a, const char *b) { return strcasecmp(a, b); }
