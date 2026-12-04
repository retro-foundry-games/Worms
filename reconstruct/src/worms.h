/* WRMS.EXE (Worms, Team17, 1995): the types and globals the units share. */
#ifndef WORMS_H
#define WORMS_H

#include <stddef.h>
#include <stdint.h>

/* Watcom 10.0a rejects a negative array size (E1020). */
#define STATIC_ASSERT(name, cond) typedef char assert_##name[(cond) ? 1 : -1]

/* Evidence for every layout: docs/structures.md. A field's width is that of
   the instructions that access it; int32_t signedness is the default unless
   a comment says otherwise. A field nothing addresses directly is still
   declared, to keep the offsets. */

#pragma pack(1)

/* 28 bytes; 10 at 0x33706a. Count: the loop at 0x130992 ends at 0x118. */
typedef struct {
    int32_t x;
    int32_t y;
    int32_t speed_x;
    int32_t speed_y;
    int32_t weapon;
    int32_t fuse;
    int32_t spin;
} bomblet_t;
STATIC_ASSERT(bomblet_t_size, sizeof(bomblet_t) == 0x1c);

/* 40 bytes; 24 at 0x337182. Count: the loops at 0x13091b (end 0x3c0) and 0x130484. */
typedef struct {
    int32_t x;
    int32_t y;
    int32_t old_x;
    int32_t old_y;
    int32_t speed_x;
    int32_t speed_y;
    int32_t spin;
    int32_t trigger_mode;
    int32_t fuse;
    int32_t view_follow_ticks;
} mine_t;
STATIC_ASSERT(mine_t_size, sizeof(mine_t) == 0x28);

/* 172 bytes; 16 at 0x337542. Count: 0x12ca67. 4 teams of 4. The names are
   inferred; x and y are in 1/512 pixel. */
typedef struct {
    int32_t anim_frame;
    int32_t animation;
    int32_t aim_animation;
    int32_t unused_0c;
    int32_t speed_x;
    int32_t speed_y;
    int32_t x;
    int32_t y;
    int32_t draw_x;
    int32_t draw_y;
    int32_t walk_step;
    int32_t ground_slope;
    int32_t facing;
    int32_t last_facing;
    int32_t thrown;
    int32_t jump_phase;
    int32_t jump_launched;
    int32_t bounce_roll;
    int32_t weapon;
    int32_t saved_panel_entry;
    int32_t walking;
    int32_t name_length;
    int32_t energy_digits;
    int32_t damage_digits;
    int32_t label_hidden;
    int32_t energy;
    int32_t pending_damage;
    int32_t damage_display;
    int32_t weapon_damage;
    int32_t last_attacker;
    int32_t refresh_ticks;
    int32_t surrendered;
    int32_t saved_aim;
    int32_t moved_this_turn;
    int32_t saved_fuse;
    int32_t saved_bounce;
    int32_t alt_weapon_5;
    int32_t alt_weapon_3;
    int32_t alt_weapon_9;
    int32_t picture_dx;
    int32_t picture_dy;
    uint8_t *picture;                   /* set to 0x201db0 by 0x113635 */
    uint8_t *picture_right;
} worm_t;
STATIC_ASSERT(worm_t_size, sizeof(worm_t) == 0xac);

/* 12 bytes; 4 at 0x338002. Count: 0x110456. */
typedef struct {
    int32_t strong_shell;
    int32_t strong_bomblets;
    int32_t strong_walker;
} team_powerups_t;
STATIC_ASSERT(team_powerups_t_size, sizeof(team_powerups_t) == 0x0c);

/* 36 bytes; 9 at 0x338032 and 2 at 0x338176 (only the first is seen in use).
 * The counts are inferred from where the next array starts. */
typedef struct {
    int32_t x;
    int32_t y;
    int32_t old_x;
    int32_t old_y;
    int32_t speed_x;
    int32_t speed_y;
    uint8_t *picture;
    int32_t kind_or_fuse;               /* shots: kind; timed_shots: fuse */
    int32_t life_or_kind;               /* shots: life; timed_shots: weapon */
} projectile_t;
STATIC_ASSERT(projectile_t_size, sizeof(projectile_t) == 0x24);

/* 36 bytes; 5 at 0x3381be, which 0x12f422, 0x131c49, 0x131f32 and 0x113985's
 * clearing index from 0x3381be: what is dropped for the worms to collect
 * (crates, inferred from 0x131c49's message). */
typedef struct {
    int32_t x;                          /* in 1/512 pixel; 0: not in use */
    int32_t y;
    int32_t speed_x;                    /* added to x each tick */
    int32_t speed_y;                    /* added to y each tick */
    int32_t settle_count;
    int32_t content;                    /* 0 to 23: its place in the tables of
                                           what it holds */
    int32_t under_offset;               /* where in landscape_pixels the picture under
                                           it was saved from; 0: not drawn there */
    int32_t drop_delay;
    int32_t parachute_ticks;
} crate_t;
STATIC_ASSERT(crate_t_size, sizeof(crate_t) == 0x24);

/* 32 bytes; 32 at 0x3383d2. Count: the searches at 0x130eeb and 0x130f56. */
typedef struct {
    int32_t x;
    int32_t y;
    int32_t old_x;
    int32_t old_y;
    int32_t speed_x;
    int32_t speed_y;
    int32_t picture_offset;
    int32_t is_flag;
} remains_t;
STATIC_ASSERT(remains_t_size, sizeof(remains_t) == 0x20);

/* 44 bytes; 1 at 0x3387d2. Indexed by 0x2c; one element fits before 0x3387fe. */
typedef struct {
    int32_t x;
    int32_t y;
    int32_t speed_x;
    int32_t speed_y;
    int32_t direction;
    int32_t jump_ticks;
    int32_t old_x;
    int32_t old_y;
    int32_t fuse;
    int32_t frame;
    uint8_t *picture;
} walker_t;
STATIC_ASSERT(walker_t_size, sizeof(walker_t) == 0x2c);

/* 24 bytes; 8 at 0x3387fe. Count: the search at 0x12b358. */
typedef struct {
    int32_t x;
    int32_t y;
    int32_t age;
    int32_t radius;
    int32_t damage;
    int32_t centre_drop;
} blast_t;
STATIC_ASSERT(blast_t_size, sizeof(blast_t) == 0x18);

/* The game state: 0x1b4e bytes that 0x11041d and 0x110437 copy whole.
   The comment on a member is its address in the live copy. */
typedef struct {
    bomblet_t bomblets[10];             /* 0x33706a */
    mine_t mines[24];                   /* 0x337182 */
    worm_t worms[16];                   /* 0x337542 */
    team_powerups_t team_bonuses[4];    /* 0x338002 */
    projectile_t shots[9];              /* 0x338032 */
    projectile_t timed_shots[2];        /* 0x338176 */
    crate_t crates[5];                  /* 0x3381be */
    int32_t stock[4 * 22];               /* 0x338272: [team * 22 + weapon], meaning inferred */
    remains_t death_debris[32];         /* 0x3383d2 */
    walker_t walkers[1];                /* 0x3387d2 */
    blast_t blasts[8];                  /* 0x3387fe */
    uint8_t gap_1854[4];                /* 0x3388be */
    int32_t zoom_change;                /* 0x3388c2 */
    int32_t wind_change_pending;        /* 0x3388c6 */
    int32_t worm_in_blast;              /* 0x3388ca */
    uint16_t cell_mask;                 /* 0x3388ce: mask for the cell map; unsigned: every load zero-extends */
    int32_t random_state;               /* 0x3388d0 */
    int32_t random_addend;              /* 0x3388d4 */
    int32_t unused_186e;                /* 0x3388d8 */
    int32_t turn_ticks_left;            /* 0x3388dc */
    int32_t current_worm;               /* 0x3388e0: worm index, inferred */
    int32_t current_team;               /* 0x3388e4 */
    int32_t arrow_wait;                 /* 0x3388e8 */
    int32_t arrow_speed_y;              /* 0x3388ec */
    int32_t arrow_y;                    /* 0x3388f0 */
    int32_t shot_power;                 /* 0x3388f4 */
    int32_t aim_dx;                     /* 0x3388f8 */
    int32_t aim_dy;                     /* 0x3388fc */
    int32_t aim_angle;                  /* 0x338900 */
    int32_t fuse_ticks;                 /* 0x338904 */
    int32_t idle_ticks;                 /* 0x338908 */
    int32_t typing_code;                /* 0x33890c */
    int32_t code_cursor;                /* 0x338910 */
    int32_t wind;                       /* 0x338914 */
    int32_t wind_shown;                 /* 0x338918 */
    int32_t wind_bar_start;             /* 0x33891c */
    int32_t power_shown;                /* 0x338920 */
    int32_t power_bar_start;            /* 0x338924 */
    int32_t found_worm;                 /* 0x338928 */
    int32_t acted_this_tick;            /* 0x33892c */
    int32_t power_drawn;                /* 0x338930 */
    int32_t wind_drawn;                 /* 0x338934 */
    int32_t turn_actions_left;          /* 0x338938 */
    int32_t turn_ticks;                 /* 0x33893c */
    int32_t round_running;              /* 0x338940 */
    int32_t dig_ticks;                  /* 0x338944 */
    int32_t choosing_point;             /* 0x338948 */
    int32_t pointer_qx;                 /* 0x33894c */
    int32_t pointer_qy;                 /* 0x338950 */
    int32_t impact_x;                   /* 0x338954 */
    int32_t impact_y;                   /* 0x338958 */
    int32_t impact_frame;               /* 0x33895c */
    uint8_t *impact_picture;            /* 0x338960: a picture */
    int32_t kamikaze_flying;            /* 0x338964 */
    int32_t dig_step_x;                 /* 0x338968 */
    int32_t dig_step_y;                 /* 0x33896c */
    int32_t aim_step_wait;              /* 0x338970 */
    int32_t slope_frame_offset;         /* 0x338974 */
    int32_t kamikaze_state;             /* 0x338978 */
    int32_t kamikaze_ticks;             /* 0x33897c */
    int32_t death_wait;                 /* 0x338980 */
    int32_t teleport_out_ticks;         /* 0x338984 */
    int32_t teleport_in_ticks;          /* 0x338988 */
    int32_t airstrike_wait;             /* 0x33898c */
    int32_t burst_ticks;                /* 0x338990 */
    int32_t homing_target_x;            /* 0x338994 */
    int32_t homing_target_y;            /* 0x338998 */
    int32_t homing_target_set;          /* 0x33899c */
    int32_t line_length;                /* 0x3389a0 */
    int32_t rope_state;                 /* 0x3389a4 */
    int32_t bungee_state;               /* 0x3389a8 */
    int32_t bungee_length;              /* 0x3389ac */
    int32_t homing_unread_1946;         /* 0x3389b0 */
    int32_t homing_ticks;               /* 0x3389b4 */
    int32_t homing_unread_194e;         /* 0x3389b8 */
    int32_t gravity;                    /* 0x3389bc */
    int32_t ground_friction;            /* 0x3389c0 */
    int32_t wind_max;                   /* 0x3389c4 */
    int32_t burst_hit_x;                /* 0x3389c8 */
    int32_t burst_hit_y;                /* 0x3389cc */
    int32_t shake_size;                 /* 0x3389d0 */
    int32_t shake_dy;                   /* 0x3389d4 */
    int32_t shake_dx;                   /* 0x3389d8 */
    int32_t shake_phase;                /* 0x3389dc */
    int32_t girder_shape;               /* 0x3389e0 */
    int32_t placing_girder;             /* 0x3389e4 */
    int32_t stock_index;                /* 0x3389e8 */
    char *weapon_line;                  /* 0x3389ec: text of the chosen weapon, inferred */
    int32_t drop_turns;                 /* 0x3389f0 */
    int32_t pan_phase;                  /* 0x3389f4 */
    int32_t pan_zooming;                /* 0x3389f8 */
    int32_t teleport_pointer;           /* 0x3389fc */
    int32_t mine_pushed;                /* 0x338a00 */
    int32_t bounce;                     /* 0x338a04 */
    int32_t turn_clock_stopped;         /* 0x338a08 */
    int32_t line_x;                     /* 0x338a0c */
    int32_t line_y;                     /* 0x338a10 */
    int32_t line_end_x;                 /* 0x338a14 */
    int32_t line_end_y;                 /* 0x338a18 */
    int32_t line_anchor_x;              /* 0x338a1c */
    int32_t line_anchor_y;              /* 0x338a20 */
    int32_t line_prev_x;                /* 0x338a24 */
    int32_t line_prev_y;                /* 0x338a28 */
    int32_t line_step_x;                /* 0x338a2c */
    int32_t line_step_y;                /* 0x338a30 */
    int32_t current_worm_blasted;       /* 0x338a34 */
    int32_t reset_weapon;               /* 0x338a38 */
    int32_t fire_punch_rising;          /* 0x338a3c */
    int32_t airstrike_started;          /* 0x338a40 */
    int32_t one_shot_used;              /* 0x338a44 */
    int32_t fire_punch_used;            /* 0x338a48 */
    int32_t team_last_worm[4];          /* 0x338a4c */
    int32_t fall_check_worm;            /* 0x338a5c */
    int32_t walk_step_wait;             /* 0x338a60 */
    int32_t sight_hidden;               /* 0x338a64 */
    int32_t jump_stall_ticks;           /* 0x338a68 */
    int32_t fire_key_held;              /* 0x338a6c */
    int32_t fkey_pressed;               /* 0x338a70 */
    int32_t fkey_prev;                  /* 0x338a74 */
    int32_t fkey_last;                  /* 0x338a78 */
    int32_t squash_dx;                  /* 0x338a7c */
    int32_t squash_dy;                  /* 0x338a80 */
    int32_t squash_ticks;               /* 0x338a84 */
    int32_t worm_killed;                /* 0x338a88 */
    int32_t dying_worm;                 /* 0x338a8c */
    int32_t fkey_toggle_f1;             /* 0x338a90 */
    int32_t fkey_toggle_f2;             /* 0x338a94 */
    int32_t fkey_toggle_f3;             /* 0x338a98 */
    int32_t fkey_toggle_f4;             /* 0x338a9c */
    int32_t fkey_toggle_f5;             /* 0x338aa0 */
    int32_t fkey_toggle_f6;             /* 0x338aa4 */
    int32_t fkey_toggle_f7;             /* 0x338aa8 */
    int32_t fkey_toggle_f8;             /* 0x338aac */
    int32_t fkey_toggle_f9;             /* 0x338ab0 */
    int32_t fkey_toggle_f10;            /* 0x338ab4 */
    int32_t fkey_toggle_f11;            /* 0x338ab8 */
    int32_t fkey_toggle_spare1;         /* 0x338abc */
    int32_t fkey_toggle_spare2;         /* 0x338ac0 */
    int32_t unused_1a5a;                /* 0x338ac4 */
    int32_t unused_1a5e;                /* 0x338ac8 */
    int32_t farewell_ticks;             /* 0x338acc */
    int32_t dig_stop_requested;         /* 0x338ad0 */
    int32_t released_from_line;         /* 0x338ad4 */
    int32_t turn_ended;                 /* 0x338ad8 */
    int32_t punch_piece_phase;          /* 0x338adc */
    int32_t drill_piece_phase;          /* 0x338ae0 */
    int32_t blink_phase;                /* 0x338ae4 */
    int32_t time_out_handled;           /* 0x338ae8 */
    int32_t self_move_weapon_used;      /* 0x338aec */
    int32_t end_turn_choice;            /* 0x338af0 */
    int32_t changing_worm;              /* 0x338af4 */
    int32_t unlock_wait;                /* 0x338af8 */
    int32_t mine_drop_ticks;            /* 0x338afc */
    int32_t shotgun_shots;              /* 0x338b00 */
    int32_t shotgun_paid;               /* 0x338b04 */
    int32_t weapon_locked;              /* 0x338b08 */
    int32_t long_shot_hit;              /* 0x338b0c */
    int32_t long_shot_wait;             /* 0x338b10 */
    int32_t full_damage_hit;            /* 0x338b14 */
    int32_t first_worm_out;             /* 0x338b18 */
    int32_t hurt_self;                  /* 0x338b1c */
    int32_t hurt_own_team;              /* 0x338b20 */
    int32_t nearby_cry_ticks;           /* 0x338b24 */
    int32_t first_blood;                /* 0x338b28 */
    int32_t worm_left_landscape;        /* 0x338b2c */
    int32_t hurt_enemy;                 /* 0x338b30 */
    int32_t near_miss_own;              /* 0x338b34 */
    int32_t near_miss_other;            /* 0x338b38 */
    int32_t revenge_hit;                /* 0x338b3c */
    int32_t same_victim_again;          /* 0x338b40 */
    int32_t last_victim;                /* 0x338b44 */
    int32_t teams_left;                 /* 0x338b48 */
    uint8_t gap_1ae2[12];               /* 0x338b4c */
    int32_t unused_1aee;                /* 0x338b58 */
    int32_t team_out_announced[4];      /* 0x338b5c */
    int32_t walker_turn_wait;           /* 0x338b6c */
    int32_t walker_jump_sound_wait;     /* 0x338b70 */
    int32_t walker_hold_frame;          /* 0x338b74 */
    int32_t damage_dealt;               /* 0x338b78 */
    int32_t settle_ticks;               /* 0x338b7c */
    int32_t controls_locked;            /* 0x338b80 */
    uint32_t tick_count;                /* 0x338b84: unsigned: compared with jbe/ja */
    int32_t zoom;                       /* 0x338b88 */
    int32_t view_x;                     /* 0x338b8c */
    int32_t view_y;                     /* 0x338b90 */
    int32_t view_target_qx;             /* 0x338b94 */
    int32_t view_target_qy;             /* 0x338b98 */
    int32_t view_qx;                    /* 0x338b9c */
    int32_t view_qy;                    /* 0x338ba0 */
    int32_t view_follow_mode;           /* 0x338ba4 */
    int32_t fall_damage_done;           /* 0x338ba8 */
    int32_t turns_played;               /* 0x338bac */
    int32_t retreat_ticks;              /* 0x338bb0 */
    int32_t acted_this_turn;            /* 0x338bb4 */
} state_t;

