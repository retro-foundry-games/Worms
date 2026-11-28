#ifndef CD_H
#define CD_H
#include <stdint.h>

/* The CD-ROM drive: MSCDEX behind INT 2Fh, and the audio tracks. */
void cd_open(const char *sheet);        /* the cue sheet beside the disc image */
/* DPMI 0300h with INT 2Fh: `st` is the real-mode call structure. 1 if served. */
int  cd_int2f(void *st);
/* `frames` stereo frames at 44100 Hz of whatever the drive is playing, or
 * silence. From the audio thread. */
void cd_pull(int16_t *out, int frames);
void cd_report(void);
#endif
