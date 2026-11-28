# System library code

This folder is the runtime foundation of The Broken Seal: boot, `sySynch()`'s
tick loop, the 20-slot event scheduler, IWRAM/EWRAM bump allocators, OAM depth
sorting, register write queues, fixed-point/matrix math, decompressors, atomic
flash saving, link-cable I/O, the ROM header, and the 1,000-row resource
directory. For the four core concepts, see
[The system library](../../../../docs/tbs/system.md).

## File map

| File(s)                                                                                                  | Role                                                                                                                                               |
| -------------------------------------------------------------------------------------------------------- | -------------------------------------------------------------------------------------------------------------------------------------------------- |
| `system.c`, `system_internal.h`                                                                          | Parent translation unit `#include`ing the `system_*.c` parts in ROM order                                                                          |
| `entry.s`, `system_start_up.c`, `irq.s`, `irq_table.s`                                                   | ROM entry vector, `syInit`, IWRAM setup, and ARM IRQ dispatcher                                                                                    |
| `system_frame.c`                                                                                         | `sySynch()` blocking tick loop, `syVBlankHandler`, key repeat, and sleep (`L + R` for 3 s, or 3 min idle)                                          |
| `system_event.c`                                                                                         | 20-entry `EventBuf` (`EVENT_PASS_TICK = 0xC80`, `EVENT_PASS_VBLANK = 0x480`), `sySetEvent`, `syCloseEvent`, suspend/resume                         |
| `system_heap.c`, `heap_release.s`                                                                        | IWRAM/EWRAM linear bump allocators and 62 numbered slots in `HeapSlots[64]`                                                                        |
| `ewram.s`, `iwram.s`, `iwram_entry.s`, `iwram_high.s`, `iwram_routines.s`                                | Fixed RAM layout (`MainRoutineStateWork`, `ActorSnapshotWork`) and hot ARM routines (multiply, divide, sqrt, matrix product, fills, decompressors) |
| `system_oam.c`, `system_vram_cache.c`, `system_io_write_queue.c`, `system_screen_fade.c`                 | 256-bucket OAM depth sorter, sprite VRAM cache, VBlank register write queue, hardware brightness fades                                             |
| `system_math.c`, `system_matrix.c`, `math_table.c`, `trig.s`, `inner_product.s`                          | 16.16 fixed-point math, quarter-turn sine table, 3×4 matrix transforms, 3D-to-2D projection                                                        |
| `system_decompress.c`, `decompress_byte_lz.s`, `decompress_tagged_lz.s`                                  | Byte LZ, tagged LZ, move-to-front LZ, halfword LZ, sprite picture, and 1bpp glyph decoders                                                         |
| `system_bup.c`, `bupdata.c`                                                                              | Atomic copy-on-write flash saving (3 files × 2 × 4 KB parts across 16 sectors)                                                                     |
| `system_serial.c`                                                                                        | Per-VBlank link-cable packet exchange and 20-byte chunked block transfers                                                                          |
| `system_debug_text.c`, `number_text.c`                                                                   | BG0 cursor-based debug printer (`syPrint`, `syPrintHex`, `syPrintDecimal`)                                                                         |
| `rom_header.s`, `resource_directory.s`                                                                   | 192-byte GBA header (`AGSJ`–`AGSI`), 1,000-row resource directory (25 trailing spare rows), and `ResourceBuildStamp`                               |
| `stubs.s`, `stub.inc`, `stub_table.inc`, `sprite_stubs.s`, `sprite_metadata.c`                           | System library jump-table stubs (`StubsSystem`) and stub macros                                                                                    |
| `overlay/overlay.ld`, `overlay/imports.inc`, `overlay/overlays.list`                                     | Linker rules for all 96 compressed overlays and master import stub list                                                                            |
| `channel_update_entry.s`, `resident_mixer.s`, `resident_mixer_interpolate.s`, `mixer_render.s`, `bios.s` | Camelot's 352-sample/frame IWRAM audio mixer and 4 BIOS wrappers (Halt, Stop, CpuSet, SoundBias)                                                   |

## The tick loop

