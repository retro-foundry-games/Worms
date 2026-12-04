# Structures

Declarations: `reconstruct/src/worms.h`. Addresses are linear.

**Confirmed** means the instructions show it. **Inferred** means a reading of
what they are for, or a bound nothing checks.

## Method

Recursive descent over the code object (0x110000-0x14a28a) from the codemap's
routines and jump tables, plus 0x110e85 and 0x111ea0: 64950 instructions,
2018 data addresses with a constant displacement. For each: access widths,
extensions, the conditional jump after a compare, and, for indexed accesses,
the multiple of the index (register values followed within a basic block).
Not seen: an access through a pointer held in a register with no data
displacement, and code the descent does not reach. So "no access of another
width" means none by displacement.

## The game state: 0x1b4e bytes

| claim | status | evidence |
| --- | --- | --- |
| 0x11041d copies 0x33706a-0x338bb8 to 0x33551c-0x33706a; 0x110437 copies it back, then calls 0x12a334 | confirmed | the two routines; both match as struct assignments |
| Nothing addresses the copy except those two routines | confirmed | the only displacements or immediates in the copy's range are their two operands. 0x33704e-0x337066 also appear, but as the live array's addresses less 0x1c: the loops at 0x12b526-0x12b619 step the register before using it |
| Their only callers are 0x12acdd and 0x12ad7e, in 0x12acc2 | confirmed for direct calls | scan for `call`/`jmp` rel32 |
| It is the state an instant replay restarts from | inferred | below |
| It is one object in the source | inferred | it is copied whole and its parts tile it exactly. The copy alone would also fit adjacent objects copied by size |
| It is packed | confirmed as layout | one 16-bit field at 0x3388ce; the 32-bit fields before it lie at 2 mod 4, those after it at 0 mod 4 |

0x12acc2 acts on `replay_state`. On 1 it calls 0x11041d, saves `input_timer_ticks`,
zeroes the stream index `replay_pos` and sets `replay_recording` to the tick counter
0x338b84. On 2 it bounds the length `replay_length` to 0x3e80, calls 0x110437,
restores `input_timer_ticks`, rewinds the index and sets `replay_playing`. While
`replay_playing` is set it calls 0x12ab9d, which feeds values from the uint32
stream `input_replay_record` back at the recorded ticks; while `replay_recording` is set,
0x12aa78 appends to that stream when 0x3354f4, 0x3354f0 or 0x3354e0 change.
Hence: `replay_recording` recording since, `replay_playing` replaying (inferred).

## Layout

The arrays tile the first 0x1854 bytes with no gap or overlap: each ends where
the next one's lowest displacement is.

| offset | address | element x count | stride | count |
| --- | --- | --- | --- | --- |
| 0x0000 | 0x33706a | 28 x 10 | confirmed | confirmed: 0x130992-0x130d98 ends at 0x118. 0x12b4f5, 0x12b558 and 0x12b5c2 fill 5, 0x12b62c 8 |
| 0x0118 | 0x337182 | 40 x 24 | confirmed | confirmed: 0x13097c (0x3c0), 0x13049a (0x18) |
| 0x04d8 | 0x337542 | 172 x 16 | confirmed | confirmed: 0x12ca67 (`cmp ecx, 0x10`), 0x1158bd (0xac0) |
| 0x0f98 | 0x338002 | 12 x 4 | confirmed | confirmed: 0x110456 |
| 0x0fc8 | 0x338032 | 36 x 9 | confirmed | inferred: 0x113934 clears 8 from the first (0x113a2c) |
| 0x110c | 0x338176 | 36 x 2 | confirmed | confirmed as a base of its own: 0x12c9dc adds its argument times 36 to 0x338176, 0x12ba66 a variable that is 0. Only entry 0 is seen in use; the count is inferred from where 0x1154 starts |
| 0x1154 | 0x3381be | 36 x 5 | confirmed | confirmed: 0x12f422, 0x131b10 and 0x113934's clearing (0x113a5a) all index from 0x3381be, 0x12f515 ends at 5 |
| 0x1208 | 0x338272 | int32 [88], 22 per team | confirmed: 88 and 4 | confirmed: 0x1137fb fills four rows, 21 from `match_weapon_stocks` and the 22nd from `match_extra_stock` |
| 0x1368 | 0x3383d2 | 32 x 32 | confirmed | confirmed: searches at 0x130eeb, 0x130f56 (0x400) |
| 0x1768 | 0x3387d2 | 44 x 1 | confirmed: indexed by 44 | inferred: only one fits. The loops at 0x1158c5 use index 0 only |
| 0x1794 | 0x3387fe | 24 x 8 | confirmed | confirmed: 0x12b35a (0xc0) |
| 0x1854 | 0x3388be | scalars and small arrays, to 0x338bb8 | | |

- **Fields.** Every access by displacement is 32-bit, except: 0x3388ce is
  16-bit (confirmed, about 200 accesses); `test byte` on a few flag fields,
  `xor byte` on 0x338a90-0x338ab8 and one byte load of 0x3388e0, which are
  narrowed operations on 32-bit fields (inferred).
- **Signedness.** `int32_t` where nothing says otherwise (inferred). No load
  of a state field is followed by `shr` or `div`. 0x338b84 is compared with
  `jbe`/`ja`: unsigned. One `jbe` at 0x1184c0 tests worm `x`, which
  other compares treat as signed: left `int32_t`. 0x3388ce is zero-extended:
  `uint16_t`.
- **Unaddressed dwords** inside an element are declared as fields to keep the
  offsets. Nothing shows they exist as separate members.
- `int32_t[4]` at 0x338a4c (indexed `(n + 1 & 3) * 4`) and 0x338b5c (cleared
  by the loop at 0x113a06, indexed per team at 0x11844b): confirmed stride;
  counts inferred. The other indexed accesses in the scalar part (0x338a90 on)
  were not made into arrays.

### The 172-byte record (`worm_t`)

The base is 0x337542, not 0x33755a as the first units had it: the lowest
displacement indexed by 172 is 0x337542, and 16 elements from there end at
0x338002, where the next array begins. 0x33755a is `x`.

| claim | status | evidence |
| --- | --- | --- |
| One per worm, 4 consecutive per team | inferred | 16 elements; 0x118436 sums `energy` over 4 consecutive ones, and when the sum is 0 shows an elimination message |
| `energy` (+0x64) is the energy | inferred | that sum |
| `x`, `y` (+0x18, +0x1c) are the position in 1/512 pixel | inferred | drawn at value / 512 less a constant (0x1110f9) |
| `name_length` (+0x54) is the name's length | inferred | set by the loop over the 16-byte names at `worm_names` (0x11147f's unit) |
| `anim_frame` (+0) has flags | inferred | `test byte, 0xf` at 0x11eeb8 |

The names of the other records and of all fields are readings of their uses
(inferred); *Renamed fields* below maps the earlier `rec<size>_t` and
`field_<offset>` names to them.

### Teams' stock and the weapon panel

- `stock[team * 22 + weapon]` is what each team has of each weapon, -1 for
  unlimited (inferred: 0x113896 adds to all but the -1 entries; 0x114847 lets
  an entry be taken only when its count is not 0).
- 0x113635 stores 0x201db0 in worm `picture` and `picture_right`: pointers
  (confirmed by the value; what is drawn from them is inferred).