STATIC_ASSERT(state_0000, offsetof(state_t, bomblets) == 0x0000);
STATIC_ASSERT(state_0118, offsetof(state_t, mines) == 0x0118);
STATIC_ASSERT(state_04d8, offsetof(state_t, worms) == 0x04d8);
STATIC_ASSERT(state_0f98, offsetof(state_t, team_bonuses) == 0x0f98);
STATIC_ASSERT(state_0fc8, offsetof(state_t, shots) == 0x0fc8);
STATIC_ASSERT(state_110c, offsetof(state_t, timed_shots) == 0x110c);
STATIC_ASSERT(state_1154, offsetof(state_t, crates) == 0x1154);
STATIC_ASSERT(state_1208, offsetof(state_t, stock) == 0x1208);
STATIC_ASSERT(state_1368, offsetof(state_t, death_debris) == 0x1368);
STATIC_ASSERT(state_1768, offsetof(state_t, walkers) == 0x1768);
STATIC_ASSERT(state_1794, offsetof(state_t, blasts) == 0x1794);
STATIC_ASSERT(state_1864, offsetof(state_t, cell_mask) == 0x1864);
STATIC_ASSERT(state_1866, offsetof(state_t, random_state) == 0x1866);
STATIC_ASSERT(state_1876, offsetof(state_t, current_worm) == 0x1876);
STATIC_ASSERT(state_19e2, offsetof(state_t, team_last_worm) == 0x19e2);
STATIC_ASSERT(state_1af2, offsetof(state_t, team_out_announced) == 0x1af2);
STATIC_ASSERT(state_1b1a, offsetof(state_t, tick_count) == 0x1b1a);
STATIC_ASSERT(state_1b4a, offsetof(state_t, acted_this_turn) == 0x1b4a);
STATIC_ASSERT(state_size, sizeof(state_t) == 0x1b4e);

/* 18 bytes; 1024 at 0x1d0f50 (0x11041d clears them): particles. 0x12e692 and
 * 0x13020c take them in eight sets of 128, one for each of weapon_particle_sets. */
typedef struct {
    int32_t x, y;                       /* in 1/512 pixel; 0 as x: not in use */
    int32_t speed_x, speed_y;
    uint8_t colour;
    uint8_t age;                        /* inferred: 0x12fa63 drops one above 5 */
} particle_t;
STATIC_ASSERT(particle_t_size, sizeof(particle_t) == 0x12);

/* 24 bytes; 128 at 0x35a9b0, which 0x12f6c3 takes in eight sets of 16: the
 * pieces thrown out where a shot hits (use inferred). */
typedef struct {
    int32_t x, y;                       /* in 1/512 pixel; 0 as x: not in use */
    int32_t speed_x, speed_y;
    int32_t age;                        /* inferred: 0x12f760 ends one at 128 */
    int32_t serial;                     /* weapon_flame_serial when it was made */
} debris_t;
STATIC_ASSERT(debris_t_size, sizeof(debris_t) == 0x18);

#pragma pack()
/* The live game state, and the copy kept for the replay (use inferred). */
/* 0x33551c */
extern state_t game_replay_start;
/* 0x33706a */
extern state_t game;

/* One per team; the meaning is inferred. */
typedef struct {
    int32_t bar_shown;
    int32_t bar_total;
    int32_t rounds_won;
} team_tally_t;
STATIC_ASSERT(team_tally_t_size, sizeof(team_tally_t) == 0x0c);

/* Globals more than one unit uses. */

/* 0x16dcc3 */
extern int32_t menu_overlay_open;
/* 0x16dccb */
extern int32_t match_preview_ticks;
/* 0x16dcef: one per team, inferred */
extern int32_t match_team_energies[4];
/* 0x16dcff */
extern team_tally_t match_team_tallies[4];
/* 0x16df3a: the 16 worm names, 16 bytes each, indexed flat (0x1119dd holds a
   name's offset apart from the array). */
extern uint8_t worm_names[16 * 16];
/* 0x17278c */
extern int32_t demo_running;
/* 0x175390 */
extern uint8_t panel_energy_bars[];
/* 0x23f1b0 */
extern uint8_t panel_bar_sheet[];
/* 0x25b2f0: 200 lines of 320 pixels, which 0x11017c clears whole. */
extern uint8_t gfx_screen_buffer[64000];
/* 0x2ac1f0 */
extern uint8_t gfx_team_fonts[];
/* 0x3354d0 */
extern int32_t landscape_theme;
/* 0x335510 */
extern int32_t gfx_planar_mode;

/* 0x1642f9, 0x164322, 0x16434b: three lines of 41 characters, the prompt for a
 * landscape's code, the line showing the code of one generated and a third;
 * the code is at column 26 of each. */
extern char landscape_code_prompt_line[41], landscape_code_shown_line[41], landscape_code_saved_line[41];
/* 0x164374: weapon text lines */
extern char panel_weapon_lines[25][41];
/* 0x16dcd3 */
extern int32_t match_team_count;
/* 0x16f37c */
extern int32_t view_bars_last_tick;
/* 0x16f3a4 */
extern int32_t landscape_failed;
/* 0x3354e4 */
extern int32_t msg_state;
/* 0x3354fc */
extern int32_t msg_time_left;
/* 0x33550c */
extern int32_t msg_scroll;

/* 0x16dd2f */
extern int32_t landscape_seed;
/* 0x16dd37 */
extern int32_t landscape_code_666_flag;
/* 0x16f390 */
extern int32_t game_paused;
/* 0x16f3a8 */
extern int32_t landscape_forced_theme;
/* 0x1719cc */
#define opt_music_volume (saved_settings.music_volume)
/* 0x201db0: 320-wide graphics */
extern uint8_t gfx_sprite_sheet[784][320];
/* 0x26edf0: the same with every 16 pixels mirrored. */
extern uint8_t gfx_sprite_sheet_mirrored[784][320];

/* 0x16dd73 */
extern int32_t game_cheat_on;
/* 0x16dd33 */
extern int32_t landscape_regen_pending;
/* 0x16dd3f */
extern int32_t menu_pointer_frozen;
/* 0x16dd6b */
extern int32_t landscape_generating;
/* 0x16dd4b */
extern int32_t panel_y;
/* 0x16dda7 */
extern int32_t msg_weapon_line_wait;
/* 0x17206b */
extern int32_t match_round_time_left;
/* 0x3354bc */
extern char landscape_last_code[];
/* 0x3354dc */
extern int32_t input_mouse_right;

/* An entry of the weapon panel, two pages of 12 at 0x16f3b4. The names are
   inferred. */
typedef struct {
    char *text;
    void (*select)(void);
    int32_t icon;          /* offset of its picture, none if negative */
    int32_t no_hover_select;
    int32_t weapon;        /* -1 if it is not a weapon */
} panel_entry_t;
STATIC_ASSERT(panel_entry_t_size, sizeof(panel_entry_t) == 0x14);
/* 0x16f3b4 */
extern panel_entry_t panel_entries[];

/* 0x16dcdb */
extern int32_t view_demo_sign_hidden;
/* 0x16dd43: the weapon panel is open, inferred */
extern int32_t panel_open;
/* 0x16dd47: the panel's slide speed, inferred */
extern int32_t panel_slide_speed;
/* 0x16dd4f */
extern int32_t panel_page;
/* 0x16dd63 */
extern int32_t panel_chosen_column;
/* 0x1719dc: 0x1103a0 plays no film while this is 0. The first of the three
 * switches of 0x122a31; the others are gfx_planar_mode and opt_zoom_between_turns. */
#define opt_full_motion_video (saved_settings.full_motion_video)
/* 0x16f6fc */
extern int32_t challenge_mode;
/* 0x3354b8 */
extern int32_t panel_open_wait;
/* 0x3354d8 */
extern int32_t view_sprite_count;
/* 0x3354e0 */
extern int32_t input_mouse_left;

/* 0x16dd57: the panel pointer, in quarter pixels, inferred */
extern int32_t panel_pointer_qx;
/* 0x16dd5b */
extern int32_t panel_pointer_qy;
/* 0x16dd67 */
extern int32_t panel_visible;
/* 0x16ddaf */
extern int32_t screen_loading_shown;
/* 0x2430b0 */
extern uint8_t panel_power_bar_picture[];
/* 0x3350b0 */
extern uint8_t pal_base[];
/* 0x3354f0 */
extern int32_t input_mouse_y;
/* 0x3354f4 */
extern int32_t input_mouse_x;
/* 0x335504 */
extern int32_t input_mouse_prev_x;
/* 0x335508 */
extern int32_t input_mouse_prev_y;
/* 0x335514 */
extern int32_t gfx_page_offset;

/* 0x1c5150: the message strip, 40 lines of 320 pixels filled whole. A message
 * is drawn into its second half, from line 20, and shown from two lines for
 * every 512 of msg_scroll on. */
extern uint8_t msg_strip[12800];
/* 0x1c8350: each worm's name and energy, drawn three worms to every 12 lines
 * of 320 pixels. */
extern uint8_t view_worm_labels[];

/* 0x16dcb3 */
extern int32_t view_top_bar_slide;
/* 0x16dcbb */
extern int32_t match_round_setup_pending;
/* 0x16dcbf */
extern int32_t gfx_video_mode_set;
/* 0x16f628: the CD's path from the environment */
extern char *cd_path;
/* 0x1719c0 */
#define opt_turn_seconds (saved_settings.turn_seconds)
/* 0x1727f8 */
extern int32_t net_game;
/* 0x1727fc: set when NETINFO has a serial port's setting (0x13df69). */
extern int32_t net_serial;

/* 0x122f40: whether the file can be opened for reading. */
int file_exists(const char *name);

/* 0x16f698, 0x16f69c: added to the row of the layer behind the landscape and
   of the one behind that (use of the layers inferred). */
extern int32_t view_back_row, view_far_row;
/* 0x243fb0: the water's frames (view.c). */
extern uint8_t view_water_frames[];
/* 0x2addb0: the landscape, 960 wide. */
extern uint8_t landscape_pixels[];
/* 0x30c8b0, 0x320cb0: the two layers behind it, 324 wide. */
extern uint8_t landscape_near_layer[], landscape_far_layer[];

/* 0x16f6c8: what 0x12acc2 is to do, inferred */
extern int32_t replay_state;

/* 0x16419e, 0x1641c7: messages */
extern char msg_ex_worm[], msg_team_no_more[];
/* 0x16f6b4, 0x16f6b8 */
extern int32_t match_end_sound_wait, match_decided;
/* 0x172250 */
extern int32_t view_hold_ticks;

/* 0x16dcc7, 0x16dcdf, 0x16dd6f */
extern int32_t game_action_replay_on, panel_hover_refresh_ticks, landscape_undo_on;
/* 0x16f6b0-0x16f6cc */
extern int32_t match_last_team, replay_worms_out, replay_recorded, replay_worms_out_goal, ai_owns_turn;
/* 0x171b68, 0x171b6c, 0x171b70 */
#define opt_teleport_delay (saved_settings.teleport_delay)
#define opt_airstrike_delay (saved_settings.airstrike_delay)
#define opt_homing_delay (saved_settings.homing_delay)
/* 0x171b7c, 0x171b80, 0x171b8c: more of the second page of the options. */
#define opt_worm_select (saved_settings.worm_select)
#define opt_worm_retreat (saved_settings.worm_retreat)
#define opt_fall_damage (saved_settings.fall_damage)
/* 0x335518 */
extern int32_t cd_track_ticks_left;

/* 0x196350: the cell map, one cell to 2x2 pixels of the landscape. */
extern uint16_t landscape_cells[][480];

/* 0x16f6d0 */
extern int32_t worm_fired;

/* Functions more than one unit uses. */

/* 0x110456 */
void weapon_clear_strong_bonuses(void);
/* 0x111245 */
void gfx_draw_small_glyph(int c, uint8_t *dst, const uint8_t *font);
/* 0x11162c */
void view_draw_team_names(int y);
/* 0x112282 */
void match_total_team_energy(void);
/* 0x1123b8 */
void view_update_energy_bars(uint8_t *dst, int pitch);
/* 0x1126f3 */
void view_slide_energy_strip(void);
/* 0x112857 */
void view_draw_bottom_panel(void);
/* 0x112904 */
void view_reset_power_wind_bars(void);
/* 0x1129b6: it reads no argument, but 0x122bda and 0x122fd2 pass gfx_planar_mode,
 * so it has no prototype here. */
void gfx_present_buffer_set_mode();
/* 0x112a53 */
void panel_write_weapon_stock(char *text, int weapon);
/* 0x116a7f */
void gfx_set_bios_mode(int mode);
/* 0x118117 */
void gfx_blit_masked_clipped(const uint8_t *src, uint8_t *dst, int x, int y, int width,
                int height, int src_pitch, int dst_pitch);
