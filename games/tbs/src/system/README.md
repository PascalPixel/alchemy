# System Library (`games/tbs/src/system/`)

This page is a guide to the `games/tbs/src/system/` folder of the Alchemy
project. The system library in it is the low-level runtime kernel that boots
Golden Sun: The Broken Seal and drives every frame on Game Boy Advance hardware.

Everything else in the game sits on top of this folder. It owns startup, the
`slSynch()` tick loop, the 20-slot event table, IWRAM and EWRAM heaps, and
fixed-point and matrix math. It also handles sprite depth sorting,
decompressors, link-cable transfers, atomic flash saving, and the 8 MB Game Pak
layout.

The system library is never seen directly on screen, yet it underlies every
fade, tilted World Map scanline, and corruption-safe save slot. The sections
below give the file map, the GBA hardware and `r4` ABI rules, the full SGL-style
call reference, and the ROM and flash layout. The high-level runtime model is
described in [The system library](../../../../docs/tbs/engine.md).

## File map

| File(s)                                                                                   | Role                                                                                                                                                                                                                                                                                                                                                                      |
| ----------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| `system.c`, `sl_local.h`                                                                  | Parent translation unit `#include`ing the `sl_*.c` parts in ROM order, each named `sl_` and a short name that this table maps to its work; `sl_local.h` holds the includes, the `_call_via_r3` declaration, the debug text's screen block and the stack-pointer helpers they share                                                                                        |
| `crt0.s`, `sl_sys.c`, `sl_module.c`                                                       | Power-on entry (`slEntry` sets the stacks and calls `slInit`), `slInit`, header language, build stamp, resource lookup, stub-table dummies, overlay loading (`slOverlayLoad` unpacks and fixes long branches), and ROM reverb code templates                                                                                                                              |
| `sl_irq.s`, `irq_table.s`, `sl_vblank.c`                                                  | ARM IRQ dispatcher (saves `r4` itself), handler tables, the European editions' pulled-cartridge halt (`slHalt`, `irq_table.s`), in DE and ES the unused stop on a pulled cartridge (`slStopOnGamePakRemoved`, `sl_irq.s`), `slVBlankHandler` (OAM and scroll copies, write queue, VBlank events, keypad read, mixer), soft-reset keypad interrupt, and reverb code loader |
| `sl_frame.c`, `sl_per.c`                                                                  | IWRAM code and handler install (`slInstallIWRAMAndIRQs`), `slIntFunction`, `slSynch()` (relocates stack to a fixed IWRAM address during events, copies any overlapping caller stack slice aside and restores it on return, and checks `EventsRunning`), soft reset, sleep (`L + R` for 3 s or 3 min idle), and key repeat                                                 |
| `sl_event.c`                                                                              | 20-entry `EventBuf` (`EVENT_PASS_TICK = 0xC80`, `EVENT_PASS_VBLANK = 0x480`), `slSetEvent`, `slCloseEvent`, and suspend and resume                                                                                                                                                                                                                                        |
| `sl_mem.c`, `sl_memfast.s`                                                                | IWRAM and EWRAM LIFO bump allocators (`slHeapRelease` frees the block and everything allocated after it) and 62 numbered slots in `HeapSlots[64]` (`slHeapSlotAllocate` prefers IWRAM and is idempotent on occupied slots; `slHeapSlotAllocateEWRAM` prefers EWRAM)                                                                                                       |
| `ewram.c`, `iwram.c`, `iwram_high.c`                                                      | Typed C RAM definitions (`MainRoutineStateWork`, `ActorSnapshotWork`, `EventBuf`, `HeapSlots`)                                                                                                                                                                                                                                                                            |
| `sl_mul.s`, `sl_arith.s`, `sl_word.s`, `sl_small.s`, `sl_div.s`, `decompress_sprite_lz.s` | Hot ARM routines resident in IWRAM: 16.16 multiply and divide, square root, word fills and copies, the 1bpp glyph-row expander, integer division (the ROM's `__divsi3`–`__umodsi3` Thumb stubs jump into it), and the sprite picture decoder                                                                                                                              |
| `sl_obj.c`, `sl_objsort.s`, `sl_objvram.c`, `sl_bgsync.c`, `sl_coloff.c`                  | 256-bucket OAM depth sorter (its ARM OAM build kernel runs from a RAM copy), sprite VRAM cache, VBlank register write queue, hardware brightness fades                                                                                                                                                                                                                    |
| `sl_math.c`, `math_table.c`, `trig.s`                                                     | Random numbers, `slAtan`, square roots, polar offsets, quarter-turn sine and tangent tables, `slSin` and `slCos`                                                                                                                                                                                                                                                          |
| `sl_matrix2.c`, `sl_projset.c`, `sl_project.c`, `sl_mtx.s`                                | 3×4 matrix stack and transforms, look-at camera (its inner product runs from a stack copy), focal length and depth range, 3D-to-2D projection, and `CurrentMatrix` with its IWRAM point transform and matrix multiply                                                                                                                                                     |
| `sl_expand.c`, `decompress_byte_lz.s`, `decompress_halfword_lz.s`                         | C entries that run each ARM decoder from a heap or stack copy (`slDecompressByteLZ`, `slDecompressTaggedLZ`, `slDecompressMoveToFrontLZ`, `slDecompressHalfwords`), and the byte LZ and halfword LZ decoders                                                                                                                                                              |
| `decompress_tagged_lz.s`, `move_to_front.inc`                                             | Tagged LZ and move-to-front LZ decoders (`move_to_front.inc` holds the queue steps, shared with the window's 4bpp tile decoder), and the ARM helpers the register write queue and `slOverlayLoad` run from RAM copies                                                                                                                                                     |
| `sl_palette.c`, `sl_palcode.s`                                                            | Canvas fades for battle effects, the element glow, and the Lucky Wheels, each running a colour-ramp ARM kernel from a stack copy                                                                                                                                                                                                                                          |
| `sl_bup.c`, `bupdata.c`                                                                   | Atomic copy-on-write flash saving (3 files × 2 × 4 KB parts across 16 sectors; vendor drivers in [`games/common/sdk/flash/`](../../../common/sdk/flash))                                                                                                                                                                                                                  |
| `sl_serial.c`                                                                             | Per-VBlank link-cable packet exchange and 20-byte chunked block transfers                                                                                                                                                                                                                                                                                                 |
| `sl_text.c`, `number_text.c`                                                              | BG0 cursor-based debug printer (`slPrint`, `slPrintHex`, `slPrintDecimal`), number text, window graphics, and basic sprite palettes                                                                                                                                                                                                                                       |
| `rom_start.c`, `sl_header.s`, `resource_directory.s`                                      | 192-byte GBA header (`AGSJ`–`AGSI`), 1,000-row resource directory (25 trailing spare rows), `ResourceBuildStamp`                                                                                                                                                                                                                                                          |
| `stubs.s`, `stub.inc`, `sprite_stubs.s`, `sprite_metadata.c`                              | `StubsSystem` jump table (called by overlays), stub macros, and `StubsResource` with its sprite animation metadata lookup                                                                                                                                                                                                                                                 |
| `overlay/overlay.ld`, `overlay/imports.inc`, `overlay/overlays.list.tsv`                  | Linker rules for all 96 compressed overlays, the import stub list the build cuts down for each, and the table of their packed streams                                                                                                                                                                                                                                     |
| `channel_update_entry.s`, `resident_mixer.s`, `bios.s`                                    | Camelot's 352-samples-per-frame IWRAM audio mixer (kept here to share the `r4`-scratch ABI) and 3 BIOS wrappers (`BiosCpuSet`, `BiosSoundBiasOff`, `BiosSoundBiasOn`)                                                                                                                                                                                                     |

## Raw GBA hardware and the r4 ABI

Reading the ROM beside [GBATEK](https://problemkaputt.de/gbatek.htm) shows one
hardware constraint driving almost every low-level decision. The 16-bit Game Pak
bus takes **8 cycles** to fetch a 32-bit ARM instruction, while the 32 KB
on-chip **IWRAM** delivers one in **1 cycle**. Because of that gap, ARM code
never runs directly from ROM. Hot ARM routines live permanently in IWRAM (for
example `sl_mul.s`, `sl_arith.s`, and `sl_div.s`) or copy into IWRAM or the
stack on demand, while ROM code runs in 16-bit Thumb mode.

| GBATEK hardware fact                                                     | How the system library responds                                                                                                                                                                            |
| ------------------------------------------------------------------------ | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| Fast IWRAM is only 32 KB                                                 | Keeps bookkeeping tiny (1-level matrix stack, 20-slot `EventBuf`) and stages temporary ARM helpers in heap slots                                                                                           |
| Only ARM mode has 64-bit multiply (`smull`)                              | Keeps 16.16 `slMulFX` as an ARM routine in IWRAM called from Thumb                                                                                                                                         |
| BIOS provides div, sqrt, atan, and LZ decoders                           | Never uses them: Camelot supplies faster custom routines (even compiler division routes to `system/`), calling only 4 BIOS SWIs: `Halt` (`02h`), `Stop` (`03h`), `CpuSet` (`0Bh`), and `SoundBias` (`19h`) |
| `Halt` wakes on any IRQ; `Stop` wakes only on keypad, cartridge, or link | Loops on `Halt` until its own VBlank flag sets, and arms the keypad IRQ before `Stop` sleep                                                                                                                |
| BIOS IRQ prologue saves `r0–r3, r12, lr` before calling the user handler | Camelot's IWRAM IRQ handler (`sl_irq.s`) explicitly saves **`r4` itself** to honour `-fcall-used-r4`                                                                                                       |
| A DMA channel is 3 contiguous words (source, dest, control)              | Writes all three atomically with one store instruction and feeds per-scanline registers via HBlank DMA                                                                                                     |
| Affine BG reference origin can change every scanline                     | Drives the tilted World Map ground per scanline via HBlank DMA                                                                                                                                             |
| Direct Sound is two sample FIFOs; mixing is software                     | Runs Camelot's custom 352-samples-per-frame IWRAM mixer every VBlank                                                                                                                                       |

- **Registers and `-fcall-used-r4`:** The GBA's CPU keeps working values in
  sixteen registers (`r0–r15`). Under the standard ARM and Thumb calling
  convention, a function may freely overwrite `r0–r3` (caller-saved scratch) but
  must preserve `r4–r11` on the stack before returning (callee-saved). Camelot
  compiles with **`-fcall-used-r4`**, moving `r4` into the scratch pool across
  all game code. That covers every Thumb C file (Alchemy GCC `xgcc`, a July 2000
  GCC 2.96 snapshot), ARM C file (GCC 2.95.2), hand-written assembly routine,
  and inline asm statement. Doing so trades one saved register for smaller,
  faster Thumb prologues (`slDMAXCopy` takes its 4 arguments in `r0–r3` and
  clobbers no callee-saved registers). Only the reconstructed flash and `m4a`
  sound routines in `games/common/sdk/` compile with `old_agbcc`.
- **Empirical measurements from matching:** Outside `slAtan`'s 16-bit return,
  angles pass in 32-bit registers (narrowing to 16-bit `ANGLE` breaks matching
  in 349 TBS functions and 663 TLA functions). Outside `system/`, game code
  writes hardware MMIO registers directly far more often than through the VBlank
  queue (**521 direct stores vs. 75 queued**).

## SGL lineage and call reference

Comparing the ROM against
[SGL's manual](https://www.infochunk.com/saturn/segahtml_en/sgl/sglr/) (Sega's
Saturn library) shows 37 functions that correspond to SGL's by name and role
wherever math flows, so the library keeps SGL's prefix, `sl`, and their SGL
names. They share `FIXED`, 65,536-unit `ANGLE`, 12-word `MATRIX`, identical
`slRotX`, `slRotY`, and `slRotZ` matrix entries and signs, divisor-first
`slDivFX(divisor, dividend)`, `slAtan`, `slPerspective`, and `slDMAXCopy`.
Bookkeeping is trimmed to fit 32 KB IWRAM: a 1-level matrix stack instead of 20,
a 20-slot `EventBuf` instead of 64 × 128-byte work blocks, level-only
`slLookAt`, and cursor-based `slPrint`. The tables below follow `StubsSystem` in
[`stubs.s`](stubs.s), plus common inlines.

### Events and the tick

| Call                               | Behaviour                                                                          | SGL counterpart                               |
| ---------------------------------- | ---------------------------------------------------------------------------------- | --------------------------------------------- |
| `slSynch`                          | Runs `n` game ticks (tick-pass events, OAM build, VBlank wait) and returns         | `slExecuteEvent` + `slSynch` combined         |
| `slInitEvent`                      | Clears the 20-entry event table                                                    | `slInitEvent` (64 entries in SGL)             |
| `slSetEvent`                       | Registers an event at a priority and sorts `EventBuf`; updates priority if present | `slSetEvent` (no priority; returns `EVENT *`) |
| `slCloseEvent`                     | Removes an event callback from `EventBuf`                                          | `slCloseEvent` (takes `EVENT *`)              |
| `slSuspendEvent` / `slResumeEvent` | Suspends or resumes one event (or all if `NULL`)                                   | None                                          |
| `slExecuteEvent`                   | Runs all active events in a pass (`EVENT_PASS_TICK` or `EVENT_PASS_VBLANK`)        | `slExecuteEvent` (single pass in SGL)         |
| `slSetEventFlags`                  | Sets per-event flags (e.g., keep running while overlay events are suspended)       | None                                          |
| `slIntFunction`                    | Installs or enables an interrupt handler (`NULL` disables)                         | `slIntFunction` (VBlank-only in SGL)          |
| `slInputResetKeyRepeat`            | Resets held-button repeat timers                                                   | None                                          |

### Math & Matrix

| Call                                                                                                        | Behaviour                                                                             | SGL counterpart                                      |
| ----------------------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------- | ---------------------------------------------------- |
| `slRandom`                                                                                                  | Next 16-bit PRNG output (`0..65535`; callers mask bits rather than scaling)           | `slRandom`                                           |
| `slAtan`                                                                                                    | Vector angle from Y axis (16-bit `ANGLE`)                                             | `slAtan`                                             |
| `slSquart`, `slSquartIWRAM`, `slSquartFX`                                                                   | Integer (ROM or IWRAM) and fixed-point sqrt (`slSquartFX` computes 8 fractional bits) | `slSquart` / `slSquartFX`                            |
| `slSin`, `slCos`, `slVectorAddPolarOffset`                                                                  | Quarter-turn trig and polar ground offset                                             | `slSin` / `slCos`                                    |
| `slMulFX`, `slDivFX`, `slIntegerDivide`, `slIntegerDivideUnsigned`                                          | 16.16 multiply and divide (`b / a` divisor first) and integer division                | `slMulFX` / `slDivFX`                                |
| `slInitMatrix`, `slUnitMatrix`, `slUnitMatrixCurrent`, `slUnitMatrixCurrentInline`                          | Initialise stack and identity matrices                                                | `slInitMatrix` / `slUnitMatrix`                      |
| `slPushMatrix`, `slPopMatrix`                                                                               | 1-level matrix save and restore (second push ignored)                                 | `slPushMatrix` / `slPopMatrix` (20 deep)             |
| `slGetMatrix`, `slLoadMatrix`, `slMultiMatrix`                                                              | Copy out, load, or multiply into current matrix                                       | `slGetMatrix` / `slLoadMatrix` / `slMultiMatrix`     |
| `slRotX`, `slRotY`, `slRotZ`, `slMatrixRotate`                                                              | Rotate current matrix about axes                                                      | `slRotX` / `slRotY` / `slRotZ`                       |
| `slMatrixTranslateVector`, `slMatrixScaleVector`, `slMatrixRotateTranslate`, `slMatrixRotateTranslateScale` | Vector translate and scale, plus combined transforms                                  | `slTranslate` / `slScale` (scalars in SGL)           |
| `slLookAt`, `slLookAtLoad`                                                                                  | Multiply or load level-horizon camera matrix                                          | `slLookAt` (adds roll in SGL)                        |
| `slCalcPoint`, `slConvert3Dto2D`                                                                            | Transform 3D point and project to screen (returns draw scale, writes depth)           | `slCalcPoint` / `slConvert3Dto2D`                    |
| `slPerspective`, `slSetScreenDist`                                                                          | Set vertical FOV or focal length and near and far clip                                | `slPerspective` (horizontal FOV) / `slSetScreenDist` |

### Memory, DMA, I/O, Graphics, Link, Save & Resources

| Call                                                                                                                                                                                                                                                                                     | Behaviour                                                                                      | SGL counterpart                     |
| ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ---------------------------------------------------------------------------------------------- | ----------------------------------- |
| `slHeapInit`, `slHeapSlotAllocate`, `slHeapSlotAllocateEWRAM`, `slHeapSlotRelease`, `slHeapAllocate`, `slHeapAllocateEWRAM`, `slHeapRelease`, `slHeapGetRemainingIWRAM`, `slHeapGetRemainingEWRAM`                                                                                       | LIFO bump allocators and 62 heap slots                                                         | None                                |
| `slWordsClear`, `slWordsFill`, `slWordsCopy`                                                                                                                                                                                                                                             | Word-aligned RAM operations                                                                    | None                                |
| `slDMAXCopy`, `slDMAWait`, `DMA_FILL16`, `DMA_FILL32`, `DMA0_STOP`                                                                                                                                                                                                                       | DMA transfers, fills, and HBlank DMA0 stop                                                     | `slDMAXCopy` / `slDMAWait`          |
| `slIOWriteQueueStore8`, `slIOWriteQueueStore16`, `slIOWriteQueueStore32`, `slIOWriteQueueSetBits8`, `slIOWriteQueueSetBits16`, `slIOWriteQueueSetBits32`, `slIOWriteQueueClearBits8`, `slIOWriteQueueClearBits16`, `slIOWriteQueueClearBits32`                                           | Queued VBlank hardware register writes                                                         | `slTransferEntry` (role equivalent) |
| `IO_WRITE8`, `IO_WRITE16`, `IO_WRITE32`, `slIORead16`                                                                                                                                                                                                                                    | Immediate hardware register read and write                                                     | None                                |
| `slDecompressByteLZ`, `slDecompressTaggedLZ`, `slDecompressMoveToFrontLZ`, `slDecompressHalfwords`, `slDecompressSpritePicture`, `slDecompressBitRuns`                                                                                                                                   | Asset and 1bpp font decoders                                                                   | None                                |
| `slVRAMCacheReset`, `slVRAMCacheFreeEntry`, `slVRAMCacheReleaseVRAM`, `slVRAMCacheLoad`, `slVRAMCacheFindFreeEntry`, `slVRAMCacheAllocateEntry`, `slVRAMCacheReload`                                                                                                                     | Sprite VRAM block cache                                                                        | None                                |
| `slOAMMatrixAllocateFromTransform`, `slOAMAddSpriteAtDepth`                                                                                                                                                                                                                              | Allocate OAM affine matrix (32) or submit sprite to depth bucket (256)                         | `slDispSprite` (role equivalent)    |
| `slPaletteLoadBasicSpriteColors`, `slWindowLoadGraphics`                                                                                                                                                                                                                                 | Load shared sprite palettes and UI font and borders                                            | None                                |
| `slScreenFadeToBlack`, `slScreenFadeFromBlack`, `slScreenFadeToWhite`, `slScreenFadeFromWhite`, `slScreenFadeStart`, `slScreenFadeWait`                                                                                                                                                  | Hardware brightness fades (leaving BG0 debug text untouched on short fades)                    | `slColOffsetA` (role equivalent)    |
| `slPrint`, `slPrintHex`, `slPrintDecimal`                                                                                                                                                                                                                                                | BG0 debug text output (gated by `DebugTextEnabled`)                                            | `slPrint` / `slPrintHex`            |
| `slPrintBlanks`, `slPrintClear`                                                                                                                                                                                                                                                          | Erase spans or clear BG0 debug text (always writes regardless of `DebugTextEnabled`)           | None                                |
| `slSerialInit`, `slSerialPollAndTransfer`, `slSerialWaitForStatusMask`, `slSerialRemoveIRQHandlers`, `slSerialStartSend`, `slSerialStartReceive`, `slSerialWaitForSend`, `slSerialWaitForReceive`, `slSerialWaitForTransfers`, `slSerialGetActiveTransfers`, `slSerialStepBlockTransfer` | Per-VBlank link-cable exchange and 20-byte chunked transfers                                   | None                                |
| `slBupInitState`, `slBupWritePart`, `slBupReadPart`, `slBupDeletePart`, `slBupLoadFileSummaries`, `slBupReleaseState`                                                                                                                                                                    | Copy-on-write flash save API                                                                   | SGL backup library (`BUP_`)         |
| `slCopyBuildStamp`, `slResourceGetTableEntry`, `slOverlayLoad`, `slSoundLoadReverbCode`, `slGetLanguage`                                                                                                                                                                                 | Build stamp, resource lookup, overlay unpack + long-branch fixup, reverb code, header language | `slGetLanguage`                     |
| `slResourceReservedNoOperation`, `slDummyReturnZero`, `slDummyReservedNoOperationA`–`slDummyReservedNoOperationE`                                                                                                                                                                        | Stub-table placeholders                                                                        | `slNoOperation`                     |

## The 8 MB Game Pak, modules, and flash hardware

### Modules and stub calls

The 8 MB ROM (`0x08000000–0x08800000`) splits into **14 fixed-address resident
modules** in [`ld_script.ld`](../../ld_script.ld). Each opens with an
append-only `stubs.s` jump table of 8-byte `*Stub` thunks (e.g., `btRunStub` →
`btRun`). Camelot's adherence to that append-only rule is visible in the
European editions, where a single new stub was added at the end. Cross-module
calls hit the target module's stub table, and overlay calls take two hops
(overlay import stub → module stub → target). **Module 0 (`system/`) is the
exception:** other resident modules call its functions directly without going
through `StubsSystem`, so only overlays use `StubsSystem`.

### Resource directory

![Isaac walks into the door of a house in Vale: two table lookups find and unpack the house's scene overlay from the resource directory](https://alchemy.pascalpixel.com/guides/world/door.gif)

The resource directory holds 1,000 rows (`0..999`), including 25 trailing spare
slots so additions never shift existing IDs. In rough order, it covers UI and
fonts, the title screen, battle backgrounds, minigames and battle effects,
monsters, maps and tilesets, and the 96 overlays. An early row points to
`ResourceBuildStamp`, which saves record to detect mismatched builds.

### Flash chip hardware

The 64 KB flash chip cannot overwrite bytes in place. Each 4 KB sector must be
erased whole and programmed byte-by-byte with read-back verification and
timeouts so that a failing chip cannot hang the console. Cartridges shipped with
flash chips from **four vendors** probed at runtime. Because Atmel chips have
128-byte physical sectors,
[`games/common/sdk/flash/`](../../../common/sdk/flash) erases 32 at a time to
emulate 4 KB sectors.
