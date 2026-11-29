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

0x12acc2 acts on `dat_16f6c8`. On 1 it calls 0x11041d, saves `dat_3435e4`,
zeroes the stream index `dat_172248` and sets `dat_172244` to the tick counter
0x338b84. On 2 it bounds the length `dat_17224c` to 0x3e80, calls 0x110437,
restores `dat_3435e4`, rewinds the index and sets `dat_17223c`. While
`dat_17223c` is set it calls 0x12ab9d, which feeds values from the uint32
stream `dat_186350` back at the recorded ticks; while `dat_172244` is set,
0x12aa78 appends to that stream when 0x3354f4, 0x3354f0 or 0x3354e0 change.
Hence: `dat_172244` recording since, `dat_17223c` replaying (inferred).

## Layout

The arrays tile the first 0x1854 bytes with no gap or overlap: each ends where
the next one's lowest displacement is.

| offset | address | element x count | stride | count |
| --- | --- | --- | --- | --- |
| 0x0000 | 0x33706a | 28 x 10 | confirmed | confirmed: 0x130992-0x130d98 ends at 0x118. 0x12b568 fills only 5 |
| 0x0118 | 0x337182 | 40 x 24 | confirmed | confirmed: 0x13097c (0x3c0), 0x13049a (0x18) |
| 0x04d8 | 0x337542 | 172 x 16 | confirmed | confirmed: 0x12ca67 (`cmp ecx, 0x10`), 0x1158bd (0xac0) |
| 0x0f98 | 0x338002 | 12 x 4 | confirmed | confirmed: 0x110456 |
| 0x0fc8 | 0x338032 | 36 x 16 | confirmed | inferred: 16 fit before 0x338272. 0x113934 clears 8 from the first (0x113a2c), element 9 alone, and 5 from element 11 (0x113a5a), so it may be several objects |
| 0x1208 | 0x338272 | int32 [4][22] | confirmed: 88 and 4 | confirmed: 0x1137fb fills four rows, 21 from `dat_1719e4` and the 22nd from `dat_171ba8` |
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
  `jbe`/`ja`: unsigned. One `jbe` at 0x1184c0 tests worm `field_18`, which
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
0x338002, where the next array begins. 0x33755a is `field_18`.

| claim | status | evidence |
| --- | --- | --- |
| One per worm, 4 consecutive per team | inferred | 16 elements; 0x118436 sums `field_64` over 4 consecutive ones, and when the sum is 0 shows an elimination message |
| `field_64` energy | inferred | that sum |
| `field_18`, `field_1c` x, y in 1/512 pixel | inferred | drawn at value / 512 less a constant (0x1110f9) |
| `field_54` name length | inferred | set by the loop over the 16-byte names at `dat_16df3a` (0x11147f's unit) |
| `field_00` has flags | inferred | `test byte, 0xf` at 0x11eeb8 |

The meaning of the other records is not known; they are `rec<size>_t`.

### Teams' stock and the weapon panel

- `field_1208[team][weapon]` is what each team has of each weapon, -1 for
  unlimited (inferred: 0x113896 adds to all but the -1 entries; 0x114847 lets
  an entry be taken only when its count is not 0).
- 0x113635 stores 0x201db0 in worm `field_a4` and `field_a8`: pointers
  (confirmed by the value; what is drawn from them is inferred).
- `field_1982` (0x3389ec) holds a text address (confirmed: 0x113635 stores
  0x164374, and 0x114c65 a panel entry's first member, which 0x11a349 shows).
- 0x16f3b4, outside the state: 20-byte entries `{text, handler, icon,
  field_0c, weapon}`, two pages of 12 (confirmed stride and members used; the
  names are inferred): `panel_entry_t` in `worms.h`.

## Outside the state

- `dat_16dcff`, 12 bytes x 4: per team, two values the energy bars are drawn
  from (`field_00` moves towards `field_04`, 0x1121b2) and a third dword.
  `dat_16dcef` is an `int32_t[4]` before it. The grouping is inferred: the
  instructions address these by constant address only.
- Structures only one unit uses stay in that unit until a second one needs
  them: `bar_t` (12 bytes, 0x174f00), `message_t` (0x174f48) and the 294-byte
  records at 0x172964.

## Outside the state, from 0x114de0 on

- 0x342bd8: 256 bytes, the keys by scan code, copied once a tick from the 256 at
  0x342cd8, which the keyboard handler writes (confirmed: the copy at 0x116054;
  that the indices are scan codes is inferred from 0xf, Tab, switching on what
  0x38, Alt, and 0x32, M, do). The units' single bytes (`dat_342c10` and the
  rest) lie inside it; not yet declared as one array in `worms.h`.
- 0x37fb28: 13-byte records indexed by `dat_37fcfc`; the first dword is a tick
  the main loop may run to while `dat_1727f8` is set (stride and that member
  confirmed; a recording being played back is inferred).
- 0x174b00: `int32_t[256]`, the squares (confirmed: 0x115a95).
- 0x16f628: a `char *`, what `getenv("WORMSCD")` returns (inferred from the
  name and from its use as a `%s` argument).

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
- 0x112282, which sums `field_64` and writes `dat_16dcff`, went from 241 bytes
  to 312 against the original's 310; it does not match yet.
- No function that matched, or was unverified, changed status.
