/* SPDX-License-Identifier: GPL-2.0-or-later */
/* In place of cd_audio.cpp. Not ported yet: there is no music. */

static int volume = 255;

int cd_init(void) { return 1; }
int cd_play_track(int track) { (void)track; return 0; }
void cd_pause(void) { }
void cd_resume(void) { }
void cd_stop(void) { }
void cd_set_volume(int level) { volume = level; }
int cd_get_volume(void) { return volume; }