/* 0x11a21b */
void weapon_line_write_stock(char *text);
/* 0x13d102 */
void input_tick_save(void);
/* 0x13d13e */
void input_tick_restore(void);
/* 0x111915 */
void msg_render_line(const char *text, uint8_t *dst);
/* 0x11147f */
void worm_draw_name_labels(void);
/* 0x11158f */
void view_render_team_names(void);
/* 0x111c5c */
void msg_tick(void);
/* 0x11267e */
void gfx_mirror_sprite_sheet(void);
/* 0x112e3c */
void match_setup_round(int seed);
/* 0x113137 */
void landscape_make_random_code(void);
/* 0x11319f */
void landscape_blank_shown_code(void);
/* 0x1131b2 */
void landscape_find_custom_picture(char *name);
/* 0x1169c7 */
void input_mouse_init(void);
/* 0x11870d */
void turn_reset_state(void);
/* 0x128021 */
int random_range(int low, int high);
/* 0x110010 */
void cd_fade_volume(int from, int to);
/* 0x110fe9 */
void worm_arrow_reset(void);
/* 0x113f98 */
void landscape_try_codes(void);
/* 0x128055 */
int rng_hash_code(const char *text);
/* 0x147572 */
void gfx_blit_sprite(const uint8_t *src, uint8_t *dst, int width, int height);
/* 0x110096 */
void cd_change_track(int track, int level);
/* 0x1110f9 */
void worm_arrow_draw(void);
/* 0x1124be */
void turn_change_wind(void);
/* 0x114737 */
void panel_toggle(void);
/* 0x114847 */
void panel_take_entry(void);
/* 0x114ae1 */
void panel_slide(void);
/* 0x114c65 */
void panel_track_pointer(void);
/* 0x114f76 */
void view_draw_round_wins(int y);
/* 0x11115c */
void view_draw_panel_tab(void);
/* 0x11118a */
void view_draw_turn_timer(void);
/* 0x111dc5 */
void view_draw_power_bar(const uint8_t *src, uint8_t *dst);
/* 0x111fc8 */
void view_draw_energy_bars(void);
/* 0x1125a1 */
void view_draw_wind_bar(const uint8_t *src, uint8_t *dst);
/* 0x113c99 */
void view_draw_pause_sign(void);
/* 0x113f55 */
void view_draw_replay_sign(void);
/* 0x114a32 */
void panel_draw_icons(void);
/* 0x114c24 */
void panel_draw_pointer(void);
/* 0x1150fc */
void view_draw_status_label(void);
/* 0x1151c1 */
void view_draw_blink_sign_32x8(void);
/* 0x11524c */
void view_draw_objects(void);
/* 0x1152d1 */
void view_draw_frame(void);
/* 0x11666b */
int file_load(const char *name, void *dst);
/* 0x120718 */
void pal_fade_wait(int arg);
/* 0x110477 */
void game_init_state(void);
/* 0x112d10 */
void cd_check_disc(void);
/* 0x113216 */
void landscape_code_key(void);
/* 0x113934 */
void match_clear_round(void);
/* 0x11103b */
void worm_arrow_bounce(void);
/* 0x113b27 */
void view_step_power_wind_shown(void);
/* 0x113b8e */
void view_zoom_tick(void);
/* 0x113daa */
void game_pause_tick(void);
/* 0x1140ee: the argument, landscape_seed at both calls, is not read */
void match_intermission_tick(int seed);
/* 0x11561e */
void input_move_pointer(void);
/* 0x1152a7 */
void game_tick_view_and_panel(void);
/* 0x1155ee */
void game_reset_tick_count(void);
/* 0x1157b1 */
void view_follow_moving(void);
/* 0x117a77 */
void view_draw_sprite(const uint8_t *src, uint8_t *dst, int x, int y, int width,
                int height);
/* 0x117cb7 */
void view_clamp_position(void);
/* 0x117de8 */
void view_draw(void);
/* 0x117e20 */
void view_follow_target(void);
/* 0x117f9d */
void view_shake_step(void);
/* 0x118053 */
void gfx_copy_screen(const uint8_t *src, uint8_t *dst);
/* 0x118076 */
void view_queue_sprite(void *sprite, int x, int y, int width, int height);
/* 0x1180c2 */
void view_draw_queued(void);
/* 0x11825b */
void turn_clear_event_flags(void);
/* 0x1182c7 */
void worm_default_facing(void);
/* 0x1182e5 */
void turn_replay_end_record(void);
/* 0x118323 */
void turn_replay_start_record(void);
/* 0x118357 */
int snd_pan_for_worm(int worm);
/* 0x112a5e */
void panel_init_weapon_lines(void);
/* 0x114817 */
void panel_hide_now(void);
/* 0x1183b9 */
int snd_pan_at_x(int x);
/* 0x118413 */
void match_announce_teams_out(void);
/* 0x11849f */
void worm_take_out(int worm);
/* 0x11862a */
void view_aim_at_current_worm(void);
/* 0x118897 */
int match_team_alive(int team);
/* 0x1188e8 */
void match_count_teams_left(void);
/* 0x118975 */
void match_end_round_if_won(void);
/* 0x118a3e */
int turn_next_worm(void);
/* 0x118ac6 */
void turn_advance_worm(void);
/* 0x16f6a0: one per team. */
extern int32_t match_team_loss_flags[4];
/* 0x111989: queues a message; it does not read its second argument, for which
 * 0x11a30c passes the second half of msg_strip. */
void msg_enqueue(char *text, uint8_t *unused, int n, int time);
/* 0x11a30c: calls 0x111989 with these unless demo_running is set */
void msg_queue(char *text, int n, int time);
/* 0x129dd7 */
void replay_reset_state(void);
/* 0x13b472: plays a sound */
void snd_play(int sound, int pan, int volume, int worm);
/* 0x1144c0 */
void panel_set_entry5_variant(void);
/* 0x11451c */
void panel_set_entry3_variant(void);
/* 0x114578 */
void panel_set_entry9_variant(void);
/* 0x118b57 */
void weapon_refresh_timed_lines(void);
/* 0x118bed */
void turn_switch_worm(void);
/* 0x118e53 */
void turn_start_next(void);
/* 0x119182 */
void turn_tick(void);
/* 0x11941c */
void turn_tick_countdowns(void);
/* 0x119612 */
void view_aim_at_current_worm_free(void);
/* 0x119661 */
void weapon_take_from_stock(void);
/* 0x11969a */
void turn_skip_or_surrender(void);
/* 0x1197ab */
void weapon_use_up(void);
/* 0x1197ed */
int rope_launch_blocked(void);
/* 0x11994a */
void weapon_fire(void);
/* 0x11a326 */
void msg_show(const char *text);
/* 0x11a349 */
void msg_show_long(char *text);
/* 0x11a38d */
void weapon_set_fuse(int fuse, char *line, int column);
/* 0x11a3d5 */
void weapon_set_bounce(int bounce, char *line, char *at);
/* 0x110065 */
void cd_restart_track(void);
/* 0x1103a0 */
void cd_play_next_film(void);
/* 0x116086 */
void input_mouse_drop_motion(void);
/* 0x11628d */
void input_install_timer(void);
/* 0x11630c */
void input_remove_timer(void);
/* 0x11632f */
void input_flush_keys(void);
/* 0x11634e */
uint8_t input_get_key(void);
/* 0x116485 */
void input_install_keyboard(void);
/* 0x1164ee */
void input_remove_keyboard(void);
/* 0x11655b */
int file_length(const char *name);
/* 0x116590 */
int file_can_open(const char *name);
/* 0x116820 */
void input_mouse_require(void);
/* 0x11686a */
void input_mouse_poll(void);
/* 0x11690c */
void gfx_wait_vretrace(void);
/* 0x11691b */
void gfx_set_mode_x(void);
/* 0x1169a1 */
void gfx_flip_page(void);
/* 0x116cd4 */
void file_list_matching(const char *pattern);
/* 0x11fc4a */
void worm_deal_damage(void);
/* 0x14a2e3 */
int rt_printf(const char *fmt, ...);
/* 0x14a306 */
void rt_exit(int status);

/* Declarations more than one translation unit uses. */
/* 0x16414c: "TIME'S UP!" */
extern char msg_times_up[];
/* 0x164175 */
extern char msg_get_em[];
/* 0x16f692 */
extern int32_t file_list_count;
/* 0x171cdc */
extern int32_t pal_fade_colours;
/* 0x3354e8 */
extern int32_t input_mouse_left_prev;
/* 0x335500 */
extern int32_t input_mouse_right_prev;
/* 0x342bd8: the keys by scan code. */
extern uint8_t input_keys[256];
/* 0x342cd8: the keys held, by scan code; the keyboard interrupt 0x116420
   writes them. */
extern volatile uint8_t input_keys_held[256];
/* 0x342dd8: the landscape pictures' names, without their extensions. */
extern char landscape_names[256][8];
/* 0x3435e4: the tick counter the timer interrupt advances. */
extern volatile int32_t input_timer_ticks;

/* Functions of worm.c and later units. */

/* 0x11aa26 */
void weapon_keys(void);
/* 0x11b1ae */
void worm_jump_launch(int worm);
/* 0x11b566 */
void worm_walk_step(int worm, int direction);
/* 0x11b6b2 */
void weapon_aim_keys(void);
/* 0x11b8a1 */
void weapon_dig_stop(void);
/* 0x11bafe */
void weapon_teleport_tick(void);
/* 0x11bd19 */
void weapon_airstrike_tick(void);
/* 0x11be4d */
void weapon_homing_take_target(void);
/* 0x11beed */
void worm_cycle_labels(void);
/* 0x12a374: asks the cell map and the landscape about a worm at (x, y) in
 * pixels, inferred. */
int worm_pixel_solid_for(int worm, int x, int y);

/* 0x11c78b */
int worm_thrown_hits_worm(int worm);
/* 0x11c928 */
void worm_end_jump(int worm);
/* 0x11c95e */
void worm_land_fire_punch(int worm);
/* 0x11c982 */
void worm_stop_thrown(int worm);
/* 0x11c9b8 */
void worm_land_jump_hard(int worm);
/* 0x11ca06 */
void worm_land_thrown_hard(int worm);

/* 0x16ddb3: not aligned. */
extern int32_t landscape_slippery;

/* 0x11da8d: puts the current weapon's aiming animation in aim_animation, by the
 * aim, inferred. */
int worm_aim_animation(int worm);
/* 0x11dbf1 */
void weapon_kamikaze_picture(int n, int dx, int dy);
/* 0x11dddb */
void weapon_animation_action(int n);
/* 0x11e41c */
void weapon_drill_carve(int worm);
/* 0x11e490 */
void weapon_drill_tick(int worm, int n);
/* 0x11e6d6 */
void weapon_fire_punch_carve(int worm);
/* 0x11f494 */
void worm_add_damage(int worm, int damage);
/* 0x12ba66 */
void weapon_fire_timed(int weapon);
/* 0x12d136 */
void weapon_fire_shot(int arg);
/* 0x12d870: whether some worm is in a box, inferred; it leaves which in
 * found_worm. */
int weapon_box_hits_other_worm(int x, int y, int width, int height);
/* 0x12f526 */
void landscape_cut_shape(const uint8_t *src, uint8_t *dst, int x, int y, int width,
                int height, int src_pitch, int dst_pitch);

/* 0x172208 */
extern int32_t worm_sight_off;

/* 0x172254: with it set, 0x12d987 finds only the current worm. */
extern int32_t crate_pickup_only_current;
/* 0x1d0f50 */
extern particle_t weapon_particles[1024];
/* 0x1fd090: which sets of particles are in use. */
extern int32_t weapon_particle_sets[8];
/* 0x1fd0b0: the four colours each of the 8 sets' particles are given, read
 * at set * 4 + n. */
extern int32_t weapon_particle_colours[8 * 4];

/* The routines of unit_12d870.c; 0x12d870 is above. */
int weapon_box_hits_worm(int x, int y, int width, int height);
int weapon_box_hits_sheep(int x, int y, int width, int height);
void weapon_shot_fall(int n);
int weapon_larger_abs(int a, int b);
void weapon_homing_steer(int n);
void weapon_rope_hit_particles(int x, int y, int direction);
void weapon_shots_tick(void);

/* 0x172224 */
extern int32_t rope_retry_wait;
/* 0x11a93d */
void weapon_choose_ninja_rope(void);
/* 0x12f20d: leaves what it found in mine_pushed. */
void weapon_push_mines(int x, int y, int size);
/* 0x12f32a, 0x12f422: push what is within a square of size pixels. */
void weapon_push_bomblets(int x, int y, int size);
void crate_blast_nearby(int x, int y, int size);
/* 0x12f62b: takes up to four colours for a set from the landscape below
 * (x, y). */
void weapon_particles_pick_colours(int x, int y, int set, int height);
/* 0x12f6c3, 0x12f760, 0x12f8e5: make a set's pieces, move the 16 from first
 * on and draw all of them. */
void weapon_debris_start(int x, int y, int set, int count);
int weapon_debris_tick(int first);
void weapon_debris_draw(void);
/* 0x131b10 */
void crate_restore_under(int n);
extern debris_t weapon_debris[128];
/* 0x35b5b0: which of the eight sets of weapon_debris are in use. */
extern int32_t weapon_debris_sets[8];
/* 0x171b88: with it 0, 0x12f6c3, 0x12f760 and 0x12f8e5 do nothing; an option
 * page turns it over. */
#define opt_flamelets (saved_settings.flamelets)
/* 0x17220c */
extern int32_t crate_blast_sound_wait;
/* 0x12f9ca: makes the first count particles of a set at (x, y). */
void weapon_particles_start(int x, int y, int set, int count);
/* 0x12fa63: moves the 128 particles from first on; returns settle_ticks. */
int weapon_particles_tick(int first);
/* 0x12fc28, 0x12fd0c, 0x12fdeb: what the entry n of blasts leaves, by its
 * size. */
void weapon_crater_large(int n);
void weapon_crater_medium(int n);
void weapon_crater_small(int n);
/* 0x12feca: the tick of the blasts and what they throw out. */
void weapon_blasts_tick(void);
/* 0x1303cb: draws the flashes of the entries of blasts. */
void weapon_blasts_draw(void);
/* 0x130479: puts an entry of mines at (x, y), in 1/512 pixel. */
void weapon_mine_place(int x, int y);
/* 0x1304ea, 0x130914: the tick of mines and its drawing. */
void weapon_mines_tick(void);
void weapon_mines_draw(void);
/* 0x130989: the tick of bomblets. */
void weapon_bomblets_tick(void);
/* 0x130da9: draws bomblets. */
void weapon_bomblets_draw(void);
/* 0x130edd: puts the two entries of death_debris that a worm at (x, y) leaves,
 * inferred. */
void worm_death_debris_add(int x, int y, int worm);
/* 0x130fef, 0x131253: the tick of death_debris and its drawing. */
void worm_death_debris_tick(void);
void worm_death_debris_draw(void);
/* 0x13131b: how a picture, width by height from the byte picture of sheet 736
 * on, would lie at (x, y) of the landscape: whether it touches something
 * solid. */
int landscape_piece_overlaps(int width, int height, int picture, int x, int y);
/* 0x13148f: 0x12808b, for a part at (x, y) cut to 960 by 400. */
void landscape_blit_sheet_clipped(const uint8_t *src, int sx, int sy, int width, int height,
                uint8_t *dst, int x, int y);
/* 0x171b84: an option an option page turns over; with it set, 0x13131b
 * counts a place over 200 pixels from the current worm as touching. */