- `weapon_line` (0x3389ec) holds a text address (confirmed: 0x113635 stores
  0x164374, and 0x114c65 a panel entry's first member, which 0x11a349 shows).
- 0x16f3b4, outside the state: 20-byte entries `{text, handler, icon,
  no_hover_select, weapon}`, two pages of 12 (confirmed stride and members
  used; the names are inferred): `panel_entry_t` in `worms.h`.

## Outside the state

- `match_team_tallies`, 12 bytes x 4: per team, two values the energy bars are drawn
  from (`bar_shown` moves towards `bar_total`, 0x1121b2) and a third dword.
  `match_team_energies` is an `int32_t[4]` before it. The grouping is inferred: the
  instructions address these by constant address only.
- Structures only one unit uses stay in that unit until a second one needs
  them: `bar_t` (12 bytes, 0x174f00) and `message_t` (0x174f48).

## The challenge missions (0x17293c-0x1745f2)

- 25 records of 0x126 bytes, `mission_t` in `worms.h`. 25 of them end at
  0x1745f2, where a separate int32_t flag lies (0x13fe87, 0x120d8e), with the
  chosen mission's number from 0 behind it at 0x1745f6.
- +0 is the number from 1 (the data), which puts the base at 0x17293c and not
  at 0x172940; +4 a title and +8 eight lines of text (0x124300 draws them),
  +0x28 a name (0x112f44), +0xd6 the password that 0x124456 compares what was
  typed with and 0x124300 shows.
- 0x13fe80 copies fields from +0x2c to +0x122 into the options, the teams and
  the starting stocks ("The missions and the rankings" below).
- 0x34399c is the line 0x124300 builds with `sprintf`; the password being typed
  is its 10th character on (0x124499, 0x124456), after "PASSWORD:".

## Outside the state, from 0x114de0 on

- 0x342bd8: 256 bytes, the keys by scan code, copied once a tick from the 256 at
  0x342cd8, which the keyboard handler writes (confirmed: the copy at 0x116054;
  that the indices are scan codes is inferred from 0xf, Tab, switching on what
  0x38, Alt, and 0x32, M, do). One array in `worms.h`: a single key is
  `input_keys[scan code]`.
- 0x37fb28: 13-byte records indexed by `net_first_machine`; the first dword is a tick
  the main loop may run to while `net_game` is set (stride and that member
  confirmed; a recording being played back is inferred).
- 0x174b00: `int32_t[256]`, the squares (confirmed: 0x115a95).
- 0x16f628: a `char *`, what `getenv("WORMSCD")` returns (inferred from the
  name and from its use as a `%s` argument).

## The view (view.c)

- State fields (use inferred): `zoom` the zoom, 65536 to one (bounded to
  1..0x20000 by 0x117cb7); `view_x`/`view_y` the view's corner in the
  landscape; `view_qx`/`view_qy` the view's centre in quarter pixels, less
  (160, 84), moved towards `view_target_qx`/`view_target_qy` by a fraction `view_follow_mode`
  chooses (0x117e20); `shake_size`, `shake_phase`, `shake_dy`, `shake_dx`
  the screen shake's size, phase and y and x offsets (0x117f9d).
- 0x243fb0: five banks of eight water frames of 18 rows of 132 bytes (confirmed
  strides 0x948 and 0x4a40; five banks end exactly at 0x25b2f0, the view's
  buffer).
- 0x2addb0 landscape, 960 wide; 0x30c8b0 and 0x320cb0 two layers 324 wide
  (confirmed as the pitches passed to 0x1402cc and 0x142cf0).
- 0x1658af: an unaligned `int32_t[256]`, read at `phase` and `phase + 80`.

## Turns (0x118053-0x11a431)

- 0x1cfb50: 20-byte entries `{sprite, x, y, width, height}`, `view_sprite_count` of
  them, drawn last first by 0x1180c2 (confirmed).
- 0x16f6a0: `int32_t[4]`, indexed by team (confirmed: 0x11849f writes
  `[worm / 4]`, 0x11941c reads `[match_last_team]`). `main.c` declares four
  separate globals there; they should become this array in `worms.h` when that
  unit is next edited.
- 0x16e1dc: 24-byte records indexed by a worm's `animation` (stride confirmed;
  only the first dword is read by 0x11994a). 0x16e08c: `int32_t` per weapon,
  the column of the stock in its panel line.
- Worm fields seen with 0x11994a: `animation` is the action `weapon` leads to
  (inferred), `alt_weapon_3`/`alt_weapon_9` are cleared for all four worms of a team
  when a weapon's stock runs out.

## Weapons (0x11a431-0x11bfa1)

- 0x164374: the weapons' lines, `char[][41]` (confirmed stride: the choosing
  routines pass lines 0 to 24; `[1]`, `[10]`, `[11]`, `[12]` are the timed
  weapons', with the bounce written 25 or 28 bytes in).
- 0x11a431 `(time, weapon, stock, line)` stores `weapon` in the worm's
  `weapon` and `time` in `weapon_damage` (confirmed stores, names inferred);
  `stock >= 0` becomes `stock_index`, the index into `stock`.
- Worm `alt_weapon_5`, `alt_weapon_3`, `alt_weapon_9`: each, set, turns a weapon's key
  into a second weapon (0x11a849, 0x11a70b, 0x11a5bc).
- 0x342bd8: the keys by scan code, `uint8_t[256]` (confirmed: 0x11aa26 reads
  F1-F11, 1-5, `-` and `=`; 0x11b6b2 the up and down arrows). 0x11aa26 keeps
  the F key pressed in `fkey_pressed`, the last one in `fkey_prev` and
  `fkey_last`, and one toggle per key in `fkey_toggle_f1`-`fkey_toggle_f11`.
- 0x16e1dc: the 24-byte records also have `int32_t` members at 0x0c and 0x10,
  which 0x11b8a1 copies to the worm's `picture_dx` and `picture_dy`.

## Shared functions

`worms.h` declares each function more than one unit uses. One pair of
declarations disagreed: 0x118117, now `(src, dst, x, y, width, height,
src_pitch, dst_pitch)` as its clipping against 320 and 168 reads them
(confirmed for the four register arguments and the first two on the stack; the
pitches are inferred).

## What typing does to the code

- 0x11041d, 0x110437, 0x110456: match, and the byte comparer checks the member
  offsets (moving 0x110456 to the wrong array is reported by address).
- 0x110fe9 and 0x11103b match only with these globals typed as members of one
  object; as loose globals they differed (62/82 bytes with 20 differing, and
  189/190 with 97). So loose globals and members do not compile alike under
  Watcom 10.0a. This supports, but does not prove, that the original reached
  these through one object.
- 0x112282, which sums `energy` and writes `match_team_tallies`, went from 241 bytes
  to 312 against the original's 310; it does not match yet.
- No function that matched, or was unverified, changed status.

## The animation table and the sheets (0x11d67a, 0x11dbf1, 0x11e41c)

- 0x16e1dc, 24-byte entries indexed by a weapon (0x11d67a takes weapon) or
  an animation (the worm's `animation`). `first_frame` times 16 goes to a worm's `anim_frame`;
  `offset_x` and `offset_y` to its `picture_dx` and `picture_dy`, which 0x11ca4c
  adds to the position it draws the worm at: offsets of the picture. 0x11dbf1
  writes an entry, with `last_frame = first_frame + 1`.
- Pictures 0x11dbf1, 0x11e41c and 0x11e6d6 choose lie in the 320-wide graphics
  at 0x201db0 for one facing and, at the same row and column, in the mirrored
  copy at 0x26edf0 for the other: row 384 column 224 (plus 0 to 64), row 688
  columns 240 and 304.


## The animation's tick (0x11ef72, 0x11f2dd)

- 0x16e1dc: `last_frame` is the last frame, `frame_step` what a tick adds to the
  worm's `anim_frame` (1/16 frame; 0x11ef72 branches on its sign, 0x11f2dd
  multiplies it by the worm's `walking`) and `action_frame` the frame from which
  0x11ef72 calls 0x11dddb. All confirmed as `int32_t` by signed compares and
  `imul`.
- Worm `energy`, `pending_damage` and `label_hidden`: 0x11f494 adds a hit to
  `pending_damage`; with `damage_dealt` set and `pending_damage >= energy` it clears both
  and sets `label_hidden`. `last_attacker` is the worm that last hurt this one
  (0x11f7e4, inferred), `refresh_ticks` is set by 0x11f765 for a worm without
  energy.

## Remarks and damage (0x11f7e4-0x11fd16)

- 0x11f7e4 takes `worm_hurt_most - 1` for the worm just hurt and sets `full_damage_hit`,
  `hurt_self`, `hurt_own_team`, `first_blood`, `hurt_enemy` and `same_victim_again`,
  with the victims in `worm_remark_victim`, `worm_remark_last_victim` and `last_victim`. 0x11f943
  picks one sound by these and by `long_shot_hit`, `first_worm_out`, `worm_left_landscape`,
  `near_miss_own`, `near_miss_other` (with `worm_remark_near_miss`) and `revenge_hit`.
- 0x11fc4a takes each worm's `pending_damage` off `energy` and sets `damage_display` to
  0x9600; 0x11fd16 counts that down by 0x170 a tick and 0x1200d1 draws
  `damage_display / 512` as the height of what rises over the worm (confirmed
  accesses; "damage display" inferred). `dying_worm` and `farewell_ticks` are the
  worm that died and the ticks before its farewell.
- Worm `picture` and `picture_right` (`uint8_t *`): this tick's picture in the
  sheet of the worm's facing and at the same offset in the one at 0x201db0;
  0x1202d9 rebases `picture_right` into the mirrored sheet.
- 0x1c8350 holds the worms' labels, three to a row of 12 lines. (0x1c6a50 is
  the second half of the 40-line message strip at 0x1c5150.)

## Palette fades (0x1204c9-0x1205b1)

- 0x171cd4 level, 0x171cd8 its target, 0x171cdc the number of colours, 0x171ce0
  `tick_count` at the last step, 0x171cd0 the palette faded to (0: scale),
  0x171ce8 set when 0x3575bc has to be loaded into the VGA (0x120593), 0x171cec
  cleared and set by each step. 0x171ce4 is set by 0x12051a, which starts a
  fade of the shown palette to black: 0x1204c9 returns whether that fade has
  reached level 0.

## Screens of text and the team list (0x120969-0x121f16)

- 0x343cfc: 32 entries of 0x14 bytes (`label_t`), a line of text on the
  320x168 view at 0x34a3bc: x, y, width, height, text. 0x120969 stores one,
  0x120b1c returns the one that holds a point (from entry 1), 0x120bd1 copies
  its rectangle back from the picture at 0x1dcf50. 0x3590ac is the last entry
  in use. `menu_label_highlights[32]` counts highlights per entry; a highlighted line is
  drawn from the font's second sheet (0x171d11). The arrays follow each other:
  `menu_team_order[16]`, `menu_label_highlights[32]`, the entries, the faded palette at
  0x343f7c and the font at 0x34437c.
