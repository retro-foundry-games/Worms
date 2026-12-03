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
    int32_t field_00;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    int32_t field_10;
    int32_t field_14;
    int32_t field_18;
} rec1c_t;
STATIC_ASSERT(rec1c_t_size, sizeof(rec1c_t) == 0x1c);

/* 40 bytes; 24 at 0x337182. Count: the loops at 0x13091b (end 0x3c0) and 0x130484. */
typedef struct {
    int32_t field_00;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    int32_t field_10;
    int32_t field_14;
    int32_t field_18;
    int32_t field_1c;
    int32_t field_20;
    int32_t field_24;
} rec28_t;
STATIC_ASSERT(rec28_t_size, sizeof(rec28_t) == 0x28);

/* 172 bytes; 16 at 0x337542. Count: 0x12ca67. 4 teams of 4. The name is
   inferred, and so are: field_18/field_1c position in 1/512 pixel (x, y),
   field_54 name length, field_64 energy. */
typedef struct {
    int32_t field_00;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    int32_t field_10;
    int32_t field_14;
    int32_t field_18;
    int32_t field_1c;
    int32_t field_20;
    int32_t field_24;
    int32_t field_28;
    int32_t field_2c;
    int32_t field_30;
    int32_t field_34;
    int32_t field_38;
    int32_t field_3c;
    int32_t field_40;
    int32_t field_44;
    int32_t field_48;
    int32_t field_4c;
    int32_t field_50;
    int32_t field_54;
    int32_t field_58;
    int32_t field_5c;
    int32_t field_60;
    int32_t field_64;
    int32_t field_68;
    int32_t field_6c;
    int32_t field_70;
    int32_t field_74;
    int32_t field_78;
    int32_t field_7c;
    int32_t field_80;
    int32_t field_84;
    int32_t field_88;
    int32_t field_8c;
    int32_t field_90;
    int32_t field_94;
    int32_t field_98;
    int32_t field_9c;
    int32_t field_a0;
    uint8_t *field_a4;     /* sprite data: set to 0x201db0 by 0x113635 */
    uint8_t *field_a8;
} worm_t;
STATIC_ASSERT(worm_t_size, sizeof(worm_t) == 0xac);

/* 12 bytes; 4 at 0x338002. Count: 0x110456. */
typedef struct {
    int32_t field_00;
    int32_t field_04;
    int32_t field_08;
} rec0c_t;
STATIC_ASSERT(rec0c_t_size, sizeof(rec0c_t) == 0x0c);

/* 36 bytes; 9 at 0x338032 and 2 at 0x338176 (only the first is seen in use).
 * The counts are inferred from where the next array starts. */
typedef struct {
    int32_t field_00;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    int32_t field_10;
    int32_t field_14;
    uint8_t *field_18;     /* a picture */
    int32_t field_1c;
    int32_t field_20;
} rec24_t;
STATIC_ASSERT(rec24_t_size, sizeof(rec24_t) == 0x24);

/* 36 bytes; 5 at 0x3381be, which 0x12f422, 0x131c49, 0x131f32 and 0x113985's
 * clearing index from 0x3381be: what is dropped for the worms to collect
 * (crates, inferred from 0x131c49's message). */
typedef struct {
    int32_t field_00;                   /* x in 1/512 pixel; 0: not in use */
    int32_t field_04;                   /* y */
    int32_t field_08;                   /* added to x each tick */
    int32_t field_0c;                   /* added to y each tick */
    int32_t field_10;
    int32_t field_14;                   /* 0 to 23: its place in the tables of
                                           what it holds */
    int32_t field_18;                   /* where in dat_2addb0 the picture under
                                           it was saved from; 0: not drawn there */
    int32_t field_1c;
    int32_t field_20;
} crate_t;
STATIC_ASSERT(crate_t_size, sizeof(crate_t) == 0x24);

/* 32 bytes; 32 at 0x3383d2. Count: the searches at 0x130eeb and 0x130f56. */
typedef struct {
    int32_t field_00;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    int32_t field_10;
    int32_t field_14;
    int32_t field_18;
    int32_t field_1c;
} rec20_t;
STATIC_ASSERT(rec20_t_size, sizeof(rec20_t) == 0x20);

/* 44 bytes; 1 at 0x3387d2. Indexed by 0x2c; one element fits before 0x3387fe. */
typedef struct {
    int32_t field_00;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    int32_t field_10;
    int32_t field_14;
    int32_t field_18;
    int32_t field_1c;
    int32_t field_20;
    int32_t field_24;
    uint8_t *field_28;                  /* a picture */
} rec2c_t;
STATIC_ASSERT(rec2c_t_size, sizeof(rec2c_t) == 0x2c);

/* 24 bytes; 8 at 0x3387fe. Count: the search at 0x12b358. */
typedef struct {
    int32_t field_00;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    int32_t field_10;
    int32_t field_14;
} rec18_t;
STATIC_ASSERT(rec18_t_size, sizeof(rec18_t) == 0x18);

/* The game state: 0x1b4e bytes that 0x11041d and 0x110437 copy whole.
   The comment on a member is its address in the live copy. */
typedef struct {
    rec1c_t field_0000[10];             /* 0x33706a */
    rec28_t field_0118[24];             /* 0x337182 */
    worm_t field_04d8[16];              /* 0x337542 */
    rec0c_t field_0f98[4];              /* 0x338002 */
    rec24_t field_0fc8[9];              /* 0x338032 */
    rec24_t field_110c[2];              /* 0x338176 */
    crate_t field_1154[5];              /* 0x3381be */
    int32_t field_1208[4 * 22];          /* 0x338272: [team * 22 + weapon], meaning inferred */
    rec20_t field_1368[32];             /* 0x3383d2 */
    rec2c_t field_1768[1];              /* 0x3387d2 */
    rec18_t field_1794[8];              /* 0x3387fe */
    uint8_t gap_1854[4];                /* 0x3388be */
    int32_t field_1858;                 /* 0x3388c2 */
    int32_t field_185c;                 /* 0x3388c6 */
    int32_t field_1860;                 /* 0x3388ca */
    uint16_t field_1864;                /* 0x3388ce: mask for the cell map; unsigned: every load zero-extends */
    int32_t field_1866;                 /* 0x3388d0 */
    int32_t field_186a;                 /* 0x3388d4 */
    int32_t field_186e;                 /* 0x3388d8 */
    int32_t field_1872;                 /* 0x3388dc */
    int32_t field_1876;                 /* 0x3388e0: worm index, inferred */
    int32_t field_187a;                 /* 0x3388e4 */
    int32_t field_187e;                 /* 0x3388e8 */
    int32_t field_1882;                 /* 0x3388ec */
    int32_t field_1886;                 /* 0x3388f0 */
    int32_t field_188a;                 /* 0x3388f4 */
    int32_t field_188e;                 /* 0x3388f8 */
    int32_t field_1892;                 /* 0x3388fc */
    int32_t field_1896;                 /* 0x338900 */
    int32_t field_189a;                 /* 0x338904 */
    int32_t field_189e;                 /* 0x338908 */
    int32_t field_18a2;                 /* 0x33890c */
    int32_t field_18a6;                 /* 0x338910 */
    int32_t field_18aa;                 /* 0x338914 */
    int32_t field_18ae;                 /* 0x338918 */
    int32_t field_18b2;                 /* 0x33891c */
    int32_t field_18b6;                 /* 0x338920 */
    int32_t field_18ba;                 /* 0x338924 */
    int32_t field_18be;                 /* 0x338928 */
    int32_t field_18c2;                 /* 0x33892c */
    int32_t field_18c6;                 /* 0x338930 */
    int32_t field_18ca;                 /* 0x338934 */
    int32_t field_18ce;                 /* 0x338938 */
    int32_t field_18d2;                 /* 0x33893c */
    int32_t field_18d6;                 /* 0x338940 */
    int32_t field_18da;                 /* 0x338944 */
    int32_t field_18de;                 /* 0x338948 */
    int32_t field_18e2;                 /* 0x33894c */
    int32_t field_18e6;                 /* 0x338950 */
    int32_t field_18ea;                 /* 0x338954 */
    int32_t field_18ee;                 /* 0x338958 */
    int32_t field_18f2;                 /* 0x33895c */
    uint8_t *field_18f6;                /* 0x338960: a picture */
    int32_t field_18fa;                 /* 0x338964 */
    int32_t field_18fe;                 /* 0x338968 */
    int32_t field_1902;                 /* 0x33896c */
    int32_t field_1906;                 /* 0x338970 */
    int32_t field_190a;                 /* 0x338974 */
    int32_t field_190e;                 /* 0x338978 */
    int32_t field_1912;                 /* 0x33897c */
    int32_t field_1916;                 /* 0x338980 */
    int32_t field_191a;                 /* 0x338984 */
    int32_t field_191e;                 /* 0x338988 */
    int32_t field_1922;                 /* 0x33898c */
    int32_t field_1926;                 /* 0x338990 */
    int32_t field_192a;                 /* 0x338994 */
    int32_t field_192e;                 /* 0x338998 */
    int32_t field_1932;                 /* 0x33899c */
    int32_t field_1936;                 /* 0x3389a0 */
    int32_t field_193a;                 /* 0x3389a4 */
    int32_t field_193e;                 /* 0x3389a8 */
    int32_t field_1942;                 /* 0x3389ac */
    int32_t field_1946;                 /* 0x3389b0 */
    int32_t field_194a;                 /* 0x3389b4 */
    int32_t field_194e;                 /* 0x3389b8 */
    int32_t field_1952;                 /* 0x3389bc */
    int32_t field_1956;                 /* 0x3389c0 */
    int32_t field_195a;                 /* 0x3389c4 */
    int32_t field_195e;                 /* 0x3389c8 */
    int32_t field_1962;                 /* 0x3389cc */
    int32_t field_1966;                 /* 0x3389d0 */
    int32_t field_196a;                 /* 0x3389d4 */
    int32_t field_196e;                 /* 0x3389d8 */
    int32_t field_1972;                 /* 0x3389dc */
    int32_t field_1976;                 /* 0x3389e0 */
    int32_t field_197a;                 /* 0x3389e4 */
    int32_t field_197e;                 /* 0x3389e8 */
    char *field_1982;                   /* 0x3389ec: text of the chosen weapon, inferred */
    int32_t field_1986;                 /* 0x3389f0 */
    int32_t field_198a;                 /* 0x3389f4 */
    int32_t field_198e;                 /* 0x3389f8 */
    int32_t field_1992;                 /* 0x3389fc */
    int32_t field_1996;                 /* 0x338a00 */
    int32_t field_199a;                 /* 0x338a04 */
    int32_t field_199e;                 /* 0x338a08 */
    int32_t field_19a2;                 /* 0x338a0c */
    int32_t field_19a6;                 /* 0x338a10 */
    int32_t field_19aa;                 /* 0x338a14 */
    int32_t field_19ae;                 /* 0x338a18 */
    int32_t field_19b2;                 /* 0x338a1c */
    int32_t field_19b6;                 /* 0x338a20 */
    int32_t field_19ba;                 /* 0x338a24 */
    int32_t field_19be;                 /* 0x338a28 */
    int32_t field_19c2;                 /* 0x338a2c */
    int32_t field_19c6;                 /* 0x338a30 */
    int32_t field_19ca;                 /* 0x338a34 */
    int32_t field_19ce;                 /* 0x338a38 */
    int32_t field_19d2;                 /* 0x338a3c */
    int32_t field_19d6;                 /* 0x338a40 */
    int32_t field_19da;                 /* 0x338a44 */
    int32_t field_19de;                 /* 0x338a48 */
    int32_t field_19e2[4];              /* 0x338a4c */
    int32_t field_19f2;                 /* 0x338a5c */
    int32_t field_19f6;                 /* 0x338a60 */
    int32_t field_19fa;                 /* 0x338a64 */
    int32_t field_19fe;                 /* 0x338a68 */
    int32_t field_1a02;                 /* 0x338a6c */
    int32_t field_1a06;                 /* 0x338a70 */
    int32_t field_1a0a;                 /* 0x338a74 */
    int32_t field_1a0e;                 /* 0x338a78 */
    int32_t field_1a12;                 /* 0x338a7c */
    int32_t field_1a16;                 /* 0x338a80 */
    int32_t field_1a1a;                 /* 0x338a84 */
    int32_t field_1a1e;                 /* 0x338a88 */
    int32_t field_1a22;                 /* 0x338a8c */
    int32_t field_1a26;                 /* 0x338a90 */
    int32_t field_1a2a;                 /* 0x338a94 */
    int32_t field_1a2e;                 /* 0x338a98 */
    int32_t field_1a32;                 /* 0x338a9c */
    int32_t field_1a36;                 /* 0x338aa0 */
    int32_t field_1a3a;                 /* 0x338aa4 */
    int32_t field_1a3e;                 /* 0x338aa8 */
    int32_t field_1a42;                 /* 0x338aac */
    int32_t field_1a46;                 /* 0x338ab0 */
    int32_t field_1a4a;                 /* 0x338ab4 */
    int32_t field_1a4e;                 /* 0x338ab8 */
    int32_t field_1a52;                 /* 0x338abc */
    int32_t field_1a56;                 /* 0x338ac0 */
    int32_t field_1a5a;                 /* 0x338ac4 */
    int32_t field_1a5e;                 /* 0x338ac8 */
    int32_t field_1a62;                 /* 0x338acc */
    int32_t field_1a66;                 /* 0x338ad0 */
    int32_t field_1a6a;                 /* 0x338ad4 */
    int32_t field_1a6e;                 /* 0x338ad8 */
    int32_t field_1a72;                 /* 0x338adc */
    int32_t field_1a76;                 /* 0x338ae0 */
    int32_t field_1a7a;                 /* 0x338ae4 */
    int32_t field_1a7e;                 /* 0x338ae8 */
    int32_t field_1a82;                 /* 0x338aec */
    int32_t field_1a86;                 /* 0x338af0 */
    int32_t field_1a8a;                 /* 0x338af4 */
    int32_t field_1a8e;                 /* 0x338af8 */
    int32_t field_1a92;                 /* 0x338afc */
    int32_t field_1a96;                 /* 0x338b00 */
    int32_t field_1a9a;                 /* 0x338b04 */
    int32_t field_1a9e;                 /* 0x338b08 */
    int32_t field_1aa2;                 /* 0x338b0c */
    int32_t field_1aa6;                 /* 0x338b10 */
    int32_t field_1aaa;                 /* 0x338b14 */
    int32_t field_1aae;                 /* 0x338b18 */
    int32_t field_1ab2;                 /* 0x338b1c */
    int32_t field_1ab6;                 /* 0x338b20 */
    int32_t field_1aba;                 /* 0x338b24 */
    int32_t field_1abe;                 /* 0x338b28 */
    int32_t field_1ac2;                 /* 0x338b2c */
    int32_t field_1ac6;                 /* 0x338b30 */
    int32_t field_1aca;                 /* 0x338b34 */
    int32_t field_1ace;                 /* 0x338b38 */
    int32_t field_1ad2;                 /* 0x338b3c */
    int32_t field_1ad6;                 /* 0x338b40 */
    int32_t field_1ada;                 /* 0x338b44 */
    int32_t field_1ade;                 /* 0x338b48 */
    uint8_t gap_1ae2[12];               /* 0x338b4c */
    int32_t field_1aee;                 /* 0x338b58 */
    int32_t field_1af2[4];              /* 0x338b5c */
    int32_t field_1b02;                 /* 0x338b6c */
    int32_t field_1b06;                 /* 0x338b70 */
    int32_t field_1b0a;                 /* 0x338b74 */
    int32_t field_1b0e;                 /* 0x338b78 */
    int32_t field_1b12;                 /* 0x338b7c */
    int32_t field_1b16;                 /* 0x338b80 */
    uint32_t field_1b1a;                /* 0x338b84: unsigned: compared with jbe/ja */
    int32_t field_1b1e;                 /* 0x338b88 */
    int32_t field_1b22;                 /* 0x338b8c */
    int32_t field_1b26;                 /* 0x338b90 */
    int32_t field_1b2a;                 /* 0x338b94 */
    int32_t field_1b2e;                 /* 0x338b98 */
    int32_t field_1b32;                 /* 0x338b9c */
    int32_t field_1b36;                 /* 0x338ba0 */
    int32_t field_1b3a;                 /* 0x338ba4 */
    int32_t field_1b3e;                 /* 0x338ba8 */
    int32_t field_1b42;                 /* 0x338bac */
    int32_t field_1b46;                 /* 0x338bb0 */
    int32_t field_1b4a;                 /* 0x338bb4 */
} state_t;