#define opt_girder_restrict (saved_settings.girder_restrict)
/* 0x171b9c: an option, 0 to 4; with it set, 0x1304ea gives what a worm
 * touches a delay. */
#define opt_mine_delay (saved_settings.mine_delay)
/* 0x13009b and 0x13020c: a shot's end; solid is whether the landscape is, at
 * the pixel hit. */
void weapon_shotgun_hit(int x, int y, int speed_x, int speed_y, int solid);
void weapon_bullet_hit(int x, int y, int speed_x, int speed_y, int solid);
/* 0x1327ba */
void rope_attach(void);
/* 0x13956d: while the computer plays at ai_skill 0 and its weapon is 0: once
 * ai_flight_left has run out, gives the pixel (*x, *y) as the one hit, and then
 * returns 1. */
int ai_shot_timer_expired(int *x, int *y, int *hit_x, int *hit_y);

/* 0x172234: long_shot_wait as it was when worm_hurt_most_amount was last raised by a
 * blast. */
extern int32_t worm_hurt_most_wait;
/* 0x132993 and 0x134d25: called when a blast reaches the current worm, with
 * rope_state 2 and bungee_state 2 or more. */
void rope_release(void);
void rope_bungee_release(void);

/* The routines of unit_12e620.c. In a blast, (x, y) is in 1/512 pixel and
 * radius in pixels. */
void weapon_shots_draw(void);
void weapon_particles_draw(void);
void weapon_blast_hurt_worms(int x, int y, int radius, int damage, int lower);
void weapon_hit_hurt_worms(int x, int y, int radius, int damage, int lower);

/* The current worm. */
#define WORM game.worms[game.current_worm]

/* 0x11a431 */
void weapon_choose(int time, int weapon, int stock, char *line);

/* 0x11a51b */
void weapon_choose_bazooka(void);
/* 0x11a9d8 */
void weapon_choose_skip_go(void);

/* 24 bytes: one animation, inferred. frame_step is what a tick adds to a
   worm's anim_frame (in 1/16 frame; its sign is the direction); offset_x and
   offset_y go to the worm's picture_dx and picture_dy. */
typedef struct {
    int32_t first_frame;
    int32_t last_frame;
    int32_t frame_step;
    int32_t offset_x;
    int32_t offset_y;
    int32_t action_frame;
} worm_anim_t;
STATIC_ASSERT(worm_anim_t_size, sizeof(worm_anim_t) == 0x18);
/* 0x16e1dc: indexed by a worm's animation. */
extern worm_anim_t worm_animations[];

/* 0x11d67a */
int worm_animation_end(int worm);
/* 0x12ae82: takes a position in pixels and a speed. */
void view_follow_point(int x, int y, int dx, int dy);
/* 0x12b335 */
void weapon_blast_add(int x, int y, int arg2, int arg3, int arg4);
/* 0x16f6d8: where in the sheets the pictures 0x11dbf1 chose start. */
extern uint8_t *weapon_kamikaze_sheet_pos;
/* 0x16f6dc: the offsets 0x11dbf1 chose with them. */
extern int32_t weapon_kamikaze_draw_dx, weapon_kamikaze_draw_dy, weapon_kamikaze_hit_dx, weapon_kamikaze_hit_dy;

/* 0x12a346: its two pointers are to locals no caller seen reads. */
int worm_ground_step_no_cells(int worm, int x, int y, int *out0, int *out1, int direction);
/* 0x17222c */
extern int32_t worm_hurt_most;
/* 0x172230 */
extern int32_t worm_hurt_most_amount;

/* 0x12a1eb */
void worm_cellmap_update(int worm);
/* 0x11d980 */
int worm_flight_frame(int worm);
/* 0x16f398 */
extern int32_t replay_sign_blink;
/* 0x16f6f0, 0x16f6f4, 0x16f6f8: worms a remark is about, inferred. */
extern int32_t worm_remark_victim, worm_remark_near_miss, worm_remark_last_victim;
/* 0x343658: set by 0x11f8c7. */
extern int32_t turn_others_lost_more;

/* 0x120435 */
void gfx_wait_retrace(void);
/* 0x120453 */
void pal_load_vga(const uint8_t *palette);
/* 0x1204a0 */
void pal_overscan_black(void);
/* 0x1204c9 */
int pal_is_faded_out(void);
/* 0x171cd4 */
extern int32_t pal_fade_level;
/* 0x171ce4 */
extern int32_t pal_fade_out_started;
/* 0x3575bc: 256 palette entries of 4 bytes. */
extern uint8_t pal_shown[0x400];

/* 0x120510 */
void pal_fade_out(void);
/* 0x12056c */
void pal_fade_in(void);
/* 0x120579 */
void pal_fade_to_palette(uint8_t *palette);
/* 0x120593 */
void pal_upload_if_changed(void);
/* 0x1205b1 */
void pal_fade_step(void);
/* 0x171cd0: the palette a fade goes to, 0 for one that scales (0x1205b1). */
extern uint8_t *pal_fade_palette;

/* 0x120718 */
void pal_fade_wait(int target);
/* 0x120842: draws a string in the 10-pixel font into a 320-wide buffer. */
void gfx_draw_text(uint8_t *dst, char *text);
/* 0x12092c */
void screen_draw_text_at(int x, int y, char *text);
/* 0x120969 */
void screen_set_label(int n, int x, int y, char *text);
/* 0x171cd8, 0x171ce0: a fade's target level and the time of its last step. */
extern int32_t pal_fade_goal, pal_fade_last_tick;
/* 0x171d11: which of the font's sheets 0x120842 draws with. */
extern int32_t menu_font_sheet;
/* 0x3354c8 */
extern int32_t menu_pointer_on_label;
/* 0x34a3bc: a 320x168 view that text is drawn into. */
extern uint8_t menu_text_view[];

/* A line of text on the view, where 0x120969 put it. Entry 0 is not used by
 * the routines that go through them. */
typedef struct {
    int32_t x, y, width, height;
    char *text;
} label_t;
typedef char label_size[sizeof(label_t) == 0x14 ? 1 : -1];
/* 0x343cfc */
extern label_t menu_labels[32];
/* 0x3590ac: the last entry of menu_labels in use. */
extern int32_t menu_last_label;

/* 0x1208f1 */
void screen_draw_text_centred(int y, char *text);
/* 0x120a30 */
void screen_add_label_centred(int y, char *text);
/* 0x120aa3 */
void screen_add_label_at(int x, int y, char *text);
/* 0x120b1c */
int screen_label_at_point(int x, int y);
/* 0x120b92 */
void screen_draw_label(int n);
/* 0x120d09 */
void screen_redraw_label(int n);
/* 0x120bd1 */
void screen_erase_label(int n);
/* 0x120c75 */
void screen_label_highlight(int n, int add);
/* 0x120cc6 */
void screen_clear_highlights(void);
/* 0x120d4b */
int menu_enough_teams(void);
/* 0x127cb1: clears the highlights of menu_labels, and copies the 320x168
 * picture at 0x1dcf50 over the view. */
void menu_draw_background(void);
/* 0x171cc4, 0x171cc8: two int32_t that each screen sets as it is drawn. */
extern int32_t menu_pointer_x, menu_pointer_y;
/* 0x171cf0 to 0x171d1d: each screen sets these as it is drawn; 0x171cfc takes
 * the time, game.tick_count. */
extern int32_t menu_slide_rows, menu_slide_pos, menu_screen_shown, menu_screen_opened_tick;
extern int32_t menu_screen;

/* 20 records of 0xaa bytes, one per team of a list (inferred; the screens
 * show the first 16, 0x12334b ranks the worms of all). 0x171d7c's
 * lines take the first 8 bytes. name[0] is the team's, 8 characters; the other
 * four its worms', 16. The four int32_t of each name are cleared with it;
 * named[n] is whether name n is not blank, except that 0x121a9b sets named[0]
 * for the team as a whole. */
#pragma pack(1)
typedef struct {
    char name[5][0x12];
    int32_t kills[5];
    int32_t deaths[5];
    int32_t named[5];
    int32_t matches[5];
} team_t;
#pragma pack()
typedef char team_t_size[sizeof(team_t) == 0xaa ? 1 : -1];
typedef char team_t_named[offsetof(team_t, named) == 0x82 ? 1 : -1];
/* 0x1709e0 */
#define menu_teams (saved_settings.teams)

/* 0x171728 and 0x171778: an int32_t per team of menu_teams each. */
#define menu_team_controls (saved_settings.team_controls)
#define menu_team_energies (saved_settings.team_energies)
/* 0x1719e4: the starting stock of each weapon, which every team's row of
 * game.stock is set up from. */
#define match_weapon_stocks (saved_settings.weapon_stocks)
/* 0x1145d4, 0x1146e1: turn the cheat on and off. */
void match_cheat_on(void);
void match_cheat_off(void);
/* 0x16f700: whether the cheat that 0x1222e1 sets is on. */
extern int32_t menu_cheat_on;
/* 0x171e0a: lines of text of the options' screen (meaning inferred), on a
 * 2-byte boundary. */
extern char *menu_weapon_lines[18];
/* 0x13c425: sets a volume, 0 to 255 (inferred: 0x11041d's units and the
 * audio screen scale opt_music_volume to it). */
void cd_set_volume(int arg);
/* 0x171bac: a switch of the audio screen, inferred. */
#define opt_zoom_between_turns (saved_settings.zoom_between_turns)
/* 0x16f704: a number into the names of landscape_names. */
extern int32_t file_list_pos;
/* 0x121013: writes a number right aligned into `width` characters. */
void menu_format_number(char *dst, int value, int width);
/* Loads the saved settings, if their file is there. Returns 0. */
int file_load_status(void);
/* 0x121c51: right aligns the part before the first space of 8 characters. */
void menu_right_align_name(const char *src, char *dst);
/* 0x171cbc: set when a screen has stepped through the names of landscape_names
 * (meaning inferred). */
extern int32_t menu_sample_set_browsed;
/* 0x171d25: the time of a screen's last repeated press. */
extern int32_t menu_repeat_tick;
/* 0x171a50: a record of 14 bytes per team: the number of its flag, 0 to 7,
 * and 8 characters copied from a name of landscape_names (not terminated). The last
 * 2 bytes are not seen used. It lies in the saved block, 20 records up to
 * 0x171b68. */
#pragma pack(1)
typedef struct {
    int32_t flag;
    char name[8];
    uint8_t pad[2];
} team_flag_voice_t;
#pragma pack()
STATIC_ASSERT(team_flag_voice_t_size, sizeof(team_flag_voice_t) == 14);
STATIC_ASSERT(team_flag_voice_t_name, offsetof(team_flag_voice_t, name) == 4);
#define menu_team_flags (saved_settings.team_flags)
/* 0x172794: per side, a hash of the team name whose sound effects are loaded
 * (0x13b5d4). */
extern int32_t snd_bank_hashes[4];
/* 0x1167a4: writes a file; exits if it cannot be opened. */
int file_save(const char *name, const void *data, int length);
/* A record of the rankings of the challenge mode: a name, of which 8
 * characters are used, a score and the number of a mission from 1, shown as a
 * percentage of 25. The screen shows 10; the 11th takes a new entry before
 * 0x14013c sorts. */
typedef struct {
    char name[16];
    int32_t score;
    int32_t mission;
} challenge_rank_t;
STATIC_ASSERT(challenge_rank_t_size, sizeof(challenge_rank_t) == 0x18);
/* 0x171bb0: the last 11 records of the saved block. */
#define challenge_rankings (saved_settings.rankings)

/* 0x1719d4: a setting of 0 to 10 that 0x13af91 takes as 1000 a step above
 * 5000. */
#define opt_audio_quality (saved_settings.audio_quality)
/* 0x1717c8: counts kept for the teams, which 0x121069 prints and 0x121194
 * sorts by. */
typedef struct {
    int32_t played;
    int32_t won;
    int32_t lost;
    int32_t worms_killed;
    int32_t worms_lost;
    int32_t points;
} team_league_t;
typedef char team_league_t_size[sizeof(team_league_t) == 0x18 ? 1 : -1];
#define menu_league_records (saved_settings.league_records)
/* 0x1709e0: the 0x12d8 bytes that are saved to a file, loaded from one and set
 * to defaults as one block (docs/structures.md). The names of its members as
 * globals are macros for them. */
typedef struct {
    team_t teams[20];
    int32_t team_controls[20];
    int32_t team_energies[20];
    team_league_t league_records[20];
    int32_t friendly;
    int32_t action_replay;
    int32_t random_placing;
    int32_t round_time_shown;
    int32_t rounds_to_win;
    int32_t round_minutes;
    int32_t turn_seconds;
    int32_t team_limit;
    int32_t sudden_death;
    int32_t music_volume;
    int32_t effects_volume;
    int32_t audio_quality;
    uint8_t unknown_ff8[4];
    int32_t full_motion_video;
    int32_t saved_double_buffer;
    int32_t weapon_stocks[21];
    int32_t spare_stock;
    int32_t max_mines;
    int32_t banzai;
    int32_t action_tracking;
    int32_t spare_setting;
    uint8_t unknown_106c[4];
    team_flag_voice_t team_flags[20];
    int32_t teleport_delay;
    int32_t airstrike_delay;
    int32_t homing_delay;
    int32_t crate_drops;
    int32_t wind_strength;
    int32_t worm_select;
    int32_t worm_retreat;
    int32_t girder_restrict;
    int32_t flamelets;
    int32_t fall_damage;
    int32_t stockpiling;
    int32_t booby_traps;
    int32_t dud_mines;
    int32_t mine_delay;
    int32_t same_landscape;
    int32_t level_compat;
    int32_t extra_stock;
    int32_t zoom_between_turns;
    challenge_rank_t rankings[11];
} saved_t;
STATIC_ASSERT(saved_t_whole, sizeof(saved_t) == 0x12d8);
STATIC_ASSERT(saved_t_team_controls, offsetof(saved_t, team_controls) == 0x171728 - 0x1709e0);
STATIC_ASSERT(saved_t_team_energies, offsetof(saved_t, team_energies) == 0x171778 - 0x1709e0);
STATIC_ASSERT(saved_t_league_records, offsetof(saved_t, league_records) == 0x1717c8 - 0x1709e0);
STATIC_ASSERT(saved_t_friendly, offsetof(saved_t, friendly) == 0x1719a8 - 0x1709e0);
STATIC_ASSERT(saved_t_audio_quality, offsetof(saved_t, audio_quality) == 0x1719d4 - 0x1709e0);
STATIC_ASSERT(saved_t_full_motion_video, offsetof(saved_t, full_motion_video) == 0x1719dc - 0x1709e0);
STATIC_ASSERT(saved_t_weapon_stocks, offsetof(saved_t, weapon_stocks) == 0x1719e4 - 0x1709e0);
STATIC_ASSERT(saved_t_spare_stock, offsetof(saved_t, spare_stock) == 0x171a38 - 0x1709e0);
STATIC_ASSERT(saved_t_spare_setting, offsetof(saved_t, spare_setting) == 0x171a48 - 0x1709e0);
STATIC_ASSERT(saved_t_team_flags, offsetof(saved_t, team_flags) == 0x171a50 - 0x1709e0);
STATIC_ASSERT(saved_t_teleport_delay, offsetof(saved_t, teleport_delay) == 0x171b68 - 0x1709e0);
STATIC_ASSERT(saved_t_zoom_between_turns, offsetof(saved_t, zoom_between_turns) == 0x171bac - 0x1709e0);
STATIC_ASSERT(saved_t_rankings, offsetof(saved_t, rankings) == 0x171bb0 - 0x1709e0);
extern saved_t saved_settings;
/* 0x357dbc: a second block laid out as the one at 0x1709e0, which 0x13fd79
 * and 0x13fd91 copy to and from it. */
