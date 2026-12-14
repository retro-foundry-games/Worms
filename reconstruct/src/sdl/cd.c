/* SPDX-License-Identifier: GPL-2.0-or-later */
/* In place of ../cd_audio.cpp: the disc's audio tracks are the files the
 * game's cue sheet, WORMS.DAT, names. */
#include <stdio.h>
#include <string.h>

#include <SDL3/SDL.h>
#include <vorbis/vorbisfile.h>

#include "port.h"

static OggVorbis_File file;
static int open_track, paused, volume = 255;
static SDL_AudioStream *stream;

static int track_file(int track, char *path, unsigned size)
{
    char cue[1024], line[256], name[128] = "";
    FILE *f = __real_fopen(port_path("C:\\WORMS.DAT", cue, sizeof cue), "r");
    int number, found = 0;

    while (f && !found && fgets(line, sizeof line, f)) {
        if (sscanf(line, " FILE \"%127[^\"]\"", name) == 1)
            continue;
        if (sscanf(line, " TRACK %d AUDIO", &number) == 1 && number == track
            && strstr(line, "AUDIO")) {
            char dos[160];
            snprintf(dos, sizeof dos, "C:\\%s", name);
            port_path(dos, path, size);
            found = 1;
        }
    }
    if (f)
        fclose(f);
    return found;
}

static void feed(void *unused, SDL_AudioStream *out, int wanted, int total)
{
    char buffer[4096];
    int section;

    (void)unused;
    (void)total;
    while (wanted > 0 && open_track && !paused) {
        long got = ov_read(&file, buffer, sizeof buffer, 0, 2, 1, &section);
        if (got <= 0)
            break;                          /* a track plays once */
        SDL_PutAudioStreamData(out, buffer, got);
        wanted -= got;
    }
}

static void lock(void) { if (stream) SDL_LockAudioStream(stream); }
static void unlock(void) { if (stream) SDL_UnlockAudioStream(stream); }

void cd_stop(void)
{
    lock();
    if (open_track)
        ov_clear(&file);
    open_track = paused = 0;
    if (stream)
        SDL_ClearAudioStream(stream);
    unlock();
}

int cd_init(void) { return 1; }

int cd_play_track(int track)
{
    char path[1024];

    cd_stop();
    if (!track_file(track, path, sizeof path))
        return 0;
    FILE *f = __real_fopen(path, "rb");
    if (!f)
        return 0;
    if (ov_open(f, &file, NULL, 0)) {
        fclose(f);
        return 0;
    }
    const vorbis_info *info = ov_info(&file, -1);
    const SDL_AudioSpec spec = { SDL_AUDIO_S16LE, info->channels, info->rate };
    if (!stream && SDL_WasInit(SDL_INIT_AUDIO)) {
        stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, feed, NULL);
        if (stream)
            SDL_ResumeAudioStreamDevice(stream);
    }
    lock();
    if (stream) {
        SDL_SetAudioStreamFormat(stream, &spec, NULL);
        SDL_SetAudioStreamGain(stream, volume / 255.0f);
    }
    open_track = 1;
    unlock();
    return 1;
}

void cd_pause(void) { lock(); paused = 1; unlock(); }
void cd_resume(void) { lock(); paused = 0; unlock(); }

void cd_set_volume(int level)
{
    volume = level < 0 ? 0 : level > 255 ? 255 : level;
    if (stream)
        SDL_SetAudioStreamGain(stream, volume / 255.0f);
}

int cd_get_volume(void) { return volume; }