![Isaac talks to Garet's sister in Vale while dialogue types out letter by letter](https://alchemy.pascalpixel.com/guides/window/talk.gif)

Each iteration of `sySynch()` (`system_frame.c`) runs five steps:

1. Execute every active tick-pass event in `EventBuf`
   (`EVENT_PASS_TICK = 0xC80`), descending by `priority`.
2. Flatten all sprites submitted into the 256 depth buckets
   (`syOAMAddSpriteAtDepth`) into shadow OAM (`syOAMBuildBuffer`).
3. Set `TickRenderPending = 1`.
4. Halt until `syVBlankHandler` commits the finished OAM buffer and queued I/O
   writes (`syIOWriteQueueFlushPending`) to hardware.
5. Clear the OAM depth buckets, increment `TickCount`, and update key-repeat and
   idle-sleep timers.

Unlike _The Lost Age_, TBS's `sySynch()` relocates the stack to a fixed IWRAM
address before running events (backing up any overlapping caller stack and
restoring it on return). Code reachable from an event checks `EventsRunning`
before ever calling `sySynch()`.

## Memory map and bump allocators

- **IWRAM (32 KB, 32-bit, 1-cycle)** holds the stack, IRQ dispatcher, hot ARM
  routines (`iwram_routines.s`), the audio mixer, and `IwramHeap`.
- **EWRAM (256 KB, 16-bit, slower)** holds persistent globals
  (`MainRoutineStateWork`, `ActorSnapshotWork`), the 32 KB unpacked overlay
  buffer (`0x02008000`), the 64 KB map grid, and `EwramHeap`.

Both heaps (`system_heap.c`) are **bump (linear stack) allocators**: allocations
advance a pointer, and releasing a block rewinds the allocator to that block
(freeing everything allocated after it). Long-lived subsystem states (such as
`FieldStateWork` and `MenuState`) register in **62 numbered heap slots** inside
`HeapSlots[64]` (`syHeapSlotAllocate` allocates on first call and returns the
cached pointer thereafter). `gmMainRoutineRun` resets both heaps between modes.

## Saving

![Isaac opens the Pause menu by Vale's river, selects Save your quest, picks slot 1, and confirms the save](https://alchemy.pascalpixel.com/guides/runtime/save.gif)

`system_bup.c` writes saves atomically across the cartridge's 64 KB flash chip
(16 × 4 KB sectors; low-level vendor drivers live in
[`games/common/sdk/flash/`](../../../common/sdk/flash)). Each of the three save
files consists of **two 4 KB parts** (1 sector each), leaving **10 spare
sectors**. `syBupWritePart` writes the updated part with an incremented sequence
counter and checksum into a spare sector, verifies it by reading it back, and
only then retires the previous sector — so a power cut mid-save leaves the older
copy intact. The Save UI lives in
[Windows](../window/README.md#saving-and-shared-screens).

## How an overlay reaches the rest of the game

![Isaac climbs the steps to Vale's Sanctum door, fading out of Vale and loading the Sanctum overlay](https://alchemy.pascalpixel.com/guides/front/sanctum-door.gif)

An overlay unpacks into EWRAM at `0x02008000` (`syOverlayLoad` decompresses it
and patches long branches). Two stub tables bridge the overlay and the main
image:

- **Entry table (`scene/entry.s`):** 6 fixed-order stubs at the start of the
  overlay ([Scenes](../scene/README.md#the-entry-table)).
- **Import table (at the end of the overlay):** Built automatically from
  `overlay/imports.inc` containing only the stubs for main-image functions that
  overlay actually calls.

96 overlays cover all 201 scenes: a multi-scene overlay (like
[`crossbone_isle.c`](../scene/crossbone_isle.c)) branches on the active scene
ID, while five towns' Sanctums reuse a single scene and branch on entrance ID.

## SGL lineage and hardware design

Comparing the ROM against
[SGL's manual](https://www.infochunk.com/saturn/segahtml_en/sgl/sglr/) (Sega's
Saturn library) and [GBATEK](https://problemkaputt.de/gbatek.htm) shows three
layers: ARM IWRAM assembly (`iwram_routines.s`), register-pinned inline macros
(`include/system/asm.h`), and C89.

- **SGL math preserved faithfully:** 16.16 `FIXED`, 65,536-unit `ANGLE`, 12-word
  `MATRIX`, identical `syRotX`/`Y`/`Z` matrix entries and signs, divisor-first
  `syDivFX(divisor, dividend)` matching `slDivFX`, 16-bit `syAtan` return,
  `syPerspective`/`sySetScreenDist`, and 4-word `syDMAXCopy`.
- **Bookkeeping shrunk for 32 KB IWRAM:** 1-level matrix stack (vs. SGL's 20),
  20-entry priority-sorted `EventBuf` (vs. SGL's 64 events with 128-byte work
  blocks), level-only `syLookAt`, and cursor-based `syPrint`.
- **ABI and compilers:** All game C compiles as Thumb with `-fcall-used-r4`
  (making `r0–r4` caller-saved scratch across C, assembly, and macros), using
  July 2000 GCC (Red Hat 2.96 era) for Thumb C, GCC 2.95.2 for ARM C, and
  `old_agbcc` for the SDK sound/flash libraries. Outside `syAtan`'s return,
  angles pass in 32-bit registers (narrowing to 16-bit breaks matching in 349
  TBS functions and 663 TLA functions), and game code writes hardware I/O
  registers directly far more often than via the VBlank queue (521 direct vs. 75
  queued).
- **Minimal BIOS calls:** Only 4 BIOS calls (`Halt`, `Stop`, `CpuSet`,
  `SoundBias`); division, sqrt, `atan`, and decompression are all custom code.

## SGL call reference

Where a routine matches an SGL function, Alchemy uses SGL's name with `sy` in
place of `sl` (37 calls total). Tables follow `StubsSystem` in
[`stubs.s`](stubs.s), plus common inlines.

### Events and the tick

| Call                               | Behavior                                                                           | SGL counterpart                               |
| ---------------------------------- | ---------------------------------------------------------------------------------- | --------------------------------------------- |
| `sySynch`                          | Runs `n` game ticks (tick-pass events, OAM build, VBlank wait) and returns         | `slExecuteEvent` + `slSynch` combined         |
| `syInitEvent`                      | Clears the 20-entry event table                                                    | `slInitEvent` (64 entries in SGL)             |
| `sySetEvent`                       | Registers an event at a priority and sorts `EventBuf`; updates priority if present | `slSetEvent` (no priority; returns `EVENT *`) |
| `syCloseEvent`                     | Removes an event callback from `EventBuf`                                          | `slCloseEvent` (takes `EVENT *`)              |
| `sySuspendEvent` / `syResumeEvent` | Suspends or resumes one event (or all if `NULL`)                                   | None                                          |
| `syExecuteEvent`                   | Runs all active events in a pass (`EVENT_PASS_TICK` or `EVENT_PASS_VBLANK`)        | `slExecuteEvent` (single pass in SGL)         |
| `sySetEventFlags`                  | Sets per-event flags (e.g., keep running while overlay events are suspended)       | None                                          |
| `syIntFunction`                    | Installs/enables an interrupt handler (`NULL` disables)                            | `slIntFunction` (VBlank-only in SGL)          |
| `syInputResetKeyRepeat`            | Resets held-button repeat timers                                                   | None                                          |

### Math & Matrix

| Call                                                                  | Behavior                                                                 | SGL counterpart                                      |
| --------------------------------------------------------------------- | ------------------------------------------------------------------------ | ---------------------------------------------------- |
| `syRandom`                                                            | Next 16-bit PRNG output (`0..65535`)                                     | `slRandom`                                           |
| `syAtan`                                                              | Vector angle from Y axis (`ANGLE`)                                       | `slAtan`                                             |
| `sySquart` / `sySquartIWRAM` / `sySquartFX`                           | Integer (ROM/IWRAM) and 16.16 fixed-point square root                    | `slSquart` / `slSquartFX`                            |
| `sySin` / `syCos` / `syVectorAddPolarOffset`                          | Quarter-turn trig and polar ground offset                                | `slSin` / `slCos`                                    |
| `syMulFX` / `syDivFX` / `syIntegerDivide{,Unsigned}`                  | 16.16 multiply/divide (`b / a` divisor first) and integer division       | `slMulFX` / `slDivFX`                                |
| `syInitMatrix` / `syUnitMatrix{,Current,CurrentInline}`               | Initialize stack and identity matrices                                   | `slInitMatrix` / `slUnitMatrix`                      |
| `syPushMatrix` / `syPopMatrix`                                        | 1-level matrix save/restore (second push ignored)                        | `slPushMatrix` / `slPopMatrix` (20 deep)             |
| `syGetMatrix` / `syLoadMatrix` / `syMultiMatrix`                      | Copy out, load, or multiply into current matrix                          | `slGetMatrix` / `slLoadMatrix` / `slMultiMatrix`     |
| `syRotX` / `syRotY` / `syRotZ` / `syMatrixRotate`                     | Rotate current matrix about axes                                         | `slRotX` / `slRotY` / `slRotZ`                       |
| `syMatrixTranslateVector` / `ScaleVector` / `RotateTranslate{,Scale}` | Vector translate/scale and combined transforms                           | `slTranslate` / `slScale` (scalars in SGL)           |
| `syLookAt` / `syLookAtLoad`                                           | Multiply or load level-horizon camera matrix                             | `slLookAt` (adds roll in SGL)                        |
| `syCalcPoint` / `syConvert3Dto2D`                                     | Transform 3D point; project to screen (returns draw scale, writes depth) | `slCalcPoint` / `slConvert3Dto2D`                    |
| `syPerspective` / `sySetScreenDist`                                   | Set vertical FOV or focal length and near/far clip                       | `slPerspective` (horizontal FOV) / `slSetScreenDist` |

### Memory, DMA, I/O, Graphics, Link, Save & Resources

| Call                                                                                                                                      | Behavior                                                                    | SGL counterpart                     |
| ----------------------------------------------------------------------------------------------------------------------------------------- | --------------------------------------------------------------------------- | ----------------------------------- |
| `syHeapInit` / `SlotAllocate{,EWRAM}` / `SlotRelease` / `Allocate{,EWRAM}` / `Release` / `GetRemaining{IWRAM,EWRAM}`                      | Bump allocators and 62 heap slots                                           | None                                |
| `syWordsClear` / `Fill` / `Copy`                                                                                                          | Word-aligned RAM operations                                                 | None                                |
| `syDMAXCopy` / `syDMAWait` / `DMA_FILL{16,32}` / `DMA0_STOP`                                                                              | DMA transfers, fills, and HBlank DMA0 stop                                  | `slDMAXCopy` / `slDMAWait`          |
| `syIOWriteQueue{Store,SetBits,ClearBits}{8,16,32}` / `IO_WRITE{8,16,32}` / `syIORead16`                                                   | Queued VBlank register writes and immediate I/O                             | `slTransferEntry` (role equivalent) |
| `syDecompress{ByteLZ,TaggedLZ,MoveToFrontLZ,Halfwords,SpritePicture,BitRuns}`                                                             | Asset and 1bpp font decoders                                                | None                                |
| `syVRAMCache{Reset,FreeEntry,ReleaseVRAM,Load,FindFreeEntry,AllocateEntry,Reload}`                                                        | Sprite VRAM block cache                                                     | None                                |
| `syOAMMatrixAllocateFromTransform` / `syOAMAddSpriteAtDepth`                                                                              | Allocate OAM affine matrix (32) / submit sprite to depth bucket (256)       | `slDispSprite` (role equivalent)    |
| `syPaletteLoadBasicSpriteColors` / `syWindowLoadGraphics`                                                                                 | Load shared sprite palettes and UI font/borders                             | None                                |
| `syScreenFade{To,From}{Black,White}` / `Start` / `Wait`                                                                                   | Hardware brightness fades (leaving BG0 debug text untouched on short fades) | `slColOffsetA` (role equivalent)    |
| `syPrint{,Hex,Decimal,Blanks,Clear}`                                                                                                      | BG0 debug text output (`DebugTextEnabled` gates first three)                | `slPrint` / `slPrintHex`            |
| `sySerial{Init,PollAndTransfer,WaitForStatusMask,RemoveIRQHandlers,StartSend,StartReceive,WaitFor*,GetActiveTransfers,StepBlockTransfer}` | Per-VBlank link-cable exchange and 20-byte chunked transfers                | None                                |
| `syBup{InitState,WritePart,ReadPart,DeletePart,LoadFileSummaries,ReleaseState}`                                                           | Copy-on-write flash save API                                                | SGL backup library (`BUP_`)         |
| `syCopyBuildStamp` / `syResourceGetTableEntry` / `syOverlayLoad` / `sySoundLoadReverbCode` / `syGetLanguage`                              | Build stamp, resource lookup, overlay loader, reverb code, header language  | `slGetLanguage`                     |
| `syDummyNoOperationHook` / `syDummyReturnZero` / `syDummyReservedNoOperationA..E`                                                         | Stub-table placeholders                                                     | `slNoOperation`                     |

## The Game Pak

![Isaac walks into a house in Vale, triggering a scene overlay load from the resource directory](https://alchemy.pascalpixel.com/guides/world/door.gif)

- **8 MB ROM (`0x08000000–0x08800000`)** divided into **14 fixed-address
  modules** in [`ld_script.ld`](../../ld_script.ld), each opening with its own
  `stubs.s` jump table of 8-byte `*Stub` thunks (e.g. `btRunStub` → `btRun`).
  Cross-module calls hit a module's stub table; overlay calls take two hops
  (overlay import stub → module stub → target). Only `StubsSystem` is called
  directly by other main-image modules.
- **Resource directory (`resource_directory.s`):** 1,000 rows (`0..999`, with 25
  trailing empty rows). Roughly in order: UI/fonts, title, battle backgrounds,
  minigames/battle effects, monsters, maps/tilesets, and the 96 overlays. One
  early row points to `ResourceBuildStamp`, which saves record to spot
  mismatched builds.
- **64 KB flash chip:** Low-level vendor drivers (4 flash chip makers) live in
  [`games/common/sdk/flash/`](../../../common/sdk/flash).