extern saved_t challenge_settings_backup;
/* 0x16f708: that block's defaults. */
extern saved_t file_default_saves;
/* 0x171d7c: the table's line for each team. */
extern char *menu_league_lines[16];
/* 0x171d3c, 0x171d4c, 0x171d5c: per side of a game, the team of menu_teams
 * that plays it, or a negative number, and what 0x12174c copies from
 * menu_team_controls and menu_team_energies for that team. */
extern int32_t match_side_teams[4], match_side_controls[4], match_side_energies[4];
/* 0x1615bb, 0x1615bf, 0x161611: lines of text the screens show. */
extern char menu_text_yes[], menu_text_no[], menu_text_exit[];
/* 0x1719a8: 0 or 1, chosen on the screen 0x12128d draws (inferred). */
#define match_friendly (saved_settings.friendly)
/* 0x343c3c: the teams in the order 0x12128d shows them. */
extern int32_t menu_team_order[16];
/* 0x3590a0, 0x3590a4, 0x3590a8: on that screen, how many teams are chosen, a
 * bit for each, and the page of 8 shown. */
extern int32_t menu_teams_chosen, menu_teams_chosen_mask, menu_teams_page;
extern char menu_text_league[], menu_text_friendly[];
/* 0x16e03b: the four team names, 16 bytes each, indexed flat; 0x16e07c: each
   one's width in pixels. */
extern uint8_t team_names[4 * 16];
extern int32_t team_name_widths[4];
/* 0x12128d */
void menu_draw_team_select(void);

/* 0x171d21: the team of menu_teams whose names the lines of 0x171dc4 show. */
extern int32_t menu_edited_team;
extern char *menu_team_name_lines[5];
/* 0x121a2b */
void menu_team_names_to_lines(void);

/* 0x1dcf50: the picture without the text, 320 wide. */
extern uint8_t menu_background[];

/* 0x120fde: clears the teams' counts. */
void menu_clear_league_stats(void);
/* 0x161651: "NEXT". */
extern char menu_text_next[];
/* 0x1fd130: colours of four bytes, the first one 0, which replace a picture's
 * first 16 and last 80. */
extern uint8_t pal_fixed_colours[0x400];
/* 0x1ffd30: the flags' pictures, 16 bytes apart, 320 wide: just ahead of
 * gfx_sprite_sheet. */
extern uint8_t gfx_cross_pictures[];

/* 0x171a44: a switch of the options (the last of the first page). */
#define opt_action_tracking (saved_settings.action_tracking)

/* The 25 challenge missions. 0x13fe80 takes a mission's options and the
 * team it brings, which becomes team 19 of menu_teams. */
#pragma pack(1)
typedef struct {
    int32_t number;
    char *title;
    char *text[8];
    char *name;
    int32_t turn_time;          /* opt_turn_seconds */
    int32_t player_worms;       /* 0x13fda5's n for the first side's team */
    int32_t enemy_worms;        /* the same for team 19 */
    int32_t flag;               /* menu_team_flags[19] */
    char flag_name[8];
    char team_name[5][0x12];    /* menu_teams[19].name */
    int32_t enemy_energy;       /* menu_team_energies[19] */
    int32_t player_energy;      /* menu_team_energies of the first side's team */
    int32_t enemy_control;      /* menu_team_controls[19] */
    int32_t options[11];        /* options of the second page */
    char *password;
    int32_t stocks[18];         /* the stocks of weapons, and opt_max_mines */
    int32_t points;             /* the points, which the round's seconds
                                   lessen (0x1401ba) */
} mission_t;
#pragma pack()
STATIC_ASSERT(mission_t_size, sizeof(mission_t) == 0x126);
STATIC_ASSERT(mission_t_name, offsetof(mission_t, name) == 0x28);
STATIC_ASSERT(mission_t_team, offsetof(mission_t, team_name) == 0x44);
STATIC_ASSERT(mission_t_options, offsetof(mission_t, options) == 0xaa);
STATIC_ASSERT(mission_t_password, offsetof(mission_t, password) == 0xd6);
STATIC_ASSERT(mission_t_points, offsetof(mission_t, points) == 0x122);
/* 0x17293c: 25 records, up to 0x1745f2. */
extern mission_t challenge_missions[25];
/* 0x172938: the points of the challenge mode. */
extern int32_t challenge_points;
/* 0x12300b: saves challenge_settings_backup to the settings' file. Returns 0. */
int file_save_kept_status(void);
/* 0x1745f2: set once 0x13fe80 has put the settings away in challenge_settings_backup;
 * 0x120d73 then brings them back. 0x1745f6: the mission chosen, from 0. */
extern int32_t challenge_settings_kept;
extern int32_t challenge_mission;
/* 0x13fd79, 0x13fd91: copy the saved block to challenge_settings_backup, and back. */
void challenge_save_settings(void);
void challenge_restore_settings(void);
/* 0x13fda5: of a team's five names keeps those up to number n. */
void challenge_set_team_size(int team, int n);
/* 0x13fe04: turns on three weapons for all worms, by their options. */
void challenge_set_alt_weapons(void);
/* 0x13fe80: sets the game up for a mission. */
void challenge_setup_mission(int mission);
/* 0x14013c: sorts the rankings. */
void challenge_sort_rankings(void);
/* 0x1401ba: adds a won mission's points to challenge_points. */
void challenge_add_points(void);
/* 0x140223: puts challenge_points into the rankings of challenge_settings_backup and saves it. */
void challenge_record_score(void);
/* 0x16157f: "CHALLENGE MODE". */
extern char menu_text_challenge_mode[];

/* 0x124a85: counts a tick of the round and of the whole time. */
void match_clock_tick(void);
/* 0x124b89: also sets match_round_timed_out if the result is 0. Returns the seconds left
 * of match_round_time_left's ticks (inferred). */
int match_round_seconds_left(void);
/* 0x16dd77 */
extern int32_t demo_long_round;
/* 0x171ee8: numbers of music tracks (inferred), 0x110096's first argument. */
extern int32_t menu_track_numbers[17];

/* 0x16ddf3: by such a number, the CD's track that 0x13c2a4 plays and its
 * length in the ticks of cd_track_ticks_left, which counts it down (inferred). The
 * landscape's settings fill element 18. */
typedef struct {
    int32_t track;
    int32_t ticks;
} music_t;
STATIC_ASSERT(music_t_size, sizeof(music_t) == 8);
extern music_t cd_tunes[23];
/* 0x16df2e: which of 0x1103a0's films was last chosen; 0x16df32: whether one
 * is due. */
extern int32_t cd_film_index, cd_film_due;

/* 0x1719bc: the options' time of a round, 5 to 35; 35 is none (it shows as
 * "OFF" and the time does not run). */
#define opt_round_minutes (saved_settings.round_minutes)

/* 0x160b55: a blank line of the screens. */
extern char menu_text_blank[];
/* 0x16dcd7: set with match_sudden_death when sudden death begins. */
extern int32_t match_sudden_death_pending;
/* 0x16dd53 */
extern int32_t panel_flip_page;
/* 0x1719c8: the option of sudden death. 0x171dbc: whether it has begun
 * (inferred). */
#define opt_sudden_death (saved_settings.sudden_death)
extern int32_t match_sudden_death;
/* 0x172067: ticks of the whole match. 0x17206f: of this round. 0x172073:
 * whether the round's time was out when 0x124b89 was last asked. */
extern int32_t match_ticks, match_round_ticks, match_round_timed_out;
/* 0x124aec: sets the round's time. */
void match_round_time_reset(void);

/* 0x113d7b */
void cd_volume_restore(void);
void cd_resume(void);
/* 0x124808: opens the screen that ends the challenge mode. */
void menu_challenge_complete_open(void);
/* 0x124bba, 0x124cac: write the round's and the match's time and draw it at
 * y. */
void menu_draw_round_time(int y);
void menu_draw_match_time(int y);
/* 0x124f09: draws the quit options. */
void menu_quit_options_draw(void);
/* 0x124fb0, 0x12500c: set five settings aside and put them back. */
void menu_quit_stash_panel_state(void);
void menu_quit_restore_panel_state(void);
/* 0x17223c */
extern int32_t replay_playing;

/* 0x34369c: what is counted per worm during a match, up to the password line
 * at 0x34399c. Names are not given: the uses typed so far show widths only. */
typedef struct {
    int32_t last_energy;
    int32_t kills;
    int32_t times_hurt;
    int32_t enemies_hurt;
    int32_t deaths_unread;
    int32_t direct_hit_turns;
    int32_t status;
    int32_t most_kills_in_turn;
    int32_t damage_taken;
    int32_t damage_dealt;
    int32_t deaths;
    int32_t turns;
} worm_match_stats_t;
STATIC_ASSERT(worm_match_stats_t_size, sizeof(worm_match_stats_t) == 0x30);
extern worm_match_stats_t match_worm_stats[16];

/* A point of the 960-wide landscape is solid if its pixel is not 128 or its
 * 2x2 cell has one of the bits in game.cell_mask. */
#define SOLID(x, y)                                                       \
    ((y) > 0 && (uint32_t)(x) < 960 &&                                    \
     ((landscape_pixels[(y) * 960 + (x)] != 128) |                              \
      (landscape_cells[(y) / 2][(x) / 2] & game.cell_mask)))

/* 0x14a29d: writes a formatted string; its arguments go on the stack. */
int rt_sprintf(char *buf, const char *format, ...);
/* 0x1720ef: the number of the match's rounds; it lies before the line of
 * 0x124cac. */
extern int32_t match_rounds_played;
/* 0x161730, 0x161809, 0x16184f, 0x1618f8: lines of text the screens show. */
extern char menu_text_saving_status[], menu_text_continue[], menu_text_continue_match[], menu_text_match_statistics[];

/* 0x121926: whether the n characters are all spaces. */
int menu_name_is_blank(const char *text, int n);
/* 0x12194a: whether a name that is not blank is taken by an entry other than
 * (team, entry). */
int menu_name_taken(const char *name, int team, int entry);
/* 0x121a9b */
void menu_team_names_from_lines(void);
/* 0x121be1, 0x121c0d: show and erase the line at 0x161638. */
void menu_show_name_exists(void);
void menu_hide_name_exists(void);
/* 0x125fa7 */
void menu_artists_draw(void);
/* 0x171d29: the line of the screen being typed into, from 1, or 0. */
extern int32_t menu_typing_line;

/* 0x120cdd: moves the highlight to entry n. */
void screen_move_highlight(int n);
/* 0x12051a, 0x121ca1, 0x121df5, and the screens' ticks. */
void pal_fade_out_all(void);
void menu_draw_team_edit(void);
void menu_clear_team(void);
void menu_tick_weapon_options(void);
void menu_tick_team_select(void);
void menu_tick_clear_team(void);
void menu_tick_audio_options(void);
void menu_tick_video_options(void);
void menu_tick_custom_files(void);
void menu_tick_load_save(void);
void menu_tick_status_confirm(void);
void menu_tick_worm_rankings(void);
void menu_tick_clear_league(void);
void menu_game_options_tick(void);
void menu_game_options2_tick(void);
void menu_game_options3_tick(void);
void menu_challenge_mission_tick(void);
void menu_challenge_rankings_tick(void);
void menu_challenge_complete_tick(void);
void menu_worm_options_tick(void);
void menu_round_drawn_tick(void);
void menu_quit_options_tick(void);
void menu_round_result_tick(void);
void menu_match_result_tick(void);
void menu_match_stats_tick(void);
void menu_credits_tick(void);
void menu_artists_tick(void);
/* 0x171d31, 0x171dd8: lines of the screen of a team's names (and 0x171df1).
 * 0x171d6c: four lines of text, one per value of menu_team_controls. */
extern char menu_energy_line[], menu_sample_set_line[], menu_gravestone_line[];
extern char *menu_control_names[4];
/* 0x161687: a pattern of file names (inferred from 0x116cd4). */
extern char menu_custom_sfx_glob[];

/* 0x126256: one tick of typing into a line of the screen of a team's names.
 * 0x12605b: starts typing into line 1 to 5. 0x1261ba: stops typing unless the
 * name is taken, and returns whether it stopped. */
void menu_team_edit_type_key(void);
void menu_team_edit_begin_typing(int line);
int menu_team_edit_try_end_typing(void);

/* 0x135992: a number from low to high (inferred: a random one). */
int ai_rng_range(int low, int high);
/* 0x135974, 0x1359c6, 0x135aa3, 0x135ce5, 0x135d42, 0x135d8e, 0x135e51 */
void ai_rng_seed(unsigned seed);
int ai_key_aim_and_fire(int angle, int facing, int power, int hold);
int ai_key_select_weapon(int weapon, int fuse, int bounce);
int ai_open_sky_above(int x, int y);
int ai_count_clear_rows_above(int x, int y);
int ai_worm_clear_of_allies(int worm, int range);
int ai_score_blast_at_worm(int worm, int range);
/* 0x16dce3 */
extern int32_t landscape_reuse_state;
extern int32_t match_redo_round_flag, landscape_force_new;
/* 0x171b90: a setting of the second page of the options. */
#define opt_stockpiling (saved_settings.stockpiling)
/* The screens' openers that 0x126bac calls, and 0x122122. */
void menu_open_main(void);
void menu_open_exit_to_dos(void);
void menu_open_team_edit(void);
void menu_worm_options_open(void);
void menu_open_game_options(void);
void menu_open_weapon_options(void);
void menu_open_audio_options(void);
void menu_open_clear_league(void);
void menu_open_video_options(void);
void menu_open_team_select(void);
void menu_credits_open(void);
void menu_open_load_save(void);
void menu_open_status_confirm(void);
void menu_open_clear_team(void);
void menu_open_worm_rankings(void);
void menu_match_stats_open(void);
void menu_open_custom_files(void);
void menu_game_options2_open(void);
void menu_game_options3_open(void);
void menu_challenge_mission_open(void);
void menu_challenge_rankings_open(void);
void menu_artists_open(void);
void match_cheat_worm_weapons(void);

/* The count of a turn, which 0x127338 keeps: the worm whose turn is counted
 * (-1 before the first, -2 once the round is over), the tick from which the
 * next may start, and what 0x126f6c adds to that worm's direct_hit_turns. */
extern int32_t turn_counted_worm, turn_next_tick, match_round_result, turn_direct_hits;
/* How many sides share the first place (0x127483). */
extern int32_t match_leader_count;
/* The line of a team's names being edited has changed (0x125ff1's typing). */
extern int32_t menu_name_changed;
/* How many teams the screen lets be chosen. */
#define menu_team_limit (saved_settings.team_limit)
void weapon_stock_keep_infinite(void);
void match_clock_start(void);
/* Sets up a round; starts what is counted per worm. */
void match_round_start(void);
void match_stats_reset(void);

/* Per side, in a match: how many worms it has lost, and what other sides lost
 * in its turns (0x127338). */
extern int32_t match_worms_lost[4], match_worms_killed[4];
/* Per side: the rounds of the match it has won (0x12789e); opt_rounds_to_win of them
 * win the match. */