STATIC_ASSERT(state_0000, offsetof(state_t, field_0000) == 0x0000);
STATIC_ASSERT(state_0118, offsetof(state_t, field_0118) == 0x0118);
STATIC_ASSERT(state_04d8, offsetof(state_t, field_04d8) == 0x04d8);
STATIC_ASSERT(state_0f98, offsetof(state_t, field_0f98) == 0x0f98);
STATIC_ASSERT(state_0fc8, offsetof(state_t, field_0fc8) == 0x0fc8);
STATIC_ASSERT(state_110c, offsetof(state_t, field_110c) == 0x110c);
STATIC_ASSERT(state_1154, offsetof(state_t, field_1154) == 0x1154);
STATIC_ASSERT(state_1208, offsetof(state_t, field_1208) == 0x1208);
STATIC_ASSERT(state_1368, offsetof(state_t, field_1368) == 0x1368);
STATIC_ASSERT(state_1768, offsetof(state_t, field_1768) == 0x1768);
STATIC_ASSERT(state_1794, offsetof(state_t, field_1794) == 0x1794);
STATIC_ASSERT(state_1864, offsetof(state_t, field_1864) == 0x1864);
STATIC_ASSERT(state_1866, offsetof(state_t, field_1866) == 0x1866);
STATIC_ASSERT(state_1876, offsetof(state_t, field_1876) == 0x1876);
STATIC_ASSERT(state_19e2, offsetof(state_t, field_19e2) == 0x19e2);
STATIC_ASSERT(state_1af2, offsetof(state_t, field_1af2) == 0x1af2);
STATIC_ASSERT(state_1b1a, offsetof(state_t, field_1b1a) == 0x1b1a);
STATIC_ASSERT(state_1b4a, offsetof(state_t, field_1b4a) == 0x1b4a);
STATIC_ASSERT(state_size, sizeof(state_t) == 0x1b4e);

/* 18 bytes; 1024 at 0x1d0f50 (0x11041d clears them): particles. 0x12e692 and
 * 0x13020c take them in eight sets of 128, one for each of dat_1fd090. */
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
    int32_t field_14;                   /* dat_172258 when it was made */
} rec35a9b0_t;
STATIC_ASSERT(rec35a9b0_t_size, sizeof(rec35a9b0_t) == 0x18);

#pragma pack()
/* The live game state, and the copy kept for the replay (use inferred). */
/* 0x33551c */
extern state_t dat_33551c;
/* 0x33706a */
extern state_t dat_33706a;

/* One per team; the meaning is inferred. */
typedef struct {
    int32_t field_00;
    int32_t field_04;
    int32_t field_08;
} rec16dcff_t;
STATIC_ASSERT(rec16dcff_t_size, sizeof(rec16dcff_t) == 0x0c);

/* Globals more than one unit uses. */

/* 0x16dcc3 */
extern int32_t dat_16dcc3;
/* 0x16dccb */
extern int32_t dat_16dccb;
/* 0x16dcef: one per team, inferred */
extern int32_t dat_16dcef[4];
/* 0x16dcff */
extern rec16dcff_t dat_16dcff[4];
/* 0x16df3a: the 16 worm names, 16 bytes each, indexed flat (0x1119dd holds a
   name's offset apart from the array). */
extern uint8_t dat_16df3a[16 * 16];
/* 0x17278c */
extern int32_t dat_17278c;
/* 0x175390 */
extern uint8_t dat_175390[];
/* 0x23f1b0 */
extern uint8_t dat_23f1b0[];
/* 0x25b2f0: 200 lines of 320 pixels, which 0x11017c clears whole. */
extern uint8_t dat_25b2f0[64000];
/* 0x2ac1f0 */
extern uint8_t dat_2ac1f0[];
/* 0x3354d0 */
extern int32_t dat_3354d0;
/* 0x335510 */
extern int32_t dat_335510;

/* 0x1642f9, 0x164322, 0x16434b: three lines of 41 characters, the prompt for a
 * landscape's code, the line showing the code of one generated and a third;
 * the code is at column 26 of each. */
extern char dat_1642f9[41], dat_164322[41], dat_16434b[41];
/* 0x164374: weapon text lines */
extern char dat_164374[25][41];
/* 0x16dcd3 */
extern int32_t dat_16dcd3;
/* 0x16f37c */
extern int32_t dat_16f37c;
/* 0x16f3a4 */
extern int32_t dat_16f3a4;
/* 0x3354e4 */
extern int32_t dat_3354e4;
/* 0x3354fc */
extern int32_t dat_3354fc;
/* 0x33550c */
extern int32_t dat_33550c;

/* 0x16dd2f */
extern int32_t dat_16dd2f;
/* 0x16dd37 */
extern int32_t dat_16dd37;
/* 0x16f390 */
extern int32_t dat_16f390;
/* 0x16f3a8 */
extern int32_t dat_16f3a8;
/* 0x1719cc */
extern int32_t dat_1719cc;
/* 0x201db0: 320-wide graphics */
extern uint8_t dat_201db0[784][320];
/* 0x26edf0: the same with every 16 pixels mirrored. */
extern uint8_t dat_26edf0[784][320];

/* 0x16dd73 */
extern int32_t dat_16dd73;
/* 0x16dd33 */
extern int32_t dat_16dd33;
/* 0x16dd3f */
extern int32_t dat_16dd3f;
/* 0x16dd6b */
extern int32_t dat_16dd6b;
/* 0x16dd4b */
extern int32_t dat_16dd4b;
/* 0x16dda7 */
extern int32_t dat_16dda7;
/* 0x17206b */
extern int32_t dat_17206b;
/* 0x3354bc */
extern char dat_3354bc[];
/* 0x3354dc */
extern int32_t dat_3354dc;

/* An entry of the weapon panel, two pages of 12 at 0x16f3b4. The names are
   inferred. */
typedef struct {
    char *text;
    void (*select)(void);
    int32_t icon;          /* offset of its picture, none if negative */
    int32_t field_0c;
    int32_t weapon;        /* -1 if it is not a weapon */
} panel_entry_t;
STATIC_ASSERT(panel_entry_t_size, sizeof(panel_entry_t) == 0x14);
/* 0x16f3b4 */
extern panel_entry_t dat_16f3b4[];

/* 0x16dcdb */
extern int32_t dat_16dcdb;
/* 0x16dd43: the weapon panel is open, inferred */
extern int32_t dat_16dd43;
/* 0x16dd47: the panel's slide speed, inferred */
extern int32_t dat_16dd47;
/* 0x16dd4f */
extern int32_t dat_16dd4f;
/* 0x16dd63 */
extern int32_t dat_16dd63;
/* 0x1719dc: 0x1103a0 plays no film while this is 0. The first of the three
 * switches of 0x122a31; the others are dat_335510 and dat_171bac. */
extern int32_t dat_1719dc;
/* 0x16f6fc */
extern int32_t dat_16f6fc;
/* 0x3354b8 */
extern int32_t dat_3354b8;
/* 0x3354d8 */
extern int32_t dat_3354d8;
/* 0x3354e0 */
extern int32_t dat_3354e0;

/* 0x16dd57: the panel pointer, in quarter pixels, inferred */
extern int32_t dat_16dd57;
/* 0x16dd5b */
extern int32_t dat_16dd5b;
/* 0x16dd67 */
extern int32_t dat_16dd67;
/* 0x16ddaf */
extern int32_t dat_16ddaf;
/* 0x2430b0 */
extern uint8_t dat_2430b0[];
/* 0x3350b0 */
extern uint8_t dat_3350b0[];
/* 0x3354f0 */
extern int32_t dat_3354f0;
/* 0x3354f4 */
extern int32_t dat_3354f4;
/* 0x335504 */
extern int32_t dat_335504;
/* 0x335508 */
extern int32_t dat_335508;
/* 0x335514 */
extern int32_t dat_335514;

/* 0x1c5150: the message strip, 40 lines of 320 pixels filled whole. A message
 * is drawn into its second half, from line 20, and shown from two lines for
 * every 512 of dat_33550c on. */
extern uint8_t dat_1c5150[12800];
/* 0x1c8350: each worm's name and energy, drawn three worms to every 12 lines
 * of 320 pixels. */
extern uint8_t dat_1c8350[];

/* 0x16dcb3 */
extern int32_t dat_16dcb3;
/* 0x16dcbb */
extern int32_t dat_16dcbb;
/* 0x16dcbf */
extern int32_t dat_16dcbf;
/* 0x16f628: the CD's path from the environment */
extern char *dat_16f628;
/* 0x1719c0 */
extern int32_t dat_1719c0;
/* 0x1727f8 */
extern int32_t dat_1727f8;
/* 0x1727fc: set when NETINFO has a serial port's setting (0x13df69). */
extern int32_t dat_1727fc;

/* 0x122f40: whether the file can be opened for reading. */
int sub_122f40(const char *name);

/* 0x16f698, 0x16f69c: added to the row of the layer behind the landscape and
   of the one behind that (use of the layers inferred). */
extern int32_t dat_16f698, dat_16f69c;
/* 0x243fb0: the water's frames (unit_116d51.c). */
extern uint8_t dat_243fb0[];
/* 0x2addb0: the landscape, 960 wide. */
extern uint8_t dat_2addb0[];
/* 0x30c8b0, 0x320cb0: the two layers behind it, 324 wide. */
extern uint8_t dat_30c8b0[], dat_320cb0[];

/* 0x16f6c8: what 0x12acc2 is to do, inferred */
extern int32_t dat_16f6c8;

/* 0x16419e, 0x1641c7: messages */
extern char dat_16419e[], dat_1641c7[];
/* 0x16f6b4, 0x16f6b8 */
extern int32_t dat_16f6b4, dat_16f6b8;
/* 0x172250 */
extern int32_t dat_172250;

/* 0x16dcc7, 0x16dcdf, 0x16dd6f */
extern int32_t dat_16dcc7, dat_16dcdf, dat_16dd6f;
/* 0x16f6b0-0x16f6cc */
extern int32_t dat_16f6b0, dat_16f6bc, dat_16f6c0, dat_16f6c4, dat_16f6cc;
/* 0x171b68, 0x171b6c, 0x171b70 */
extern int32_t dat_171b68, dat_171b6c, dat_171b70;
/* 0x171b7c, 0x171b80, 0x171b8c: more of the second page of the options. */
extern int32_t dat_171b7c, dat_171b80, dat_171b8c;
/* 0x335518 */
extern int32_t dat_335518;

