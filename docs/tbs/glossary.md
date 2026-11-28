# Glossary

Concise definitions of the technical and game-specific terms used across The
Broken Seal's documentation and source code. Origins from Golden Sun's English
text, Sega's Saturn Graphics Library (**SGL**), or **GBATEK** are noted where
relevant.

## Project & Codebase

### Matching decompilation

Reconstructed C, assembly, and editable assets (PNG, WAV, MIDI, `.po`, `.tsv`)
that compile and link into a ROM **byte-for-byte identical** to the original
retail cartridge — bugs and quirks intact ([Welcome](../../games/README.md)).

### Edition

One of the six retail releases of The Broken Seal (`tbs-ja`, `tbs-en`, `tbs-de`,
`tbs-es`, `tbs-fr`, `tbs-it`). The five non-Japanese releases are the
**international editions**, which also differ slightly in code (such as 8 vs. 12
simultaneous windows and extra testers in `debug/level.c`).

### BUG, BUGFIX, and UBFIX

Source markers preserving retail behavior beside clean fixes: `/* BUG: */` /
`BUGFIX` keeps a shipped bug beside an opt-in fix; `/* UB: */` / `UBFIX` marks C
undefined behavior beside a clean version.

### Unused

Code or data present on the retail cartridge that nothing in normal gameplay
reaches. Comments opening with `Unused:` explain why, and `UNUSED` marks
unreferenced functions. Code reachable through [debug menus](#debug-menus) is
not counted as unused. [Unused](https://alchemy.pascalpixel.com/tbs/unused)
collects them.

### Module and stub

One of the **14** fixed-address stretches of always-loaded Thumb code in the
**main image** (`ld_script.ld`). Cross-module and overlay calls jump through
fixed 8-byte `*Stub` thunks (`stubs.s`, e.g., `btRunStub` → `btRun`) at the
start of each module.

### Object and parts

A single compiled `.o` file. Large translation units (`system/system.c`,
`battle/battle.c`, `shop/shop.c`) `#include` sibling `.c` files in ROM order so
code stays modular while matching one object.

## Engine & Hardware

### Mode

One complete top-level gameplay context run by `gmMainRoutineRun`: field mode
(one scene), battle mode (`MODE_BATTLE`), Lucky Dice (`MODE_DICE`), or Lucky
Wheels (`MODE_SLOTS`). Menus and shops are blocking functions inside field mode,
not modes ([Engine & Runtime](engine.md#1-the-mode-loop-and-cold-starts)).

### Wait, tick, frame, VBlank, and slowdown

- **Wait:** Calling `sySynch(n)` (`system_frame.c`), which runs `n` game ticks
  inline and returns (combining SGL's `slExecuteEvent` and `slSynch`). Only
  foreground C may call `sySynch()`.
- **Tick:** One logical engine step (`TickCount`) inside `sySynch()`.
- **Frame & VBlank:** One ~60 Hz display refresh (`FrameCount`) ending in the
  vertical blanking interrupt (`syVBlankHandler`), which commits finished ticks,
  polls input, and runs `MixerEnter`.
- **Slowdown:** When a tick exceeds one frame, VBlank redisplays the prior frame
  until the tick finishes, stretching tick-timed gameplay smoothly while
  VBlank-timed music keeps exact tempo.

### Event

A registered C callback (`EVENT` in `EventBuf`, capacity **20**) invoked once
per tick by `sySynch()` (`EVENT_PASS_TICK = 0xC80`) or once per frame by
`syVBlankHandler` (`EVENT_PASS_VBLANK = 0x480`), sorted descending by `priority`
(modeled on SGL's `slSetEvent` family). _Not_ a cutscene (see
[Script](#cue-script-and-script-command)).

### Fixed-point and angle

Signed 16.16 fixed-point numbers (`FIXED`, `toFIXED`, `FIXEDtoINT`,
`FX`-suffixed functions) and 16-bit turns (`ANGLE`, `65536 = 360°`, `DEGtoANG`),
following Sega's SGL conventions.

### IWRAM, EWRAM, and heap slots

GBA Work RAM regions (GBATEK): 32 KB fast single-cycle **IWRAM** (stack, IRQs,
hot ARM math, audio mixer) and 256 KB slower **EWRAM** (persistent globals, 32
KB unpacked overlay, current map). Two linear bump allocators (`IwramHeap`,
`EwramHeap`) wipe between modes; **62 numbered heap slots** (`HeapSlots[64]`)
cache subsystem state pointers.

### Resource directory and overlay

`syResourceDirectoryTable` (`resource_directory.s`) is a flat **1,000-row** ROM
pointer table for compressed assets and **96 scene overlays**. Entering a scene
unpacks one overlay into EWRAM (`0x02008000`) with a fixed 6-stub entry table
(`scene/entry.s`) and a build-generated import table
([Engine & Runtime](engine.md#3-compressed-scene-overlays)).

### Flash chip

The 64 KB non-volatile save chip on the 8 MB **Game Pak**, divided into 16 × 4
KB sectors. Each of the three save files uses two 4 KB parts (10 spare sectors)
for atomic copy-on-write saving via `syBup*`.

## World, Scenes & Maps

### Scene, area, and rooms map

A **scene** is one loadable place (`ScenesWork`, **201** rows) binding an
overlay, map, area, and flags. An **area** (**71** areas) groups related scenes
sharing a banner, music rules, and area-temp flags. Building interiors pack
side-by-side onto a shared 128×128 **rooms map**, isolated by entrance camera
bounds.

### Map and metatile

A 128×128 grid of 16×16-pixel **metatiles** drawn across 3 GBA background layers
(ground, walls, roofs). Each metatile holds 2×2 tiles, a ground height shape,
and a **metatile behavior** ID (`240+` universal; lower values scene-specific)
([World, Scenes & Maps](world.md#maps-and-height-based-collision)).

### Actor and actor script

An **actor** (`ActorsWork`, up to **64** per scene) is any independent field
entity: Isaac, NPCs, chests, snow footprints, Psynergy sparks, or the camera
target. Each runs a non-blocking `SC_*` bytecode **actor script** stepped every
tick by `fdActorUpdateAllOnField`.

### Cue, script, and script command

A **cue** is one row of a scene's interaction table (`CUE_TALK`, `CUE_STEP`,
`CUE_EXAMINE`, `PSYNERGY_ON_*`, `CUE_EXIT`), scanned top-down (first match
wins). A **script** (`sc*`) is a blocking C cutscene function in an overlay
built from **script commands** (`fdScript*`, `fdActor*`, `fdCamera*`) — distinct
from an [actor script](#actor-and-actor-script) or an [event](#event).

### Field request

A prioritized request recorded in `FieldStateWork` during a tick and serviced
cleanly between ticks by `fdModeRun` (12 kinds: battle, talk, examine, step,
menu, Psynergy, exit, etc.).

### Debug menus

Hidden developer tools gated by `DebugMode`: scene selector, 4,096-flag editor,
live palette editor, walk-through-walls, single-tick freeze/step, sound test,
and 10 test rooms across 3 overlays ([Debugging & Modding](modding.md)).

## Battle & RPG Data

### Unit and formation

`UNIT` is the unified 332-byte fighter struct (stats, HP/PP, class, Djinn,
Psynergy, 15 packed inventory slots, ailments) shared by all playable characters
and active battle enemies, recomputed from scratch by `gmUnitCalculate`. A
**formation** (`Formations`, **380** rows) defines an enemy encounter group (up
to 5 slots).

### Playback queue and battle effect

A **battle effect** (`battle_effect_*.c`) is a blocking C animation painted onto
a 128×128 6-bit brightness canvas (using palette ramps, VBlank decay, blitters,
and particle **motes**). At the impact frame it calls `btPlaybackStart()` to
release the **playback queue** (`battle_playback.c`), a tick-pass event that
concurrently animates hit shakes, HP drops, and log lines
([Battle & Effects](battle.md)).

### Psynergy, Djinn, and Summons

Golden Sun's magic system across four ordered elements: **Venus** (earth),
**Mercury** (water), **Mars** (fire), and **Jupiter** (wind). **Djinn** (**28**
in TBS) boost stats and element levels (determining class) while Set, or unleash
to Standby to fuel **16 single-element Summons**.

![Isaac casts Spire at an Orc, Skeleton, and Minotaur](https://alchemy.pascalpixel.com/abilities/spire.gif)

![Isaac unleashes the Venus Djinni Flint against a Skeleton](https://alchemy.pascalpixel.com/abilities/flint.gif)

![Isaac summons Venus against an Orc, Skeleton, and Minotaur](https://alchemy.pascalpixel.com/abilities/venus.gif)

## UI, Graphics & Sound

### Window and message

A **window** is a bordered UI box animated by `mnWindowSystemUpdate` (12 in
`tbs-ja`, 8 in international editions; distinct from GBA hardware
`WIN0`/`WIN1`). A **message** is a Huffman-compressed string in `text/<lang>.po`
decoded with dynamic placeholders into a 512-entry ring buffer before typing
([Dialogue, Menus & Shops](ui.md)).

### Clear Data password

A checksummed transfer string generated after completing The Broken Seal
(`scene/clear_data_password.c`) to carry your party, items, Djinn, and story
flags into The Lost Age.

### Palette number, OAM sprite, and tileset

GBA display primitives: 4 background layers (`BG0–BG3`) built from 8×8 tiles in
a **tileset**, hardware **sprites** (`OBJ` in **OAM**) showing pictures from
vertical **sprite sheets**, and 4-bit **palette numbers** selecting one of
sixteen 16-color palettes ([Graphics & Sound](assets.md)).