extern int32_t match_rounds_won[4];
/* The settings of the options that more than one unit reads. */
#define opt_action_replay (saved_settings.action_replay)
#define opt_round_time_shown (saved_settings.round_time_shown)
#define opt_rounds_to_win (saved_settings.rounds_to_win)
/* Cleared by 0x127a63. */
extern int32_t replay_recording, replay_pos;
/* choosing_point as the menu of a round found it. */
extern int32_t menu_saved_choosing_point;
/* The entry of menu_labels that is highlighted. */
extern int32_t menu_highlighted;
/* The 10-pixel font, in 320-wide lines: per sheet two rows of 32 glyphs of
 * 10x10 pixels. */
extern uint8_t menu_font[];
/* Copies `rows` lines of 10 pixels between 320-wide pictures, leaving the
 * destination where the source is 0; nothing if `skip` is not 0 (inferred). */
void gfx_blit_glyph10(const uint8_t *src, uint8_t *dst, int rows, int skip);
/* The glyph of a character. */
int gfx_font_glyph(char c);
void pal_fade_to_dim(void);
void match_copy_team_sides(void);
void menu_check_cheat_codes(void);
/* 0x12789e passes it the winners' bits, which it does not read. */
void menu_round_drawn_open(int unused);
void menu_quit_options_open(void);
void menu_round_result_open(int mask);
void menu_match_result_open(int mask);
void match_start(void);
void menu_demo_idle_tick(void);
int turn_track_change(void);
int match_find_winners(void);
void menu_game_tick(void);
void view_draw_round_timer(int y);
void menu_pointer_reset(void);
void menu_slide_tick(void);

void menu_screen_tick(void);
void menu_screen_open(void);
void menu_replay_cancel(void);
void menu_pointer_move(void);
void menu_pointer_draw(void);
void menu_slide_blit(void);
void menu_credits_verify(void);
void random_seed(uint32_t seed);
void snd_shutdown(void);

/* 0x30b9b0: per column of the landscape, a line of its surface
 * (docs/structures.md). */
extern int32_t landscape_surface[960];
/* A 320-wide sheet of pictures. */
extern uint8_t landscape_object_sheet[];
/* More settings of the options that more than one unit reads: worms placed at
 * random, not 0; the number of the objects at 0x337182; and an option of
 * theirs. */
#define opt_random_placing (saved_settings.random_placing)
#define opt_max_mines (saved_settings.max_mines)
#define opt_dud_mines (saved_settings.dud_mines)
/* The landscape's routines from 0x12808b on that another file calls. */
void gfx_blit_behind(const uint8_t *src, int sx, int sy, int width, int height,
                uint8_t *dst, int x, int y, int src_pitch, int dst_pitch,
                int unused, int mirrored);
void landscape_set_pixel(int x, int y, uint8_t value);
int landscape_get_pixel(int x, int y);
void landscape_pick_spot(int *px, int *py, int below);
int landscape_spot_taken(int x, int y);
int landscape_column_top(int x);

/* 0x16f686: PCX state, inferred: replace palette entries, bytes per row and
 * rows. */
typedef struct {
    int32_t keep_palette;
    int32_t bytes_per_line;
    int32_t rows;
} pcx_state_t;
STATIC_ASSERT(pcx_state_t_size, sizeof(pcx_state_t) == 0x0c);
extern pcx_state_t file_pcx_state;
/* Unpack a 960x400 PCX picture and its colours, or one of any size
 * (0x116c1f, 0x116c8f); a file's length, which exits without one
 * (0x11650a); and reading up to `length` bytes of a file as one item. */
int file_pcx_decode_landscape(const uint8_t *data, uint8_t *dst, uint8_t *palette, int size);
int file_pcx_decode(const uint8_t *data, uint8_t *dst, uint8_t *palette, int size);
int file_length_or_exit(const char *name);
int file_load_raw(const char *name, void *dst, int length);
/* The landscape's theme and what its file of settings says: the water, the
 * colours moved for a picture drawn to be (0x8888) and further numbers. */
extern int32_t landscape_from_file, landscape_water_loaded, landscape_backdrop_loaded, landscape_file_backdrop, landscape_file_water;
extern int32_t landscape_file_track;
/* A file name that is being built. */
extern char file_name_buffer[];
/* The value 0x110b94 saw last. */
extern int32_t landscape_theme_loaded;
/* Settings of the options that more than one unit reads. */
#define opt_wind_strength (saved_settings.wind_strength)
#define opt_same_landscape (saved_settings.same_landscape)
void landscape_load_theme(void);
void worm_cellmap_clear(void);
/* 0x129753: loads the landscape of the name in file_name_buffer and places on it. */
void landscape_load_file(void);

/* The worms and the objects put on the landscape, its lowest lines cleared,
 * the first solid line of each column, and a picture of 320 lines' width
 * copied to the landscape's, with the colours it replaces put aside and
 * back. */
void landscape_place_worms(void);
void landscape_place_mines(void);
void landscape_clear_bottom(void);
void landscape_find_surface(void);
void landscape_convert_back(const uint8_t *src, uint8_t *dst);
void landscape_convert_far(const uint8_t *src, uint8_t *dst);
void landscape_restore_colours(void);
/* 0x1295a1 and 0x1296fe, of the landscape's loading. */
void landscape_load_backdrops(void);
void landscape_set_physics(int first, int second, int third);

/* The landscape's whole making from a number, or from the file already
 * loaded; and two plays of the theme's sound, at a worm's place or at a
 * column in 1/512 pixel. */
void landscape_generate(uint32_t seed);
void snd_splash_at_worm(int worm, int volume);
void snd_splash_at_x(int x, int volume);
/* 0x1fce90: one entry per bit of the cell map: a 16x16 picture entered into
 * it by 0x129ee3, and where. The use of `used` is inferred. */
typedef struct {
    int32_t used;
    const uint8_t *picture;
    int32_t x, y;
} mapped_t;
STATIC_ASSERT(mapped_t_size, sizeof(mapped_t) == 0x10);
extern mapped_t worm_cell_pictures[16];
void worm_cellmap_add(int bit, const uint8_t *picture, int x, int y);
/* Where a file is read to, and a pointer that 0x129dd7 sets to it. */
extern uint8_t landscape_file_data[];
extern uint8_t *gfx_drawn_over_top;
/* Cleared by 0x129dd7. */
extern int32_t landscape_undo_count;
/* A setting of the options. */
#define opt_level_compat (saved_settings.level_compat)

/* The steps of making a landscape (landscape.c). */
void landscape_scatter_objects(int skip, int chance, int range, int first);
void landscape_mark_runs(void);
void landscape_fill_texture(const uint8_t *texture);
void landscape_draw_edge(const uint8_t *strip, int mark);
void landscape_draw_edge_over(const uint8_t *strip, int mark);
void landscape_clear(void);
void landscape_draw_outline(void);
void landscape_add_bridge(void);
void landscape_set_wind(void);

/* 0x1116ed (main.c). */
int worm_ground_slope(int x, int y, int *out_x, int *out_y, int dx);
/* The worms' pictures in the cell map, and the keeping of what a copy draws
 * over. */
void worm_cellmap_remove(int bit);
void worm_cellmap_update_all(void);
int worm_trace_line_for(int worm, int *x, int *y, int old_x, int old_y, int *out1,
               int *out0);
void gfx_drawn_over_begin(void);
void gfx_drawn_over_restore(void);
void gfx_drawn_over_save(const uint8_t *src, uint8_t *dst, int width, int height,
                int src_pitch, int dst_pitch);
void input_replay_release_keys(void);

/* The replay and the keys by scan code (unit_12a7e6.c), and 0x11041d. */
void match_replay_save_state(void);
void match_replay_restore_state(void);
void input_replay_press_keys(uint32_t keys);
uint32_t input_replay_keys_mask(void);
void input_replay_record_tick(void);
void input_replay_play_tick(void);
void input_replay_tick(void);

/* The routines of weapons.c from 0x12b02a. */
int landscape_trace_line(int *x, int *y, int old_x, int old_y, int *out1, int *out0);
void turn_take_time(void);
void weapon_cluster_bomblets(int x, int y);
void weapon_banana_bomblets(int x, int y);
void weapon_banana2_bomblets(int x, int y);
void weapon_airstrike_start(void);
void weapon_draw_target_pointer(void);
void weapon_draw_sight(void);
void weapon_draw_homing_target(void);
void weapon_impact_tick(void);
/* 0x1658af: a sine table of 256 entries, 65536 to one (inferred). It is not
 * aligned. */
extern int32_t math_sines_256[256];
/* 0x171a40: the first page of the game options has it as a setting
 * (frontend.c). */
#define opt_banzai (saved_settings.banzai)
/* 0x172228 */
extern int32_t weapon_airstrike_bombs;

/* The routines of weapons.c from 0x12ba01. */
void weapon_impact_draw(void);
void landscape_find_surface_offset(int x, int y, int *out_x, int *out_y);
void weapon_bounce(int x, int y, int *speed_x, int *speed_y, int slow);
void weapon_banana_explode(int x, int y);
void weapon_banana2_explode(int x, int y);
void weapon_cluster_explode(int x, int y);
void weapon_dynamite_explode(int x, int y);
void weapon_timed_shot_near_cry(int n);

/* The routines of weapons.c from 0x12ca71. */
void weapon_timed_shot_tick(void);
void weapon_timed_shot_draw(void);
void weapon_fire_bullet(void);
void weapon_burst_tick(void);

/* 0x11138d: shows worm n's energy (main.c). */
void worm_draw_energy_label(int n);
/* 0x128183 */
void landscape_blit_clipped(const uint8_t *src, int sx, int sy, int width, int height,
                uint8_t *dst, int x, int y, int src_pitch, int dst_pitch,
                int bottom);
/* 0x171b74, 0x171b94: settings of the options' second and third pages.
 * 0x131c49 drops nothing with opt_crate_drops 0 and takes the times of its drops
 * by it. */
#define opt_crate_drops (saved_settings.crate_drops)
#define opt_booby_traps (saved_settings.booby_traps)
/* 0x172308: how many drops there have been, 40 at most; unsigned: 0x131c49
 * compares it with jae. 0x35b8fc: when the next is. */
extern uint32_t crate_drop_count;
extern int32_t crate_next_drop_time;
/* 0x1723e4: what each of the 24 places of a drop holds, a weapon's number
 * from 0, and from 30 on other things; with 0x172504's names. */
extern int32_t crate_kinds_net[24];

/* The routines of weapons.c from 0x13182d that another file calls. */
void weapon_girder_tick(void);
void weapon_girder_draw(void);
void crate_save_under(int n);
int weapon_mine_near(int x, int y);
int crate_near(int x, int y);

/* 0x172218: what the line of 0x1327ba calls 0x12b4d2 for when it is let
 * go of; 0x12a0c2's routines clear it. */
extern int32_t rope_let_go;
/* 0x1326e5 */
void rope_line_step(int x, int y, int to_x, int to_y, int *step_x, int *step_y);
/* 0x132993: lets go of the line. */
void rope_release(void);
/* The line of 0x1327ba and 0x133007: its angle, 0x200000 to a turn
 * as the sine table's index times 512, and the angle before the last step (a
 * new line's first one too). */
extern int32_t rope_angle;
extern int32_t rope_prev_angle;
/* How fast the angle changes. */
extern int32_t rope_angle_speed;
/* Set to 25 with a new line and counted down while the worm swings; at 0 the
 * arrows act and the line may be let go. */
extern int32_t rope_grip_wait;
/* Ticks until the swing may make its first sound again: set to 25 with it,
 * cleared with a new line. */
extern int32_t rope_swing_sound_wait;
/* With it set the arrows across do not push; counted down by the tick. */
extern int32_t rope_push_wait;
/* 0x165caf: 4096 sines of a turn, 0x10000 for 1. It is not aligned. */
extern int32_t math_sines_4096[4096];
/* 0x1339da, 0x133b27, 0x133f4e: of the entry of walkers. */
void weapon_sheep_start(void);
void weapon_sheep_jump(int x, int y, int dx, int land);
void weapon_sheep_walk(int x, int y);
/* 0x1354cc: the whole square root of n, of -n below 0. */
int ai_int_sqrt(int n);
/* 0x1726d0: a worm's number, -1 for none; 0x1356bd and the routines after it
 * take its team, the number over 4. */
extern int32_t ai_worm;
/* 0x172694: how much of rope_angle_speed, in 1/65536, a tick keeps, by its size in
 * units of 256, up to 8. */
extern int32_t rope_damping_factors[9];
/* 0x1726b8: 3 times the way the worm faced when 0x1348c4 hung it; 0x133793
 * takes it from the line's far end across when bungee_state is 2 or more. */
extern int32_t rope_bungee_side;
/* 0x1726bc, 0x1726c0, 0x1726c8, which 0x1348c4 sets up for the hanging: how
 * fast the line grows, whether it has its full length, and, from 0x100 up to
 * 0x800, what divides the swaying of its end. */
extern int32_t rope_bungee_growth, rope_bungee_full, rope_bungee_sway_div;
/* 0x132ba8, 0x132db2, 0x132e09 */
void rope_keys(void);
void rope_abort(void);
int rope_end_hits_ground(void);

/* 0x1726e0, 0x1726e4: the last number of 0x135992 and what it adds. */
extern int32_t ai_rng_state, ai_rng_increment;
/* 0x1726e8: counts 0x135aa3's calls. */
extern int32_t ai_choose_calls;
/* 0x35ba0c: below 50, 0x135aa3 does nothing. */
extern int32_t ai_tick_count;
/* 0x35ba18: counts down the calls 0x1359c6 waits after turning. */
extern int32_t ai_turn_wait;
/* 0x35ba58: a weapon (inferred: the one the computer's worm is to use). */
extern int32_t ai_weapon;

/* 0x1360c6, 0x13615e, 0x1361b5, 0x136269, 0x1362ab, 0x13631d, 0x1364ac,
 * 0x1365b1 */
int ai_ally_within_range(int x, int y, int range);
int ai_self_within_range(int x, int y, int range);
int ai_blast_spares_allies(int x, int y, int range);
void ai_score_all_targets(void);
int ai_fly_clear_of_start(int *x, int *y, int *dx, int *dy);
void ai_spoil_aim_point(int *x, int *y);
void ai_spoil_fuse(void);
int ai_find_ballistic_shot(int weapon);
/* 0x1726d8: 0, 1 or 2: how far 0x13631d and 0x1364ac spoil an aim (inferred:
 * a computer player's skill). */
extern int32_t ai_skill;
/* 0x35b900: 0x135e51's value of each worm, which 0x136269 fills in. */
extern int32_t ai_worm_values[16];
/* 0x35ba1c to 0x35ba54: the shot 0x1365b1 found: the time it was thrown for
 * (0 for none), its squared miss in pixels, its target's value in ai_worm_values,
 * where it is thrown from in 1/512 pixel, its side (1 or -1), what each tick
 * adds to its velocity, its fuse or flight in ticks, its velocity, and the
 * target worm. 0x35ba50 is set to 1 with it. Meanings inferred. */
extern int32_t ai_shot_time, ai_shot_miss, ai_shot_value, ai_shot_x, ai_shot_y;
extern int32_t ai_shot_side, ai_shot_accel_x, ai_shot_accel_y, ai_shot_fuse, ai_shot_speed_x;
extern int32_t ai_shot_speed_y, ai_shot_found, ai_shot_target;

/* 0x136c28, 0x1370f4, 0x137155, 0x1371bc, 0x137248, 0x13738c, 0x137437,
 * 0x137585, 0x137600, 0x13770f */