/* 0x196350: the cell map, one cell to 2x2 pixels of the landscape. */
extern uint16_t dat_196350[][480];

/* 0x16f6d0 */
extern int32_t dat_16f6d0;

/* Functions more than one unit uses. */

/* 0x110456 */
void sub_110456(void);
/* 0x111245 */
void sub_111245(int c, uint8_t *dst, const uint8_t *font);
/* 0x11162c */
void sub_11162c(int y);
/* 0x112282 */
void sub_112282(void);
/* 0x1123b8 */
void sub_1123b8(uint8_t *dst, int pitch);
/* 0x1126f3 */
void sub_1126f3(void);
/* 0x112857 */
void sub_112857(void);
/* 0x112904 */
void sub_112904(void);
/* 0x1129b6: it reads no argument, but 0x122bda and 0x122fd2 pass dat_335510,
 * so it has no prototype here. */
void sub_1129b6();
/* 0x112a53 */
void sub_112a53(char *text, int weapon);
/* 0x116a7f */
void sub_116a7f(int mode);
/* 0x118117 */
void sub_118117(const uint8_t *src, uint8_t *dst, int x, int y, int width,
                int height, int src_pitch, int dst_pitch);
/* 0x11a21b */
void sub_11a21b(char *text);
/* 0x13d102 */
void sub_13d102(void);
/* 0x13d13e */
void sub_13d13e(void);
/* 0x111915 */
void sub_111915(const char *text, uint8_t *dst);
/* 0x11147f */
void sub_11147f(void);
/* 0x11158f */
void sub_11158f(void);
/* 0x111c5c */
void sub_111c5c(void);
/* 0x11267e */
void sub_11267e(void);
/* 0x112e3c */
void sub_112e3c(int seed);
/* 0x113137 */
void sub_113137(void);
/* 0x11319f */
void sub_11319f(void);
/* 0x1131b2 */
void sub_1131b2(char *name);
/* 0x1169c7 */
void sub_1169c7(void);
/* 0x11870d */
void sub_11870d(void);
/* 0x128021 */
int sub_128021(int low, int high);
/* 0x110010 */
void sub_110010(int from, int to);
/* 0x110fe9 */
void sub_110fe9(void);
/* 0x113f98 */
void sub_113f98(void);
/* 0x128055 */
int sub_128055(const char *text);
/* 0x147572 */
void sub_147572(const uint8_t *src, uint8_t *dst, int width, int height);
/* 0x110096 */
void sub_110096(int track, int level);
/* 0x1110f9 */
void sub_1110f9(void);
/* 0x1124be */
void sub_1124be(void);
/* 0x114737 */
void sub_114737(void);
/* 0x114847 */
void sub_114847(void);
/* 0x114ae1 */
void sub_114ae1(void);
/* 0x114c65 */
void sub_114c65(void);
/* 0x114f76 */
void sub_114f76(int y);
/* 0x11115c */
void sub_11115c(void);
/* 0x11118a */
void sub_11118a(void);
/* 0x111dc5 */
void sub_111dc5(const uint8_t *src, uint8_t *dst);
/* 0x111fc8 */
void sub_111fc8(void);
/* 0x1125a1 */
void sub_1125a1(const uint8_t *src, uint8_t *dst);
/* 0x113c99 */
void sub_113c99(void);
/* 0x113f55 */
void sub_113f55(void);
/* 0x114a32 */
void sub_114a32(void);
/* 0x114c24 */
void sub_114c24(void);
/* 0x1150fc */
void sub_1150fc(void);
/* 0x1151c1 */
void sub_1151c1(void);
/* 0x11524c */
void sub_11524c(void);
/* 0x1152d1 */
void sub_1152d1(void);
/* 0x11666b */
int sub_11666b(const char *name, void *dst);
/* 0x120718 */
void sub_120718(int arg);
/* 0x110477 */
void sub_110477(void);
/* 0x112d10 */
void sub_112d10(void);
/* 0x113216 */
void sub_113216(void);
/* 0x113934 */
void sub_113934(void);
/* 0x11103b */
void sub_11103b(void);
/* 0x113b27 */
void sub_113b27(void);
/* 0x113b8e */
void sub_113b8e(void);
/* 0x113daa */
void sub_113daa(void);
/* 0x1140ee: the argument, dat_16dd2f at both calls, is not read */
void sub_1140ee(int seed);
/* 0x11561e */
void sub_11561e(void);
/* 0x1152a7 */
void sub_1152a7(void);
/* 0x1155ee */
void sub_1155ee(void);
/* 0x1157b1 */
void sub_1157b1(void);
/* 0x117a77 */
void sub_117a77(const uint8_t *src, uint8_t *dst, int x, int y, int width,
                int height);
/* 0x117cb7 */
void sub_117cb7(void);
/* 0x117de8 */
void sub_117de8(void);
/* 0x117e20 */
void sub_117e20(void);
/* 0x117f9d */
void sub_117f9d(void);
/* 0x118053 */
void sub_118053(const uint8_t *src, uint8_t *dst);
/* 0x118076 */
void sub_118076(void *sprite, int x, int y, int width, int height);
/* 0x1180c2 */
void sub_1180c2(void);
/* 0x11825b */
void sub_11825b(void);
/* 0x1182c7 */
void sub_1182c7(void);
/* 0x1182e5 */
void sub_1182e5(void);
/* 0x118323 */
void sub_118323(void);
/* 0x118357 */
int sub_118357(int worm);
/* 0x112a5e */
void sub_112a5e(void);
/* 0x114817 */
void sub_114817(void);
/* 0x1183b9 */
int sub_1183b9(int x);
/* 0x118413 */
void sub_118413(void);
/* 0x11849f */
void sub_11849f(int worm);
/* 0x11862a */
void sub_11862a(void);
/* 0x118897 */
int sub_118897(int team);
/* 0x1188e8 */
void sub_1188e8(void);
/* 0x118975 */
void sub_118975(void);
/* 0x118a3e */
int sub_118a3e(void);
/* 0x118ac6 */
void sub_118ac6(void);
/* 0x16f6a0: one per team. */
extern int32_t dat_16f6a0[4];
/* 0x111989: queues a message; it does not read its second argument, for which
 * 0x11a30c passes the second half of dat_1c5150. */
void sub_111989(char *text, uint8_t *unused, int n, int time);
/* 0x11a30c: calls 0x111989 with these unless dat_17278c is set */
void sub_11a30c(char *text, int n, int time);
/* 0x129dd7 */
void sub_129dd7(void);
/* 0x13b472: plays a sound */
void sub_13b472(int sound, int pan, int volume, int worm);
/* 0x1144c0 */
void sub_1144c0(void);
/* 0x11451c */
void sub_11451c(void);
/* 0x114578 */
void sub_114578(void);
/* 0x118b57 */
void sub_118b57(void);
/* 0x118bed */
void sub_118bed(void);
/* 0x118e53 */
void sub_118e53(void);
/* 0x119182 */
void sub_119182(void);
/* 0x11941c */
void sub_11941c(void);
/* 0x119612 */
void sub_119612(void);
/* 0x119661 */
void sub_119661(void);
/* 0x11969a */
void sub_11969a(void);
/* 0x1197ab */
void sub_1197ab(void);
/* 0x1197ed */
int sub_1197ed(void);
/* 0x11994a */
void sub_11994a(void);
/* 0x11a326 */
void sub_11a326(const char *text);
/* 0x11a349 */
void sub_11a349(char *text);
/* 0x11a38d */
void sub_11a38d(int fuse, char *line, int column);
/* 0x11a3d5 */
void sub_11a3d5(int bounce, char *line, char *at);
/* 0x110065 */
void sub_110065(void);
/* 0x1103a0 */
void sub_1103a0(void);
/* 0x116086 */
void sub_116086(void);
/* 0x11628d */
void sub_11628d(void);
/* 0x11630c */
void sub_11630c(void);
/* 0x11632f */
void sub_11632f(void);
/* 0x11634e */
uint8_t sub_11634e(void);
/* 0x116485 */
void sub_116485(void);
/* 0x1164ee */
void sub_1164ee(void);
/* 0x11655b */
int sub_11655b(const char *name);
/* 0x116590 */
int sub_116590(const char *name);
/* 0x116820 */
void sub_116820(void);
/* 0x11686a */
void sub_11686a(void);
/* 0x11690c */
void sub_11690c(void);
/* 0x11691b */
void sub_11691b(void);
/* 0x1169a1 */
void sub_1169a1(void);
/* 0x116cd4 */
void sub_116cd4(const char *pattern);
/* 0x11fc4a */
void sub_11fc4a(void);
/* 0x14a2e3 */
int sub_14a2e3(const char *fmt, ...);
/* 0x14a306 */
void sub_14a306(int status);

/* Declarations more than one translation unit uses. */
/* 0x16414c: "TIME'S UP!" */
extern char dat_16414c[];
/* 0x164175 */
extern char dat_164175[];
/* 0x16f692 */
extern int32_t dat_16f692;
/* 0x171cdc */
extern int32_t dat_171cdc;
/* 0x3354e8 */
extern int32_t dat_3354e8;
/* 0x335500 */
extern int32_t dat_335500;
/* 0x342bd8: the keys by scan code. */
extern uint8_t dat_342bd8[256];
/* 0x342cd8: the keys held, by scan code; the keyboard interrupt 0x116420
   writes them. */
extern volatile uint8_t dat_342cd8[256];
/* 0x342dd8: the landscape pictures' names, without their extensions. */
extern char dat_342dd8[256][8];
/* 0x3435e4: the tick counter the timer interrupt advances. */
extern volatile int32_t dat_3435e4;

/* Functions of unit_1183b9.c and later units. */

/* 0x11aa26 */
void sub_11aa26(void);
/* 0x11b1ae */
void sub_11b1ae(int worm);
/* 0x11b566 */
void sub_11b566(int worm, int direction);
/* 0x11b6b2 */
void sub_11b6b2(void);
/* 0x11b8a1 */
void sub_11b8a1(void);
/* 0x11bafe */
void sub_11bafe(void);
/* 0x11bd19 */
void sub_11bd19(void);
/* 0x11be4d */
void sub_11be4d(void);
/* 0x11beed */
void sub_11beed(void);
/* 0x12a374: asks the cell map and the landscape about a worm at (x, y) in
 * pixels, inferred. */
int sub_12a374(int worm, int x, int y);

/* 0x11c78b */
int sub_11c78b(int worm);
/* 0x11c928 */
void sub_11c928(int worm);
/* 0x11c95e */
void sub_11c95e(int worm);
/* 0x11c982 */
void sub_11c982(int worm);
/* 0x11c9b8 */
void sub_11c9b8(int worm);
/* 0x11ca06 */
void sub_11ca06(int worm);

/* 0x16ddb3: not aligned. */
extern int32_t dat_16ddb3;

/* 0x11da8d: puts the current weapon's aiming animation in field_08, by the
 * aim, inferred. */
int sub_11da8d(int worm);
/* 0x11dbf1 */
void sub_11dbf1(int n, int dx, int dy);
/* 0x11dddb */
void sub_11dddb(int n);
/* 0x11e41c */
void sub_11e41c(int worm);
/* 0x11e490 */
void sub_11e490(int worm, int n);
/* 0x11e6d6 */
void sub_11e6d6(int worm);
/* 0x11f494 */
void sub_11f494(int worm, int damage);
/* 0x12ba66 */
void sub_12ba66(int weapon);
/* 0x12d136 */
void sub_12d136(int arg);
/* 0x12d870: whether some worm is in a box, inferred; it leaves which in
 * field_18be. */
int sub_12d870(int x, int y, int width, int height);
/* 0x12f526 */
void sub_12f526(const uint8_t *src, uint8_t *dst, int x, int y, int width,
                int height, int src_pitch, int dst_pitch);

/* 0x172208 */
extern int32_t dat_172208;

/* 0x172254: with it set, 0x12d987 finds only the current worm. */
extern int32_t dat_172254;
/* 0x1d0f50 */
extern particle_t dat_1d0f50[1024];
/* 0x1fd090: which sets of particles are in use. */
extern int32_t dat_1fd090[8];
/* 0x1fd0b0: the four colours each of the 8 sets' particles are given, read
 * at set * 4 + n. */
extern int32_t dat_1fd0b0[8 * 4];

/* The routines of unit_12d870.c; 0x12d870 is above. */
int sub_12d987(int x, int y, int width, int height);
int sub_12da8b(int x, int y, int width, int height);
void sub_12db38(int n);
int sub_12dc03(int a, int b);
void sub_12dc2b(int n);
void sub_12def3(int x, int y, int direction);
void sub_12df80(void);

/* 0x172224 */
extern int32_t dat_172224;
/* 0x11a93d */
void sub_11a93d(void);
/* 0x12f20d: leaves what it found in field_1996. */
void sub_12f20d(int x, int y, int size);
/* 0x12f32a, 0x12f422: push what is within a square of size pixels. */
void sub_12f32a(int x, int y, int size);
void sub_12f422(int x, int y, int size);
/* 0x12f62b: takes up to four colours for a set from the landscape below
 * (x, y). */
void sub_12f62b(int x, int y, int set, int height);
/* 0x12f6c3, 0x12f760, 0x12f8e5: make a set's pieces, move the 16 from first
 * on and draw all of them. */
