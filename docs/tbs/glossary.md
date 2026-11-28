# Glossary

Concise definitions of the technical and game-specific terms used across The
Broken Seal's documentation and source code. Where a name comes from Golden
Sun's English text, Sega's Saturn Graphics Library (**SGL**), or **GBATEK**,
that origin is noted directly.

## Project & Codebase

### Matching decompilation

Reconstructed C, assembly, and editable assets (PNG, WAV, MIDI, `.po`, `.tsv`)
that compile and link into a ROM **byte-for-byte identical** to the original
retail cartridge — bugs and quirks intact ([Welcome](../../games/README.md)).

### Edition

One of the six retail releases of _The Broken Seal_ (`tbs-ja`, `tbs-en`,
`tbs-de`, `tbs-es`, `tbs-fr`, `tbs-it`). The five non-Japanese releases are the
**international editions**, which also differ slightly in code (for example,
`WINDOW_COUNT` is 12 in `tbs-ja` and 8 in the international editions).

### BUG, BUGFIX, and UBFIX

Standard source markers preserving original retail behavior while documenting
fixes: `/* BUG: */` / `BUGFIX` preserves a shipped bug (such as Sleep's sheep
falling through the floor) beside an opt-in fix; `/* UB: */` / `UBFIX` marks C
undefined behavior whose compiled order is preserved alongside a clean version.

### Unused

