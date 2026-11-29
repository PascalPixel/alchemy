# System Library (`games/tbs/src/system/`)

This folder is the runtime kernel of The Broken Seal, owning startup, the
`sySynch()` tick loop, events, heaps, math, flash saving, and the 8 MB Game Pak
layout. For the high-level runtime model, see
[Engine & Runtime](../../../../docs/tbs/engine.md).

## File map

| File(s)                                                                                                  | Role                                                                                                                                                                                                                                                            |
| -------------------------------------------------------------------------------------------------------- | --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| `system.c`, `system_internal.h`                                                                          | Parent translation unit `#include`ing the `system_*.c` parts in ROM order                                                                                                                                                                                       |
| `entry.s`, `system_start_up.c`, `irq.s`, `irq_table.s`                                                   | ROM entry vector, `syInit`, IWRAM setup, ARM IRQ dispatcher (saves `r4` itself)                                                                                                                                                                                 |
| `system_frame.c`                                                                                         | `sySynch()` (relocates stack to a fixed IWRAM address during events, copying any overlapping caller stack slice aside and restoring it on return; checks `EventsRunning`), `syVBlankHandler`, key repeat, sleep (`L + R` 3 s or 3 min idle)                     |
| `system_event.c`                                                                                         | 20-entry `EventBuf` (`EVENT_PASS_TICK = 0xC80`, `EVENT_PASS_VBLANK = 0x480`), `sySetEvent`, `syCloseEvent`, suspend/resume                                                                                                                                      |
| `system_heap.c`, `heap_release.s`                                                                        | IWRAM/EWRAM LIFO bump allocators (`syHeapRelease` frees the block and everything allocated after it) and 62 numbered slots in `HeapSlots[64]` (`syHeapSlotAllocate` prefers IWRAM and is idempotent on occupied slots; `syHeapSlotAllocateEWRAM` prefers EWRAM) |
| `ewram.s`, `iwram.s`, `iwram_entry.s`, `iwram_high.s`, `iwram_routines.s`                                | Fixed RAM layout (`MainRoutineStateWork`, `ActorSnapshotWork`) and hot ARM math/fill/decompressor routines                                                                                                                                                      |
| `system_oam.c`, `system_vram_cache.c`, `system_io_write_queue.c`, `system_screen_fade.c`                 | 256-bucket OAM depth sorter, sprite VRAM cache, VBlank register write queue, hardware brightness fades                                                                                                                                                          |
| `system_math.c`, `system_matrix.c`, `math_table.c`, `trig.s`, `inner_product.s`                          | 16.16 fixed-point math, quarter-turn sine table, 3×4 matrix transforms, 3D-to-2D projection                                                                                                                                                                     |
| `system_decompress.c`, `decompress_byte_lz.s`, `decompress_tagged_lz.s`                                  | Byte LZ, tagged LZ, move-to-front LZ, halfword LZ, sprite picture, and 1bpp glyph decoders                                                                                                                                                                      |
| `system_bup.c`, `bupdata.c`                                                                              | Atomic copy-on-write flash saving (3 files × 2 × 4 KB parts across 16 sectors; vendor drivers in [`games/common/sdk/flash/`](../../../common/sdk/flash))                                                                                                        |
| `system_serial.c`                                                                                        | Per-VBlank link-cable packet exchange and 20-byte chunked block transfers                                                                                                                                                                                       |
| `system_debug_text.c`, `number_text.c`                                                                   | BG0 cursor-based debug printer (`syPrint`, `syPrintHex`, `syPrintDecimal`)                                                                                                                                                                                      |
| `rom_header.s`, `resource_directory.s`                                                                   | 192-byte GBA header (`AGSJ`–`AGSI`), 1,000-row resource directory (25 trailing spare rows), `ResourceBuildStamp`                                                                                                                                                |
| `stubs.s`, `stub.inc`, `stub_table.inc`, `sprite_stubs.s`, `sprite_metadata.c`                           | `StubsSystem` jump table (called by overlays) and stub macros                                                                                                                                                                                                   |
| `overlay/overlay.ld`, `overlay/imports.inc`, `overlay/overlays.list`                                     | Linker rules for all 96 compressed overlays and build-generated import stub list                                                                                                                                                                                |
| `channel_update_entry.s`, `resident_mixer.s`, `resident_mixer_interpolate.s`, `mixer_render.s`, `bios.s` | Camelot's 352-sample/frame IWRAM audio mixer (kept here to share the `r4`-scratch ABI) and 4 BIOS wrappers                                                                                                                                                      |

## Raw GBA hardware and the r4 ABI