void sub_12f6c3(int x, int y, int set, int count);
int sub_12f760(int first);
void sub_12f8e5(void);
/* 0x131b10 */
void sub_131b10(int n);
extern rec35a9b0_t dat_35a9b0[128];
/* 0x35b5b0: which of the eight sets of dat_35a9b0 are in use. */
extern int32_t dat_35b5b0[8];
/* 0x171b88: with it 0, 0x12f6c3, 0x12f760 and 0x12f8e5 do nothing; an option
 * page turns it over. */
extern int32_t dat_171b88;
/* 0x17220c */
extern int32_t dat_17220c;
/* 0x12f9ca: makes the first count particles of a set at (x, y). */
void sub_12f9ca(int x, int y, int set, int count);
/* 0x12fa63: moves the 128 particles from first on; returns field_1b12. */
int sub_12fa63(int first);
/* 0x12fc28, 0x12fd0c, 0x12fdeb: what the entry n of field_1794 leaves, by its
 * size. */
void sub_12fc28(int n);
void sub_12fd0c(int n);
void sub_12fdeb(int n);
/* 0x12feca: the tick of the blasts and what they throw out. */
void sub_12feca(void);
/* 0x1303cb: draws the flashes of the entries of field_1794. */
void sub_1303cb(void);
/* 0x130479: puts an entry of field_0118 at (x, y), in 1/512 pixel. */
void sub_130479(int x, int y);
/* 0x1304ea, 0x130914: the tick of field_0118 and its drawing. */
void sub_1304ea(void);
void sub_130914(void);
/* 0x130989: the tick of field_0000. */
void sub_130989(void);
/* 0x130da9: draws field_0000. */
void sub_130da9(void);
/* 0x130edd: puts the two entries of field_1368 that a worm at (x, y) leaves,
 * inferred. */
void sub_130edd(int x, int y, int worm);
/* 0x130fef, 0x131253: the tick of field_1368 and its drawing. */
void sub_130fef(void);
void sub_131253(void);
/* 0x13131b: how a picture, width by height from the byte picture of sheet 736
 * on, would lie at (x, y) of the landscape: whether it touches something
 * solid. */
int sub_13131b(int width, int height, int picture, int x, int y);
/* 0x13148f: 0x12808b, for a part at (x, y) cut to 960 by 400. */
void sub_13148f(const uint8_t *src, int sx, int sy, int width, int height,
                uint8_t *dst, int x, int y);
/* 0x171b84: an option an option page turns over; with it set, 0x13131b
 * counts a place over 200 pixels from the current worm as touching. */
extern int32_t dat_171b84;
/* 0x171b9c: an option, 0 to 4; with it set, 0x1304ea gives what a worm
 * touches a delay. */
extern int32_t dat_171b9c;
/* 0x13009b and 0x13020c: a shot's end; solid is whether the landscape is, at
 * the pixel hit. */
void sub_13009b(int x, int y, int speed_x, int speed_y, int solid);
void sub_13020c(int x, int y, int speed_x, int speed_y, int solid);
/* 0x1327ba */
void sub_1327ba(void);
/* 0x13956d: while the computer plays at dat_1726d8 0 and its weapon is 0: once
 * dat_35b940 has run out, gives the pixel (*x, *y) as the one hit, and then
 * returns 1. */
int sub_13956d(int *x, int *y, int *hit_x, int *hit_y);

/* 0x172234: field_1aa6 as it was when dat_172230 was last raised by a
 * blast. */
extern int32_t dat_172234;
/* 0x132993 and 0x134d25: called when a blast reaches the current worm, with
 * field_193a 2 and field_193e 2 or more. */
void sub_132993(void);
void sub_134d25(void);

/* The routines of unit_12e620.c. In a blast, (x, y) is in 1/512 pixel and
 * radius in pixels. */
void sub_12e620(void);
void sub_12e692(void);
void sub_12e78f(int x, int y, int radius, int damage, int lower);
void sub_12ec91(int x, int y, int radius, int damage, int lower);

/* The current worm. */
#define WORM dat_33706a.field_04d8[dat_33706a.field_1876]

/* 0x11a431 */
void sub_11a431(int time, int weapon, int stock, char *line);

/* 0x11a51b */
void sub_11a51b(void);
/* 0x11a9d8 */
void sub_11a9d8(void);

/* 24 bytes: one animation, inferred. field_00 and field_04 are its first and
   last frame, field_08 what a tick adds to a worm's field_00 (in 1/16 frame;
   its sign is the direction), field_0c and field_10 go to the worm's field_9c
   and field_a0, and field_14 is the frame at which the weapon acts. */
typedef struct {
    int32_t field_00;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    int32_t field_10;
    int32_t field_14;
} rec16e1dc_t;
STATIC_ASSERT(rec16e1dc_t_size, sizeof(rec16e1dc_t) == 0x18);
/* 0x16e1dc: indexed by a worm's field_04. */
extern rec16e1dc_t dat_16e1dc[];

/* 0x11d67a */
int sub_11d67a(int worm);
/* 0x12ae82: takes a position in pixels and a speed. */
void sub_12ae82(int x, int y, int dx, int dy);
/* 0x12b335 */
void sub_12b335(int x, int y, int arg2, int arg3, int arg4);
/* 0x16f6d8: where in the sheets the pictures 0x11dbf1 chose start. */
extern uint8_t *dat_16f6d8;
/* 0x16f6dc: the offsets 0x11dbf1 chose with them. */
extern int32_t dat_16f6dc, dat_16f6e0, dat_16f6e4, dat_16f6e8;

/* 0x12a346: its two pointers are to locals no caller seen reads. */
int sub_12a346(int worm, int x, int y, int *out0, int *out1, int direction);
/* 0x17222c */
extern int32_t dat_17222c;
/* 0x172230 */
extern int32_t dat_172230;

/* 0x12a1eb */
void sub_12a1eb(int worm);
/* 0x11d980 */
int sub_11d980(int worm);
/* 0x16f398 */
extern int32_t dat_16f398;
/* 0x16f6f0, 0x16f6f4, 0x16f6f8: worms a remark is about, inferred. */
extern int32_t dat_16f6f0, dat_16f6f4, dat_16f6f8;
/* 0x343658: set by 0x11f8c7. */
extern int32_t dat_343658;

/* 0x120435 */
void sub_120435(void);
/* 0x120453 */
void sub_120453(const uint8_t *palette);
/* 0x1204a0 */
void sub_1204a0(void);
/* 0x1204c9 */
int sub_1204c9(void);
/* 0x171cd4 */
extern int32_t dat_171cd4;
/* 0x171ce4 */
extern int32_t dat_171ce4;
/* 0x3575bc: 256 palette entries of 4 bytes. */
extern uint8_t dat_3575bc[0x400];

/* 0x120510 */
void sub_120510(void);
/* 0x12056c */
void sub_12056c(void);
/* 0x120579 */
void sub_120579(uint8_t *palette);
/* 0x120593 */
void sub_120593(void);
/* 0x1205b1 */
void sub_1205b1(void);
/* 0x171cd0: the palette a fade goes to, 0 for one that scales (0x1205b1). */
extern uint8_t *dat_171cd0;

/* 0x120718 */
void sub_120718(int target);
/* 0x120842: draws a string in the 10-pixel font into a 320-wide buffer. */
void sub_120842(uint8_t *dst, char *text);
/* 0x12092c */
void sub_12092c(int x, int y, char *text);
/* 0x120969 */
void sub_120969(int n, int x, int y, char *text);
/* 0x171cd8, 0x171ce0: a fade's target level and the time of its last step. */
extern int32_t dat_171cd8, dat_171ce0;
/* 0x171d11: which of the font's sheets 0x120842 draws with. */
extern int32_t dat_171d11;
/* 0x3354c8 */
extern int32_t dat_3354c8;
/* 0x34a3bc: a 320x168 view that text is drawn into. */
extern uint8_t dat_34a3bc[];

/* A line of text on the view, where 0x120969 put it. Entry 0 is not used by
 * the routines that go through them. */
typedef struct {
    int32_t x, y, width, height;
    char *text;
} label_t;
typedef char label_size[sizeof(label_t) == 0x14 ? 1 : -1];
/* 0x343cfc */
extern label_t dat_343cfc[32];
/* 0x3590ac: the last entry of dat_343cfc in use. */
extern int32_t dat_3590ac;

/* 0x1208f1 */
void sub_1208f1(int y, char *text);
/* 0x120a30 */
void sub_120a30(int y, char *text);
/* 0x120aa3 */
void sub_120aa3(int x, int y, char *text);
/* 0x120b1c */
int sub_120b1c(int x, int y);
/* 0x120b92 */
void sub_120b92(int n);
/* 0x120d09 */
void sub_120d09(int n);
/* 0x120bd1 */
void sub_120bd1(int n);
/* 0x120c75 */
void sub_120c75(int n, int add);
/* 0x120cc6 */
void sub_120cc6(void);
/* 0x120d4b */
int sub_120d4b(void);
/* 0x127cb1: clears the highlights of dat_343cfc, and copies the 320x168
 * picture at 0x1dcf50 over the view. */
void sub_127cb1(void);
/* 0x171cc4, 0x171cc8: two int32_t that each screen sets as it is drawn. */
extern int32_t dat_171cc4, dat_171cc8;
/* 0x171cf0 to 0x171d1d: each screen sets these as it is drawn; 0x171cfc takes
 * the time, dat_33706a.field_1b1a. */
extern int32_t dat_171cf0, dat_171cf4, dat_171cf8, dat_171cfc;
extern int32_t dat_171d1d;

/* 20 records of 0xaa bytes, one per team of a list (inferred; the screens
 * show the first 16, 0x12334b ranks the worms of all). 0x171d7c's
 * lines take the first 8 bytes. name[0] is the team's, 8 characters; the other
 * four its worms', 16. The four int32_t of each name are cleared with it;
 * named[n] is whether name n is not blank, except that 0x121a9b sets named[0]
 * for the team as a whole. */
#pragma pack(1)
typedef struct {
    char name[5][0x12];
    int32_t field_5a[5];
    int32_t field_6e[5];
    int32_t named[5];
    int32_t field_96[5];
} rec1709e0_t;
#pragma pack()
typedef char rec1709e0_size[sizeof(rec1709e0_t) == 0xaa ? 1 : -1];
typedef char rec1709e0_named[offsetof(rec1709e0_t, named) == 0x82 ? 1 : -1];
/* 0x1709e0 */
extern rec1709e0_t dat_1709e0[20];

/* 0x171728 and 0x171778: an int32_t per team of dat_1709e0 each. */
extern int32_t dat_171728[20], dat_171778[20];
/* 0x1719e4: the starting stock of each weapon, which every team's row of
 * dat_33706a.field_1208 is set up from. */
extern int32_t dat_1719e4[21];
/* 0x1145d4, 0x1146e1: turn the cheat on and off. */
void sub_1145d4(void);
void sub_1146e1(void);
/* 0x16f700: whether the cheat that 0x1222e1 sets is on. */
extern int32_t dat_16f700;
/* 0x171e0a: lines of text of the options' screen (meaning inferred), on a
 * 2-byte boundary. */
extern char *dat_171e0a[18];
/* 0x13c425: sets a volume, 0 to 255 (inferred: 0x11041d's units and the
 * audio screen scale dat_1719cc to it). */
void sub_13c425(int arg);
/* 0x171bac: a switch of the audio screen, inferred. */
extern int32_t dat_171bac;
/* 0x16f704: a number into the names of dat_342dd8. */
extern int32_t dat_16f704;
/* 0x121013: writes a number right aligned into `width` characters. */
void sub_121013(char *dst, int value, int width);
/* Loads the saved settings, if their file is there. Returns 0. */
int sub_123037(void);
/* 0x121c51: right aligns the part before the first space of 8 characters. */
void sub_121c51(const char *src, char *dst);
/* 0x171cbc: set when a screen has stepped through the names of dat_342dd8
 * (meaning inferred). */
extern int32_t dat_171cbc;
/* 0x171d25: the time of a screen's last repeated press. */
extern int32_t dat_171d25;
/* 0x171a50: a record of 14 bytes per team: the number of its flag, 0 to 7,
 * and 8 characters copied from a name of dat_342dd8 (not terminated). The last
 * 2 bytes are not seen used. It lies in the saved block; the number of records
 * is not shown. */
#pragma pack(1)
typedef struct {
    int32_t flag;
    char name[8];
    uint8_t field_0c[2];
} rec171a50_t;
#pragma pack()
STATIC_ASSERT(rec171a50_t_size, sizeof(rec171a50_t) == 14);
STATIC_ASSERT(rec171a50_t_name, offsetof(rec171a50_t, name) == 4);
extern rec171a50_t dat_171a50[];
/* 0x172794: per side, a hash of the team name whose sound effects are loaded
 * (0x13b5d4). */
extern int32_t dat_172794[4];
/* 0x1167a4: writes a file; exits if it cannot be opened. */
int sub_1167a4(const char *name, const void *data, int length);
/* A record of the rankings of the challenge mode: a name, of which 8
 * characters are used, a score and the number of a mission from 1, shown as a
 * percentage of 25. The screen shows 10; the 11th takes a new entry before
 * 0x14013c sorts. */
typedef struct {
    char name[16];
    int32_t field_10;
    int32_t field_14;
} rec171bb0_t;
STATIC_ASSERT(rec171bb0_t_size, sizeof(rec171bb0_t) == 0x18);
/* 0x171bb0: the last 11 records of the saved block. */
extern rec171bb0_t dat_171bb0[11];

