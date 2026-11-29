# System Library (`games/tla/src/system/`)

The runtime kernel of Golden Sun: The Lost Age lives here, handling hardware
boot, the frame loop, flash saving, and the resource directory.

Module 0 runs every tick of gameplay: startup, the caller-stack `sySynch()`
loop, 24 event slots, `RamHeapSlots`, OAM and VRAM, atomic 12 KB flash saves,
link-cable packets, and the 16 MB Game Pak layout. Over The Broken Seal, TLA
drops stack switching from `sySynch()`, adds four event slots, and moves
`syUnitGet` and `syGameFlag*` here.

Use the sections ahead to trace swapped event passes, compiler codegen changes,
flash saving, the 15-module ROM layout, a file map, and every system call
changed from TBS. See [Engine & Runtime](../../../../docs/tla/engine.md) for the
conceptual architecture, or
[The Broken Seal's system library](../../../tbs/src/system/README.md#sgl-lineage-and-call-reference)
for the full base SGL call reference.

## Boot, `sySynch()`, and swapped event passes

In The Broken Seal, `sySynch()` relocates the stack before running events. The
Lost Age drops that step and runs tick events **directly on the caller's
stack**. `EventBuf` also grows by 4 slots to **24 entries**, and the two pass
offsets swap (`EVENT_PASS_VBLANK = 0xC80`, `EVENT_PASS_TICK = 0x480`). Placing
VBlank callbacks at the front of the descending-priority table lets
`syVBlankHandler` exit early as soon as it reaches the first tick event instead
of scanning all 24 slots during VBlank.

As in TBS, `gmMainRoutineRun` clears the event list and bump heaps between
modes. Only fixed `ewram.s` blocks (`MainRoutineStateWork`, `CharacterUnits`,
`SnapshotObjects`) and `GameFlags` survive across modes. With `DebugMode`
enabled, `gmMainRoutineRun` also exposes four hidden boot shortcuts: Venus
Lighthouse entrance, post-Title screen, Mt. Aleph summit, and an alternate Title
entry.

## Compiler codegen changes from The Broken Seal

The Lost Age inherits the same SGL-derived system library and `-fcall-used-r4`
register contract explained in
[The Broken Seal's system library](../../../tbs/src/system/README.md#raw-gba-hardware-and-the-r4-abi),
with three visible signs that Camelot kept evolving both the library and its
compiler:

- **Inline 4-byte indirect calls:** TBS reaches fast IWRAM multiply through a
  helper macro returning via `ip` so the caller keeps `lr`. TLA drops both the
  macro and helper: its compiler emits `mov lr, rN` followed by the second half
  of a `bl`. That takes four bytes inline with no helper at all, which no
  released GCC produces.
- **High-register function pointer caching:** Thumb instructions barely touch
  `r8–r11`, while the new indirect call accepts any register. That lets
  `syMatrixBuildLookAt` park the addresses of fixed-point multiply, divide, and
  dot-product in `r11`, `r9`, and `r10` by name.
- **Updated unit-matrix macro:** `system/` builds `1.0` first when initializing
  an identity matrix, while `battle/` still carries The Broken Seal's original
  order.

## Saving and flash

Save files are never overwritten in place. Each of the 3 save slots is a single
**12 KB** part filling three 4 KB flash sectors across **5** three-sector slots
on the 64 KB chip, leaving two spare slots at all times.

`syBupWritePart` writes the new copy with an incremented sequence number,
verifies it by reading it back, and only then retires the older copy. Each copy
is tagged with a checksum and `ResourceBuildStamp`. Before every read or write,
the SDK flash library ([`games/common/sdk/flash/`](../../../common/sdk/flash))
probes which of the four flash vendors' chips is on the cartridge and enforces
hardware timeouts.

## 16 MB Game Pak, modules, and the resource directory

![Felix walks north into a house door in Daila, triggering an overlay load from the resource directory](https://alchemy.pascalpixel.com/tla/guides/world/door.gif)

- **15 fixed-address modules ([`ld_script.ld`](../../ld_script.ld)):** The
  linker splits the main image into 15 modules, adding Super Lucky Dice as its
  own module. Four of them (`game`, `field_mode`, `menu`, and `shop`) shift base
  addresses per language edition. Cross-module calls jump through 8-byte stubs
  in each module's `stubs.s`, with **module 0 (`system/`) as the exception**.
  Other resident modules call `system/` directly, while only the 114 compressed
  overlays go through `StubsSystem` (two hops via each overlay's import table).
- **2,048-row resource directory (`resource_directory.s`):** Maps IDs `0..2047`
  (leaving 325 spare trailing rows) to UI and fonts, title art, battle
  backgrounds, minigames, summons, and battle effects. It also indexes the World
  Map, monsters, maps and tilesets, and the 114 overlays (Daila's overlay is row
  1617).

## File map

| File(s)                                                                                                  | Role                                                                                                                                                                                                                                   |
| -------------------------------------------------------------------------------------------------------- | -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| `system.c`, `system_internal.h`                                                                          | Parent translation unit `#include`ing the `system_*.c` parts in ROM order                                                                                                                                                              |
| `entry.s`, `system_start_up.c`, `irq.s`, `irq_table.s`                                                   | ROM entry vector, `syInit`, IWRAM setup, and ARM IRQ dispatcher                                                                                                                                                                        |
| `system_frame.c`                                                                                         | Caller-stack `sySynch()`, `syRenderBuildOAMList`, `syWaitForVBlankInterrupt` (proactive pre-VBlank audio render and busy-wait), `syVBlankHandler`, no-op `sySoundLoadReverbCode`, sleep (`L + R + Select`, Pause Sleep, or 3 min idle) |
| `system_event.c`                                                                                         | 24-entry `EventBuf` with swapped passes (`EVENT_PASS_VBLANK = 0xC80`, `EVENT_PASS_TICK = 0x480`)                                                                                                                                       |
| `system_heap.c`, `heap_release.s`                                                                        | IWRAM and EWRAM bump allocators and 62 slots accessed via fixed-address `RamHeapSlots`                                                                                                                                                 |
| `system_flags.c`                                                                                         | `syUnitGet` and `syGameFlag*` bit, byte, and nibble helpers (moved here from `game/` in TLA; flag index wraps modulo 4,096)                                                                                                            |
| `ewram.s`, `iwram.s`, `iwram_entry.s`, `iwram_high.s`, `iwram_routines.s`                                | Fixed RAM layout (`MainRoutineStateWork`, `CharacterUnits`, `SnapshotObjects`) and hot IWRAM ARM routines                                                                                                                              |
| `system_oam.c`, `system_vram_cache.c`, `system_io_write_queue.c`, `system_screen_fade.c`                 | Clamped OAM depth buckets (`syOAMAddSpriteAtDepthClamped`), sprite VRAM cache (`syVRAMCacheCountFreeBlocks`), VBlank register write queue, and screen fades                                                                            |
| `system_math.c`, `system_matrix.c`, `math_table.c`, `trig.s`, `inner_product.s`                          | 16.16 fixed-point math and 3×4 matrix transforms (`syTranslate`, `syScale`, `syMatrixScaleUniform`, `syMatrixSetRotateY`, `syMatrixSetTranslation`)                                                                                    |
| `system_decompress.c`, `decompress_byte_lz.s`, `decompress_tagged_lz.s`                                  | Asset and overlay decompressors                                                                                                                                                                                                        |
| `system_bup.c`, `bupdata.c`                                                                              | Atomic 12 KB copy-on-write flash saving (vendor drivers in [`games/common/sdk/flash/`](../../../common/sdk/flash))                                                                                                                     |
| `system_serial.c`                                                                                        | Per-VBlank link-cable packets and 20-byte chunked transfers (Battle Arena lobby and TBS Clear Data transfer)                                                                                                                           |
| `system_debug_text.c`, `number_text.c`                                                                   | BG0 cursor-based debug printer (`syPrint*`)                                                                                                                                                                                            |
| `rom_header.s`, `resource_directory.s`                                                                   | 192-byte header (`AGFJ`–`AGFI`), 2,048-row resource directory, and `ResourceBuildStamp`                                                                                                                                                |
| `stubs.s`, `stub.s`, `overlay/overlay.ld`, `overlay/imports.inc`, `overlay/overlays.list`                | `StubsSystem`, stub macro, and linker rules for all 114 `-Os` compressed overlays                                                                                                                                                      |
| `channel_update_entry.s`, `resident_mixer.s`, `resident_mixer_interpolate.s`, `mixer_render.s`, `bios.s` | Camelot's 528-sample-per-frame IWRAM audio mixer and BIOS wrappers                                                                                                                                                                     |

## System calls added or changed from The Broken Seal

All base calls match
[The Broken Seal's SGL call reference](../../../tbs/src/system/README.md#sgl-lineage-and-call-reference).
TLA adds these calls to `StubsSystem` (moving `syUnitGet` and `syGameFlag*` from
`game/` into module 0) and drops TBS's `syRandom16Below` and `syDMAWait`:

| Call                                                                                           | Behavior                                                                                                                   | SGL and TBS note                                          |
| ---------------------------------------------------------------------------------------------- | -------------------------------------------------------------------------------------------------------------------------- | --------------------------------------------------------- |
| `syUnitGet`                                                                                    | Returns `UNIT *` for a character or active enemy (`NULL` out of range)                                                     | Moved from TBS `game/` (dead return-address read removed) |
| `syGameFlagGet`, `syGameFlagSet`, `syGameFlagClear`, `syGameFlagToggle`                        | Read, set, clear, or flip one of 4,096 game flags (wraps modulo 4,096; `Toggle` unused)                                    | Moved from TBS `game/`                                    |
| `syGameFlagGetByte`, `syGameFlagSetByte`, `syGameFlagIncrementByte`, `syGameFlagDecrementByte` | Read, write, or clamped increment or decrement of an 8-bit counter inside `GameFlags` (`Increment` and `Decrement` unused) | New in TLA                                                |
| `syGameFlagGetNibble`, `syGameFlagSetNibble`                                                   | Read or write a 4-bit counter inside `GameFlags` (unused)                                                                  | New in TLA                                                |
| `syFindEvent`                                                                                  | Index of a callback in `EventBuf` (used by `field_tile_animation.c` and `scene/ankohl_ruins.c`)                            | Exists `UNUSED` in TBS C; newly exported in `StubsSystem` |
| `sySoundLoadReverbCode`                                                                        | Range-checks reverb code and returns `0` without copying mixer code                                                        | Loads IWRAM reverb mixer code in TBS; no-op in TLA        |
| `syVRAMCacheCountFreeBlocks`                                                                   | Count free sprite VRAM cache blocks                                                                                        | New in TLA                                                |
| `syOAMAddSpriteAtDepthClamped`                                                                 | Submit sprite clamped below UI window depth (`OAM_DEPTH_WINDOW`)                                                           | Replaces `syOAMAddSpriteAtDepth` in `StubsSystem`         |
| `syResourceReservedNoOperation`                                                                | No-op taking a resource ID                                                                                                 | Replaces `syDummyNoOperationHook` in `StubsSystem`        |
| `syMatrixSetRotateY`                                                                           | Overwrite current matrix with Y rotation (clearing translation)                                                            | `slRotY` multiplies instead                               |
| `syMatrixSetTranslation`                                                                       | Overwrite translation column while keeping rotation (battle setup only)                                                    | New in TLA                                                |
| `syTranslate`, `syScale`, `syMatrixScaleUniform`                                               | Translate by 3 scalars, scale by 3 scalars, or uniform scale                                                               | `slTranslate` and `slScale`                               |