int ai_find_straight_shot(void);
int ai_key_fire_shot(void);
void ai_plan_wind_shot(void);
void ai_plan_fused_shot(void);
int ai_plan_straight_shot(int forced);
void ai_shot_to_power_aim(void);
int ai_pick_better_shot(void);
int ai_has_close_weapon(void);
int ai_close_weapon_fits(void);
int ai_key_use_close_weapon(void);
/* 0x135490, 0x13549c: initial values of 0x136c28's automatic arrays, by
 * ai_skill: the most energy of a target, and the squared miss, in pixels,
 * it must stay under. */
typedef struct {
    int32_t value[3];
} skill3_t;
extern const skill3_t ai_shot_energy_limits, ai_shot_miss_limits;
/* 0x1726ec: calls of 0x1370f4 to let pass before it aims. */
extern int32_t ai_aim_delay;
/* 0x35ba04: whether the target of 0x136c28's shot has half the energy limit or
 * more; 0x35ba08: 0x137248's argument, which lifts the limits. */
extern int32_t ai_target_strong, ai_limits_lifted;
/* 0x35ba40, 0x35ba4c: the power and the aim 0x13738c works out from the
 * velocity in ai_shot_speed_x and ai_shot_speed_y. */
extern int32_t ai_shot_power, ai_shot_aim;
/* 0x35b97c: energy of the worm 0x1378bf finds with 0x1357f1, -1 for none,
 * which 0x137600 and 0x13770f hold against a limit for each weapon. */
extern int32_t ai_target_energy;
/* 0x35b988 to 0x35ba00: what 0x1365b1 or 0x136c28 left in ai_shot_time and the
 * rest, kept for weapon 0 (0x137155), 4 or 0x24 (0x1371bc) and 6 or 0x27
 * (0x137248): the time, the velocity, what a tick adds to it, ai_shot_found, the
 * target's value, the fuse, the squared miss and the side. 0x35b9c0 and
 * 0x35b994 say whether it is 0x24 and 0x27. */
extern int32_t ai_w0_time, ai_w0_speed_x, ai_w0_speed_y, ai_w0_accel_x, ai_w0_accel_y;
extern int32_t ai_w0_value, ai_w0_fuse, ai_w0_miss, ai_w0_side;
extern int32_t ai_w4_time, ai_w4_speed_x, ai_w4_speed_y, ai_w4_accel_x, ai_w4_accel_y;
extern int32_t ai_w4_found, ai_w4_value, ai_w4_fuse, ai_w4_miss, ai_w4_side;
extern int32_t ai_w4_is_w36;
extern int32_t ai_w6_time, ai_w6_speed_x, ai_w6_speed_y, ai_w6_accel_x, ai_w6_accel_y;
extern int32_t ai_w6_found, ai_w6_value, ai_w6_fuse, ai_w6_miss, ai_w6_side;
extern int32_t ai_w6_is_w39;
/* 0x169caf: the angle, 0x400 for a quarter turn, by 2048 times the part of
 * the length that goes down, from -2048 to 2048. */
extern int32_t math_arcsines[4097];

/* 0x1378bf, 0x137c20, 0x137d29, 0x1383c2, 0x1383eb */
int ai_plan_walk_to_enemy(int dir);
int ai_key_walk_to(int target, int dir);
void ai_plan_safe_walk(int dir);
void ai_draw_safe_walk(void);
int ai_key_safe_walk(void);
/* 0x1726f0, 0x1726f4: where 0x137d29 last walked from when not drawing, in
 * 1/512 pixel; 0x1726f8: set while it draws its walk. */
extern int32_t ai_walk_from_x, ai_walk_from_y, ai_walk_drawing;
/* 0x35b954 to 0x35b96c, of 0x137d29's and 0x1383eb's walk: its side (1 or
 * -1), the y and x of the best place found, that place's score, the worm's
 * last x, and two counts down from 8. */
extern int32_t ai_walk_side, ai_walk_best_y, ai_walk_best_x, ai_walk_best_score, ai_walk_last_x;
extern int32_t ai_walk_stand_count, ai_walk_rest_count;
/* 0x35b970, 0x35b974, 0x35b980: 0x137c20's two counts and last x; 0x35b978,
 * 0x35b984: the x where 0x1378bf's walk ends and the one it aims at. */
extern int32_t ai_step_stuck_count, ai_step_rest_count, ai_walk_end_x, ai_step_last_x, ai_walk_target_x;
/* 0x35ba10, 0x35ba14: the y and x that 0x1116ed gives these routines. */
extern int32_t ai_slope_y, ai_slope_x;

/* 0x135572, 0x135635: the squared distance from (x, y), in pixels, to the
 * nearest entry of mines, and to the nearest worm whose bit is in mask;
 * 0x7fffffff for none. */
int ai_nearest_mine_dist2(int x, int y);
int ai_nearest_worm_dist2(int x, int y, int mask);

/* 0x13865e, 0x1388df, 0x13896e, 0x1389af, 0x138bee, 0x138d93, 0x138ecc,
 * 0x1394ad, 0x13950f */
int ai_plan_air_drop(void);
int ai_diagonal_solid(int x, int y);
int ai_four_pixels_filled(const uint8_t *pixels);
int ai_find_safe_spot(int divisor);
int ai_plan_open_sky_target(void);
int ai_key_fire_at_pointer(void);
void ai_turn_step(void);
void ai_seed_timed_shot(int i);
void ai_seed_shot(int i);
/* 0x13555c, 0x1395ad, 0x1395eb, 0x13962e, 0x139653 */
void ai_release_keys(void);
void ai_seed_shot_no_advance(int i);
int ai_turn_tick_limit(void);
int ai_team_is_computer(void);
void ai_tick(void);
/* 0x1354a8: the range of 0x13865e's 0x1360c6; 0x1354b4, 0x1354c0: what
 * 0x1389af's place must keep to, from worms and from mines, in squared
 * pixels; each an automatic array's initial values, by ai_skill. */
extern const skill3_t ai_drop_ranges, ai_place_apart_limits, ai_place_clear_limits;
/* 0x1726d4: set while the computer plays the current worm. 0x1726dc: what
 * 0x138ecc is to do next. */
extern int32_t ai_playing, ai_state;
/* 0x35b940: 0x13950f's copy of ai_shot_fuse, which 0x13956d counts down.
 * 0x35b948: ticks 0x138d93 waits before it lets input_mouse_left be 1. 0x35b94c,
 * 0x35b950: the point the computer aims at, in pixels once it is set up. */
extern int32_t ai_flight_left, ai_fire_wait, ai_aim_x, ai_aim_y;
/* 0x35b944: ticks the computer has played its worm; from 3000 on, 0x1395eb
 * has it choose weapon 0x3d and press space. */
extern int32_t ai_turn_ticks;

/* 0x13976f, 0x1397b5, 0x1397d8, 0x1397f2, 0x13983c, 0x139873, 0x13989b,
 * 0x1398ba, 0x1398d8, 0x1398f7 */
int snd_parse_hex(const uint8_t *s);
int snd_parse_decimal(const uint8_t *s);
void pal_set_colour_rgb(int colour, int red, int green, int blue);
uint32_t dpmi_dos_alloc(int bytes);
int dpmi_dos_largest_block(void);
int dpmi_dos_free(uint32_t block);
void snd_gus_write_reg_word(int voice, int reg, int value);
void snd_gus_write_reg_byte(int voice, int reg, int value);
int snd_gus_read_reg_word(int voice, int reg);
int snd_gus_read_reg_byte(int voice, int reg);
/* 0x37bc28 to 0x37bc38: the ports at base + 0x104, + 0x105, + 0x107, + 0x103
 * and + 0x102 of the card (inferred: a Gravis UltraSound). */
extern int32_t snd_gus_data_low_port, snd_gus_data_high_port, snd_gus_dram_port, snd_gus_register_port, snd_gus_voice_port;

/* 0x139915, 0x13995a, 0x139997, 0x139a2a, 0x139a7a, 0x139abc, 0x139b44,
 * 0x139d28, 0x139e85, 0x139ed2 */
void snd_gus_poke(int address, int value);
int snd_gus_peek(int address);
void snd_gus_upload(const uint8_t *from, int bytes, int address, int unused);
void snd_gus_download(int address, int bytes, uint8_t *to);
void snd_gus_set_voice_rate(int voice, int rate);
void snd_gus_set_voice_volume(int voice, int left, int right);
void snd_gus_start_voice(int voice, int begin, int end, int rate, int loop, int unused,
                int left, int right);
void snd_gus_reset_voices(void);
void snd_gus_reset(void);
void snd_gus_shutdown(void);
/* 0x17270c: the card's base port (inferred). 0x172714: the next byte of the
 * card's memory (inferred). 0x172764: what 0x139a7a divides a rate by.
 * 0x172768: the number of voices. 0x17276c: a bit for each voice that
 * 0x139b44 may start. */
extern int32_t snd_gus_port, snd_gus_next_addr, snd_gus_rate_divisor, snd_gus_voices, snd_gus_start_mask;
/* A bank of sound effects: where each of 256 sounds starts and ends, in bytes
 * from the end of the two tables, where the samples are. */
typedef struct {
    int32_t start[256];
    int32_t end[256];
} sfxbank_t;
STATIC_ASSERT(sfxbank_t_size, sizeof(sfxbank_t) == 0x800);
/* 0x37bc3c: the bank last played from or being built. 0x139b44 takes its
 * address from a sample's to get the address in the card's memory
 * (inferred). */
extern sfxbank_t *snd_current_bank;

/* The Sound Blaster driver (0x13a185 on). 0x172770: what 0x13a2e1 returns, set
 * from 0x13a1c7 (inferred: a card answers). 0x172774: the highest DSP version
 * 0x13a0d5 returns. 0x172778: the output rate (inferred, from DSP command 0x41
 * in 0x13a500). 0x17277c: what 0x13ac38 divides a voice's rate by. 0x172780:
 * set while 0x13a900 fills a buffer. */
extern int32_t snd_sb_present, snd_sb_dsp_limit, snd_sb_rate, snd_sb_filling;
extern uint32_t snd_sb_rate_divisor;
/* 0x35ba5c: for each of 256 volumes, the word each sample byte adds to the
 * mix. */
extern int16_t snd_volume_table[256 * 256];
/* 0x37ba5c: the two output buffers. */
extern uint8_t *snd_output_buffers[2];
/* 0x37bbac, 0x37bbb0: the interrupt masks 0x13aa0a found, of port 0x21 and of
 * the line's own controller. 0x37bbb8: 0xb6db, which 0x13a900 adds to
 * 0x37bbbc; 0x37bc00: counts its calls. */
extern int32_t snd_old_master_mask, snd_old_irq_mask;
/* volatile: the counter 0x13aa0a clears and 0x13a900 advances. */
extern volatile int32_t snd_irq_count;
/* volatile by the user's approval: 0x13aa0a's match needs both. */
extern volatile int32_t snd_irq_step, snd_irq_sum;
/* 0x37bbc0, 0x37bbc4: the DMA controller's mode and flip-flop ports. 0x37bbc8,
 * 0x37bbd4: the command and mask ports of the interrupt line's controller.
 * 0x37bbcc: the line, then its vector. 0x37bbd0, 0x37bbd8: the DMA channel.
 * 0x37bbdc, 0x37bbec, 0x37bbe0: its page, address and count ports. 0x37bbf4:
 * the mask port; 0x37bbf0 masks the channel there. 0x37bbf8: its mode. */
extern int32_t snd_dma_mode_port, snd_dma_flipflop_port, snd_pic_command_port, snd_irq_vector, snd_dma_channel;
extern int32_t snd_pic_mask_port, snd_dma_unmask_value, snd_dma_page_port, snd_dma_count_port, snd_dma_address_port;
extern int32_t snd_dma_mask_value, snd_dma_mask_port, snd_dma_mode;
/* 0x37bbe4: the buffer to be played next; 0x37bbe8: its samples. */
extern uint8_t *snd_next_buffer;
extern int32_t snd_block_samples;
/* 0x37bbfc: T of BLASTER. 0x37bc04: the DSP is of version 3 (0x13a207);
 * 0x37bc20: of version 4; 0x37bc08: of neither; 0x37bc1c: of 2 or later.
 * 0x37bc24: the version. */
extern int32_t snd_blaster_type, snd_dsp_v3, snd_dsp_v1, snd_dsp_v2_or_later, snd_dsp_v4;
extern int32_t snd_dsp_version;
/* 0x37bc0c, 0x37bc10, 0x37bc14, 0x37bc18: the ports at base + 0xe, + 0xa,
 * + 0xc, and the base. */
extern int32_t snd_dsp_ack_port, snd_dsp_read_port, snd_dsp_write_port, snd_base_port;
/* 0x37bc40: the interrupt's old handler. 0x37bc4c: which buffer is next. */
extern void (__interrupt __far *snd_old_irq_handler)(void);
extern uint8_t snd_buffer_index;
/* 0x37bb84: where each of the 8 voices has got to; 0 if it is not playing. */
extern const uint8_t *snd_voice_positions[8];

/* 0x13a0d5, 0x13a138, 0x13a207, 0x13a594: the DSP's version, reset, set-up
 * and block start. 0x13c473 and 0x13c586, the mixers, are assembly that
 * writes into its own code. */
int snd_sb_dsp_version(void);
int snd_sb_dsp_reset_once(void);
void snd_sb_init_dsp(void);
void snd_sb_start_block(void);
void snd_mix_voice_stereo(int voice, int add, uint8_t *to, uint8_t *end);
void snd_mix_voice_mono(int voice, int add, uint8_t *to, uint8_t *end);
/* 0x13a185, 0x13a1c7, 0x13a2a0, 0x13a2e1, 0x13a591, 0x13a728, 0x13a813,
 * 0x13a900, 0x13aa0a, 0x13ab64 */
void snd_sb_mixer_set_bit1(void);
int snd_sb_dsp_reset(void);
void snd_blaster_field(char key, const char *s, char *to);
int snd_sb_detect(void);
int snd_return_zero(void);
void snd_mix_buffer_stereo(void);
void snd_mix_buffer_mono(void);
void __interrupt __far snd_sb_isr(void);
void snd_sb_hook_irq(void);
void snd_build_volume_table(void);

/* 0x172710: the KB of memory 0x139fe5 found on the card, 0x200 at most; 0 for
 * no card (inferred). */
extern int32_t snd_gus_memory_kb;
/* 0x139ef4, 0x139fe5 */
int snd_gus_probe_memory(void);
int snd_gus_detect(void);

/* The sound driver's upper part. 0x1726fc: the four banks, one per side with a
 * Sound Blaster (inferred: each side's own voices). 0x172784: set when there
 * is a card; 0x172788: 0x300000, or 0x80000 for an UltraSound with less than
 * 0x400 KB. 0x172790: the voice 0x13b472 used last. 0x1727a4: set once the
 * banks are loaded. */
extern sfxbank_t *snd_banks[4];
extern int32_t snd_card_present, snd_sample_space, snd_next_voice, snd_banks_loaded;
/* 0x1719d0: a setting that scales every sound's volume, in tenths.
 * 0x171dc0: a team, an index of menu_team_flags (0x120417). */
#define opt_effects_volume (saved_settings.effects_volume)
extern int32_t menu_first_team;
/* 0x338bd8: a buffer for reading files. */
extern uint8_t file_read_buffer[0xa000];
/* 0x37bba4: the rate sounds are played at. 0x37bba8: the DOS memory of the
 * output buffers, as 0x1397f2 returns it. 0x37bbb4: the DSP's time constant. */