/* The 0x12d8 bytes from 0x1709e0 are saved to a file, loaded from one and
 * set to defaults as one block: dat_1709e0 to dat_171bb0 lie in it. It is one
 * object, of which only the end is typed yet (docs/structures.md); this
 * stands for it where it is copied whole. */
typedef struct {
    uint8_t bytes[0x11d0];
    rec171bb0_t ranking[11];
} saved_t;
STATIC_ASSERT(saved_t_whole, sizeof(saved_t) == 0x12d8);
/* 0x357dbc: a second block laid out as the one at 0x1709e0, which 0x13fd79
 * and 0x13fd91 copy to and from it. */
extern saved_t dat_357dbc;
/* 0x16f708: that block's defaults. */
extern saved_t dat_16f708;
/* 0x1719d4: a setting of 0 to 10 that 0x13af91 takes as 1000 a step above
 * 5000. */
extern int32_t dat_1719d4;
/* 0x1717c8: counts kept for the teams, which 0x121069 prints and 0x121194
 * sorts by. */
typedef struct {
    int32_t field_00;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    int32_t field_10;
    int32_t field_14;
} rec1717c8_t;
typedef char rec1717c8_size[sizeof(rec1717c8_t) == 0x18 ? 1 : -1];
extern rec1717c8_t dat_1717c8[20];
/* 0x171d7c: the table's line for each team. */
extern char *dat_171d7c[16];
/* 0x171d3c, 0x171d4c, 0x171d5c: per side of a game, the team of dat_1709e0
 * that plays it, or a negative number, and what 0x12174c copies from
 * dat_171728 and dat_171778 for that team. */
extern int32_t dat_171d3c[4], dat_171d4c[4], dat_171d5c[4];
/* 0x1615bb, 0x1615bf, 0x161611: lines of text the screens show. */
extern char dat_1615bb[], dat_1615bf[], dat_161611[];
/* 0x1719a8: 0 or 1, chosen on the screen 0x12128d draws (inferred). */
extern int32_t dat_1719a8;
/* 0x343c3c: the teams in the order 0x12128d shows them. */
extern int32_t dat_343c3c[16];
/* 0x3590a0, 0x3590a4, 0x3590a8: on that screen, how many teams are chosen, a
 * bit for each, and the page of 8 shown. */
extern int32_t dat_3590a0, dat_3590a4, dat_3590a8;
extern char dat_16161c[], dat_161625[];
/* 0x16e03b: the four team names, 16 bytes each, indexed flat; 0x16e07c: each
   one's width in pixels. */
extern uint8_t dat_16e03b[4 * 16];
extern int32_t dat_16e07c[4];
/* 0x12128d */
void sub_12128d(void);

/* 0x171d21: the team of dat_1709e0 whose names the lines of 0x171dc4 show. */
extern int32_t dat_171d21;
extern char *dat_171dc4[5];
/* 0x121a2b */
void sub_121a2b(void);

/* 0x1dcf50: the picture without the text, 320 wide. */
extern uint8_t dat_1dcf50[];

/* 0x120fde: clears the teams' counts. */
void sub_120fde(void);
/* 0x161651: "NEXT". */
extern char dat_161651[];
/* 0x1fd130: colours of four bytes, the first one 0, which replace a picture's
 * first 16 and last 80. */
extern uint8_t dat_1fd130[0x400];
/* 0x1ffd30: the flags' pictures, 16 bytes apart, 320 wide: just ahead of
 * dat_201db0. */
extern uint8_t dat_1ffd30[];

/* 0x171a44: a switch of the options (the last of the first page). */
extern int32_t dat_171a44;

/* The 25 challenge missions. 0x13fe80 takes a mission's options and the
 * team it brings, which becomes team 19 of dat_1709e0. */
#pragma pack(1)
typedef struct {
    int32_t number;
    char *title;
    char *text[8];
    char *name;
    int32_t field_2c;           /* dat_1719c0 */
    int32_t field_30;           /* 0x13fda5's n for the first side's team */
    int32_t field_34;           /* the same for team 19 */
    int32_t flag;               /* dat_171a50[19] */
    char flag_name[8];
    char team_name[5][0x12];    /* dat_1709e0[19].name */
    int32_t field_9e;           /* dat_171778[19] */
    int32_t field_a2;           /* dat_171778 of the first side's team */
    int32_t field_a6;           /* dat_171728[19] */
    int32_t field_aa[11];       /* options of the second page */
    char *password;
    int32_t field_da[18];       /* the stocks of weapons, and dat_171a3c */
    int32_t field_122;          /* the points, which the round's seconds
                                   lessen (0x1401ba) */
} mission_t;
#pragma pack()
STATIC_ASSERT(mission_t_size, sizeof(mission_t) == 0x126);
STATIC_ASSERT(mission_t_name, offsetof(mission_t, name) == 0x28);
STATIC_ASSERT(mission_t_team, offsetof(mission_t, team_name) == 0x44);
STATIC_ASSERT(mission_t_options, offsetof(mission_t, field_aa) == 0xaa);
STATIC_ASSERT(mission_t_password, offsetof(mission_t, password) == 0xd6);
STATIC_ASSERT(mission_t_points, offsetof(mission_t, field_122) == 0x122);
/* 0x17293c: 25 records, up to 0x1745f2. */
extern mission_t dat_17293c[25];
/* 0x172938: the points of the challenge mode. */
extern int32_t dat_172938;
/* 0x12300b: saves dat_357dbc to the settings' file. Returns 0. */
int sub_12300b(void);
/* 0x1745f2: set once 0x13fe80 has put the settings away in dat_357dbc;
 * 0x120d73 then brings them back. 0x1745f6: the mission chosen, from 0. */
extern int32_t dat_1745f2;
extern int32_t dat_1745f6;
/* 0x13fd79, 0x13fd91: copy the saved block to dat_357dbc, and back. */
void sub_13fd79(void);
void sub_13fd91(void);
/* 0x13fda5: of a team's five names keeps those up to number n. */
void sub_13fda5(int team, int n);
/* 0x13fe04: turns on three weapons for all worms, by their options. */
void sub_13fe04(void);
/* 0x13fe80: sets the game up for a mission. */
void sub_13fe80(int mission);
/* 0x14013c: sorts the rankings. */
void sub_14013c(void);
/* 0x1401ba: adds a won mission's points to dat_172938. */
void sub_1401ba(void);
/* 0x140223: puts dat_172938 into the rankings of dat_357dbc and saves it. */
void sub_140223(void);
/* 0x16157f: "CHALLENGE MODE". */
extern char dat_16157f[];

/* 0x124a85: counts a tick of the round and of the whole time. */
void sub_124a85(void);
/* 0x124b89: also sets dat_172073 if the result is 0. Returns the seconds left
 * of dat_17206b's ticks (inferred). */
int sub_124b89(void);
/* 0x16dd77 */
extern int32_t dat_16dd77;
/* 0x171ee8: numbers of music tracks (inferred), 0x110096's first argument. */
extern int32_t dat_171ee8[17];

/* 0x16ddf3: by such a number, the CD's track that 0x13c2a4 plays and its
 * length in the ticks of dat_335518, which counts it down (inferred). The
 * landscape's settings fill element 18. */
typedef struct {
    int32_t track;
    int32_t ticks;
} music_t;
STATIC_ASSERT(music_t_size, sizeof(music_t) == 8);
extern music_t dat_16ddf3[23];
/* 0x16df2e: which of 0x1103a0's films was last chosen; 0x16df32: whether one
 * is due. */
extern int32_t dat_16df2e, dat_16df32;

/* 0x1719bc: the options' time of a round, 5 to 35; 35 is none (it shows as
 * "OFF" and the time does not run). */
extern int32_t dat_1719bc;

/* 0x160b55: a blank line of the screens. */
extern char dat_160b55[];
/* 0x16dcd7: set with dat_171dbc when sudden death begins. */
extern int32_t dat_16dcd7;
/* 0x16dd53 */
extern int32_t dat_16dd53;
/* 0x1719c8: the option of sudden death. 0x171dbc: whether it has begun
 * (inferred). */
extern int32_t dat_1719c8, dat_171dbc;
/* 0x172067: ticks of the whole match. 0x17206f: of this round. 0x172073:
 * whether the round's time was out when 0x124b89 was last asked. */
extern int32_t dat_172067, dat_17206f, dat_172073;
/* 0x124aec: sets the round's time. */
void sub_124aec(void);

/* 0x113d7b */
void sub_113d7b(void);
void sub_13c3d9(void);
/* 0x124808: opens the screen that ends the challenge mode. */
void sub_124808(void);
/* 0x124bba, 0x124cac: write the round's and the match's time and draw it at
 * y. */
void sub_124bba(int y);
void sub_124cac(int y);
/* 0x124f09: draws the quit options. */
void sub_124f09(void);
/* 0x124fb0, 0x12500c: set five settings aside and put them back. */
void sub_124fb0(void);
void sub_12500c(void);
/* 0x17223c */
extern int32_t dat_17223c;

/* 0x34369c: what is counted per worm during a match, up to the password line
 * at 0x34399c. Names are not given: the uses typed so far show widths only. */
typedef struct {
    int32_t field_00;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    int32_t field_10;
    int32_t field_14;
    int32_t field_18;
    int32_t field_1c;
    int32_t field_20;
    int32_t field_24;
    int32_t field_28;
    int32_t field_2c;
} rec34369c_t;
STATIC_ASSERT(rec34369c_t_size, sizeof(rec34369c_t) == 0x30);
extern rec34369c_t dat_34369c[16];

/* A point of the 960-wide landscape is solid if its pixel is not 128 or its
 * 2x2 cell has one of the bits in dat_33706a.field_1864. */
#define SOLID(x, y)                                                       \
    ((y) > 0 && (uint32_t)(x) < 960 &&                                    \
     ((dat_2addb0[(y) * 960 + (x)] != 128) |                              \
      (dat_196350[(y) / 2][(x) / 2] & dat_33706a.field_1864)))

/* 0x14a29d: writes a formatted string; its arguments go on the stack. */
int sub_14a29d(char *buf, const char *format, ...);
/* 0x1720ef: the number of the match's rounds; it lies before the line of
 * 0x124cac. */
extern int32_t dat_1720ef;
/* 0x161730, 0x161809, 0x16184f, 0x1618f8: lines of text the screens show. */
extern char dat_161730[], dat_161809[], dat_16184f[], dat_1618f8[];

/* 0x121926: whether the n characters are all spaces. */
int sub_121926(const char *text, int n);
/* 0x12194a: whether a name that is not blank is taken by an entry other than
 * (team, entry). */
int sub_12194a(const char *name, int team, int entry);
/* 0x121a9b */
void sub_121a9b(void);
/* 0x121be1, 0x121c0d: show and erase the line at 0x161638. */
void sub_121be1(void);
void sub_121c0d(void);
/* 0x125fa7 */
void sub_125fa7(void);
/* 0x171d29: the line of the screen being typed into, from 1, or 0. */
extern int32_t dat_171d29;

/* 0x120cdd: moves the highlight to entry n. */
void sub_120cdd(int n);
/* 0x12051a, 0x121ca1, 0x121df5, and the screens' ticks. */
void sub_12051a(void);
void sub_121ca1(void);
void sub_121df5(void);
void sub_1223c2(void);
void sub_12145d(void);
void sub_121fb1(void);
void sub_122701(void);
void sub_122b48(void);
void sub_122d5e(void);
void sub_123099(void);
void sub_123212(void);
void sub_123607(void);
void sub_1236c3(void);
void sub_1239dd(void);
void sub_123e51(void);
void sub_1241d5(void);
void sub_12456b(void);
void sub_124750(void);
void sub_124896(void);
void sub_124986(void);
void sub_124e5a(void);
void sub_1250c5(void);
void sub_125636(void);
void sub_1257b7(void);
void sub_125d4e(void);
void sub_125f6f(void);
void sub_12602b(void);
/* 0x171d31, 0x171dd8: lines of the screen of a team's names (and 0x171df1).
 * 0x171d6c: four lines of text, one per value of dat_171728. */
extern char dat_171d31[], dat_171dd8[], dat_171df1[];
extern char *dat_171d6c[4];
/* 0x161687: a pattern of file names (inferred from 0x116cd4). */
extern char dat_161687[];

/* 0x126256: one tick of typing into a line of the screen of a team's names.
 * 0x12605b: starts typing into line 1 to 5. 0x1261ba: stops typing unless the
 * name is taken, and returns whether it stopped. */
void sub_126256(void);
void sub_12605b(int line);
int sub_1261ba(void);

/* 0x135992: a number from low to high (inferred: a random one). */
int sub_135992(int low, int high);
/* 0x135974, 0x1359c6, 0x135aa3, 0x135ce5, 0x135d42, 0x135d8e, 0x135e51 */
void sub_135974(unsigned seed);
int sub_1359c6(int angle, int facing, int power, int hold);
int sub_135aa3(int weapon, int fuse, int bounce);
int sub_135ce5(int x, int y);
int sub_135d42(int x, int y);
int sub_135d8e(int worm, int range);
int sub_135e51(int worm, int range);
/* 0x16dce3 */
extern int32_t dat_16dce3;
extern int32_t dat_16dceb, dat_16dce7;
/* 0x171b90: a setting of the second page of the options. */
extern int32_t dat_171b90;
/* The screens' openers that 0x126bac calls, and 0x122122. */
void sub_120d73(void);
void sub_120f49(void);
void sub_121ead(void);
void sub_12494c(void);
void sub_123974(void);
void sub_122366(void);
void sub_122670(void);
void sub_12364a(void);
void sub_122b0e(void);
void sub_1213e0(void);
void sub_125f35(void);
void sub_122f06(void);
void sub_1231b4(void);
void sub_121f16(void);
void sub_1235c8(void);
void sub_125cb4(void);
void sub_122cf0(void);
void sub_123deb(void);
void sub_124187(void);
void sub_1243ec(void);
void sub_124711(void);
void sub_125ff1(void);
void sub_122122(void);