- 0x1709e0: 16 records of 0xaa bytes (`team_t`): five names of 18 bytes
  (the team's, 8 shown; four worms', 16), copied by 0x12174c into
  `team_names` and `worm_names`; then four arrays of five int32_t at 0x5a,
  0x6e, 0x82 and 0x96, one element per name (0x121a9b, 0x121df5). The one at
  0x82 holds whether the name is not blank (its first element: whether the
  team can be chosen). `dat_170a62` is that word.
- 0x1717c8: 16 records of six int32_t, one per team; 0x121069 prints the ones
  at 0, 4, 0xc, 0x10 and the difference of the last two, 0x121194 sorts by
  0x14 and 0. 0x171728 and 0x171778 hold an int32_t per team (0x121df5 sets 3
  and 100); 0x171728 selects one of the four lines of `menu_control_names`.
- 0x171d7c: 16 `char *`, the table's lines. 0x171dc4: five `char *`, the
  lines in which a team's names are edited, from their 14th character.

## The stocks' screen and the cheat (0x121fb1-0x122366)

- 0x1719e4: `int32_t[21]`, the starting stock per weapon. 0x122153 copies
  elements 18 to 20 into every team's row of `stock`; they are not
  symbols of their own. 0x122021 shows a negative stock as " ON", 0 as "OFF".
- 0x171e0a: 18 `char *`, the screen's lines, on a 2-byte boundary; 0x1220a0
  indexes it 0 to 17, and 0x1222e1 rewrites lines 3, 5 and 9 from six arrays
  of 11 characters at 0x171e52-0x171e93.
- 0x171e94, 0x171e98, 0x171e9c: int32_t that keep stocks 20, 18 and 19 while
  the cheat is off. 0x171ea0, 0x171ea4: how much of each of two 6-byte codes
  (0x171ea8, 0x171eae) 0x122211 has been given; each is complete above 5.
- 0x16f700: whether that cheat is on.

## The audio options and the switches (0x1223c2-0x122aa6)

- 0x171ec4: seven `char *`, the audio options' lines; 0x171f30: three, the
  switches' lines. 0x122519 writes a value at the 23rd character of a line.
- The values: 0x1719cc, 0x1719d0 and 0x1719d4 step through 0 to 10;
  0x171ee0 through 0 to 68 (a sound's number, 59 played as 3); 0x171ee4
  through 0 to 16, an index into `int32_t menu_track_numbers[17]` at 0x171ee8, whose
  elements are 0x110096's first argument (0x171f28 is element 16, not a symbol
  of its own); 0x16f704 through the `file_list_count` names of `landscape_names`.
- 0x122a31's switches are 0x1719dc, 0x335510 and 0x171bac.

## The custom files' list and load/save (0x122c34-0x122ebd)

- 0x122c34 lists 8 of `landscape_names`'s names from `file_list_pos`.
- 0x171f3c: `char[11]`, the name of the kind of file listed, filled by
  `sprintf` from 0x1616da or 0x1616e5; 0x171f47: int32_t after it, 1 for the
  first kind. 0x171f4b: five `char *`, the lines of the load and save screen.

## The saved block (0x122fdf-0x1230ac)

- 0x1709e0-0x171cb7: 0x12d8 bytes that 0x122fdf writes to the file named by
  `char *` 0x171f73, 0x123037 loads, and 0x123037 and 0x12307c first set to
  the copy at 0x16f708 (`mov ecx,0x4b6; rep movsd`). So `menu_teams`,
  0x171728, 0x171778, `menu_league_records`, 0x1719a8, 0x1719cc-0x1719e4 and
  `menu_team_flags` are members of one object: `saved_t` in `worms.h`, `saved_settings`, with each old
  global a macro for its member (the whole-block copies, loads and saves
  are one defined object; `docs/undefined-behaviour.md`).
  0x12300b writes 0x12d8 bytes from 0x357dbc, the block's second copy, to the
  same file.
- 0x171f77: which of three things 0x123146 asks about (0 to 2).

## The ranking (0x12334b-0x1235c8)

- `menu_teams`, 0x171728, 0x171778 and `menu_league_records` have 20 elements, not 16:
  0x12334b runs team to 20 over `menu_teams` (`cmp [esp+0xc], 0x140000`), and
  20 elements make each array end where the next global starts (0x171728,
  0x171778, 0x1717c8, 0x1719a8). The loops that print and clear counts run to
  16. `team_t`'s matches divides kills in the ranking's score.
- 0x3439bc: 80 records of {worm (team << 16 | name 1 to 4), score}, sorted
  whole (two `movsd` per copy); it ends at `menu_team_order`.
- 0x171f83: eight `char *`, the ranking's lines: name at 0, team at 17, points
  at 25. 0x171f7f: int32_t, ticks until the screen closes. 0x171f7b: the
  action pending, its countdown in the high half.


## The option pages (0x123607-0x1243ec)

- 0x171fa3, 0x171fcf: eleven `char *` each, the first and second page's lines;
  0x171ffb: five, the third's. A value is written from the 25th to the 30th
  character of a line. The third ends where 0x17200f lies.
- The pages' settings are int32_t between 0x1719ac and 0x1719c8, at 0x171a3c to
  0x171a44, and from 0x171b68 to 0x171ba4, all inside the saved block. Every
  instruction names its setting by a constant address, so nothing shows the
  runs to be arrays.
- 0x338940 (`round_running`) gates the round's tick (0x124a85); 0x33893c
  (`turn_ticks`) takes 50 times `opt_turn_seconds`.

## The rankings of the challenge mode (0x124426-0x1247b3)

- 0x171bb0: records of 24 bytes at the end of the saved block, ten of them
  shown: a name (8 bytes of it are shown; its size, 16, is what is left before
  +0x10), an int32_t shown in 5 characters and an int32_t shown as a
  percentage of 25 (0x12460d). 0x14013c sorts 11 (below).
- 0x172017, 0x17203f: ten `char *` each, the two screens' lines; 0x17200f: an
  int32_t, whether the password is being typed; 0x172013: its length.

## The round's end and the match's statistics (0x124bba-0x125f35)

- 0x34369c: 16 records of 48 bytes, one per worm, indexed by `i` and `i * 0xac`
  side by side (0x125821, stride 0x30 at 0x1259b2). Their end, 0x34399c, is
  where the password's line lies. 0x125821 reads +4, +8, +0x18, +0x1c, +0x20,
  +0x24, +0x28 and +0x2c as int32_t; 0x126d38 writes +0 (from the worm's
  energy) and +0x18, 0x126f12 sets +0x18 to 1 and clears all the others but
  +0, and 0x126f6c reads and writes more. Twelve int32_t: `worm_match_stats_t`.
- Of a team's record at 0x1709e0, +0x6e takes the sum of a record's +0x28,
  +0x5a of its +4, and +0x96 is counted, each for names 1 to 4 (0x125991).
- Lines with a number in them, written in place: 0x17209a (+13, +16),
  0x1720d8 (+17, +20), 0x1720f3 (+6, +9, +13, and the 'S' at +21), 0x172077
  and 0x172091 (+6), 0x1720ad and 0x1720cb (+10), 0x17212f (+15). 0x1720ef is
  an int32_t ahead of 0x1720f3: the number of the match's rounds.
- 0x17212b: a `char *`; 0x125370 prints the next mission's password, as a
  format, from its 19th character and then draws it whole.
- 0x17210b to 0x17211b: five int32_t that 0x124fb0 sets aside and 0x12500c puts
  back.
- 0x172158: 11 `char *`, the credits' lines, each byte moved up by the line's
  index plus 1 over at most 32 (0x125e33 undoes it, 0x125eb1 does it).
- In the original, 0x125370 writes the mission's number from 1 into 0x1720cb
  and from 0 into 0x1720ad, the line for after a time out (0x1253c4 has no
  `inc`).

## Typing a team's names (0x125ff1-0x126bac)

- 0x171d29: the line being typed into, 1 to 5, or 0. 0x359098: a `char *` to
  its name, `menu_team_name_lines[n - 1] + 13`; 0x359094: 8 for line 1, else 16;
  0x171d2d: the cursor's index. 0x1721b4 is set when a key changed the line
  (nothing found clears it); 0x1721b0 counts down ticks without keys.
- 0x171a50, 14 bytes per team: an int32_t at 0, the number of the team's flag
  (0 to 7, 0x126646; 0x1263bd draws the 13x14 picture 16 pixels times it into
  0x200c30), then at 4 the 8 characters that 0x1266ac copies from a name of
  `landscape_names`. The last 2 bytes are not seen used. It is `team_flag_voice_t` in
  `worms.h`, packed, its number of records not shown.
- 0x171d31 holds at +7 the three digits of the team's `menu_team_energies`, 75 to 500
  in steps of 25.
- 0x342bf9 and 0x342c0a are the keys of scan codes 0x21 and 0x32 in
  `input_keys`, 0x342c02 and 0x342c0e the shift keys.
- The front end's tick, 0x126a11, switches on `menu_screen`, the screen, 1 to
  46, through the table at 0x126959.

## The count of turns and the end of a round (0x126f6c-0x127616)