Code or data present on the cartridge that nothing in normal gameplay reaches.
Comments opening with `Unused:` explain why (such as a second version of Garet
joining Isaac in the prologue whose trigger is always bypassed by the live
path), and `UNUSED` marks unreferenced functions. Code reachable through the
[debug menus](#debug-menus) is not counted as unused.
[Unused](https://alchemy.pascalpixel.com/tbs/unused) collects them.

### Module

One of the **14** fixed-address stretches of always-loaded code in the
[main image](#main-image) (never bank-switched). Each starts at a fixed ROM
address with padding after it so one module can grow without moving another
([The Game Pak](../../games/tbs/src/system/README.md#the-game-pak)).

### Module header

The public header under `include/<folder>/<file>.h` declaring symbols exported
by `src/<folder>/<file>.c`. The entire system library uses a single umbrella
header, `include/system.h`, modeled on SGL's `sgl.h`
([Source](../../games/tbs/src/README.md#how-files-map-to-the-rom)).

### Object and parts

A single compiled `.o` file. Large translation units (like `battle/battle.c` or
`shop/shop.c`) are split across sibling `.c` files `#include`d in ROM order by
one parent `.c` file to keep functions readable while producing one matching
object.

### Naming conventions

Functions take a two-letter subsystem prefix (`sy`, `bt`, `fd`, `mn`, `gm`,
`sc`, `db`) followed by `PascalCase` words (`sySynch`, `fdActorGetById`). Types
are `UPPER_SNAKE_CASE` (`ACTOR`, `UNIT`), globals are `PascalCase` (`TickCount`,
`EventBuf`), locals and fields are `camelCase`
([Contributing](../../CONTRIBUTING.md#names)).

## System & Hardware

### System library

The core runtime foundation (`sy*`) modeled after Sega's SGL: boot (`syInit`),
tick loop, event callbacks, fixed-point math/matrices, bump allocator, OAM/VRAM
helpers, overlays, flash saving, link cable, and sound
([The system library](system.md)).

### Main routine

`gmMainRoutineRun` (`game/main_routine.c`), the top-level infinite loop that
switches between gameplay [modes](#mode), resetting both heaps and the event
table between every mode transition
([The main routine](system.md#the-main-routine)).

### Mode

One complete top-level gameplay context run by `gmMainRoutineRun`:
[field mode](#field-and-field-mode) (walking around a scene), battle mode
(`MODE_BATTLE`), Lucky Dice (`MODE_DICE`), and Lucky Wheels (`MODE_SLOTS`).
Menus and shops are blocking functions called _inside_ a mode, not modes
themselves.

### Main routine's state

`MainRoutineStateWork`, the persistent global struct outside the heap that
survives mode transitions and is written to save files — holding next
mode/destination, battle result, party data, coins, play time, and settings
([Saving](system.md#saving)).

### Tick

One logical step of the game engine (`TickCount`): one iteration of `sySynch()`
running every tick-pass [event](#event) once and advancing foreground code
([The tick loop](../../games/tbs/src/system/README.md#the-tick-loop)).

### Frame

One ~60 Hz hardware screen refresh (`FrameCount`) ending in [VBlank](#vblank).
Normally 1 tick = 1 frame; during [slowdown](#slowdown), a heavy tick spans 2+
frames while VBlank-driven music keeps exact tempo.

### Wait

Calling `sySynch(n)` (`system_frame.c`), which runs `n` game ticks inline and
returns (combining SGL's `slExecuteEvent` and `slSynch`). Only foreground code
may call `sySynch()`; [events](#event) and
[actor scripts](#actor-and-actor-script) never call it
([Waiting and events](system.md#waiting-and-events)).

### Event

A registered C callback (`EVENT` in `EventBuf`, capacity **20**) invoked once
per tick by `sySynch()` (`EVENT_PASS_TICK = 0xC80`) or once per frame by
`syVBlankHandler` (`EVENT_PASS_VBLANK = 0x480`), sorted descending by
`priority`. Managed with SGL-style `sySetEvent`, `syCloseEvent`,
`sySuspendEvent`, and `syResumeEvent`. _Not_ a cutscene (see
[Script](#script-and-script-command)).

### VBlank

The vertical blanking interval (~60 times/sec) between screen refreshes, when
the GBA triggers `syVBlankHandler` to commit finished tick buffers to VRAM/OAM,
poll the keypad, and run `MixerEnter`.

### Slowdown

What happens when a tick's computation takes longer than one frame (~1/60 s):
VBlank displays the previous completed frame again and commits the new tick on
the next VBlank, stretching tick-timed gameplay smoothly while frame-timed music
keeps normal tempo.

### Fixed-point and angle

Signed 16.16 fixed-point numbers (`FIXED`, `toFIXED`, `FIXEDtoINT`,
`FX`-suffixed functions) and 16-bit turns (`ANGLE`, `65536 = 360°`, `DEGtoANG`),
matching Sega's SGL conventions.

### IWRAM and EWRAM

The GBA's two work RAM regions (GBATEK: on-chip and on-board Work RAM): 32 KB
fast single-cycle **IWRAM** (stack, IRQs, hot ARM math/decompressors, audio
mixer) and 256 KB slower **EWRAM** (persistent globals, 32 KB unpacked overlay,
64 KB current map grid).

### Heap and heap slots

Two linear bump allocators (`IwramHeap`, `EwramHeap`) wiped between modes, plus
**62 numbered heap slots** inside `HeapSlots[64]` caching pointers to long-lived
subsystem states like `FieldStateWork` and `MenuState`
([System library code](../../games/tbs/src/system/README.md)).

### Main image

The always-mapped code executed directly from ROM in Thumb mode (~1 MB across 14
[modules](#module)), as opposed to per-scene [overlays](#overlay) unpacked into
EWRAM on demand.

### Game Pak

The physical GBA cartridge holding the **8 MB ROM** and the **64 KB
[flash chip](#flash-chip)** for save files
([The Game Pak](../../games/tbs/src/system/README.md#the-game-pak)).

### Flash chip

The 64 KB non-volatile save chip divided into **16 × 4 KB sectors** (on Atmel
chips, 32 × 128-byte physical sectors per logical 4 KB sector). Each of the
three save files occupies two 4 KB parts with 10 spare sectors for copy-on-write
atomic saves via `syBup*` (modeled on SGL's backup library).

### Stub and stub call

An 8-byte jump-table thunk (`*Stub`, e.g., `btRunStub` → `btRun`) at a fixed ROM
address at the start of each [module](#module), keeping cross-module and overlay
calls valid even when internal functions shift.

### Resource directory

`syResourceDirectoryTable` (`resource_directory.s`), a flat 1,000-row ROM
pointer table mapping numeric resource IDs to compressed overlays, maps,
tilesets, sprites, and battle backgrounds (e.g., Vale's overlay is row 883).

### Overlay

Compressed per-scene (or multi-scene) code unpacked into EWRAM (`0x02008000`) on
scene entry. **96** overlays cover all 201 scenes. Each starts with a fixed
6-stub **entry table** (`scene/entry.s`) and ends with a build-generated
**import table** of main-image stubs ([Overlays](system.md#overlays)).

## Field, Scenes & Maps

### Field and field mode

Everywhere the party walks outside battle — towns, dungeons, the World Map, and
UI scenes like the Title and File Screen — executed by `fdModeRun`
([Field](field.md)).

### Scene and area

A **scene** is one loadable place (`ScenesWork`, **201** rows) binding an
overlay, map, area, and flags. An **area** (`area_ids.h`, **71** areas) groups
related scenes sharing an arrival banner, default music, and area-temp flags.

### Room and rooms map

Building interiors packed side-by-side onto a shared 128×128 **rooms map**
grouped by architectural style (e.g., `CottageRoomsA`), isolated solely by
entrance camera bounds ([Scenes](../../games/tbs/src/scene/README.md)).

### Map and metatile

A **map** is a 128×128 grid of 16×16-pixel **metatiles** drawn on three GBA
background layers (ground, walls, roofs). Each metatile combines a 2×2 block of
8×8 GBA tiles, a terrain height shape, a **metatile behavior** ID, and optional
actor-priority override ([Maps](../../games/tbs/src/map/README.md)).

### Still image and map screen

On the tilted World Map, opening dialogue or menus renders the current view once
onto a static **still image** layer so UI windows have a free BG layer. Pressing
`R` opens the flat **map screen** plotting visited areas.

### Actor and actor script

An **actor** (`ActorsWork`, up to **64** per scene) is any independent field
entity: leader, NPCs, chests, snow footprints, Psynergy sparks (**field
effects**), and camera target. Actor IDs `0–7` are the 8 characters; `8+` map to
placement rows. Each actor runs a non-blocking `SC_*` **actor script** bytecode
table (including `SC_PLAYER` for D-pad control and `SC_WAIT` for per-actor
delays), with targeting orders acting on the actor's **watched actor**.

### Cue

One row of a scene's interaction table binding a trigger (`CUE_TALK`,
`CUE_STEP`, `CUE_EXAMINE`, `PSYNERGY_ON_*`, etc.), target actor or metatile
behavior, flag condition, and action. Scanned top-down; first match wins
([How a cue is chosen](../../games/tbs/src/scene/README.md#how-a-cue-is-chosen)).

### Script and script command

A **script** (`sc*`) is a blocking C cutscene or interaction function in a scene
overlay (between `fdScriptStart` and `fdScriptEnd`), built from **script
commands** (`fdScript*`, `fdActor*`, `fdCamera*`) that either return immediately
or block in `sySynch(1)` (`*AndWait`). Distinct from an
[actor script](#actor-and-actor-script) or an [event](#event).

### Entrance, exit, and destination

An **exit** is a conditional doorway/edge row mapping to a **destination**
`(scene, entrance)`. An **entrance** specifies arrival coordinates, facing, and
camera bounds.

### Field request

A prioritized request recorded in `FieldStateWork` by `SC_PLAYER`, `fdModeRun`,
scripts, or menus, serviced cleanly between ticks by `fdModeRun` (12 request
kinds, exit highest priority).

### Game flag

One of **4,096** boolean flags (`flags.h`) tracking story state, chests, and
Djinn. Includes 256 **scene temp flags** (wiped every scene entry) and 256
**area temp flags** (wiped on entering a new area); battles wipe neither.

### Debug menus

Hidden developer tools gated by `DebugMode`: the scene selector, 4,096-flag
editor, palette editor, walk-through-walls, single-tick freeze/step, and 10 test
scenes in `src/debug/` ([Debug scenes](../../games/tbs/src/debug/README.md)).

## Battle & Game Data

### Battle and Battle Arena

A **battle** is one fight between the party and a [formation](#formation)
([Battle](battle.md)). The **Battle Arena** (`scene/battle_arena.c`) is the
link-cable PvP and monster-battle lobby accessed from the File Screen.

### Unit

The unified fighter struct (`UNIT`: stats, HP/PP, class, Djinn, Psynergy, 15
packed inventory slots, ailments) shared by all 8 characters and active battle
enemies ([The game logic](../../games/tbs/src/game/README.md)).

### Formation

One encounter template in `Formations` (**380** rows) specifying up to 5 enemy
species with min/max spawn counts.

### Turns and actions

A **turn** gathers commands from all fighters, sorts by Agility/priority, and
executes each **action** through three steps: build (unleash/target/crit rolls),
**staging** (movement, announcement, effect launch), and resolve (mechanical
stat/HP changes).

### Staging

How an action is presented visually — attacker movement, cast glow, announcement
text, and battle effect launch — separated from combat math
(`battle_staging.c`).

### Playback queue

The queue of hit reactions, HP bar drops, and combat log lines
(`battle_playback.c`) populated during action resolution and drained
concurrently by a tick-pass event once the battle effect calls
`btPlaybackStart()`.

### Battle effect and mote

A **battle effect** (`battle_effect_*.c`) is a blocking C routine animating an
ability onto a 128×128 6-bit brightness canvas (with palette ramps, VBlank trail
decay, blitters, and HBlank line effects). A **mote** is a glowing particle dot
blitted onto the canvas at one of 10 sizes (or drawn as a sprite on the field).

### Psynergy, elements, Power/Resist, Djinn, and Summons

Golden Sun's magic system (spending **PP**) across four ordered elements:
**Venus** (earth), **Mercury** (water), **Mars** (fire), and **Jupiter** (wind).
Elemental **Power** boosts offense/healing; **Resist** reduces damage. **Djinn**
(singular: **Djinni**) grant stat bonuses and element levels (determining class)
while Set, or unleash special effects and go on Standby to fuel **Summons** (16
single-element summons in TBS).

![Isaac casts Growth in battle](https://alchemy.pascalpixel.com/abilities/growth.gif)

![Ivan unleashes the Jupiter Djinni Gust in battle](https://alchemy.pascalpixel.com/abilities/gust.gif)

![Isaac summons Ramses in battle](https://alchemy.pascalpixel.com/abilities/ramses.gif)

## Interface, Graphics & Sound

### Window and message

A **window** is a bordered UI box animated by `mnWindowSystemUpdate` (12 in
`tbs-ja`, 8 in international editions; distinct from GBA hardware
`WIN0`/`WIN1`). A **message** is a Huffman-compressed string in `text/<lang>.po`
decoded with dynamic placeholders into a 512-entry ring buffer before typing
([The menu engine](interface.md)).

### Password

A checksummed 6-bit transfer string (Bronze, Silver, or Gold; hiragana in
Japanese, look-alike-free ASCII in international editions) carrying a cleared
TBS party into _The Lost Age_ without a link cable
([Passwords](../../games/tbs/src/scene/README.md#clear-data-passwords)).

### Background layer, sprite (OAM), sprite sheet, picture, palette number, and tileset

GBA display primitives: 4 background layers (`BG0–BG3`) built from 8×8 tiles in
a **tileset**, hardware **sprites** (`OBJ` in **OAM**) showing individual
**pictures** from a vertical **sprite sheet**, and 4-bit **palette numbers**
picking one of sixteen 16-color palettes
([Graphics](../../games/tbs/src/graphics/README.md)).

### Sound

Numeric audio IDs (`MUS_*`, `SE_*`) dispatched by `sySoundPlay` onto 8
MusicPlayer2000 (m4a) players: music (`0–79`), jingles (`80–99`, which duck BGM
and fade it back in over VBlank), and sound effects (`100+`)
([Sound](../../games/tbs/src/sound/README.md)).