/* The count of a turn, which 0x127338 keeps: the worm whose turn is counted
 * (-1 before the first, -2 once the round is over), the tick from which the
 * next may start, and what 0x126f6c adds to that worm's field_14. */
extern int32_t dat_1721c0, dat_1721c4, dat_1721c8, dat_1721cc;
/* How many sides share the first place (0x127483). */
extern int32_t dat_172123;
/* The line of a team's names being edited has changed (0x125ff1's typing). */
extern int32_t dat_1721b4;
/* How many teams the screen lets be chosen. */
extern int32_t dat_1719c4;
void sub_11383f(void);
void sub_124b79(void);
/* Sets up a round; starts what is counted per worm. */
void sub_126def(void);
void sub_126f12(void);

/* Per side, in a match: how many worms it has lost, and what other sides lost
 * in its turns (0x127338). */
extern int32_t dat_34365c[4], dat_34367c[4];
/* Per side: the rounds of the match it has won (0x12789e); dat_1719b8 of them
 * win the match. */
extern int32_t dat_34366c[4];
/* The settings of the options that more than one unit reads. */
extern int32_t dat_1719ac, dat_1719b4, dat_1719b8;
/* Cleared by 0x127a63. */
extern int32_t dat_172244, dat_172248;
/* field_18de as the menu of a round found it. */
extern int32_t dat_17211f;
/* The entry of dat_343cfc that is highlighted. */
extern int32_t dat_171d15;
/* The 10-pixel font, in 320-wide lines: per sheet two rows of 32 glyphs of
 * 10x10 pixels. */
extern uint8_t dat_34437c[];
/* Copies `rows` lines of 10 pixels between 320-wide pictures, leaving the
 * destination where the source is 0; nothing if `skip` is not 0 (inferred). */
void sub_14a1db(const uint8_t *src, uint8_t *dst, int rows, int skip);
/* The glyph of a character. */
int sub_1207ed(char c);
void sub_1204f8(void);
void sub_12174c(void);
void sub_122299(void);
/* 0x12789e passes it the winners' bits, which it does not read. */
void sub_124dea(int unused);
void sub_12503f(void);
void sub_125572(int mask);
void sub_12577d(int mask);
void sub_1270df(void);
void sub_12721c(void);
int sub_127338(void);
int sub_127483(void);
void sub_127a8d(void);
void sub_1276dd(int y);
void sub_127e98(void);
void sub_127ebd(void);

void sub_126a11(void);
void sub_126bac(void);
void sub_127a63(void);
void sub_127ce5(void);
void sub_127dac(void);
void sub_127f59(void);
void sub_127dff(void);
void sub_128003(uint32_t seed);
void sub_13b093(void);

/* 0x30b9b0: per column of the landscape, a line of its surface
 * (docs/structures.md). */
extern int32_t dat_30b9b0[960];
/* A 320-wide sheet of pictures. */
extern uint8_t dat_1ea290[];
/* More settings of the options that more than one unit reads: worms placed at
 * random, not 0; the number of the objects at 0x337182; and an option of
 * theirs. */
extern int32_t dat_1719b0, dat_171a3c, dat_171b98;
/* The landscape's routines from 0x12808b on that another file calls. */
void sub_12808b(const uint8_t *src, int sx, int sy, int width, int height,
                uint8_t *dst, int x, int y, int src_pitch, int dst_pitch,
                int unused, int mirrored);
void sub_1286bc(int x, int y, uint8_t value);
int sub_1286e9(int x, int y);
void sub_128cbe(int *px, int *py, int below);
int sub_128fcb(int x, int y);
int sub_129062(int x);

/* 0x16f686: PCX state, inferred: replace palette entries, bytes per row and
 * rows. */
typedef struct {
    int32_t field_00;
    int32_t field_04;
    int32_t field_08;
} pcx_state_t;
STATIC_ASSERT(pcx_state_t_size, sizeof(pcx_state_t) == 0x0c);
extern pcx_state_t dat_16f686;
/* Unpack a 960x400 PCX picture and its colours, or one of any size
 * (0x116c1f, 0x116c8f); a file's length, which exits without one
 * (0x11650a); and reading up to `length` bytes of a file as one item. */
int sub_116c1f(const uint8_t *data, uint8_t *dst, uint8_t *palette, int size);
int sub_116c8f(const uint8_t *data, uint8_t *dst, uint8_t *palette, int size);
int sub_11650a(const char *name);
int sub_116752(const char *name, void *dst, int length);
/* The landscape's theme and what its file of settings says: the water, the
 * colours moved for a picture drawn to be (0x8888) and further numbers. */
extern int32_t dat_16dd7b, dat_16dd7f, dat_16dd83, dat_16dd87, dat_16dd8b;
extern int32_t dat_16dd8f;
/* A file name that is being built. */
extern char dat_1fcf90[];
/* The value 0x110b94 saw last. */
extern int32_t dat_3354cc;
/* Settings of the options that more than one unit reads. */
extern int32_t dat_171b78, dat_171ba0;
void sub_110b94(void);
void sub_129eb7(void);
/* 0x129753: loads the landscape of the name in dat_1fcf90 and places on it. */
void sub_129753(void);

/* The worms and the objects put on the landscape, its lowest lines cleared,
 * the first solid line of each column, and a picture of 320 lines' width
 * copied to the landscape's, with the colours it replaces put aside and
 * back. */
void sub_1290fc(void);
void sub_1292a8(void);
void sub_129401(void);
void sub_129419(void);
void sub_129471(const uint8_t *src, uint8_t *dst);
void sub_1294e1(const uint8_t *src, uint8_t *dst);
void sub_129574(void);
/* 0x1295a1 and 0x1296fe, of the landscape's loading. */
void sub_1295a1(void);
void sub_1296fe(int first, int second, int third);

/* The landscape's whole making from a number, or from the file already
 * loaded; and two plays of the theme's sound, at a worm's place or at a
 * column in 1/512 pixel. */
void sub_129a13(uint32_t seed);
void sub_129e1b(int worm, int volume);
void sub_129e61(int x, int volume);
/* 0x1fce90: one entry per bit of the cell map: a 16x16 picture entered into
 * it by 0x129ee3, and where. The use of `used` is inferred. */
typedef struct {
    int32_t used;
    const uint8_t *picture;
    int32_t x, y;
} mapped_t;
STATIC_ASSERT(mapped_t_size, sizeof(mapped_t) == 0x10);
extern mapped_t dat_1fce90[16];
void sub_129ee3(int bit, const uint8_t *picture, int x, int y);
/* Where a file is read to, and a pointer that 0x129dd7 sets to it. */
extern uint8_t dat_176350[];
extern uint8_t *dat_35b8f0;
/* Cleared by 0x129dd7. */
extern int32_t dat_172238;
/* A setting of the options. */
extern int32_t dat_171ba4;

/* The steps of making a landscape (unit_128183.c). */
void sub_128258(int skip, int chance, int range, int first);
void sub_128496(void);
void sub_128517(const uint8_t *texture);
void sub_128598(const uint8_t *strip, int mark);
void sub_12862b(const uint8_t *strip, int mark);
void sub_1286a7(void);
void sub_12871f(void);
void sub_128a7b(void);
void sub_1299c9(void);

/* 0x1116ed (unit_11041d.c). */
int sub_1116ed(int x, int y, int *out_x, int *out_y, int dx);
/* The worms' pictures in the cell map, and the keeping of what a copy draws
 * over. */
void sub_12a0c2(int bit);
void sub_12a334(void);
int sub_12a406(int worm, int *x, int *y, int old_x, int old_y, int *out1,
               int *out0);
void sub_12a58e(void);
void sub_12a5b3(void);
void sub_12a65c(const uint8_t *src, uint8_t *dst, int width, int height,
                int src_pitch, int dst_pitch);
void sub_12a747(void);

/* The replay and the keys by scan code (unit_12a7e6.c), and 0x11041d. */
void sub_11041d(void);
void sub_110437(void);
void sub_12a7e6(uint32_t keys);
uint32_t sub_12a92b(void);
void sub_12aa78(void);
void sub_12ab9d(void);
void sub_12acc2(void);

/* The routines of unit_129dd7.c from 0x12b02a. */
int sub_12b02a(int *x, int *y, int old_x, int old_y, int *out1, int *out0);
void sub_12b4d2(void);
void sub_12b4f5(int x, int y);
void sub_12b558(int x, int y);
void sub_12b5c2(int x, int y);
void sub_12b62c(void);
void sub_12b6be(void);
void sub_12b76b(void);
void sub_12b991(void);
void sub_12b9c7(void);
/* 0x1658af: a sine table of 256 entries, 65536 to one (inferred). It is not
 * aligned. */
extern int32_t dat_1658af[256];
/* 0x171a40: the first page of the game options has it as a setting
 * (unit_120417.c). */
extern int32_t dat_171a40;
/* 0x172228 */
extern int32_t dat_172228;

/* The routines of unit_129dd7.c from 0x12ba01. */
void sub_12ba01(void);
void sub_12bc9f(int x, int y, int *out_x, int *out_y);
void sub_12c038(int x, int y, int *speed_x, int *speed_y, int slow);
void sub_12c8b6(int x, int y);
void sub_12c8fa(int x, int y);
void sub_12c93e(int x, int y);
void sub_12c977(int x, int y);
void sub_12c9dc(int n);

/* The routines of unit_129dd7.c from 0x12ca71. */
void sub_12ca71(void);
void sub_12d03b(void);
void sub_12d608(void);
void sub_12d7b6(void);

/* 0x11138d: shows record n's field_64 (unit_11041d.c). */
void sub_11138d(int n);
/* 0x128183 */
void sub_128183(const uint8_t *src, int sx, int sy, int width, int height,
                uint8_t *dst, int x, int y, int src_pitch, int dst_pitch,
                int bottom);
/* 0x171b74, 0x171b94: settings of the options' second and third pages.
 * 0x131c49 drops nothing with dat_171b74 0 and takes the times of its drops
 * by it. */
extern int32_t dat_171b74;
extern int32_t dat_171b94;
/* 0x172308: how many drops there have been, 40 at most; unsigned: 0x131c49
 * compares it with jae. 0x35b8fc: when the next is. */
extern uint32_t dat_172308;
extern int32_t dat_35b8fc;
/* 0x1723e4: what each of the 24 places of a drop holds, a weapon's number
 * from 0, and from 30 on other things; with 0x172504's names. */
extern int32_t dat_1723e4[24];

/* The routines of unit_129dd7.c from 0x13182d that another file calls. */
void sub_13182d(void);
void sub_131958(void);
void sub_131aa2(int n);
int sub_131b8c(int x, int y);
int sub_131bed(int x, int y);

/* 0x172218: what the line of 0x1327ba calls 0x12b4d2 for when it is let
 * go of; 0x12a0c2's routines clear it. */
extern int32_t dat_172218;
/* 0x1326e5 */
void sub_1326e5(int x, int y, int to_x, int to_y, int *step_x, int *step_y);
/* 0x132993: lets go of the line. */
void sub_132993(void);
/* The line of 0x1327ba and 0x133007: its angle, 0x200000 to a turn
 * as the sine table's index times 512, and the angle before the last step (a
 * new line's first one too). */
extern int32_t dat_172210;
extern int32_t dat_35b8f4;
/* How fast the angle changes. */
extern int32_t dat_17221c;
/* Set to 25 with a new line and counted down while the worm swings; at 0 the
 * arrows act and the line may be let go. */
extern int32_t dat_172214;
/* Ticks until the swing may make its first sound again: set to 25 with it,
 * cleared with a new line. */
extern int32_t dat_17268c;
/* With it set the arrows across do not push; counted down by the tick. */
extern int32_t dat_172690;
/* 0x165caf: 4096 sines of a turn, 0x10000 for 1. It is not aligned. */
extern int32_t dat_165caf[4096];
/* 0x1339da, 0x133b27, 0x133f4e: of the entry of field_1768. */
void sub_1339da(void);
void sub_133b27(int x, int y, int dx, int land);
void sub_133f4e(int x, int y);
/* 0x1354cc: the whole square root of n, of -n below 0. */
int sub_1354cc(int n);
/* 0x1726d0: a worm's number, -1 for none; 0x1356bd and the routines after it
 * take its team, the number over 4. */
extern int32_t dat_1726d0;
/* 0x172694: how much of dat_17221c, in 1/65536, a tick keeps, by its size in
 * units of 256, up to 8. */
extern int32_t dat_172694[9];
/* 0x1726b8: 3 times the way the worm faced when 0x1348c4 hung it; 0x133793
 * takes it from the line's far end across when field_193e is 2 or more. */
extern int32_t dat_1726b8;
/* 0x1726bc, 0x1726c0, 0x1726c8, which 0x1348c4 sets up for the hanging: how
 * fast the line grows, whether it has its full length, and, from 0x100 up to
 * 0x800, what divides the swaying of its end. */
extern int32_t dat_1726bc, dat_1726c0, dat_1726c8;
/* 0x132ba8, 0x132db2, 0x132e09 */
void sub_132ba8(void);
void sub_132db2(void);
int sub_132e09(void);

