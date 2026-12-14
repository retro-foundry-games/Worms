/* SPDX-License-Identifier: GPL-2.0-or-later */
/* In place of ../sound.c: its eight voices, mixed by SDL from the same sample
 * banks. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <SDL3/SDL.h>

#include "../worms.h"
#include "port.h"

#define BANK_SIZE 0xc0000
#define RATE 48000
#define VOICES 8

extern char snd_custom_dir[], snd_sfx_suffix[];

static struct voice {
    const int8_t *at, *end;
    uint32_t fraction, rate;                /* fraction: of a sample, 16 bits */
    int volume, pan;
} voices[VOICES];
static uint8_t *banks[4];
static SDL_AudioStream *stream;

static void mix(void *unused, SDL_AudioStream *out, int wanted, int total)
{
    int16_t buffer[512 * 2];

    (void)unused;
    (void)total;
    while (wanted > 0) {
        int frames = wanted / 4 < 512 ? (wanted + 3) / 4 : 512;
        int32_t sum[512 * 2] = { 0 };

        for (int v = 0; v < VOICES; v++) {
            struct voice *s = &voices[v];
            int left = (s->volume * s->pan) >> 8, right = s->volume - left;
            uint32_t step = ((uint64_t)s->rate << 16) / RATE;

            for (int i = 0; s->at && i < frames; i++) {
                sum[2 * i] += *s->at * left / 2;
                sum[2 * i + 1] += *s->at * right / 2;
                s->fraction += step;
                s->at += s->fraction >> 16;
                s->fraction &= 0xffff;
                if (s->at >= s->end)
                    s->at = NULL;
            }
        }
        for (int i = 0; i < frames * 2; i++)
            buffer[i] = sum[i] > 32767 ? 32767 : sum[i] < -32768 ? -32768 : sum[i];
        SDL_PutAudioStreamData(out, buffer, frames * 4);
        wanted -= frames * 4;
    }
}

static void lock(void) { if (stream) SDL_LockAudioStream(stream); }
static void unlock(void) { if (stream) SDL_UnlockAudioStream(stream); }

static void silence(void)
{
    lock();
    memset(voices, 0, sizeof voices);
    for (int v = 0; v < VOICES; v++)
        voices[v].pan = 0x7f;
    unlock();
}

void snd_bank_load_team(int slot, const char *name)
{
    char path[0x80], word[9];
    int n;

    input_tick_save();
    for (n = 0; n < 8 && name[n] != ' ' && name[n]; n++)
        word[n] = name[n];
    word[n] = 0;
    sprintf(path, snd_custom_dir);
    strcat(path, word);
    strcat(path, snd_sfx_suffix);
    silence();
    file_load(path, banks[slot]);
    input_tick_restore();
}

int snd_init(int rate)
{
    (void)rate;                             /* the card's output rate */
    if (!stream) {
        const SDL_AudioSpec spec = { SDL_AUDIO_S16, 2, RATE };

        if (SDL_WasInit(SDL_INIT_AUDIO))
            stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, mix, NULL);
        if (stream)
            SDL_ResumeAudioStreamDevice(stream);
    }
    if (!snd_banks_loaded)
        snd_play_rate = 0x3c00;
    silence();
    if (!snd_banks_loaded) {
        for (int i = 0; i < 4; i++) {
            banks[i] = calloc(1, BANK_SIZE);
            if (!banks[i])
                exit(1);
            snd_banks[i] = (sfxbank_t *)banks[i];
        }
        for (int i = 0; i < 4; i++)
            snd_bank_load_team(i, saved_settings.team_flags[i].name);
        snd_banks_loaded = 1;
    }
    snd_card_present = 1;
    return 1;
}

void snd_shutdown(void) { silence(); }
void snd_set_output_rate(int rate) { (void)rate; }

static int clamp255(int v) { return v < 0 ? 0 : v > 255 ? 255 : v; }

/* As ../sound.c: a pan below 0 keeps the voice's. */
void snd_play(int sound, int pan, int volume, int worm)
{
    if (menu_overlay_open && sound != 0x3d && sound != 0x1a)
        return;
    if (demo_running || !snd_banks_loaded)
        return;
    snd_next_voice = (snd_next_voice + 1) & (VOICES - 1);
    const sfxbank_t *bank = snd_banks[(worm / 4) & 3];
    int32_t start = bank->start[sound & 255], end = bank->end[sound & 255];
    if (start < 0 || end > BANK_SIZE - (int)sizeof(sfxbank_t) || start >= end)
        return;
    volume = volume * saved_settings.effects_volume / 10;

    lock();
    struct voice *v = &voices[snd_next_voice];
    v->at = (const int8_t *)(bank + 1) + start;
    v->end = (const int8_t *)(bank + 1) + end;
    v->fraction = 0;
    v->rate = snd_play_rate;
    if (pan >= 0)
        v->pan = clamp255(pan);
    if (volume >= 0)
        v->volume = clamp255(volume);
    unlock();
}

/* The sounds of each side's team, again where the team has changed. */
void snd_reload_team_banks(void)
{
    input_tick_save();
    for (int side = 0; side < menu_teams_chosen; side++) {
        int team = match_side_teams[side];
        int32_t hash = 0;

        for (int i = 0; i < 8 && saved_settings.team_flags[team].name[i] != ' '
                        && saved_settings.team_flags[team].name[i]; i++)
            hash = (hash ^ saved_settings.team_flags[team].name[i]) * 2;
        if (hash != snd_bank_hashes[side]) {
            snd_bank_hashes[side] = hash;
            snd_bank_load_team(side, saved_settings.team_flags[team].name);
        }
    }
    input_tick_restore();
}
