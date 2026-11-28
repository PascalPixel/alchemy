# System Library (`games/tla/src/system/`)

Code reference for The Lost Age's runtime kernel: boot, caller-stack
`sySynch()`, 24-slot swapped-pass event scheduler, fixed-address `RamHeapSlots`,
`system_flags.c`, OAM/VRAM helpers, 3×4 matrix math, decompressors, 12 KB
copy-on-write flash saving, link-cable I/O, the ROM header, and the 2,048-row
resource directory. For the conceptual architecture, see
[Engine & Runtime](../../../../docs/tla/engine.md); for the full base SGL call
reference table, see
[The Broken Seal's system library](../../../tbs/src/system/README.md#sgl-call-reference).

## File map

| File(s)                                                                                                  | Role                                                                                                                                                                                                    |
| -------------------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| `system.c`, `system_internal.h`                                                                          | Parent translation unit `#include`ing the `system_*.c` parts in ROM order                                                                                                                               |
| `entry.s`, `system_start_up.c`, `irq.s`, `irq_table.s`                                                   | ROM entry vector, `syInit`, IWRAM setup, ARM IRQ dispatcher                                                                                                                                             |
| `system_frame.c`                                                                                         | `sySynch()` (runs events directly on caller's stack — no stack relocation unlike TBS), `syVBlankHandler`, key repeat, sleep (`L + R + Select`, Pause Sleep, or 3 min idle)                              |
| `system_event.c`                                                                                         | 24-entry `EventBuf` (4 more than TBS) with swapped passes (`EVENT_PASS_VBLANK = 0xC80`, `EVENT_PASS_TICK = 0x480` so VBlank handlers sort first)                                                        |
| `system_heap.c`, `heap_release.s`                                                                        | IWRAM/EWRAM bump allocators and 62 slots accessed via fixed-address `RamHeapSlots`                                                                                                                      |
| `system_flags.c`                                                                                         | `syUnitGet` and `syGameFlag*` bit/byte/nibble helpers (moved here from `game/` in TLA; flag index wraps modulo 4,096)                                                                                   |
| `ewram.s`, `iwram.s`, `iwram_entry.s`, `iwram_high.s`, `iwram_routines.s`                                | Fixed RAM layout (`MainRoutineStateWork`, `CharacterUnits`, `SnapshotObjects`) and hot IWRAM ARM routines                                                                                               |
| `system_oam.c`, `system_vram_cache.c`, `system_io_write_queue.c`, `system_screen_fade.c`                 | Clamped OAM depth buckets (`syOAMAddSpriteAtDepthClamped`), sprite VRAM cache (`syVRAMCacheCountFreeBlocks`), VBlank register write queue, screen fades                                                 |
| `system_math.c`, `system_matrix.c`, `math_table.c`, `trig.s`, `inner_product.s`                          | 16.16 fixed-point math and 3×4 matrix transforms (adding `syTranslate`, `syScale`, `syMatrixScaleUniform`, `syMatrixSetRotateY`, `syMatrixSetTranslation`)                                              |
| `system_decompress.c`, `decompress_byte_lz.s`, `decompress_tagged_lz.s`                                  | Asset and overlay decompressors                                                                                                                                                                         |
| `system_bup.c`, `bupdata.c`                                                                              | Atomic copy-on-write flash saving: 3 files × 1 copy × **12 KB** (3 sectors) across 5 slots on the 64 KB chip (2 always spare; vendor drivers in [`games/common/sdk/flash/`](../../../common/sdk/flash)) |
| `system_serial.c`                                                                                        | Per-VBlank link-cable packets and 20-byte chunked transfers (Battle Arena lobby & TBS Clear Data transfer)                                                                                              |
| `system_debug_text.c`, `number_text.c`                                                                   | BG0 cursor-based debug printer (`syPrint*`)                                                                                                                                                             |
| `rom_header.s`, `resource_directory.s`                                                                   | 192-byte header (`AGFJ`–`AGFI`), **2,048-row** resource directory (325 trailing spare slots), and `ResourceBuildStamp`                                                                                  |
| `stubs.s`, `stub.s`, `overlay/overlay.ld`, `overlay/imports.inc`, `overlay/overlays.list`                | `StubsSystem`, stub macro, and linker rules for all 114 `-Os` compressed overlays                                                                                                                       |
| `channel_update_entry.s`, `resident_mixer.s`, `resident_mixer_interpolate.s`, `mixer_render.s`, `bios.s` | Camelot's 528-sample/frame IWRAM audio mixer and BIOS wrappers                                                                                                                                          |

## Compiler changes and 16 MB Game Pak layout

![Felix walks north into a house door in Daila, triggering an overlay load from the resource directory](https://alchemy.pascalpixel.com/tla/guides/world/door.gif)

- **Compiler-emitted indirect calls (`-mtune=gba`):** TLA's compiler emits
  inline 4-byte indirect calls (`mov lr, rN` + half-`bl`), eliminating TBS's
  `ip`-return helper macros and allowing Thumb routines like
  `syMatrixBuildLookAt` to cache function pointers in `r9–r11`.
- **Four debug starts in `gmMainRoutineRun`:** With `DebugMode` enabled, the
  main routine supports four hidden boot shortcuts (Venus Lighthouse entrance,
  post-Title screen, Mt. Aleph summit, and alternate Title entry).
- **Updated unit-matrix macro:** `system/` initializes the identity matrix with
  `1.0` constructed first, while `battle/` retains TBS's original initialization
  order.
- **16 MB ROM (`0x08000000–0x09000000`):** 15 fixed-address modules in
  [`ld_script.ld`](../../ld_script.ld) (adding Super Lucky Dice; `game`,
  `field_mode`, `menu`, and `shop` shift base addresses per language edition).
- **Resource directory (`resource_directory.s`):** 2,048 rows (`0..2047`, 325
  spare rows at the end): UI/fonts, title, battle backgrounds, minigames,
  summons and battle effects, World Map, monsters, maps/tilesets, and the 114
  overlays (Daila's overlay is row 1617).

## System calls added or changed from The Broken Seal

All base calls match
[The Broken Seal's SGL call reference](../../../tbs/src/system/README.md#sgl-call-reference).
TLA adds the following entries to `StubsSystem` (or inlines) and drops TBS's
`syRandom16Below`, `syDMAWait`, and `DMA0_STOP`:

| Call                                               | Behavior                                                                                | SGL / TBS note                                            |
| -------------------------------------------------- | --------------------------------------------------------------------------------------- | --------------------------------------------------------- |
| `syUnitGet`                                        | Returns `UNIT *` for a character or active enemy (`NULL` out of range)                  | Moved from TBS `game/` (dead return-address read removed) |
| `syGameFlag{Get,Set,Clear,Toggle}`                 | Read, set, clear, or flip one of 4,096 game flags (wraps modulo 4,096; `Toggle` unused) | Moved from TBS `game/`                                    |
| `syGameFlag{Get,Set,Increment,Decrement}Byte`      | Read/write/clamped inc/dec of an 8-bit counter inside `GameFlags` (`Inc`/`Dec` unused)  | New in TLA                                                |
| `syGameFlag{Get,Set}Nibble`                        | Read/write a 4-bit counter inside `GameFlags` (unused)                                  | New in TLA                                                |
| `syFindEvent`                                      | Index of a callback in `EventBuf` (unused)                                              | New in TLA                                                |
| `syVRAMCacheCountFreeBlocks`                       | Count free sprite VRAM cache blocks                                                     | New in TLA                                                |
| `syOAMAddSpriteAtDepthClamped`                     | Submit sprite clamped below UI window depth (`OAM_DEPTH_WINDOW`)                        | Replaces `syOAMAddSpriteAtDepth` in `StubsSystem`         |
| `syResourceReservedNoOperation`                    | No-op taking a resource ID                                                              | Replaces `syDummyNoOperationHook` in `StubsSystem`        |
| `syMatrixSetRotateY`                               | Overwrite current matrix with Y rotation (clearing translation)                         | `slRotY` multiplies instead                               |
| `syMatrixSetTranslation`                           | Overwrite translation column while keeping rotation (battle setup only)                 | New in TLA                                                |
| `syTranslate` / `syScale` / `syMatrixScaleUniform` | Translate by 3 scalars / scale by 3 scalars / uniform scale                             | `slTranslate` / `slScale`                                 |