- 0x34365c, 0x34366c, 0x34367c, 0x34368c: four `int32_t[4]`, one element per
  side, ending where `match_worm_stats` starts; all are indexed by a side (0x127338,
  0x12789e) and 0x1270df clears the first three in one loop. Per side: worms
  lost (0x127338), rounds of the match won (0x12789e; `opt_rounds_to_win` of them win
  it), what other sides lost in its turns (0x127338, 0x127483) and the worms it
  had after the last turn. 0x126def clears two elements of 0x34366c, which
  `frontend.c` declares as `match_rounds_won` and `dat_343670`: they are
  `match_rounds_won[0]` and `[1]`.
- Of a record of `match_worm_stats`, 0x126f6c counts: +0 the energy as last seen, +4
  other sides' worms finished off in its turns (+0x1c the most in one), +8
  times it lost energy, +0xc times another side's worm lost energy in its turn
  (+0x24 how much), +0x10 and +0x28 incremented when it has none left (+0x18
  then 2), +0x14 the sum of `turn_direct_hits` over its turns, +0x20 energy it lost,
  +0x2c its turns.
- 0x1721c0: the worm whose turn is counted, -1 before the first turn, -2 once
  the round is over; 0x1721c4: the earliest tick for the next count.
- 0x127483 orders `int order[4]`, the side in the low 4 bits; 0x172123 takes
  the number of sides sharing the first place and 0x172127 4 less that.
- 0x120404: `int32_t[4]`, the initial values of 0x127338's counts; 0x120414: 3
  bytes, those of 0x1276dd's two characters.
- 0x163f60: nine lines of 41 bytes, credits; 0x127dff compares the sum of
  their checksums (0x127ddc) with 0x685d4392 and exits if it differs.
- `landscape_code_prompt_line`, `landscape_code_shown_line` and `landscape_code_saved_line` are 41-byte lines whose column 26
  0x113137 writes; 0x22c7f0 and 0x22c800 are rows of `gfx_sprite_sheet`
  (`[545] + 256` and `[545] + 272`).

## The clipped copies (0x12808b-0x128258)

- Both take the source and the x and y in it, the width, the height, the
  destination and the x and y in it and the two pitches (0x1321db pushes
  0x2addb0, the landscape, as the destination and 320 as the source's pitch);
  0x128183 then the line its clipping stops at, 0x12808b an argument it does
  not read and one that selects mirroring.

## What the landscape's routines from 0x128258 use

- 0x30b9b0: `int32_t[960]`, a line of the landscape's surface per column.
  0x128496 sets it to the first line of the column that it marks 129 (0 for
  none); 0x128258 places pictures by it, and 0x128a7b looks for a gap in it and
  writes the bridge's line over the columns it covers.
- 0x16e994: records of 16 bytes, `int32_t` x, y, width and height, of pictures
  in the 320-wide sheet at 0x1ea290 (indexed by 0x128258; their number is not
  known).
- 0x16530f: `int32_t[360]`, the table 0x12871f multiplies by an amplitude and
  divides by 65536 to get a height: a sine (inferred from the use and the 360).
- In the landscape, 128 is empty. 0x128496 marks the pixels of a column that
  are not 128 with 129 and 130 in turn, and 0x128517, 0x128598 and 0x12862b
  fill from those marks with textures.
- 0x3590b0 (`uint8_t[64]`) and 0x3590f0 (`uint8_t[192]`): where 0x129471 and
  0x1294e1 put 16 and 48 four-byte colours of 0x3350b0 aside (bytes 0 on of
  each); 0x129574 puts them back at 0x3350b0 + 0x40 and + 0x200, at colours 16
  and 128 on, as far on as the two routines move the pixels.

## What the loading of a landscape uses

- 0x16ddf3: records of 8 bytes, two `int32_t`, indexed by `*8` (0x110074,
  0x11009c, 0x1100df): the first goes to 0x13c2a4 and the second to 0x335518,
  which counts down: a CD track and its length (inferred; `music_t`). 0x129753
  writes record 18 (0x16de83), the track being the landscape's own. 23 records
  fit ahead of the text at 0x16deab (the bound is inferred from that).
- 0x16ddbb: `int32_t[14]`, ending where 0x16ddf3 starts; 0x129753 takes
  record 18's second value from entry 3 to 13.
- 0x1721e0, 0x1721ec and 0x1721f8: `int32_t[3]`, `[3]` and `[4]`, whose
  values 0x1296fe puts into 0x3389bc, 0x3389c0 and 0x3389c4 (0x1299c9 the last,
  by 0x171b78).
- A landscape file's pictures drawn by hand have its name with the extensions
  "BK1" and "BK2"; "PCX" is put back; the file "INF" holds numbers parted by
  one character each, read with `strtol`.
- 0x176350: where those files are read, up to 0x10000 bytes of the first two.
  0x129dd7 sets the pointer at 0x35b8f0 to it.
- 0x1fce90: 16 records of 16 bytes, ending at 0x1fcf90 (the loop of 0x129eb7
  ends at 0x100): `int32_t`, set to 1 by 0x129ee3 and cleared by 0x129eb7; the
  address of a 16x16 picture in a 320-wide sheet; and its x and y in the
  landscape. The record's number is the bit 0x129ee3 sets in the cells of the
  map at 0x196350 under the picture's pixels. That map is `uint16_t[200][480]`
  (0x129eb7 clears 0x2ee00 bytes); 0x129ee3 indexes it as one run, `y / 2 *
  480 + x / 2`.
- 0x3591b0: 256 records of 24 bytes (0x12a65c refuses a 257th): what a copy
  drew over, as its arguments: source, destination, width, height and the two
  pitches. The destination's bytes are stacked from 0x176350 (the pointer at
  0x35b8f0, the count at 0x172238) up to 0x186350 at most; 0x12a5b3 puts them
  back.
- 0x186350: `uint32_t` words of the replay's record (inferred), 0x12aa78
  writing and 0x12ab9d reading at the index at 0x172248; 0x12acc2 plays at most
  16000 (0x17224c), and nothing found holds the writing to a length. A word
  with 0 in its top four bits is a tick's number; with 1 to 4, the new value of
  0x3354f4, 0x3354f0, 0x3354e0 or the keys' bits, in that order. 0x35b8ec,
  0x35b8e8, 0x35b8e4 and 0x35b8e0 hold the four as last written or read. The
  keys' bits are 0x12a7e6's, for the table at 0x342bd8.
- A picture whose address lies from 0x26edf0 up to 0x2ac1f0 is read by
  0x129ee3 from 0x201db0 at the same offset, each line from its right end.
- 0x33706a (`bomblets`): 0x12b4f5, 0x12b558, 0x12b5c2 and 0x12b62c write
  `x`/`y` as a point in 1/512 pixel and `speed_x`/`speed_y` as
  its speeds (inferred); the first three leave 0, 54 or 67 in `weapon`,
  numbers 0x12b76b compares with a worm's `weapon`; all clear `fuse` and
  `spin`.
- 0x3387fe (`blasts`): 0x12b335 takes the first entry with `x` 0 and
  stores x (-1 for 0), y, 0 and its other three arguments. With all eight taken
  it still reads index 8, in the 4 bytes after the array, before it tests the
  index.
- 0x171a40: with it set, 0x12b335 makes its third argument half as much again,
  at most 90.
- 0x201db0 + 310 * 320 + 256 and + 264, and + 545 * 320 + 256 and + 559 * 320 +
  256: pictures of 6x6 (0x12b76b, 0x12b991) and 16x14 (0x12b6be).
- `timed_shots` (0x338176): 0x12ba66 fills entry 0 with a shot: x and y in
  1/512 pixel, speeds at 0x10 and 0x14, a picture at 0x18 (`uint8_t *`; in the
  mirrored sheets for weapon 11 going left), a count at 0x1c (fuse_ticks, or
  250) and the weapon at 0x20.
- 0x338960 (`impact_picture`) is a picture's address: 0x11f4d7 stores
  0x204e20 (0x201db0 + 38 * 320 + 240), 0x12ba01 adds 16 for each 16 of
  `impact_frame`.
- 0x35b8dc and 0x35b8f8: `int32_t`, where 0x12c9dc leaves a worm's number and
  an entry's x.
- `shots[0]` as 0x12d136 starts it: x and y, speeds at 0x10 and 0x14, a
  picture at 0x18, the weapon at 0x1c and 32 or 20 at 0x20: 0x1c and 0x20 hold
  each other's kind of value in `timed_shots[0]`. 0x12d608 starts bullets the
  same way in entries 0 to 7, with the worm's `weapon` at 0x1c and 0 at 0x20.
- `timed_shots[0]` as 0x12ca71 moves it: `old_x` and `old_y` keep x and y
  of before the move.
- 0x172218: `int32_t`, cleared by 0x12d136 for weapon 56.

## Shots and particles (unit_12d870.c)

- `shots[n]`, as 0x12df80 uses it: `x`/`y` position in 1/512
  pixel (0 as x: not in use), `old_x`/`old_y` the position before the
  step, `speed_x`/`speed_y` speed, `picture` the picture, `kind_or_fuse` the
  kind (0 and 2 turn their picture with their speed; 2 steers), `life_or_kind` a
  count that 0x12df80 steps down and kind 34 ends at 0.
- 0x1d0f50, 1024 records of 18 bytes (`particle_t`): x, y and the two parts of
  the speed as dwords, then two bytes, each stored alone: a colour, from one of
  the set's four dwords of `weapon_particle_colours` (`int32_t[8 * 4]`,
  read at `set * 4 + n`), and a count that 0x12fa63
  increments with `inc byte` and zero-extends. 0x113934 clears all x. 0x12def3
  fills the first 42; 0x12e692 and 0x13020c work in sets of 128, one for each
  of the eight dwords of `weapon_particle_sets`.