extern int32_t snd_play_rate, snd_time_constant;
extern uint32_t snd_dos_block;
/* 0x37ba64 to 0x37bb64, per voice: the volume, the fraction of a sample
 * reached, where the sample loops to (0: it does not), where it ends, the step
 * of 16 fraction bits, the first side's volume, the pan, the second side's
 * volume and the rate. */
extern int32_t snd_voice_volumes[8];
extern uint32_t snd_voice_fractions[8];
extern const uint8_t *snd_voice_loops[8], *snd_voice_ends[8];
extern uint32_t snd_voice_steps[8];
extern int32_t snd_voice_first_volumes[8], snd_voice_pans[8], snd_voice_second_volumes[8], snd_voice_rates[8];

/* 0x13aa9a: stops the Sound Blaster's output. 0x13adca: starts it.
 * 0x13c470 and 0x13c672: the start of the mixers' code, which 0x13b7f1 locks,
 * and the routine that follows it. */
void snd_sb_unhook_irq(void);
void snd_sb_start_output(void);
void snd_mixer_code_start(void);
void snd_mixer_code_end(void);
/* 0x1165c5: the length a file has unpacked. */
int file_unpacked_length(const char *name);
/* 0x13ac38, 0x13ac88, 0x13aceb, 0x13ad53, 0x13aed0, 0x13af91, 0x13af9f,
 * 0x13b093, 0x13b0d4, 0x13b13f, 0x13b1b7, 0x13b326, 0x13b51e, 0x13b5d4,
 * 0x13b6c0, 0x13b7f1, 0x13b94f */
void snd_voice_set_rate(int voice, int rate);
void snd_voice_set_volume(int voice, int volume);
void snd_voice_set_pan(int voice, int pan);
void snd_voice_play(int voice, const uint8_t *begin, const uint8_t *end, int rate,
                const uint8_t *loop, int volume, int pan);
void snd_sb_set_output_rate(int rate);
void snd_set_output_rate(int rate);
void snd_start_mixer(void);
void dpmi_lock_memory(const void *start, uint32_t bytes);
int snd_resample_linear(const int8_t *from, uint8_t *to, uint32_t bytes, int rate,
               int new_rate);
int snd_bank_load_resampled(const char *name, int rate, int new_rate);
void snd_bank_build_from_dir(void);
void snd_bank_resample(const uint8_t *from, uint8_t *to, int bytes, int rate,
                int new_rate);
void snd_reload_team_banks(void);
void snd_bank_load_team(int slot, const char *name);
int snd_init(int rate);
void snd_free_banks(void);

/* The registers of a real-mode interrupt, as DPMI function 0x300 takes
 * them. */
#pragma pack(1)
typedef struct {
    uint32_t edi, esi, ebp, reserved, ebx, edx, ecx, eax;
    uint16_t flags, es, ds, fs, gs, ip, cs, sp, ss;
} dpmiregs_t;
#pragma pack()
STATIC_ASSERT(dpmiregs_t_size, sizeof(dpmiregs_t) == 0x32);
STATIC_ASSERT(dpmiregs_t_es, offsetof(dpmiregs_t, es) == 0x22);

/* The CD drive's audio, from 0x13b968. A request to the device driver: the
 * header, then an IOCTL's fields or a seek's. */
#pragma pack(1)
typedef struct {
    uint8_t length, unit, command;
    uint16_t status;
    uint8_t reserved[8];
    uint8_t media;
    uint32_t address;
    uint16_t bytes;
    uint16_t sector;
    uint32_t volume;
} cdreq_t;
typedef struct {
    uint8_t length, unit, command;
    uint16_t status;
    uint8_t reserved[8];
    uint8_t mode;
    uint32_t address;
    uint16_t sectors;
    uint32_t start;
} cdseek_t;
#pragma pack()
/* The header alone (a command with no more to it, as stop), and a play's. */
#pragma pack(1)
typedef struct {
    uint8_t length, unit, command;
    uint16_t status;
    uint8_t reserved[8];
} cdhead_t;
typedef struct {
    cdhead_t head;
    uint8_t mode;
    uint32_t start;
    uint32_t sectors;
} cdplay_t;
#pragma pack()
STATIC_ASSERT(cdhead_t_size, sizeof(cdhead_t) == 0xd);
STATIC_ASSERT(cdplay_t_size, sizeof(cdplay_t) == 0x16);
STATIC_ASSERT(cdplay_t_sectors, offsetof(cdplay_t, sectors) == 0x12);
STATIC_ASSERT(cdreq_t_size, sizeof(cdreq_t) == 0x1a);
STATIC_ASSERT(cdreq_t_address, offsetof(cdreq_t, address) == 0xe);
STATIC_ASSERT(cdseek_t_size, sizeof(cdseek_t) == 0x18);
STATIC_ASSERT(cdseek_t_start, offsetof(cdseek_t, start) == 0x14);
/* 0x37bd30, 0x37bd60, 0x37bd6c, 0x37bd70: the IOCTLs' data; 0x37bd5c,
 * 0x37bd68, 0x37bd7c: requests. All point into DOS memory (inferred, from
 * 0x13b968). 0x37bd57: the last request's status. 0x37bd8c: the driver's
 * unit; 0x37bd90: the drive. 0x13c121 allocates 0x1e bytes for 0x37bd5c.
 * 0x37bd78: the 2 bytes of 0x13c019's IOCTL. 0x37bd80, 0x37bd84: the play's
 * and the stop's requests. No other use was seen of 0x37bd2c, 0x37bd64,
 * 0x37bd74 and 0x37bd88 than 0x13c121's allocations. */
extern uint8_t *cd_channel_block, *cd_head_block, *cd_disc_block, *cd_track_block;
extern cdreq_t *cd_ioctl_request, *cd_disc_request;
extern cdseek_t *cd_seek_request;
extern uint16_t cd_status;
extern int32_t cd_unit;
extern int32_t cd_drive;
extern uint8_t *cd_spare_block_a, *cd_spare_block_b, *cd_spare_block_c, *cd_lock_block, *cd_spare_block_d;
extern cdplay_t *cd_play_request;
extern cdhead_t *cd_stop_request;
/* 0x13b968, 0x13ba01, 0x13ba27, 0x13ba82, 0x13ba92, 0x13bb2a, 0x13bbd4,
 * 0x13bc7d, 0x13bd68, 0x13be2c */
void cd_send_request(void *request);
void cd_split_msf(uint32_t address, uint8_t *minute, uint8_t *second,
                uint8_t *frame);
int cd_msf_to_frames(uint32_t address);
uint32_t cd_real_mode_ptr(const void *address);
uint32_t cd_head_position(void);
void cd_read_audio_channels(uint8_t *to);
void cd_write_audio_channels(const uint8_t *from);
void cd_read_disc_info(void);
void cd_read_track_info(int16_t track);
void cd_seek(uint32_t sector);
void cd_play_frames(uint32_t start, uint32_t end);
void cd_stop_audio(void);
void cd_stop_until_idle(void);
void cd_seek_and_play(uint32_t start, uint32_t end);
int16_t cd_find_drives(void);
void cd_lock_door(uint8_t lock);
int cd_wait_disc_info(void);
void *cd_alloc_dos_memory(int size);
int cd_is_playing(void);
int cd_select_drive_letter(char letter);
int cd_set_unit(int unit);
int cd_play_track(int track);
void cd_replay_track(void);
int cd_init(void);
void cd_pause(void);
void cd_stop(void);
int cd_get_volume(void);

/* The serial port's driver, from 0x13c675. A frame of the network game, as it
 * is sent: only the low byte of number goes, and of each of bits the bits
 * 0x33 (so network.c; the rest of the names say no more). */
#pragma pack(1)
typedef struct {
    uint32_t number;
    union {
        uint8_t data[7];                /* as 0x13c962 packs them */
        struct {
            uint32_t keys;              /* 0x13d337's, or 0xd72b524d */
            int8_t mouse_dx, mouse_dy, queued_key;
        };
    };
    union {
        uint8_t bits[2];
        uint16_t team_slots;
    };
} netframe_t;
#pragma pack()
STATIC_ASSERT(netframe_t_size, sizeof(netframe_t) == 0xd);
STATIC_ASSERT(netframe_t_bits, offsetof(netframe_t, bits) == 0xb);
/* 0x37fb28: a frame for each machine. The serial driver and 0x13d9c1 use the
 * second (0x37fb35) as the last frame taken. */
extern netframe_t net_frames[16];
/* 0x13c675, 0x13c6e0, 0x13c7c4, 0x13c883, 0x13c962, 0x13c9fb, 0x13cd7d,
 * 0x13d03c, 0x13d062 */
void net_serial_receive(void);
void net_serial_transmit(void);
void net_serial_hook_irq(int irq);
void net_serial_unhook_irq(void);
int net_frame_pack(const netframe_t *frame);
int net_frame_unpack(netframe_t *frame);
int net_serial_open(int port, int bits, int stop_bits, uint32_t parity,
               uint32_t baud, uint32_t clock, int irq, int fifo);
void net_serial_close(void);
void net_serial_dump_regs(void);

/* The network game's buffers, from 0x13d102: an IPX event control block, the
 * packet's header (IPX's) and a frame. 0x13dc31 makes 32 of them in DOS
 * memory. The driver clears in_use when it is done. in_use, completion and the
 * frame are volatile: the IPX driver writes them while the game polls (the
 * empty wait on in_use in 0x13d74d); the original reads completion again after
 * testing it, with no store between (0x13d7a8, 0x13da2b). */
#pragma pack(1)
typedef struct {
    uint8_t link[4], esr[4];
    volatile uint8_t in_use, completion;
    uint16_t socket;
    uint8_t workspace[16];
    uint8_t immediate[6];
    uint16_t fragments, fragment_offset, fragment_segment, fragment_size;
    uint16_t checksum, length;
    uint8_t control, type;
    uint8_t destination[10];            /* network (4), node (6) */
    uint16_t destination_socket;
    uint8_t source[10];
    uint16_t source_socket;
    volatile netframe_t frame;
} netbuffer_t;
#pragma pack()
STATIC_ASSERT(netbuffer_t_size, sizeof(netbuffer_t) == 0x55);
STATIC_ASSERT(netbuffer_t_source, offsetof(netbuffer_t, source) == 0x3c);
STATIC_ASSERT(netbuffer_t_frame, offsetof(netbuffer_t, frame) == 0x48);
extern netbuffer_t *net_ipx_buffers[32];
/* 0x13d4d3, 0x13d509, 0x13d526, 0x13d566, 0x13d5b0, 0x13d603, 0x13d640,
 * 0x13d68f; and 0x13d17a, 0x13d19d, 0x13d337 */
void input_clear_keys(void);
void net_keys_unpack(uint32_t keys);
uint32_t net_keys_pack(void);
void net_wait_start(int a, int b, int c);
void net_wait_end(void);
int net_time_seconds(void);
int net_time_hundredths(void);
void dpmi_real_int(int number, dpmiregs_t *real);
int net_ipx_is_sender(int buffer, int machine);
int net_address_compare(int a, int b);
void net_sort_machines(void);
/* 0x13d74d, 0x13d8f9, 0x13d9c1, 0x13d9f9, 0x13da2b, 0x13daf9, 0x13dc31,
 * 0x13dc89, 0x13dc93, 0x13dd67, 0x13ddf7, 0x13de2a, 0x13de64; and 0x13cc00,
 * which takes a frame from the serial port (not in C) */
int net_serial_recv_frame(netframe_t *frame);
void net_ipx_send_frame(int machine, netframe_t frame);
void net_ipx_listen(int buffer);
void net_serial_poll_frames(void);
int net_serial_poll_search(void);
void net_ipx_poll_frames(void);
int net_ipx_poll_search(void);
void net_ipx_alloc_buffers(void);
int net_ipx_free_buffers(void);
void net_ipx_get_address(void);
void net_ipx_open_socket(void);
void net_ipx_close_socket(void);
void net_clear_frames(void);
char *net_info_get_value(const char *text, const char *key);
/* 0x13ded3, 0x13df69, 0x13e1ca, 0x13e283, 0x13e2fd, 0x13e372, 0x13e555,
 * 0x13e7b1, 0x13ea65, 0x13ed16; and of the serial port's, not in C: 0x13c8d3,
 * which puts a byte in the ring to send, 0x13c926, which takes one received or
 * returns -1, and 0x13caee, which sends a frame */
int net_serial_put_byte(uint8_t byte);
int net_serial_get_byte(void);
void net_serial_send_frame(const netframe_t *frame);
void net_modem_dial(void);
void net_serial_find_machine(void);
void net_start(void);
void net_stop(void);
/* 0x13ee11, 0x13ee5d, 0x13ee81, 0x13eeca, 0x13ef86, 0x13efc4, 0x13efe5,
 * 0x13f201, 0x13f225, 0x13f38f */
uint32_t net_least_frame_number(void);
void net_check_abort_keys(void);
void game_abort_exit(void);
void net_wait_for_others(void);
void net_set_team_slot(int machine, int slot, int team);
int net_get_team_slot(int machine, int slot);
void net_assign_teams(void);
int msg_char_allowed(char c);
void msg_net_receive(void);
void msg_strip_draw(const char *text);
/* 0x13f3e3 */
void msg_net_compose(void);
/* 0x1163b7 takes the oldest of the keys queued, 0 for none; 0x1163e2 queues
 * one. */
uint8_t input_get_kbd_key(void);
void input_put_kbd_key(uint8_t key);
/* 0x116379: hands a key to its entry of the table at 0x16f62c. */
void input_put_key(uint8_t key);
/* 0x13f8b9, 0x13fcba, 0x13fd6a */
void net_tick(void);
void net_apply_frame(void);
int net_seed_or(int value);
/* 0x14a122: copies an 8x8 picture from a source 480 bytes wide to one 640
 * wide (not in C). */
void gfx_copy_glyph8(const uint8_t *src, uint8_t *dst);
/* 0x26def0: the 8-wide font, from the space on. */
extern uint8_t gfx_font8[];
/* 0x37bda0: the strip a net message scrolls through, 640 bytes a row; the text
 * is drawn at 0x37d6a0, 10 rows down. 0x172929: the part of it shown, 0 for
 * none. */
extern uint8_t net_talk_strip[];
extern uint8_t *net_strip_shown;
void net_print_settings(void);
int net_read_netinfo(void);
int net_config_checksum(void);
void net_compare_config(void);
void net_print_machine(int machine);
void net_ipx_find_machines(void);

/* The network game's machines. 0x37fccc: how many there are. 0x37fbf8: their
 * addresses, a network's 4 bytes and a node's 6. 0x37f148: each one's place in
 * the order of the addresses. 0x37fcfc: which is first in it. 0x1727e8: the
 * socket. */
extern int32_t net_machine_count, net_first_machine;
extern uint8_t net_addresses[16][10];
extern int32_t net_machine_places[16];
extern int32_t net_socket;
/* 0x161b12 */
extern char net_text_newline[];
/* 0x37fcf4: set if machine 0 is first. 0x37f108: the machines in the order of
 * their addresses. */
extern int32_t net_machine0_first;
extern int32_t net_machine_order[16];
/* 0x1727b8, 0x1727bc: where the next byte to send goes and the next one the
 * UART is given from, in the ring at 0x37f1a8. volatile: network.c. */
extern volatile int32_t net_tx_head, net_tx_tail;
/* 0x171f73: the file of settings, or 0. */
extern char *file_settings_path;

#endif
