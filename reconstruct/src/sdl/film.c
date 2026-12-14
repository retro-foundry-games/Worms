/* SPDX-License-Identifier: GPL-2.0-or-later */
/* In place of the disc's PLAY.EXE: the films, decoded by FFmpeg. A key or a
 * mouse button ends one. */
#include <stdio.h>

#include "port.h"

#ifndef HAVE_FFMPEG

void film_play(const char *path)
{
    fprintf(stderr, "%s: built without FFmpeg, not played\n", path);
}

#else

#include <string.h>

#include <SDL3/SDL.h>
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>

static AVCodecContext *decoder(AVFormatContext *in, int index)
{
    const AVCodecParameters *par = in->streams[index]->codecpar;
    const AVCodec *codec = avcodec_find_decoder(par->codec_id);
    AVCodecContext *context = codec ? avcodec_alloc_context3(codec) : NULL;

    if (!context || avcodec_parameters_to_context(context, par) < 0
        || avcodec_open2(context, codec, NULL) < 0) {
        avcodec_free_context(&context);
        return NULL;
    }
    return context;
}

/* A picture of at most 320 by 200, pal8, in the middle of the screen. */
static void show(const AVFrame *frame)
{
    uint8_t *screen = (uint8_t *)(uintptr_t)VGA_BASE;
    int width = frame->width < 320 ? frame->width : 320;
    int height = frame->height < 200 ? frame->height : 200;
    int top = (200 - height) / 2, left = (320 - width) / 2;
    uint32_t palette[256];

    memcpy(palette, frame->data[1], sizeof palette);
    video_out(0x3c8, 0);
    for (int i = 0; i < 256; i++) {
        video_out(0x3c9, (palette[i] >> 18) & 0x3f);
        video_out(0x3c9, (palette[i] >> 10) & 0x3f);
        video_out(0x3c9, (palette[i] >> 2) & 0x3f);
    }
    for (int y = 0; y < height; y++)
        memcpy(screen + (top + y) * 320 + left, frame->data[0] + y * frame->linesize[0], width);
}

void film_play(const char *path)
{
    AVFormatContext *in = NULL;
    char host[1024];

    if (avformat_open_input(&in, port_path(path, host, sizeof host), NULL, NULL) < 0) {
        fprintf(stderr, "%s: cannot open\n", host);
        return;
    }
    avformat_find_stream_info(in, NULL);
    int video = av_find_best_stream(in, AVMEDIA_TYPE_VIDEO, -1, -1, NULL, 0);
    int audio = av_find_best_stream(in, AVMEDIA_TYPE_AUDIO, -1, -1, NULL, 0);
    AVCodecContext *pictures = video >= 0 ? decoder(in, video) : NULL;
    AVCodecContext *sound = audio >= 0 ? decoder(in, audio) : NULL;
    AVPacket *packet = av_packet_alloc();
    AVFrame *frame = av_frame_alloc();
    SDL_AudioStream *stream = NULL;

    if (sound && sound->sample_fmt == AV_SAMPLE_FMT_U8 && SDL_WasInit(SDL_INIT_AUDIO)) {
        const SDL_AudioSpec spec = { SDL_AUDIO_U8, sound->ch_layout.nb_channels, sound->sample_rate };
        stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, NULL, NULL);
        if (stream)
            SDL_ResumeAudioStreamDevice(stream);
    }
    video_film_begin();
    input_skip_clear();
    uint64_t start = SDL_GetTicksNS();
    while (pictures && !input_skip_pressed() && av_read_frame(in, packet) >= 0) {
        if (packet->stream_index == audio && sound && stream) {
            if (avcodec_send_packet(sound, packet) >= 0)
                while (avcodec_receive_frame(sound, frame) >= 0)
                    SDL_PutAudioStreamData(stream, frame->data[0],
                                           frame->nb_samples * sound->ch_layout.nb_channels);
        } else if (packet->stream_index == video && avcodec_send_packet(pictures, packet) >= 0) {
            while (avcodec_receive_frame(pictures, frame) >= 0) {
                double seconds = frame->pts * av_q2d(in->streams[video]->time_base);
                uint64_t due = start + (uint64_t)(seconds > 0 ? seconds * 1e9 : 0);
                uint64_t now = SDL_GetTicksNS();
                if (due > now)
                    SDL_DelayNS(due - now);
                if (frame->format == AV_PIX_FMT_PAL8)
                    show(frame);
            }
        }
        av_packet_unref(packet);
    }
    video_film_end();
    SDL_DestroyAudioStream(stream);
    av_frame_free(&frame);
    av_packet_free(&packet);
    avcodec_free_context(&pictures);
    avcodec_free_context(&sound);
    avformat_close_input(&in);
}

#endif
