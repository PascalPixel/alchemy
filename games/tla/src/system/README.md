# System Library (`games/tla/src/system/`)

This page is a guide to the `games/tla/src/system/` folder of the Alchemy
project, where the runtime kernel of Golden Sun: The Lost Age is kept, handling
hardware boot, the frame loop, flash saving, and the resource directory.

Module 0 runs every tick of gameplay: startup, the caller-stack `slSynch()`
loop, 24 event slots, `RamHeapSlots`, OAM and VRAM, atomic 12 KB flash saves,
link-cable packets, and the 16 MB Game Pak layout. Over The Broken Seal, TLA
drops stack switching from `slSynch()`, adds four event slots, and moves
`gmUnitGet` and `slGameFlag*` here.

The sections below cover swapped event passes, compiler codegen changes, flash
saving, the 15-module ROM layout, a file map, and every system call changed from
TBS. The conceptual architecture is described in
[The system library](../../../../docs/tla/engine.md), and the full base SGL call
reference is given in
[The Broken Seal's system library](../../../tbs/src/system/README.md#sgl-lineage-and-call-reference).

## Boot, `slSynch()`, and swapped event passes

In The Broken Seal, `slSynch()` relocates the stack before running events. The
Lost Age drops that step and runs tick events **directly on the caller's
stack**. `EventBuf` also grows by 4 slots to **24 entries**, and the two pass
offsets swap (`EVENT_PASS_VBLANK = 0xC80`, `EVENT_PASS_TICK = 0x480`). Placing
VBlank callbacks at the front of the descending-priority table lets
`slVBlankHandler` exit early as soon as it reaches the first tick event instead
of scanning all 24 slots during VBlank.

As in TBS, `gmMainRoutineRun` clears the event list and bump heaps between
engines. Only fixed `ewram.s` blocks (`MainRoutineStateWork`, `CharacterUnits`,
`SnapshotObjects`) and `GameFlags` survive across engines. With `DebugMode`
enabled, `gmMainRoutineRun` also exposes four hidden boot shortcuts: Venus
Lighthouse entrance, post-Title screen, Mt. Aleph summit, and an alternate Title
entry.

## Compiler codegen changes from The Broken Seal

The Lost Age inherits the same SGL-derived system library and `-fcall-used-r4`
register contract explained in
[The Broken Seal's system library](../../../tbs/src/system/README.md#raw-gba-hardware-and-the-r4-abi),
with three visible signs that Camelot appears to have continued developing both
the library and its compiler:

- **Inline 4-byte indirect calls:** TBS reaches fast IWRAM multiply through a
  helper macro returning via `ip` so the caller keeps `lr`. TLA drops both the
  macro and helper: its compiler emits `mov lr, rN` followed by the second half
  of a `bl`. The sequence takes four bytes inline with no helper, and no
  released GCC produces it.
- **High-register function pointer caching:** Thumb instructions rarely use
  `r8–r11`, while the new indirect call accepts any register. This allows
  `slMatrixBuildLookAt` to hold the addresses of fixed-point multiply, divide,
  and dot-product in `r11`, `r9`, and `r10` by name.
- **Updated unit-matrix macro:** `system/` builds `1.0` first when initialising
  an identity matrix, while `battle/` still carries The Broken Seal's original
  order.

## Saving and flash

Save files are never overwritten in place. Each of the 3 save slots is a single
**12 KB** part filling three 4 KB flash sectors across **5** three-sector slots
on the 64 KB chip, leaving two spare slots at all times.

`slBupWritePart` writes the new copy with an incremented sequence number,
verifies it by reading it back, and only then retires the older copy. Each copy
is tagged with a checksum and `ResourceBuildStamp`. Before every read or write,
the reconstructed flash routines
([`games/common/sdk/flash/`](../../../common/sdk/flash)) probe which of the four
flash vendors' chips is on the cartridge and enforce hardware timeouts.

## 16 MB Game Pak, modules, and the resource directory

![Felix walks north into a house door in Daila, triggering an overlay load from the resource directory](https://alchemy.pascalpixel.com/tla/guides/world/door.gif)

- **15 fixed-address modules ([`ld_script.ld`](../../ld_script.ld)):** The
  linker splits the main image into 15 modules, adding Super Lucky Dice as its
  own module. Four of them (`game`, `field_engine`, `menu`, and `shop`) shift
  base addresses per language edition. Cross-module calls jump through 8-byte
  stubs in each module's `stubs.s`, with **module 0 (`system/`) as the
  exception**. Other resident modules call `system/` directly, while only the
  114 compressed overlays go through `StubsSystem` (two hops via each overlay's
  import table).
- **2,048-row resource directory (`resource_directory.s`):** Maps IDs `0..2047`
  (leaving 325 spare trailing rows) to UI and fonts, title art, battle
  backgrounds, minigames, summons, and battle effects. It also indexes the World
  Map, monsters, maps and tilesets, and the 114 overlays (Daila's overlay is row
  1617).

## File map

| File(s)                                                                                                                                    | Role                                                                                                                                                                                                                                                                                                                                                                   |
| ------------------------------------------------------------------------------------------------------------------------------------------ | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| `system.c`, `sl_local.h`                                                                                                                   | Parent translation unit `#include`ing the `sl_*.c` parts in ROM order, and the includes and inlines the parts share                                                                                                                                                                                                                                                    |
| `crt0.s`, `sl_sys.c`, `sl_module.c`, `sl_irq.s`, `irq_table.c`                                                                             | Power-on entry (`slEntry`), `slInit`, build stamp copy and resource lookup, overlay loading (`slOverlayLoad`), ARM IRQ dispatcher, `slHalt`, the unused cartridge-removal code, and the IRQ handler tables                                                                                                                                                             |
| `sl_frame.c`, `sl_per.c`, `sl_vblank.c`                                                                                                    | IWRAM and IRQ setup (`slInstallIWRAMAndIRQs`), `slIntFunction`, `slWaitForVBlankInterrupt` (proactive pre-VBlank audio render and busy-wait), caller-stack `slSynch()` (tick events, then `slOAMBuildBuffer`), sleep (`L + R + Select`, Pause Sleep, or 3 min idle), key repeat, `slVBlankHandler`, no-op `slSoundLoadReverbCode`, and the soft-reset keypad interrupt |
| `sl_event.c`                                                                                                                               | 24-entry `EventBuf` with swapped passes (`EVENT_PASS_VBLANK = 0xC80`, `EVENT_PASS_TICK = 0x480`)                                                                                                                                                                                                                                                                       |
| `sl_mem.c`, `sl_memfast.s`                                                                                                                 | IWRAM and EWRAM bump allocators and 62 slots accessed via fixed-address `RamHeapSlots` (`slHeapRelease` and `slHeapSlotRelease` in assembly)                                                                                                                                                                                                                           |
| `sl_flags.c`                                                                                                                               | `gmUnitGet` and `slGameFlag*` bit, byte, and nibble helpers (moved here from `game/` in TLA; flag index wraps modulo 4,096)                                                                                                                                                                                                                                            |
| `ewram.s`, `iwram.s`, `iwram_high.s`, `ram.inc`                                                                                            | Fixed RAM layout (`MainRoutineStateWork`, `CharacterUnits`, `SnapshotObjects`)                                                                                                                                                                                                                                                                                         |
| `sl_mul.s`, `sl_mul_arm.c`, `sl_arith.s`, `sl_word.s`, `sl_small.s`, `sl_mtx.s`, `sl_div.s`, `sl_tbl_recip.s`                              | Hot ARM routines resident in IWRAM (16.16 multiply and divide, square root, word fill and copy, glyph-row expander, `CurrentMatrix` products, and integer divides) and, in ROM, the two high multiplies, `RelocatedInnerProduct`, the `__divsi3`–`__umodsi3` stubs, and `SystemReciprocalTable`                                                                        |
| `sl_bgsync.c`, `sl_coloff.c`, `sl_obj.c`, `sl_objvram.c`, `sl_objsort.s`, `sl_palcode.s`                                                   | VBlank register write queue, screen fades, OAM affine matrices and clamped depth slots (`slOAMAddSpriteAtDepthClamped`), sprite VRAM cache (`slVRAMCacheCountFreeBlocks`), the OAM list build (`slOAMBuildBuffer`, which runs its kernel from a stack copy), and colour-buffer fade kernels with their stack loaders (`slColorBufferHalve` and the rest)               |
| `sl_math.c`, `sl_matrix2.c`, `sl_projset.c`, `sl_project.c`, `math_table.c`, `trig.s`                                                      | 16.16 fixed-point math, 3×4 matrix transforms (`slTranslate`, `slScale`, `slMatrixScaleUniform`, `slMatrixSetRotateY`, `slMatrixSetTranslation`), projection setup (`slPerspective`), and `slConvert3Dto2D`                                                                                                                                                            |
| `sl_expand.c`, `decompress_byte_lz.s`, `decompress_halfword_lz.s`, `decompress_tagged_lz.s`, `move_to_front.inc`, `decompress_sprite_lz.s` | Asset and overlay decompressors (byte, halfword, tagged, and move-to-front LZ, run from RAM copies), the overlay branch patcher, and the IWRAM sprite picture decoder (`slIWRAMDecompress`)                                                                                                                                                                            |
| `sl_bup.c`, `bupdata.c`                                                                                                                    | Atomic 12 KB copy-on-write flash saving (vendor drivers in [`games/common/sdk/flash/`](../../../common/sdk/flash))                                                                                                                                                                                                                                                     |
| `sl_serial.c`                                                                                                                              | Per-VBlank link-cable packets and 20-byte chunked transfers (Battle Arena lobby and TBS Clear Data transfer)                                                                                                                                                                                                                                                           |
| `sl_text.c`, `number_text.c`                                                                                                               | BG0 cursor-based debug printer (`slPrint*`), its number text, and window graphics loading                                                                                                                                                                                                                                                                              |
| `rom_start.c`, `sl_header.s`, `resource_directory.s`                                                                                       | 192-byte header (`AGFJ`–`AGFI`), 2,048-row resource directory, and `ResourceBuildStamp`                                                                                                                                                                                                                                                                                |
| `stubs.s`, `stub.inc`, `overlay/overlay.ld`, `overlay/imports.inc`, `overlay/overlays.list.tsv`                                            | `StubsSystem`, stub macro, and linker rules for all 114 `-Os` compressed overlays                                                                                                                                                                                                                                                                                      |
| `channel_update_entry.s`, `resident_mixer.s`, `bios.s`                                                                                     | Camelot's 528-sample-per-frame IWRAM audio mixer and BIOS wrappers                                                                                                                                                                                                                                                                                                     |

## System calls added or changed from The Broken Seal

All base calls match
[The Broken Seal's SGL call reference](../../../tbs/src/system/README.md#sgl-lineage-and-call-reference).
TLA adds these calls to `StubsSystem` (moving `gmUnitGet` and `slGameFlag*` from
`game/` into module 0) and drops TBS's `slRandom16Below` and `slDMAWait`:

| Call                                                                                           | Behaviour                                                                                                                  | SGL and TBS note                                          |
| ---------------------------------------------------------------------------------------------- | -------------------------------------------------------------------------------------------------------------------------- | --------------------------------------------------------- |
| `gmUnitGet`                                                                                    | Returns `UNIT *` for a character or active enemy (`NULL` out of range)                                                     | Moved from TBS `game/` (dead return-address read removed) |
| `slGameFlagGet`, `slGameFlagSet`, `slGameFlagClear`, `slGameFlagToggle`                        | Read, set, clear, or flip one of 4,096 game flags (wraps modulo 4,096; `Toggle` unused)                                    | Moved from TBS `game/`                                    |
| `slGameFlagGetByte`, `slGameFlagSetByte`, `slGameFlagIncrementByte`, `slGameFlagDecrementByte` | Read, write, or clamped increment or decrement of an 8-bit counter inside `GameFlags` (`Increment` and `Decrement` unused) | New in TLA                                                |
| `slGameFlagGetNibble`, `slGameFlagSetNibble`                                                   | Read or write a 4-bit counter inside `GameFlags` (unused)                                                                  | New in TLA                                                |
| `slFindEvent`                                                                                  | Index of a callback in `EventBuf` (used by `field_tile_animation.c` and `scene/ankohl_ruins.c`)                            | Exists `UNUSED` in TBS C; newly exported in `StubsSystem` |
| `slSoundLoadReverbCode`                                                                        | Range-checks reverb code and returns `0` without copying mixer code                                                        | Loads IWRAM reverb mixer code in TBS; no-op in TLA        |
| `slVRAMCacheCountFreeBlocks`                                                                   | Count free sprite VRAM cache blocks                                                                                        | New in TLA                                                |
| `slOAMAddSpriteAtDepthClamped`                                                                 | Submit sprite clamped below UI window depth (`OAM_DEPTH_WINDOW`)                                                           | Replaces `slOAMAddSpriteAtDepth` in `StubsSystem`         |
| `slResourceReservedNoOperation`                                                                | No-op taking a resource ID                                                                                                 | Replaces `slDummyNoOperationHook` in `StubsSystem`        |
| `slMatrixSetRotateY`                                                                           | Overwrite current matrix with Y rotation (clearing translation)                                                            | `slRotY` multiplies instead                               |
| `slMatrixSetTranslation`                                                                       | Overwrite translation column while keeping rotation (battle setup only)                                                    | New in TLA                                                |
| `slTranslate`, `slScale`, `slMatrixScaleUniform`                                               | Translate by 3 scalars, scale by 3 scalars, or uniform scale                                                               | `slTranslate` and `slScale`                               |