Reading the ROM beside [GBATEK](https://problemkaputt.de/gbatek.htm) shows a
single hardware constraint driving almost every low-level decision: the 16-bit
Game Pak bus takes **8 cycles** to fetch a 32-bit ARM instruction, while the 32
KB on-chip **IWRAM** delivers one in **1 cycle**. ARM code therefore never
executes from ROM — hot ARM routines live permanently in IWRAM
(`iwram_routines.s`) or copy into IWRAM/stack on demand, while ROM code runs in
16-bit Thumb mode.

| GBATEK hardware fact                                                     | How the system library responds                                                                                                                                                                            |
| ------------------------------------------------------------------------ | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| Fast IWRAM is only 32 KB                                                 | Keeps bookkeeping tiny (1-level matrix stack, 20-slot `EventBuf`) and stages temporary ARM helpers in heap slots                                                                                           |
| Only ARM mode has 64-bit multiply (`smull`)                              | Keeps 16.16 `syMulFX` as an ARM routine in IWRAM called from Thumb                                                                                                                                         |
| BIOS provides div, sqrt, atan, and LZ decoders                           | Never uses them: Camelot supplies faster custom routines (even compiler division routes to `system/`), calling only 4 BIOS SWIs: `Halt` (`02h`), `Stop` (`03h`), `CpuSet` (`0Bh`), and `SoundBias` (`19h`) |
| `Halt` wakes on any IRQ; `Stop` wakes only on keypad/cartridge/link      | Loops on `Halt` until its own VBlank flag sets, and arms the keypad IRQ before `Stop` sleep                                                                                                                |
| BIOS IRQ prologue saves `r0–r3, r12, lr` before calling the user handler | Camelot's IWRAM IRQ handler (`irq.s`) explicitly saves **`r4` itself** to honor `-fcall-used-r4`                                                                                                           |
| A DMA channel is 3 contiguous words (source, dest, control)              | Writes all three atomically with one store instruction and feeds per-scanline registers via HBlank DMA                                                                                                     |
| Affine BG reference origin can change every scanline                     | Drives the tilted World Map ground per scanline via HBlank DMA                                                                                                                                             |
| Direct Sound is two sample FIFOs; mixing is software                     | Runs Camelot's custom 352-sample/frame IWRAM mixer every VBlank                                                                                                                                            |

- **A word on registers and `-fcall-used-r4`:** The GBA's CPU keeps working
  values in sixteen registers (`r0–r15`). Under the standard ARM/Thumb calling
  convention, a function may freely overwrite `r0–r3` (caller-saved scratch) but
  must preserve `r4–r11` on the stack before returning (callee-saved). Camelot
  compiles with **`-fcall-used-r4`**, moving `r4` into the scratch pool across
  every Thumb C file (Alchemy GCC `xgcc`, July 2000 GCC 2.96 snapshot), ARM C
  file (GCC 2.95.2), hand-written assembly routine, and inline macro in
  `include/system/asm.h` — trading one saved register for smaller, faster Thumb
  prologues (`syDMAXCopy` takes its 4 arguments in `r0–r3` and clobbers no
  callee-saved registers). Only SDK flash and `m4a` sound libraries compile with
  `old_agbcc`.
- **Empirical measurements from matching:** Outside `syAtan`'s 16-bit return,
  angles pass in 32-bit registers (narrowing to 16-bit `ANGLE` breaks matching
  in 349 TBS functions and 663 TLA functions). Outside `system/`, game code
  writes hardware MMIO registers directly far more often than through the VBlank
  queue (**521 direct stores vs. 75 queued**).

## SGL lineage and call reference

Comparing the ROM against
[SGL's manual](https://www.infochunk.com/saturn/segahtml_en/sgl/sglr/) (Sega's
Saturn library) shows 37 `sy*` functions mirroring SGL's `sl*` counterparts
wherever math flows (`FIXED`, 65,536-unit `ANGLE`, 12-word `MATRIX`, identical
`syRotX`/`Y`/`Z` matrix entries and signs, divisor-first
`syDivFX(divisor, dividend)`, `syAtan`, `syPerspective`, `syDMAXCopy`), with
bookkeeping trimmed for 32 KB IWRAM (1-level matrix stack vs. 20, 20-slot
`EventBuf` vs. 64 × 128-byte work blocks, level-only `syLookAt`, cursor-based
`syPrint`). Tables follow `StubsSystem` in [`stubs.s`](stubs.s), plus common
inlines.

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

| Call                                                                                                        | Behavior                                                                           | SGL counterpart                                      |
| ----------------------------------------------------------------------------------------------------------- | ---------------------------------------------------------------------------------- | ---------------------------------------------------- |
| `syRandom`                                                                                                  | Next 16-bit PRNG output (`0..65535`; callers mask bits rather than scaling)        | `slRandom`                                           |
| `syAtan`                                                                                                    | Vector angle from Y axis (16-bit `ANGLE`)                                          | `slAtan`                                             |
| `sySquart`, `sySquartIWRAM`, `sySquartFX`                                                                   | Integer (ROM/IWRAM) and fixed-point sqrt (`sySquartFX` computes 8 fractional bits) | `slSquart` / `slSquartFX`                            |
| `sySin`, `syCos`, `syVectorAddPolarOffset`                                                                  | Quarter-turn trig and polar ground offset                                          | `slSin` / `slCos`                                    |
| `syMulFX`, `syDivFX`, `syIntegerDivide`, `syIntegerDivideUnsigned`                                          | 16.16 multiply/divide (`b / a` divisor first) and integer division                 | `slMulFX` / `slDivFX`                                |
| `syInitMatrix`, `syUnitMatrix`, `syUnitMatrixCurrent`, `syUnitMatrixCurrentInline`                          | Initialize stack and identity matrices                                             | `slInitMatrix` / `slUnitMatrix`                      |
| `syPushMatrix`, `syPopMatrix`                                                                               | 1-level matrix save/restore (second push ignored)                                  | `slPushMatrix` / `slPopMatrix` (20 deep)             |
| `syGetMatrix`, `syLoadMatrix`, `syMultiMatrix`                                                              | Copy out, load, or multiply into current matrix                                    | `slGetMatrix` / `slLoadMatrix` / `slMultiMatrix`     |
| `syRotX`, `syRotY`, `syRotZ`, `syMatrixRotate`                                                              | Rotate current matrix about axes                                                   | `slRotX` / `slRotY` / `slRotZ`                       |
| `syMatrixTranslateVector`, `syMatrixScaleVector`, `syMatrixRotateTranslate`, `syMatrixRotateTranslateScale` | Vector translate/scale and combined transforms                                     | `slTranslate` / `slScale` (scalars in SGL)           |
| `syLookAt`, `syLookAtLoad`                                                                                  | Multiply or load level-horizon camera matrix                                       | `slLookAt` (adds roll in SGL)                        |
| `syCalcPoint`, `syConvert3Dto2D`                                                                            | Transform 3D point; project to screen (returns draw scale, writes depth)           | `slCalcPoint` / `slConvert3Dto2D`                    |
| `syPerspective`, `sySetScreenDist`                                                                          | Set vertical FOV or focal length and near/far clip                                 | `slPerspective` (horizontal FOV) / `slSetScreenDist` |

### Memory, DMA, I/O, Graphics, Link, Save & Resources

| Call                                                                                                                                                                                                                                                                                     | Behavior                                                                                       | SGL counterpart                     |
| ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ---------------------------------------------------------------------------------------------- | ----------------------------------- |
| `syHeapInit`, `syHeapSlotAllocate`, `syHeapSlotAllocateEWRAM`, `syHeapSlotRelease`, `syHeapAllocate`, `syHeapAllocateEWRAM`, `syHeapRelease`, `syHeapGetRemainingIWRAM`, `syHeapGetRemainingEWRAM`                                                                                       | LIFO bump allocators and 62 heap slots                                                         | None                                |
| `syWordsClear`, `syWordsFill`, `syWordsCopy`                                                                                                                                                                                                                                             | Word-aligned RAM operations                                                                    | None                                |
| `syDMAXCopy`, `syDMAWait`, `DMA_FILL16`, `DMA_FILL32`, `DMA0_STOP`                                                                                                                                                                                                                       | DMA transfers, fills, and HBlank DMA0 stop                                                     | `slDMAXCopy` / `slDMAWait`          |
| `syIOWriteQueueStore8`, `syIOWriteQueueStore16`, `syIOWriteQueueStore32`, `syIOWriteQueueSetBits8`, `syIOWriteQueueSetBits16`, `syIOWriteQueueSetBits32`, `syIOWriteQueueClearBits8`, `syIOWriteQueueClearBits16`, `syIOWriteQueueClearBits32`                                           | Queued VBlank hardware register writes                                                         | `slTransferEntry` (role equivalent) |
| `IO_WRITE8`, `IO_WRITE16`, `IO_WRITE32`, `syIORead16`                                                                                                                                                                                                                                    | Immediate hardware register read/write                                                         | None                                |
| `syDecompressByteLZ`, `syDecompressTaggedLZ`, `syDecompressMoveToFrontLZ`, `syDecompressHalfwords`, `syDecompressSpritePicture`, `syDecompressBitRuns`                                                                                                                                   | Asset and 1bpp font decoders                                                                   | None                                |
| `syVRAMCacheReset`, `syVRAMCacheFreeEntry`, `syVRAMCacheReleaseVRAM`, `syVRAMCacheLoad`, `syVRAMCacheFindFreeEntry`, `syVRAMCacheAllocateEntry`, `syVRAMCacheReload`                                                                                                                     | Sprite VRAM block cache                                                                        | None                                |
| `syOAMMatrixAllocateFromTransform`, `syOAMAddSpriteAtDepth`                                                                                                                                                                                                                              | Allocate OAM affine matrix (32) / submit sprite to depth bucket (256)                          | `slDispSprite` (role equivalent)    |
| `syPaletteLoadBasicSpriteColors`, `syWindowLoadGraphics`                                                                                                                                                                                                                                 | Load shared sprite palettes and UI font/borders                                                | None                                |
| `syScreenFadeToBlack`, `syScreenFadeFromBlack`, `syScreenFadeToWhite`, `syScreenFadeFromWhite`, `syScreenFadeStart`, `syScreenFadeWait`                                                                                                                                                  | Hardware brightness fades (leaving BG0 debug text untouched on short fades)                    | `slColOffsetA` (role equivalent)    |
| `syPrint`, `syPrintHex`, `syPrintDecimal`                                                                                                                                                                                                                                                | BG0 debug text output (gated by `DebugTextEnabled`)                                            | `slPrint` / `slPrintHex`            |
| `syPrintBlanks`, `syPrintClear`                                                                                                                                                                                                                                                          | Erase spans or clear BG0 debug text (always writes regardless of `DebugTextEnabled`)           | None                                |
| `sySerialInit`, `sySerialPollAndTransfer`, `sySerialWaitForStatusMask`, `sySerialRemoveIRQHandlers`, `sySerialStartSend`, `sySerialStartReceive`, `sySerialWaitForSend`, `sySerialWaitForReceive`, `sySerialWaitForTransfers`, `sySerialGetActiveTransfers`, `sySerialStepBlockTransfer` | Per-VBlank link-cable exchange and 20-byte chunked transfers                                   | None                                |
| `syBupInitState`, `syBupWritePart`, `syBupReadPart`, `syBupDeletePart`, `syBupLoadFileSummaries`, `syBupReleaseState`                                                                                                                                                                    | Copy-on-write flash save API                                                                   | SGL backup library (`BUP_`)         |
| `syCopyBuildStamp`, `syResourceGetTableEntry`, `syOverlayLoad`, `sySoundLoadReverbCode`, `syGetLanguage`                                                                                                                                                                                 | Build stamp, resource lookup, overlay unpack + long-branch fixup, reverb code, header language | `slGetLanguage`                     |
| `syDummyNoOperationHook`, `syDummyReturnZero`, `syDummyReservedNoOperationA`–`syDummyReservedNoOperationE`                                                                                                                                                                               | Stub-table placeholders                                                                        | `slNoOperation`                     |

## The 8 MB Game Pak, modules, and flash hardware

### Modules and stub calls

The 8 MB ROM (`0x08000000–0x08800000`) splits into **14 fixed-address resident
modules** in [`ld_script.ld`](../../ld_script.ld), each opening with an
append-only `stubs.s` jump table of 8-byte `*Stub` thunks (e.g., `btRunStub` →
`btRun`; you can see Camelot obey the append-only rule where European editions
added a single new stub at the end). Cross-module calls hit the target module's
stub table, and overlay calls take two hops (overlay import stub → module stub →
target). **Module 0 (`system/`) is the exception:** other resident modules call
its functions directly without going through `StubsSystem`; only overlays use
`StubsSystem`.

### Resource directory

![Isaac walks into the door of a house in Vale: two table lookups find and unpack the house's scene overlay from the resource directory](https://alchemy.pascalpixel.com/guides/world/door.gif)

1,000 rows (`0..999`, with 25 trailing spare slots so additions never shift
existing IDs): roughly UI/fonts, title, battle backgrounds, minigames/battle
effects, monsters, maps/tilesets, and the 96 overlays. An early row points to
`ResourceBuildStamp`, which saves record to detect mismatched builds.

### Flash chip hardware

The 64 KB flash chip cannot overwrite bytes in place: each 4 KB sector must be
erased whole and programmed byte-by-byte with read-back verification and
timeouts so a failing chip cannot hang the console. Cartridges shipped with
flash chips from **four vendors** probed at runtime (Atmel chips have 128-byte
physical sectors, so [`games/common/sdk/flash/`](../../../common/sdk/flash)
erases 32 at a time to emulate 4 KB sectors).