- Blasts (unit_12e620.c): 0x12e78f and 0x12ec91 walk the 16 worm records,
  `speed_x`/`speed_y` the speed they throw a worm with, `facing` 1 or -1 by
  the sign of `speed_x`, `thrown` set to 1, `jump_phase` cleared; 0x11f494
  adds the energy lost to `pending_damage`, and the loss that counts towards
  `worm_hurt_most` is at most `energy`. In 0x12ec91 the test for a worm just
  beyond the radius stands inside the one for a worm within it (the `jge` at
  0x12ed80 goes past both), so it never records a near miss; 0x12e78f does.

## What blasts leave (0x12f20d-0x1303cb)

- 0x35a9b0, 128 records of 24 bytes (`debris_t`), in eight sets of 16 with a
  dword each in `weapon_debris_sets`, which ends the array: x and y in 1/512 pixel (0
  as x: not in use), two parts of the speed, an age that 0x12f760 raises by 4
  and ends at 128, and `weapon_flame_serial`, turned over for each record made, which
  nothing seen reads. 0x12feca stores what 0x12f760 returns into
  `weapon_particle_sets[i]`, the particles' flags, not into `weapon_debris_sets[i]`.
- `blasts[n]` (0x3387fe), as 0x12feca steps it: `x`/`y` the
  position in 1/512 pixel, `age` an age (2: pushes and blast; 5: the mark,
  particles and pieces; 10: ends), `radius` the size in pixels, `damage` the
  damage and `centre_drop` 0x12e78f's `lower`. Set n of the particles and pieces
  goes with entry n.
- `crates` (0x3381be, `crate_t`): the things dropped for the worms to
  collect (crates, inferred from 0x131c49's message). `x`/`y` the
  position in 1/512 pixel, `speed_x`/`speed_y` what each tick adds to them,
  `drop_delay` and `parachute_ticks` waits before it moves and before it falls faster,
  `content` a number from 0 to 23, and `under_offset` an offset into the
  landscape, not a picture as in the other arrays of 36 bytes: where the 13 by
  12 under it was saved from (0x131aa2, kept in `crate_under_pixels[5][12][13]` at
  0x35b5d0), 0 while it is not drawn there. `settle_count` is set to 4 on landing
  and 0x131f32 steps it by 4 to 0x100. 0x12f422 takes an entry away with a
  blast. 0x131c49's search for a free one reads one past those it may use, with
  5 of them past the array.
- The shapes 0x12f526 clears out of the landscape are parts of sheets 545 and
  573 of `gfx_sprite_sheet`; the pieces' pictures are in sheet 753 of it and of
  `gfx_sprite_sheet_mirrored`.
- 0x12f62b indexes `weapon_particle_colours` by its set to store, and not to compare with the
  colour it found last.
- `bomblets[n]`, as 0x130989 and 0x130da9 use it: `x`/`y` the
  position in 1/512 pixel, `speed_x`/`speed_y` the speed, `weapon` a
  weapon's number (54 and 67 are told apart), `fuse` a fuse that only 67
  gets, `spin` the picture's number in sixteenths of a turn.
- `mines[n]`, as 0x1304ea uses it: `x`/`y` position,
  `old_x`/`old_y` the position before the step, `speed_x`/`speed_y`
  speed, `spin` the picture, `trigger_mode` 0, -1 or, as 0x130479 sets it,
  0x600 (only 0 may be delayed, -1 never goes off by touch), `fuse` the
  countdown of that delay, `view_follow_ticks` a count stepped down to 0.
- `death_debris[n]` (0x130edd, 0x130fef, 0x131253): position, the one before,
  speed and picture as above; `is_flag` 0 for the entry drawn 2 by 2 from sheet
  359, 1 for the one drawn as the flag of the worm's team, whose `picture_offset` is
  16 times `menu_team_flags[].flag`. The flags' pictures are at 0x1ffd30, below
  `gfx_sprite_sheet`. 0x130edd's searches may read entry 32, which is `walkers`.
- 0x16e854: records of 16 bytes, a column, a line (sheet) of `gfx_sprite_sheet`, a
  width and a height: the pictures of a blast's flash (0x1303cb), indexed by
  the age, 10 further on below size 45.
- 0x13131b tests a picture of sheet 736 against the landscape and the whole of
  the cell map; 0x13148f cuts a part to 960 by 400 for 0x12808b.

## The pieces, the drops and the rope (0x131533-0x133007)

- 0x17225c: four records of 40 bytes, ten dwords each, to 0x1722fc: a piece's
  column and line in the sheets from 736 of `gfx_sprite_sheet` on, its width and
  height, and three pairs of offsets: the second of two from the first
  (+0x10), one alone (+0x18) and the first of two (+0x20) from the pointer.
  `girder_shape % 4` chooses the piece and `girder_shape >= 4` two of it (girders,
  inferred).
- The places of a drop: four pairs of 24 dwords, names (pointers) and what they
  give: 0x172384 with 0x1723e4, 0x172444 with 0x1724a4, 0x172504 with 0x172564,
  0x1725c4 with 0x172624. A content is a weapon's number or 0, 30 to 34
  (0x131f32). 0x131f32 chooses a pair by `opt_booby_traps`, `net_game` and
  `net_serial`; 0x132537, drawing, by `opt_booby_traps` alone between 0x1723e4 and
  0x1724a4.
- The times between drops: 0x17230c, 0x172334 and 0x17235c, 40 bytes apart,
  chosen by `opt_crate_drops` and indexed by `crate_drop_count`, which goes to 40. The
  data from 10 to 100, 8 to 71 and 5 to 50 reads as three tables of 10, so a
  late drop reads past its own (inferred from the values and the spacing).
- The rope (inferred), in the state: `line_x`/`line_y` one end,
  `line_end_x`/`line_end_y` the other as asked for and
  `line_anchor_x`/`line_anchor_y` its copy, `line_prev_x`/`line_prev_y` the first end
  as it was before, `line_step_x`/`line_step_y` the step 0x1326e5 gives,
  `line_length` the length in 1/512 pixel and `rope_state` 2 while a line is
  out. 0x169caf is 4097 dwords of angles, by 2048 times dy over the length.
  They are arcsines from -1023 to 1023, 0x400 for a quarter turn (-341 at
  a half of the length).

## The rope's tick, the entry that walks and the fall's chute (0x133007-0x135490)

- 0x165caf: 4096 dwords, a sine of a turn with 0x10000 for 1 (values 0, 100,
  201, ...); it ends where 0x169caf starts. `rope_angle / 512` indexes it, the
  index 0x400 further on for the other coordinate.
- 0x172694: 9 dwords, 65534 down to 65450, how much of the swing's speed a
  tick keeps by that speed. 0x1726b8, after it, is a variable of its own.
- `walkers[0]` (44 bytes): +00/+04 place and +08/+0c speed in 1/512 pixel,
  +10 the way it faces (it walks that many pixels a tick), +14 a count that
  chooses flying over walking (set to 10 by a jump, cleared on landing; what
  counts it down is not read here), +18/+1c the place before the tick, +20 the
  ticks left of 500, +24 the offset of its frame, +28 its picture (a pointer:
  0x23cf20 or 0x2a9f60, which are `gfx_sprite_sheet[756] + 112` and
  `gfx_sprite_sheet_mirrored[756] + 112`, plus `frame / 16 * 16`; drawn 16 by 6).
  0x133007's neighbours index it by a local that is 0. A sheep (inferred).
- `bungee_state` 2 (0x1348c4, after a fall of more than 40 pixels): the line of
  `line_x`... hangs the worm, `line_length` growing by 0x1726bc to
  `bungee_length`; 0x1726c4 is the angle of a swaying that 0x1726c8, from 0x100 to
  0x800, divides (a parachute or the like, inferred; 0x134f12 calls 0x134e5c
  only with `bungee_state` 3, which none of these routines sets).
- 0x1726d0: a worm's number or -1; 0x1356bd-0x135887 take its team, `/ 4`.

## The computer player (0x135974-0x13974d)

What it does is inferred: it works the game by setting the keys
(`input_keys`): arrows, space (0x39), F1-F7 and F9 for the weapon's row, 1-5
for the fuse, `-` and `=` for the bounce, and scan code 0x1c (to jump).

- 0x1726d8 is 0, 1 or 2: it indexes 0x136c28's two three-entry arrays (copied
  from 0x135490 and 0x13549c, `skill3_t`), spoils aims (0x13631d, 0x1364ac) and
  scales the reaches of 0x137600 (a skill, inferred).
- `stock[team * 22 + n]` by weapon number: n 0 for weapon 0, 2 for 4, 3
  for 0x24, 4 for 6, 5 for 0x27, 6 for 0x19, 7 for 0x22, 8 for 0xb, 9 for 0x33
  (n 19 must be 0 for 0x33): which entry each weapon is checked against.