/* 0x1726e0, 0x1726e4: the last number of 0x135992 and what it adds. */
extern int32_t dat_1726e0, dat_1726e4;
/* 0x1726e8: counts 0x135aa3's calls. */
extern int32_t dat_1726e8;
/* 0x35ba0c: below 50, 0x135aa3 does nothing. */
extern int32_t dat_35ba0c;
/* 0x35ba18: counts down the calls 0x1359c6 waits after turning. */
extern int32_t dat_35ba18;
/* 0x35ba58: a weapon (inferred: the one the computer's worm is to use). */
extern int32_t dat_35ba58;

/* 0x1360c6, 0x13615e, 0x1361b5, 0x136269, 0x1362ab, 0x13631d, 0x1364ac,
 * 0x1365b1 */
int sub_1360c6(int x, int y, int range);
int sub_13615e(int x, int y, int range);
int sub_1361b5(int x, int y, int range);
void sub_136269(void);
int sub_1362ab(int *x, int *y, int *dx, int *dy);
void sub_13631d(int *x, int *y);
void sub_1364ac(void);
int sub_1365b1(int weapon);
/* 0x1726d8: 0, 1 or 2: how far 0x13631d and 0x1364ac spoil an aim (inferred:
 * a computer player's skill). */
extern int32_t dat_1726d8;
/* 0x35b900: 0x135e51's value of each worm, which 0x136269 fills in. */
extern int32_t dat_35b900[16];
/* 0x35ba1c to 0x35ba54: the shot 0x1365b1 found: the time it was thrown for
 * (0 for none), its squared miss in pixels, its target's value in dat_35b900,
 * where it is thrown from in 1/512 pixel, its side (1 or -1), what each tick
 * adds to its velocity, its fuse or flight in ticks, its velocity, and the
 * target worm. 0x35ba50 is set to 1 with it. Meanings inferred. */
extern int32_t dat_35ba1c, dat_35ba20, dat_35ba24, dat_35ba28, dat_35ba2c;
extern int32_t dat_35ba30, dat_35ba34, dat_35ba38, dat_35ba3c, dat_35ba44;
extern int32_t dat_35ba48, dat_35ba50, dat_35ba54;

/* 0x136c28, 0x1370f4, 0x137155, 0x1371bc, 0x137248, 0x13738c, 0x137437,
 * 0x137585, 0x137600, 0x13770f */
int sub_136c28(void);
int sub_1370f4(void);
void sub_137155(void);
void sub_1371bc(void);
int sub_137248(int forced);
void sub_13738c(void);
int sub_137437(void);
int sub_137585(void);
int sub_137600(void);
int sub_13770f(void);
/* 0x135490, 0x13549c: initial values of 0x136c28's automatic arrays, by
 * dat_1726d8: the most field_64 of a target, and the squared miss, in pixels,
 * it must stay under. */
typedef struct {
    int32_t value[3];
} skill3_t;
extern const skill3_t dat_135490, dat_13549c;
/* 0x1726ec: calls of 0x1370f4 to let pass before it aims. */
extern int32_t dat_1726ec;
/* 0x35ba04: whether the target of 0x136c28's shot has half the energy limit or
 * more; 0x35ba08: 0x137248's argument, which lifts the limits. */
extern int32_t dat_35ba04, dat_35ba08;
/* 0x35ba40, 0x35ba4c: the power and the aim 0x13738c works out from the
 * velocity in dat_35ba44 and dat_35ba48. */
extern int32_t dat_35ba40, dat_35ba4c;
/* 0x35b97c: field_64 of the worm 0x1378bf finds with 0x1357f1, -1 for none,
 * which 0x137600 and 0x13770f hold against a limit for each weapon. */
extern int32_t dat_35b97c;
/* 0x35b988 to 0x35ba00: what 0x1365b1 or 0x136c28 left in dat_35ba1c and the
 * rest, kept for weapon 0 (0x137155), 4 or 0x24 (0x1371bc) and 6 or 0x27
 * (0x137248): the time, the velocity, what a tick adds to it, dat_35ba50, the
 * target's value, the fuse, the squared miss and the side. 0x35b9c0 and
 * 0x35b994 say whether it is 0x24 and 0x27. */
extern int32_t dat_35b9f8, dat_35b9e0, dat_35b9dc, dat_35b9e8, dat_35b9e4;
extern int32_t dat_35b9d8, dat_35b9f0, dat_35b9f4, dat_35b9ec;
extern int32_t dat_35ba00, dat_35b998, dat_35b99c, dat_35b98c, dat_35b990;
extern int32_t dat_35b9c4, dat_35b9ac, dat_35b9c8, dat_35b9cc, dat_35b9fc;
extern int32_t dat_35b9c0;
extern int32_t dat_35b9b4, dat_35b9d4, dat_35b9d0, dat_35b9bc, dat_35b9b8;
extern int32_t dat_35b9a0, dat_35b988, dat_35b9a4, dat_35b9b0, dat_35b9a8;
extern int32_t dat_35b994;
/* 0x169caf: the angle, 0x400 for a quarter turn, by 2048 times the part of
 * the length that goes down, from -2048 to 2048. */
extern int32_t dat_169caf[4097];

/* 0x1378bf, 0x137c20, 0x137d29, 0x1383c2, 0x1383eb */
int sub_1378bf(int dir);
int sub_137c20(int target, int dir);
void sub_137d29(int dir);
void sub_1383c2(void);
int sub_1383eb(void);
/* 0x1726f0, 0x1726f4: where 0x137d29 last walked from when not drawing, in
 * 1/512 pixel; 0x1726f8: set while it draws its walk. */
extern int32_t dat_1726f0, dat_1726f4, dat_1726f8;
/* 0x35b954 to 0x35b96c, of 0x137d29's and 0x1383eb's walk: its side (1 or
 * -1), the y and x of the best place found, that place's score, the worm's
 * last x, and two counts down from 8. */
extern int32_t dat_35b954, dat_35b958, dat_35b95c, dat_35b960, dat_35b964;
extern int32_t dat_35b968, dat_35b96c;
/* 0x35b970, 0x35b974, 0x35b980: 0x137c20's two counts and last x; 0x35b978,
 * 0x35b984: the x where 0x1378bf's walk ends and the one it aims at. */
extern int32_t dat_35b970, dat_35b974, dat_35b978, dat_35b980, dat_35b984;
/* 0x35ba10, 0x35ba14: the y and x that 0x1116ed gives these routines. */
extern int32_t dat_35ba10, dat_35ba14;

/* 0x135572, 0x135635: the squared distance from (x, y), in pixels, to the
 * nearest entry of field_0118, and to the nearest worm whose bit is in mask;
 * 0x7fffffff for none. */
int sub_135572(int x, int y);
int sub_135635(int x, int y, int mask);

/* 0x13865e, 0x1388df, 0x13896e, 0x1389af, 0x138bee, 0x138d93, 0x138ecc,
 * 0x1394ad, 0x13950f */
int sub_13865e(void);
int sub_1388df(int x, int y);
int sub_13896e(const uint8_t *pixels);
int sub_1389af(int divisor);
int sub_138bee(void);
int sub_138d93(void);
void sub_138ecc(void);
void sub_1394ad(int i);
void sub_13950f(int i);
/* 0x13555c, 0x1395ad, 0x1395eb, 0x13962e, 0x139653 */
void sub_13555c(void);
void sub_1395ad(int i);
int sub_1395eb(void);
int sub_13962e(void);
void sub_139653(void);
/* 0x1354a8: the range of 0x13865e's 0x1360c6; 0x1354b4, 0x1354c0: what
 * 0x1389af's place must keep to, from worms and from field_0118, in squared
 * pixels; each an automatic array's initial values, by dat_1726d8. */
extern const skill3_t dat_1354a8, dat_1354b4, dat_1354c0;
/* 0x1726d4: set while the computer plays the current worm. 0x1726dc: what
 * 0x138ecc is to do next. */
extern int32_t dat_1726d4, dat_1726dc;
/* 0x35b940: 0x13950f's copy of dat_35ba3c, which 0x13956d counts down.
 * 0x35b948: ticks 0x138d93 waits before it lets dat_3354e0 be 1. 0x35b94c,
 * 0x35b950: the point the computer aims at, in pixels once it is set up. */
extern int32_t dat_35b940, dat_35b948, dat_35b94c, dat_35b950;
/* 0x35b944: ticks the computer has played its worm; from 3000 on, 0x1395eb
 * has it choose weapon 0x3d and press space. */
extern int32_t dat_35b944;

/* 0x13976f, 0x1397b5, 0x1397d8, 0x1397f2, 0x13983c, 0x139873, 0x13989b,
 * 0x1398ba, 0x1398d8, 0x1398f7 */
int sub_13976f(const uint8_t *s);
int sub_1397b5(const uint8_t *s);
void sub_1397d8(int colour, int red, int green, int blue);
uint32_t sub_1397f2(int bytes);
int sub_13983c(void);
int sub_139873(uint32_t block);
void sub_13989b(int voice, int reg, int value);
void sub_1398ba(int voice, int reg, int value);
int sub_1398d8(int voice, int reg);
int sub_1398f7(int voice, int reg);
/* 0x37bc28 to 0x37bc38: the ports at base + 0x104, + 0x105, + 0x107, + 0x103
 * and + 0x102 of the card (inferred: a Gravis UltraSound). */
extern int32_t dat_37bc28, dat_37bc2c, dat_37bc30, dat_37bc34, dat_37bc38;

/* 0x139915, 0x13995a, 0x139997, 0x139a2a, 0x139a7a, 0x139abc, 0x139b44,
 * 0x139d28, 0x139e85, 0x139ed2 */
void sub_139915(int address, int value);
int sub_13995a(int address);
void sub_139997(const uint8_t *from, int bytes, int address, int unused);
void sub_139a2a(int address, int bytes, uint8_t *to);
void sub_139a7a(int voice, int rate);
void sub_139abc(int voice, int left, int right);
void sub_139b44(int voice, int begin, int end, int rate, int loop, int unused,
                int left, int right);
void sub_139d28(void);
void sub_139e85(void);
void sub_139ed2(void);
/* 0x17270c: the card's base port (inferred). 0x172714: the next byte of the
 * card's memory (inferred). 0x172764: what 0x139a7a divides a rate by.
 * 0x172768: the number of voices. 0x17276c: a bit for each voice that
 * 0x139b44 may start. */
extern int32_t dat_17270c, dat_172714, dat_172764, dat_172768, dat_17276c;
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
extern sfxbank_t *dat_37bc3c;

/* The Sound Blaster driver (0x13a185 on). 0x172770: what 0x13a2e1 returns, set
 * from 0x13a1c7 (inferred: a card answers). 0x172774: the highest DSP version
 * 0x13a0d5 returns. 0x172778: the output rate (inferred, from DSP command 0x41
 * in 0x13a500). 0x17277c: what 0x13ac38 divides a voice's rate by. 0x172780:
 * set while 0x13a900 fills a buffer. */
extern int32_t dat_172770, dat_172774, dat_172778, dat_172780;
extern uint32_t dat_17277c;
/* 0x35ba5c: for each of 256 volumes, the word each sample byte adds to the
 * mix. */
extern int16_t dat_35ba5c[256 * 256];
/* 0x37ba5c: the two output buffers. */
extern uint8_t *dat_37ba5c[2];
/* 0x37bbac, 0x37bbb0: the interrupt masks 0x13aa0a found, of port 0x21 and of
 * the line's own controller. 0x37bbb8: 0xb6db, which 0x13a900 adds to
 * 0x37bbbc; 0x37bc00: counts its calls. */
extern int32_t dat_37bbac, dat_37bbb0;
/* volatile: the counter 0x13aa0a clears and 0x13a900 advances. */
extern volatile int32_t dat_37bc00;
/* volatile by the user's approval: 0x13aa0a's match needs both. */
extern volatile int32_t dat_37bbb8, dat_37bbbc;
/* 0x37bbc0, 0x37bbc4: the DMA controller's mode and flip-flop ports. 0x37bbc8,
 * 0x37bbd4: the command and mask ports of the interrupt line's controller.
 * 0x37bbcc: the line, then its vector. 0x37bbd0, 0x37bbd8: the DMA channel.
 * 0x37bbdc, 0x37bbec, 0x37bbe0: its page, address and count ports. 0x37bbf4:
 * the mask port; 0x37bbf0 masks the channel there. 0x37bbf8: its mode. */
extern int32_t dat_37bbc0, dat_37bbc4, dat_37bbc8, dat_37bbcc, dat_37bbd0;
extern int32_t dat_37bbd4, dat_37bbd8, dat_37bbdc, dat_37bbe0, dat_37bbec;
extern int32_t dat_37bbf0, dat_37bbf4, dat_37bbf8;
/* 0x37bbe4: the buffer to be played next; 0x37bbe8: its samples. */
extern uint8_t *dat_37bbe4;
extern int32_t dat_37bbe8;
/* 0x37bbfc: T of BLASTER. 0x37bc04: the DSP is of version 3 (0x13a207);
 * 0x37bc20: of version 4; 0x37bc08: of neither; 0x37bc1c: of 2 or later.
 * 0x37bc24: the version. */
extern int32_t dat_37bbfc, dat_37bc04, dat_37bc08, dat_37bc1c, dat_37bc20;
extern int32_t dat_37bc24;
/* 0x37bc0c, 0x37bc10, 0x37bc14, 0x37bc18: the ports at base + 0xe, + 0xa,
 * + 0xc, and the base. */