- `ai_worm_values[16]` (0x35b900-0x35b940): 0x135e51's packed value of each worm.
- 0x35b954-0x35b984 are the two walkers' dwords, 0x35b988-0x35ba00 three kept
  shots (weapons 0, 4 or 0x24, 6 or 0x27), their fields interleaved, so they
  are separate dwords and not three records, and 0x35ba04-0x35ba58 the shot
  being looked for. All are read and written as dwords.
- 0x1726e0/0x1726e4 are the state of 0x135992's random numbers.
- 0x135d42 adds to a count it never sets: its caller 0x137efb has its score in
  EBX, so that is what the count starts as.
- 0x1365b1 reads its local `energy` and 0x136c28 its `time` and `end_time` on
  paths that do not set them.
- 0x139653 runs it once a tick. `match_side_controls[team]` below 3 (0x13962e) makes
  the current worm's turn the computer's and is the skill copied to 0x1726d8.
  0x1726d4 says a turn is being played, 0x35b944 counts its ticks (from 3000 on
  0x1395eb has it choose weapon 0x3d and press space), 0x1726dc is the state of
  0x138ecc's switch (0 to 960, 30 cases and a default).
- 0x13865e, 0x1389af and 0x138bee ask first whether a weapon's delay is over
  (`opt_airstrike_delay`, `opt_teleport_delay`, `opt_homing_delay` times `match_team_count` against
  `turns_played`) and whether `stock[team * 22 + n]` is not 0, n 10, 11 and
  1; they set the weapon in 0x35ba58 to 0x26, 0x16 and 0x2b.
- 0x1354a8, 0x1354b4 and 0x1354c0 are three-entry arrays by 0x1726d8, as
  0x135490 and 0x13549c are.
- 0x35b940-0x35b950: 0x35b940 the ticks of the computer's shot of weapon 0,
  which 0x13956d (called from `weapons.c`) counts down
  at skill 0, to make the shot hit where it then is; 0x35b948 a count of 50
  before 0x138d93 sets 0x3354e0; 0x35b94c/0x35b950 the aim, in 1/512 pixel
  while 0x13631d spoils it and in pixels after.

## The sound driver (0x139915-0x13b968)

- **The voices.** 0x37ba64-0x37bba4 are ten arrays of 8 dwords, one entry per
  voice (0x13af9f clears them with one index; the mixers 0x13c473 and 0x13c586
  index each by `voice * 4`): volume, fraction of a sample, loop address, end
  address, step with 16 fraction bits, first side's volume, pan, second side's
  volume, rate, and where the voice has got to (0: stopped).
- **0x35ba5c** is 256 tables of 256 words, one per volume (0x13ab64 fills
  0x20000 bytes; the mixers add `volume << 9` to the base). It ends where
  0x37ba5c, the two output buffers' addresses, starts.
- **A sound effect bank** (`sfxbank_t`) is 256 start offsets, 256 end offsets
  and the samples, offsets counted from the samples (0x13b472, 0x13b326,
  0x13b1b7). 0x1726fc holds the four banks' addresses; 0x172700 is the second,
  which with an UltraSound is the one resampled for it (0x13b51e). 0x37bc3c
  points at the bank in use.
- 0x172794 is four dwords, a hash per side of the team name whose bank is
  loaded (0x13b5d4 indexes it by side).
- 0x37bc4d-0x37bc69, eight dwords off alignment, are used by 0x13a728 (the
  first four) and 0x13a813 (the others) alone, as their counters (inferred:
  static variables).
- **CD requests** (`cdreq_t`, `cdseek_t`): the device driver's request
  header, 13 bytes with the status word at 3, then the command's fields, packed.
  The pointers to them and to the IOCTLs' data are at 0x37bd30-0x37bd7c.
  0x37bc70 is DPMI's 0x32-byte block of real-mode registers, 0x37bca4 a `union
  REGS` and 0x37bcc0 a `struct SREGS`.

## The CD drive's audio, from 0x13be93

- **Requests.** `cdhead_t`, the 13-byte header, is the whole of a stop
  (0x13bef2, command 0x85, at 0x37bd84). `cdplay_t`, 0x16 bytes at 0x37bd80,
  adds a mode byte, the first frame and the count of frames (0x13be93).
  0x13c121 allocates each request and buffer in DOS memory with the size used
  as its length, but 0x1e for 0x37bd5c, which is also `cdreq_t`'s length byte
  for most IOCTLs. 0x37bd2c, 0x37bd64, 0x37bd74 and 0x37bd88 are allocated and
  no other use was seen.
- 0x37bd8c is a dword (0x13c28d stores all of it); the requests take its low
  byte.
- 0x37bccc, 0x37bd00 and 0x37bd1c are a second block of real-mode registers,
  `union REGS` and `struct SREGS`, for 0x13bf70's question to MSCDEX.
- The 9 bytes of the audio channels' settings: bytes 2 and 4 are the first two
  channels' volumes (0x13c425, 0x13c459).

## The serial driver and the network game (0x13c675-0x13ded3)

- **Rings.** 0x37f1a8 (to send) and 0x37f5a8 (received), 1024 bytes each;
  indices at 0x1727b0-0x1727bc.
- **A frame** (`netframe_t`, 13 bytes): a dword number, a dword of keys
  (0x13d337's bits, or 0xd72b524d while machines are looked for: 0x13d9c1,
  0x13daf9), three signed bytes (0x13daf9 compares the first) and two bytes at
  0xb that 0x13de2a clears as one word. 0x13c962 and 0x13c9fb send bytes 4 to
  0xa one by one and of the last two the bits 0x33 of each, in one byte; of
  the number, only the low byte.
- **0x37fb28** is 16 frames, one per machine (0x13de2a clears 16). The serial
  game's "last frame taken", 0x37fb35, is the second.
- **A buffer** (`netbuffer_t`, 0x55 bytes) is an IPX event control block with
  one fragment (0x2a bytes), IPX's 30-byte header and a frame. 32 of them are
  one block of DOS memory; 0x37faa8 holds their addresses. 0x13d74d sends from
  the first; the others receive. `in_use`, `completion` and the frame are
  `volatile` (confirmed as code): the IPX driver writes them while the game
  waits on `in_use` in an empty loop (0x13d74d), and the original reads
  `completion` again after testing it with nothing stored between (0x13d7a8,
  0x13da2b, 0x13daf9).
- **0x37fb28** is declared once, as `netframe_t[16]`: 0x115e1e's loop reads
  the tick to run to from the first dword of the entry `net_first_machine`, the
  frame's number.
- **Addresses.** 0x37fbf8 is 16 entries of 10 bytes, network and node; entry 0
  is this machine's (0x13dc93). 0x37f108 orders the machines by address,
  0x37f148 is the inverse, 0x37fccc the count, 0x37fcfc the first in order.
- `dpmiregs_t` (in `worms.h`) serves both the CD's and IPX's calls of DPMI's
  function 0x300; 0x13d5b0 makes IPX's with `intr` and a `union REGPACK`.
- 0x37efe8 is 8 saved values of the tick count, 0x172800 how many
  (0x13d102, 0x13d13e).

## The network game's end (0x13ded3-0x13fd79)

- **NETINFO** is read by letters (0x13df69) into 0x1727c8-0x1727e8; -M_D's
  text goes in capitals to 0x37f008, and 0x13e555 sends it, with its
  backslash commands, by the serial port.
- **While machines are looked for**, a frame's number is a random one (a byte
  of it over the serial port, kept in the two dwords at 0x37efe0), its first
  signed byte the seconds left and its second the check byte of the net
  configuration file.
- **In play** the two signed bytes are the mouse's movement and the third a
  key typed. The top byte of keys has 0x60 tested (0x13f8b9).
- **team_slots** is four nibbles, one a team: 0x13ef86 writes one and 0x13efc4
  reads it. 0x13efe5 puts there each team's machine's place; the teams'
  machines are four dwords at 0x17281c, and 0x37efa0 is 16 dwords, a machine's
  chosen teams.
- 0x13efe5 can write past the four at 0x17281c: it advances the index for
  every bit of menu_teams_chosen_mask, 16 of them, and does not stop at four.
- **A message** is built at 0x172830 (41 bytes) and sent as the 44 bytes at
  0x37fc98, one a tick through the queue of keys (0x1163e2): two of 0xf0 plus
  the team it is for, 39 characters with bit 7 set (0x37fc9a to 0x37fcc0) and
  three of 0x80 plus the sender's team. The loop writes 40 characters from
  0x37fc9a, and the first of the three overwrites the last. 0x13f225 takes
  them in at 0x37fd0c (41 bytes).
- 0x37bda0 is the strip the messages scroll through, 640 bytes a row, with the
  text drawn at 0x1900 in it; 0x172929 is the part shown.

## The missions and the rankings (0x13fd79-0x1402c9)

- **The saved block** (0x12d8 bytes at 0x1709e0) has a second copy at
  0x357dbc (`challenge_settings_backup`), which 0x13fd79 writes and 0x13fd91 reads back, both
  whole. Its last 11 records of 0x18 bytes, at offset 0x11d0 (0x171bb0 and
  0x358f8c), are the rankings of the challenge mode: ten that are shown and one
  that takes a new entry before 0x14013c sorts all 11. The block ends with
  them exactly. A record's score is at 0x10 and the mission reached, from 1, at
  0x14; the sort moves those and the first 8 bytes of the name only.
- **The team a mission brings** is team 19 of the 20: 0x13fe80 copies from the
  mission record the five names (`menu_teams[19].name`, from offset 0x44), the
  flag and its 8 characters (`menu_team_flags[19]`, offsets 0x38 and 0x3c), and the
  dwords of `menu_team_controls[19]` (0xa6) and `menu_team_energies[19]` (0x9e). Its offset
  0xa2 goes to `menu_team_energies` of the first side's team, `match_side_teams[0]`.
- **How many names count** is the mission's 0x30 for the first side's team and
  0x34 for team 19: 0x13fda5 sets `named[i]` for i up to that number and
  blanks the 16 characters of the names above it.
- The mission's 11 dwords at 0xaa are options (0x171b6c, 0x171b70, 0x171b68,
  0x171b74, 0x171b78, 0x171b7c, 0x171b8c, 0x171b90, 0x171b94, 0x171b98,
  0x171b9c, in that order). Of the 18 at 0xda, 17 are entries of the starting
  stocks `match_weapon_stocks` in an order of their own and the 16th is 0x171a3c; the
  fourth is stored twice. Stocks 5, 6, 7 and 17 are set to -1. 0x13fe04 turns
  weapons on for all 16 worms (`alt_weapon_3`, `alt_weapon_9`, `alt_weapon_5`) by stocks
  20, 19 and 18.
- The dword at 0x122 is the mission's points: 0x1401ba takes one off per second
  of the round (50 ticks), but keeps half, and adds `energy` plus 100 for
  each of the first 4 worms with `x` set. The sum is kept at 0x172938.

## Renamed fields

The records were `rec<size>_t` or `rec<address>_t` and their members
`field_<offset>` (hexadecimal, from the record's start) until the names below,
which are readings of the uses (inferred). Older text, such as the findings in
`bytematching.md`, uses the old names. `queue_state_t` (main.c) and
`packed_t` (system.c) keep theirs.

### `state_t`

| old | new | old | new | old | new |
| --- | --- | --- | --- | --- | --- |
| `field_0000` | `bomblets` | `field_192a` | `homing_target_x` | `field_1a36` | `fkey_toggle_f5` |
| `field_0118` | `mines` | `field_192e` | `homing_target_y` | `field_1a3a` | `fkey_toggle_f6` |
| `field_04d8` | `worms` | `field_1932` | `homing_target_set` | `field_1a3e` | `fkey_toggle_f7` |
| `field_0f98` | `team_bonuses` | `field_1936` | `line_length` | `field_1a42` | `fkey_toggle_f8` |
| `field_0fc8` | `shots` | `field_193a` | `rope_state` | `field_1a46` | `fkey_toggle_f9` |
| `field_110c` | `timed_shots` | `field_193e` | `bungee_state` | `field_1a4a` | `fkey_toggle_f10` |
| `field_1154` | `crates` | `field_1942` | `bungee_length` | `field_1a4e` | `fkey_toggle_f11` |
| `field_1208` | `stock` | `field_1946` | `homing_unread_1946` | `field_1a52` | `fkey_toggle_spare1` |
| `field_1368` | `death_debris` | `field_194a` | `homing_ticks` | `field_1a56` | `fkey_toggle_spare2` |
| `field_1768` | `walkers` | `field_194e` | `homing_unread_194e` | `field_1a5a` | `unused_1a5a` |
| `field_1794` | `blasts` | `field_1952` | `gravity` | `field_1a5e` | `unused_1a5e` |
| `field_1858` | `zoom_change` | `field_1956` | `ground_friction` | `field_1a62` | `farewell_ticks` |
| `field_185c` | `wind_change_pending` | `field_195a` | `wind_max` | `field_1a66` | `dig_stop_requested` |
| `field_1860` | `worm_in_blast` | `field_195e` | `burst_hit_x` | `field_1a6a` | `released_from_line` |
| `field_1864` | `cell_mask` | `field_1962` | `burst_hit_y` | `field_1a6e` | `turn_ended` |
| `field_1866` | `random_state` | `field_1966` | `shake_size` | `field_1a72` | `punch_piece_phase` |
| `field_186a` | `random_addend` | `field_196a` | `shake_dy` | `field_1a76` | `drill_piece_phase` |
| `field_186e` | `unused_186e` | `field_196e` | `shake_dx` | `field_1a7a` | `blink_phase` |
| `field_1872` | `turn_ticks_left` | `field_1972` | `shake_phase` | `field_1a7e` | `time_out_handled` |
| `field_1876` | `current_worm` | `field_1976` | `girder_shape` | `field_1a82` | `self_move_weapon_used` |
| `field_187a` | `current_team` | `field_197a` | `placing_girder` | `field_1a86` | `end_turn_choice` |
| `field_187e` | `arrow_wait` | `field_197e` | `stock_index` | `field_1a8a` | `changing_worm` |
| `field_1882` | `arrow_speed_y` | `field_1982` | `weapon_line` | `field_1a8e` | `unlock_wait` |
| `field_1886` | `arrow_y` | `field_1986` | `drop_turns` | `field_1a92` | `mine_drop_ticks` |
| `field_188a` | `shot_power` | `field_198a` | `pan_phase` | `field_1a96` | `shotgun_shots` |
| `field_188e` | `aim_dx` | `field_198e` | `pan_zooming` | `field_1a9a` | `shotgun_paid` |
| `field_1892` | `aim_dy` | `field_1992` | `teleport_pointer` | `field_1a9e` | `weapon_locked` |
| `field_1896` | `aim_angle` | `field_1996` | `mine_pushed` | `field_1aa2` | `long_shot_hit` |
| `field_189a` | `fuse_ticks` | `field_199a` | `bounce` | `field_1aa6` | `long_shot_wait` |
| `field_189e` | `idle_ticks` | `field_199e` | `turn_clock_stopped` | `field_1aaa` | `full_damage_hit` |
| `field_18a2` | `typing_code` | `field_19a2` | `line_x` | `field_1aae` | `first_worm_out` |
| `field_18a6` | `code_cursor` | `field_19a6` | `line_y` | `field_1ab2` | `hurt_self` |
| `field_18aa` | `wind` | `field_19aa` | `line_end_x` | `field_1ab6` | `hurt_own_team` |
| `field_18ae` | `wind_shown` | `field_19ae` | `line_end_y` | `field_1aba` | `nearby_cry_ticks` |
| `field_18b2` | `wind_bar_start` | `field_19b2` | `line_anchor_x` | `field_1abe` | `first_blood` |
| `field_18b6` | `power_shown` | `field_19b6` | `line_anchor_y` | `field_1ac2` | `worm_left_landscape` |
| `field_18ba` | `power_bar_start` | `field_19ba` | `line_prev_x` | `field_1ac6` | `hurt_enemy` |
| `field_18be` | `found_worm` | `field_19be` | `line_prev_y` | `field_1aca` | `near_miss_own` |
| `field_18c2` | `acted_this_tick` | `field_19c2` | `line_step_x` | `field_1ace` | `near_miss_other` |
| `field_18c6` | `power_drawn` | `field_19c6` | `line_step_y` | `field_1ad2` | `revenge_hit` |
| `field_18ca` | `wind_drawn` | `field_19ca` | `current_worm_blasted` | `field_1ad6` | `same_victim_again` |
| `field_18ce` | `turn_actions_left` | `field_19ce` | `reset_weapon` | `field_1ada` | `last_victim` |
| `field_18d2` | `turn_ticks` | `field_19d2` | `fire_punch_rising` | `field_1ade` | `teams_left` |
| `field_18d6` | `round_running` | `field_19d6` | `airstrike_started` | `field_1aee` | `unused_1aee` |
| `field_18da` | `dig_ticks` | `field_19da` | `one_shot_used` | `field_1af2` | `team_out_announced` |
| `field_18de` | `choosing_point` | `field_19de` | `fire_punch_used` | `field_1b02` | `walker_turn_wait` |
| `field_18e2` | `pointer_qx` | `field_19e2` | `team_last_worm` | `field_1b06` | `walker_jump_sound_wait` |
| `field_18e6` | `pointer_qy` | `field_19f2` | `fall_check_worm` | `field_1b0a` | `walker_hold_frame` |
| `field_18ea` | `impact_x` | `field_19f6` | `walk_step_wait` | `field_1b0e` | `damage_dealt` |
| `field_18ee` | `impact_y` | `field_19fa` | `sight_hidden` | `field_1b12` | `settle_ticks` |
| `field_18f2` | `impact_frame` | `field_19fe` | `jump_stall_ticks` | `field_1b16` | `controls_locked` |
| `field_18f6` | `impact_picture` | `field_1a02` | `fire_key_held` | `field_1b1a` | `tick_count` |
| `field_18fa` | `kamikaze_flying` | `field_1a06` | `fkey_pressed` | `field_1b1e` | `zoom` |
| `field_18fe` | `dig_step_x` | `field_1a0a` | `fkey_prev` | `field_1b22` | `view_x` |
| `field_1902` | `dig_step_y` | `field_1a0e` | `fkey_last` | `field_1b26` | `view_y` |
| `field_1906` | `aim_step_wait` | `field_1a12` | `squash_dx` | `field_1b2a` | `view_target_qx` |
| `field_190a` | `slope_frame_offset` | `field_1a16` | `squash_dy` | `field_1b2e` | `view_target_qy` |
| `field_190e` | `kamikaze_state` | `field_1a1a` | `squash_ticks` | `field_1b32` | `view_qx` |
| `field_1912` | `kamikaze_ticks` | `field_1a1e` | `worm_killed` | `field_1b36` | `view_qy` |
| `field_1916` | `death_wait` | `field_1a22` | `dying_worm` | `field_1b3a` | `view_follow_mode` |
| `field_191a` | `teleport_out_ticks` | `field_1a26` | `fkey_toggle_f1` | `field_1b3e` | `fall_damage_done` |
| `field_191e` | `teleport_in_ticks` | `field_1a2a` | `fkey_toggle_f2` | `field_1b42` | `turns_played` |
| `field_1922` | `airstrike_wait` | `field_1a2e` | `fkey_toggle_f3` | `field_1b46` | `retreat_ticks` |
| `field_1926` | `burst_ticks` | `field_1a32` | `fkey_toggle_f4` | `field_1b4a` | `acted_this_turn` |

### `worm_t`

| old | new | old | new | old | new |
| --- | --- | --- | --- | --- | --- |
| `field_00` | `anim_frame` | `field_3c` | `jump_phase` | `field_78` | `refresh_ticks` |
| `field_04` | `animation` | `field_40` | `jump_launched` | `field_7c` | `surrendered` |
| `field_08` | `aim_animation` | `field_44` | `bounce_roll` | `field_80` | `saved_aim` |
| `field_0c` | `unused_0c` | `field_48` | `weapon` | `field_84` | `moved_this_turn` |
| `field_10` | `speed_x` | `field_4c` | `saved_panel_entry` | `field_88` | `saved_fuse` |
| `field_14` | `speed_y` | `field_50` | `walking` | `field_8c` | `saved_bounce` |
| `field_18` | `x` | `field_54` | `name_length` | `field_90` | `alt_weapon_5` |
| `field_1c` | `y` | `field_58` | `energy_digits` | `field_94` | `alt_weapon_3` |
| `field_20` | `draw_x` | `field_5c` | `damage_digits` | `field_98` | `alt_weapon_9` |
| `field_24` | `draw_y` | `field_60` | `label_hidden` | `field_9c` | `picture_dx` |
| `field_28` | `walk_step` | `field_64` | `energy` | `field_a0` | `picture_dy` |
| `field_2c` | `ground_slope` | `field_68` | `pending_damage` | `field_a4` | `picture` |
| `field_30` | `facing` | `field_6c` | `damage_display` | `field_a8` | `picture_right` |
| `field_34` | `last_facing` | `field_70` | `weapon_damage` |  |  |
| `field_38` | `thrown` | `field_74` | `last_attacker` |  |  |

### `bomblet_t` (was `rec1c_t`)

| old | new | old | new | old | new |
| --- | --- | --- | --- | --- | --- |
| `field_00` | `x` | `field_0c` | `speed_y` | `field_18` | `spin` |
| `field_04` | `y` | `field_10` | `weapon` |  |  |
| `field_08` | `speed_x` | `field_14` | `fuse` |  |  |

### `mine_t` (was `rec28_t`)

| old | new | old | new | old | new |
| --- | --- | --- | --- | --- | --- |
| `field_00` | `x` | `field_10` | `speed_x` | `field_20` | `fuse` |
| `field_04` | `y` | `field_14` | `speed_y` | `field_24` | `view_follow_ticks` |
| `field_08` | `old_x` | `field_18` | `spin` |  |  |
| `field_0c` | `old_y` | `field_1c` | `trigger_mode` |  |  |

### `team_powerups_t` (was `rec0c_t`)

| old | new | old | new | old | new |
| --- | --- | --- | --- | --- | --- |
| `field_00` | `strong_shell` | `field_04` | `strong_bomblets` | `field_08` | `strong_walker` |

### `projectile_t` (was `rec24_t`)

| old | new | old | new | old | new |
| --- | --- | --- | --- | --- | --- |
| `field_00` | `x` | `field_0c` | `old_y` | `field_18` | `picture` |
| `field_04` | `y` | `field_10` | `speed_x` | `field_1c` | `kind_or_fuse` |
| `field_08` | `old_x` | `field_14` | `speed_y` | `field_20` | `life_or_kind` |

### `crate_t`

| old | new | old | new | old | new |
| --- | --- | --- | --- | --- | --- |
| `field_00` | `x` | `field_0c` | `speed_y` | `field_18` | `under_offset` |
| `field_04` | `y` | `field_10` | `settle_count` | `field_1c` | `drop_delay` |
| `field_08` | `speed_x` | `field_14` | `content` | `field_20` | `parachute_ticks` |

### `remains_t` (was `rec20_t`)

| old | new | old | new | old | new |
| --- | --- | --- | --- | --- | --- |
| `field_00` | `x` | `field_0c` | `old_y` | `field_18` | `picture_offset` |
| `field_04` | `y` | `field_10` | `speed_x` | `field_1c` | `is_flag` |
| `field_08` | `old_x` | `field_14` | `speed_y` |  |  |

### `walker_t` (was `rec2c_t`)

| old | new | old | new | old | new |
| --- | --- | --- | --- | --- | --- |
| `field_00` | `x` | `field_10` | `direction` | `field_20` | `fuse` |
| `field_04` | `y` | `field_14` | `jump_ticks` | `field_24` | `frame` |
| `field_08` | `speed_x` | `field_18` | `old_x` | `field_28` | `picture` |
| `field_0c` | `speed_y` | `field_1c` | `old_y` |  |  |

### `blast_t` (was `rec18_t`)

| old | new | old | new | old | new |
| --- | --- | --- | --- | --- | --- |
| `field_00` | `x` | `field_08` | `age` | `field_10` | `damage` |
| `field_04` | `y` | `field_0c` | `radius` | `field_14` | `centre_drop` |

### `debris_t` (was `rec35a9b0_t`)

| old | new | old | new | old | new |
| --- | --- | --- | --- | --- | --- |
| `field_14` | `serial` |  |  |  |  |

### `team_tally_t` (was `rec16dcff_t`)

| old | new | old | new | old | new |
| --- | --- | --- | --- | --- | --- |
| `field_00` | `bar_shown` | `field_04` | `bar_total` | `field_08` | `rounds_won` |

### `worm_anim_t` (was `rec16e1dc_t`)

| old | new | old | new | old | new |
| --- | --- | --- | --- | --- | --- |
| `field_00` | `first_frame` | `field_08` | `frame_step` | `field_10` | `offset_y` |
| `field_04` | `last_frame` | `field_0c` | `offset_x` | `field_14` | `action_frame` |

### `team_t` (was `rec1709e0_t`)

| old | new | old | new | old | new |
| --- | --- | --- | --- | --- | --- |
| `field_5a` | `kills` | `field_6e` | `deaths` | `field_96` | `matches` |

### `team_flag_voice_t` (was `rec171a50_t`)

| old | new | old | new | old | new |
| --- | --- | --- | --- | --- | --- |
| `field_0c` | `pad` |  |  |  |  |

### `challenge_rank_t` (was `rec171bb0_t`)

| old | new | old | new | old | new |
| --- | --- | --- | --- | --- | --- |
| `field_10` | `score` | `field_14` | `mission` |  |  |

### `team_league_t` (was `rec1717c8_t`)

| old | new | old | new | old | new |
| --- | --- | --- | --- | --- | --- |
| `field_00` | `played` | `field_08` | `lost` | `field_10` | `worms_lost` |
| `field_04` | `won` | `field_0c` | `worms_killed` | `field_14` | `points` |

### `mission_t`

| old | new | old | new | old | new |
| --- | --- | --- | --- | --- | --- |
| `field_2c` | `turn_time` | `field_9e` | `enemy_energy` | `field_aa` | `options` |
| `field_30` | `player_worms` | `field_a2` | `player_energy` | `field_da` | `stocks` |
| `field_34` | `enemy_worms` | `field_a6` | `enemy_control` | `field_122` | `points` |

### `worm_match_stats_t` (was `rec34369c_t`)

| old | new | old | new | old | new |
| --- | --- | --- | --- | --- | --- |
| `field_00` | `last_energy` | `field_10` | `deaths_unread` | `field_20` | `damage_taken` |
| `field_04` | `kills` | `field_14` | `direct_hit_turns` | `field_24` | `damage_dealt` |
| `field_08` | `times_hurt` | `field_18` | `status` | `field_28` | `deaths` |
| `field_0c` | `enemies_hurt` | `field_1c` | `most_kills_in_turn` | `field_2c` | `turns` |

### `pcx_state_t`

| old | new | old | new | old | new |
| --- | --- | --- | --- | --- | --- |
| `field_00` | `keep_palette` | `field_04` | `bytes_per_line` | `field_08` | `rows` |

### `netframe_t`

| old | new | old | new | old | new |
| --- | --- | --- | --- | --- | --- |
| `field_8` | `mouse_dx` | `field_a` | `queued_key` |  |  |
| `field_9` | `mouse_dy` | `field_b` | `team_slots` |  |  |

### `panel_entry_t`

| old | new | old | new | old | new |
| --- | --- | --- | --- | --- | --- |
| `field_0c` | `no_hover_select` |  |  |  |  |