extern int32_t dat_37bc0c, dat_37bc10, dat_37bc14, dat_37bc18;
/* 0x37bc40: the interrupt's old handler. 0x37bc4c: which buffer is next. */
extern void (__interrupt __far *dat_37bc40)(void);
extern uint8_t dat_37bc4c;
/* 0x37bb84: where each of the 8 voices has got to; 0 if it is not playing. */
extern const uint8_t *dat_37bb84[8];

/* 0x13a0d5, 0x13a138, 0x13a207, 0x13a594: the DSP's version, reset, set-up
 * and block start. 0x13c473 and 0x13c586, the mixers, are assembly that
 * writes into its own code. */
int sub_13a0d5(void);
int sub_13a138(void);
void sub_13a207(void);
void sub_13a594(void);
void sub_13c473(int voice, int add, uint8_t *to, uint8_t *end);
void sub_13c586(int voice, int add, uint8_t *to, uint8_t *end);
/* 0x13a185, 0x13a1c7, 0x13a2a0, 0x13a2e1, 0x13a591, 0x13a728, 0x13a813,
 * 0x13a900, 0x13aa0a, 0x13ab64 */
void sub_13a185(void);
int sub_13a1c7(void);
void sub_13a2a0(char key, const char *s, char *to);
int sub_13a2e1(void);
int sub_13a591(void);
void sub_13a728(void);
void sub_13a813(void);
void __interrupt __far sub_13a900(void);
void sub_13aa0a(void);
void sub_13ab64(void);

/* 0x172710: the KB of memory 0x139fe5 found on the card, 0x200 at most; 0 for
 * no card (inferred). */
extern int32_t dat_172710;
/* 0x139ef4, 0x139fe5 */
int sub_139ef4(void);
int sub_139fe5(void);

/* The sound driver's upper part. 0x1726fc: the four banks, one per side with a
 * Sound Blaster (inferred: each side's own voices). 0x172784: set when there
 * is a card; 0x172788: 0x300000, or 0x80000 for an UltraSound with less than
 * 0x400 KB. 0x172790: the voice 0x13b472 used last. 0x1727a4: set once the
 * banks are loaded. */
extern sfxbank_t *dat_1726fc[4];
extern int32_t dat_172784, dat_172788, dat_172790, dat_1727a4;
/* 0x1719d0: a setting that scales every sound's volume, in tenths.
 * 0x171dc0: a team, an index of dat_171a50 (0x120417). */
extern int32_t dat_1719d0, dat_171dc0;
/* 0x338bd8: a buffer for reading files. */
extern uint8_t dat_338bd8[0xa000];
/* 0x37bba4: the rate sounds are played at. 0x37bba8: the DOS memory of the
 * output buffers, as 0x1397f2 returns it. 0x37bbb4: the DSP's time constant. */
extern int32_t dat_37bba4, dat_37bbb4;
extern uint32_t dat_37bba8;
/* 0x37ba64 to 0x37bb64, per voice: the volume, the fraction of a sample
 * reached, where the sample loops to (0: it does not), where it ends, the step
 * of 16 fraction bits, the first side's volume, the pan, the second side's
 * volume and the rate. */
extern int32_t dat_37ba64[8];
extern uint32_t dat_37ba84[8];
extern const uint8_t *dat_37baa4[8], *dat_37bac4[8];
extern uint32_t dat_37bae4[8];
extern int32_t dat_37bb04[8], dat_37bb24[8], dat_37bb44[8], dat_37bb64[8];

/* 0x13aa9a: stops the Sound Blaster's output. 0x13adca: starts it.
 * 0x13c470 and 0x13c672: the start of the mixers' code, which 0x13b7f1 locks,
 * and the routine that follows it. */
void sub_13aa9a(void);
void sub_13adca(void);
void sub_13c470(void);
void sub_13c672(void);
/* 0x1165c5: the length a file has unpacked. */
int sub_1165c5(const char *name);
/* 0x13ac38, 0x13ac88, 0x13aceb, 0x13ad53, 0x13aed0, 0x13af91, 0x13af9f,
 * 0x13b093, 0x13b0d4, 0x13b13f, 0x13b1b7, 0x13b326, 0x13b51e, 0x13b5d4,
 * 0x13b6c0, 0x13b7f1, 0x13b94f */
void sub_13ac38(int voice, int rate);
void sub_13ac88(int voice, int volume);
void sub_13aceb(int voice, int pan);
void sub_13ad53(int voice, const uint8_t *begin, const uint8_t *end, int rate,
                const uint8_t *loop, int volume, int pan);
void sub_13aed0(int rate);
void sub_13af91(int rate);
void sub_13af9f(void);
void sub_13b0d4(const void *start, uint32_t bytes);
int sub_13b13f(const int8_t *from, uint8_t *to, uint32_t bytes, int rate,
               int new_rate);
int sub_13b1b7(const char *name, int rate, int new_rate);
void sub_13b326(void);
void sub_13b51e(const uint8_t *from, uint8_t *to, int bytes, int rate,
                int new_rate);
void sub_13b5d4(void);
void sub_13b6c0(int slot, const char *name);
int sub_13b7f1(int rate);
void sub_13b94f(void);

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
extern uint8_t *dat_37bd30, *dat_37bd60, *dat_37bd6c, *dat_37bd70;
extern cdreq_t *dat_37bd5c, *dat_37bd68;
extern cdseek_t *dat_37bd7c;
extern uint16_t dat_37bd57;
extern int32_t dat_37bd8c;
extern int32_t dat_37bd90;
extern uint8_t *dat_37bd2c, *dat_37bd64, *dat_37bd74, *dat_37bd78, *dat_37bd88;
extern cdplay_t *dat_37bd80;
extern cdhead_t *dat_37bd84;
/* 0x13b968, 0x13ba01, 0x13ba27, 0x13ba82, 0x13ba92, 0x13bb2a, 0x13bbd4,
 * 0x13bc7d, 0x13bd68, 0x13be2c */
void sub_13b968(void *request);
void sub_13ba01(uint32_t address, uint8_t *minute, uint8_t *second,
                uint8_t *frame);
int sub_13ba27(uint32_t address);
uint32_t sub_13ba82(const void *address);
uint32_t sub_13ba92(void);
void sub_13bb2a(uint8_t *to);
void sub_13bbd4(const uint8_t *from);
void sub_13bc7d(void);
void sub_13bd68(int16_t track);
void sub_13be2c(uint32_t sector);
void sub_13be93(uint32_t start, uint32_t end);
void sub_13bef2(void);
void sub_13bf2d(void);
void sub_13bf45(uint32_t start, uint32_t end);
int16_t sub_13bf70(void);
void sub_13c019(uint8_t lock);
int sub_13c087(void);
void *sub_13c0cd(int size);
int sub_13c237(void);
int sub_13c23d(char letter);
int sub_13c28d(int unit);
int sub_13c2a4(int track);
void sub_13c370(void);
int sub_13c121(void);
void sub_13c3ad(void);
void sub_13c408(void);
int sub_13c459(void);

/* The serial port's driver, from 0x13c675. A frame of the network game, as it
 * is sent: only the low byte of number goes, and of each of bits the bits
 * 0x33 (so unit_13c675.c; the rest of the names say no more). */
#pragma pack(1)
typedef struct {
    uint32_t number;
    union {
        uint8_t data[7];                /* as 0x13c962 packs them */
        struct {
            uint32_t keys;              /* 0x13d337's, or 0xd72b524d */
            int8_t field_8, field_9, field_a;
        };
    };
    union {
        uint8_t bits[2];
        uint16_t field_b;
    };
} netframe_t;
#pragma pack()
STATIC_ASSERT(netframe_t_size, sizeof(netframe_t) == 0xd);
STATIC_ASSERT(netframe_t_bits, offsetof(netframe_t, bits) == 0xb);
/* 0x37fb28: a frame for each machine. The serial driver and 0x13d9c1 use the
 * second (0x37fb35) as the last frame taken. */
extern netframe_t dat_37fb28[16];
/* 0x13c675, 0x13c6e0, 0x13c7c4, 0x13c883, 0x13c962, 0x13c9fb, 0x13cd7d,
 * 0x13d03c, 0x13d062 */
void sub_13c675(void);
void sub_13c6e0(void);
void sub_13c7c4(int irq);
void sub_13c883(void);
int sub_13c962(const netframe_t *frame);
int sub_13c9fb(netframe_t *frame);
int sub_13cd7d(int port, int bits, int stop_bits, uint32_t parity,
               uint32_t baud, uint32_t clock, int irq, int fifo);
void sub_13d03c(void);
void sub_13d062(void);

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
extern netbuffer_t *dat_37faa8[32];
/* 0x13d4d3, 0x13d509, 0x13d526, 0x13d566, 0x13d5b0, 0x13d603, 0x13d640,
 * 0x13d68f; and 0x13d17a, 0x13d19d, 0x13d337 */
void sub_13d17a(void);
void sub_13d19d(uint32_t keys);
uint32_t sub_13d337(void);
void sub_13d4d3(int a, int b, int c);
void sub_13d509(void);
int sub_13d526(void);
int sub_13d566(void);
void sub_13d5b0(int number, dpmiregs_t *real);
int sub_13d603(int buffer, int machine);
int sub_13d640(int a, int b);
void sub_13d68f(void);
/* 0x13d74d, 0x13d8f9, 0x13d9c1, 0x13d9f9, 0x13da2b, 0x13daf9, 0x13dc31,
 * 0x13dc89, 0x13dc93, 0x13dd67, 0x13ddf7, 0x13de2a, 0x13de64; and 0x13cc00,
 * which takes a frame from the serial port (not in C) */
int sub_13cc00(netframe_t *frame);
void sub_13d74d(int machine, netframe_t frame);
void sub_13d8f9(int buffer);
void sub_13d9c1(void);
int sub_13d9f9(void);
void sub_13da2b(void);
int sub_13daf9(void);
void sub_13dc31(void);
int sub_13dc89(void);
void sub_13dc93(void);
void sub_13dd67(void);
void sub_13ddf7(void);
void sub_13de2a(void);
char *sub_13de64(const char *text, const char *key);
/* 0x13ded3, 0x13df69, 0x13e1ca, 0x13e283, 0x13e2fd, 0x13e372, 0x13e555,
 * 0x13e7b1, 0x13ea65, 0x13ed16; and of the serial port's, not in C: 0x13c8d3,
 * which puts a byte in the ring to send, 0x13c926, which takes one received or
 * returns -1, and 0x13caee, which sends a frame */
int sub_13c8d3(uint8_t byte);
int sub_13c926(void);
void sub_13caee(const netframe_t *frame);
void sub_13e555(void);
void sub_13e7b1(void);
void sub_13ea65(void);
void sub_13ed16(void);
/* 0x13ee11, 0x13ee5d, 0x13ee81, 0x13eeca, 0x13ef86, 0x13efc4, 0x13efe5,
 * 0x13f201, 0x13f225, 0x13f38f */
uint32_t sub_13ee11(void);
void sub_13ee5d(void);
void sub_13ee81(void);
void sub_13eeca(void);
void sub_13ef86(int machine, int slot, int team);
int sub_13efc4(int machine, int slot);
void sub_13efe5(void);
int sub_13f201(char c);
void sub_13f225(void);
void sub_13f38f(const char *text);
/* 0x13f3e3 */
void sub_13f3e3(void);
/* 0x1163b7 takes the oldest of the keys queued, 0 for none; 0x1163e2 queues
 * one. */
uint8_t sub_1163b7(void);
void sub_1163e2(uint8_t key);
/* 0x116379: hands a key to its entry of the table at 0x16f62c. */
void sub_116379(uint8_t key);
/* 0x13f8b9, 0x13fcba, 0x13fd6a */
void sub_13f8b9(void);
void sub_13fcba(void);
int sub_13fd6a(int value);
/* 0x14a122: copies an 8x8 picture from a source 480 bytes wide to one 640
 * wide (not in C). */
void sub_14a122(const uint8_t *src, uint8_t *dst);
/* 0x26def0: the 8-wide font, from the space on. */
extern uint8_t dat_26def0[];
/* 0x37bda0: the strip a net message scrolls through, 640 bytes a row; the text
 * is drawn at 0x37d6a0, 10 rows down. 0x172929: the part of it shown, 0 for
 * none. */
extern uint8_t dat_37bda0[];
extern uint8_t *dat_172929;
void sub_13ded3(void);
int sub_13df69(void);
int sub_13e1ca(void);
void sub_13e283(void);
void sub_13e2fd(int machine);
void sub_13e372(void);

/* The network game's machines. 0x37fccc: how many there are. 0x37fbf8: their
 * addresses, a network's 4 bytes and a node's 6. 0x37f148: each one's place in
 * the order of the addresses. 0x37fcfc: which is first in it. 0x1727e8: the
 * socket. */
extern int32_t dat_37fccc, dat_37fcfc;
extern uint8_t dat_37fbf8[16][10];
extern int32_t dat_37f148[16];
extern int32_t dat_1727e8;
/* 0x161b12 */
extern char dat_161b12[];
/* 0x37fcf4: set if machine 0 is first. 0x37f108: the machines in the order of
 * their addresses. */
extern int32_t dat_37fcf4;
extern int32_t dat_37f108[16];
/* 0x1727b8, 0x1727bc: where the next byte to send goes and the next one the
 * UART is given from, in the ring at 0x37f1a8. volatile: unit_13c675.c. */
extern volatile int32_t dat_1727b8, dat_1727bc;
/* 0x171f73: the file of settings, or 0. */
extern char *dat_171f73;

#endif
