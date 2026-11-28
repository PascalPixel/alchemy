# Glossary

Concise definitions of the technical and game-specific terms used across The
Lost Age's documentation and source code. Where a name comes from Golden Sun's
English text, Sega's Saturn Graphics Library (**SGL**), or **GBATEK**, that
origin is noted directly.

## Project & Codebase

### Matching decompilation

Reconstructed C, assembly, and editable assets (PNG, WAV, MIDI, `.po`, `.tsv`)
that compile and link into a ROM **byte-for-byte identical** to the original
retail cartridge — bugs and quirks intact ([Welcome](../../games/README.md)).

### Edition

One of the six retail releases of _The Lost Age_ (`tla-ja`, `tla-en`, `tla-de`,
`tla-es`, `tla-fr`, `tla-it`). The five non-Japanese releases are the
**international editions**, which differ slightly in code as well as text (for
example, the map screen draws a marker's name immediately in `tla-ja` and 6
ticks later in international editions).

### BUG, BUGFIX, and UBFIX

Standard source markers preserving original retail behavior alongside clean
fixes: `/* BUG: */` / `BUGFIX` preserves a shipped bug (such as Shaman Village
allocating 7 of 8 sprite pictures and overflowing by 1,024 bytes) beside an
opt-in fix; `/* UB: */` / `UBFIX` marks C undefined behavior (such as an
uninitialized read in battle background code) beside a clean version.

### Unused

Code or data present on the cartridge that nothing in normal gameplay reaches.
Comments opening with `Unused:` explain why (such as an infinite-random-battle
test function nothing calls), and `UNUSED` marks unreferenced functions. Code
reachable via the [debug menus](#debug-menus) is not counted as unused.

### Module

One of the **15** fixed-address stretches of always-loaded code in the
[main image](#main-image) (adding [Super Lucky Dice](#super-lucky-dice) over
TBS's 14; never bank-switched). Each starts at a fixed ROM address (four vary
slightly by language edition) so modules can grow independently
([System library code](../../games/tla/src/system/README.md#tla-game-pak-notes)).

### Module header

The public header under `include/<folder>/<file>.h` declaring symbols exported
by `src/<folder>/<file>.c`. The entire system library uses a single umbrella
header, `include/system.h`, modeled on SGL's `sgl.h`.

### Object and parts

A single compiled `.o` file. Large translation units (like `battle/battle.c`,
`battle_effect/battle_effect.c`, or `shop/shop.c`) are split across sibling `.c`
files `#include`d in ROM order by one parent `.c` file to stay readable while
producing one matching object.

### Naming conventions

Functions take a two-letter subsystem prefix (`sy`, `bt`, `fd`, `mn`, `gm`,
`sc`, `db`) followed by `PascalCase` words (`sySynch`, `fdActorGetById`). Types
are `UPPER_SNAKE_CASE` (`ACTOR`, `UNIT`), globals are `PascalCase` (`TickCount`,
`EventBuf`), locals and fields are `camelCase`
([Contributing](../../CONTRIBUTING.md#names)).

## System & Hardware

### System library

The core runtime foundation (`sy*`) modeled after Sega's SGL: boot (`syInit`),
tick loop, 24-slot event scheduler, `RamHeapSlots` bump allocators, game flags &
unit lookup (`system_flags.c`), fixed-point math/matrices, OAM/VRAM helpers,
overlays, 12 KB flash saving, link cable, and sound
([The system library](system.md)).

### Main routine

`gmMainRoutineRun`, the top-level infinite loop that switches between gameplay
[modes](#mode), resetting both heaps and the event table between every mode
transition ([The main routine](system.md#the-main-routine)).

### Mode

One complete top-level gameplay context run by `gmMainRoutineRun`:
[field mode](#field-and-field-mode) (one scene), battle mode (`MODE_BATTLE`),
Lucky Dice (`MODE_DICE`), Lucky Wheels (`MODE_SLOTS`), and
[Super Lucky Dice](#super-lucky-dice) (`MODE_SUPER_DICE`). Menus, shops, and the
forge are blocking functions called _inside_ a mode, not modes themselves.

### Super Lucky Dice

Contigo's third game of chance alongside Lucky Dice and Lucky Wheels
(`fdSuperLuckyDiceRun` in `field/dice_game.c`), given its own resident
[module](#module): throw four dice, then play Hi-Lo to double winnings
([Field code](../../games/tla/src/field/README.md)).

### Main routine's state

`MainRoutineStateWork`, the persistent global struct outside the heap that
survives mode transitions and is written to save files — holding next
mode/destination, battle result, party order, coins, forge state, play time, and
settings ([Saving](system.md#saving)).

### Tick

One logical step of the game engine (`TickCount`): one iteration of `sySynch()`
running every tick-pass [event](#event) once and advancing foreground code.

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

A registered C callback (`EVENT` in `EventBuf`, capacity **24**) invoked once
per tick by `sySynch()` (`EVENT_PASS_TICK = 0x480`) or once per frame by
`syVBlankHandler` (`EVENT_PASS_VBLANK = 0xC80`), sorted descending by
`priority`. Managed with SGL-style `sySetEvent`, `syCloseEvent`,
`sySuspendEvent`, `syResumeEvent`, and `syFindEvent`. _Not_ a cutscene (see
[Script](#script-and-script-command)).

### VBlank

The vertical blanking interval (~60 times/sec) between screen refreshes, when
the GBA triggers `syVBlankHandler` to commit finished tick buffers to VRAM/OAM,
poll buttons, and run `MixerEnter`.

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
fast single-cycle **IWRAM** (stack, IRQs, hot ARM math/rasterizers, audio mixer)
and 256 KB slower **EWRAM** (persistent globals, 32 KB unpacked overlay, current
map grid).

### Heap and heap slots

Two linear bump allocators (`IwramHeap`, `EwramHeap`) wiped between modes, plus
**62 numbered heap slots** accessed at a fixed address via `RamHeapSlots` (e.g.,
`RamHeapSlots->fieldState`)
([System library code](../../games/tla/src/system/README.md)).

### Main image

The always-mapped code executed directly from ROM in Thumb mode across **15**
[modules](#module), as opposed to per-scene [overlays](#overlay) unpacked into
EWRAM on demand.

### Game Pak

The physical GBA cartridge holding the **16 MB ROM** and the **64 KB
[flash chip](#flash-chip)** for save files
([TLA Game Pak notes](../../games/tla/src/system/README.md#tla-game-pak-notes)).

### Flash chip

The 64 KB non-volatile save chip divided into **16 × 4 KB sectors**. Each of the
three save files occupies one **12 KB copy** (3 contiguous sectors) across 5
available slots (2 always spare) for copy-on-write atomic saves via `syBup*`
(modeled on SGL's backup library).

### Stub and stub call

An 8-byte jump-table thunk (`*Stub`, e.g., `btRunStub` → `btRun`) at a fixed ROM
address at the start of each [module](#module), keeping cross-module and overlay
calls valid even when internal functions shift.

### Resource directory

`syResourceDirectoryTable` (`resource_directory.s`), a flat **2,048-row** ROM
pointer table mapping numeric resource IDs to compressed overlays, maps,
tilesets, sprites, and battle backgrounds (e.g., Daila's overlay is row 1617).

### Overlay

Compressed per-scene (or multi-scene) code compiled with `-Os` and unpacked into
EWRAM (`0x02008000`) on scene entry. **114** overlays cover all 325 scenes. Each
starts with a fixed **7-stub entry table** (`scene/entry.s`, adding
`scPrepareMap`) and ends with a build-generated **import table** of main-image
stubs ([Overlays](system.md#overlays)).

## Field, Scenes & Maps

### Field and field mode

Everywhere the party walks or sails outside battle — towns, dungeons, the World
Map, and UI scenes like the Title and File Screen — executed by `fdModeRun`
([Field](field.md)).

### The ship

Piers's **Lemurian Ship**, which replaces the leader actor on the World Map to
sail across the sea (with dedicated sea encounter zones) and, once given wings
by Hamma at Atteka Inlet, flies over land with no random encounters.

### Scene and area

A **scene** is one loadable place (`ScenesWork`, **325** rows) binding an
overlay, map, area, and flags. An **area** (`area_ids.h`, **97** areas) groups
related scenes sharing a display name, default music, and area-temp flags.

### Room and rooms map

Building interiors packed side-by-side onto a shared 128×128 **rooms map**
(e.g., `champa_rooms.c`, which also holds islet houses reached via entrances
8–9), isolated solely by entrance camera bounds
([Scenes](../../games/tla/src/scene/README.md)).

### Metatile

One 16×16-pixel square of a 128×128 map grid drawn on three GBA background
layers (ground, walls, roofs). Each TLA metatile combines four grids: 2×2 tiles
(`grid_picture.tsv`), **metatile behavior** (`grid_behavior.tsv`), dedicated
terrain flags (`grid_shape.tsv`), and ground height shape (`shape_grid.tsv`)
([Maps](../../games/tla/src/map/README.md)).

### Still image and map screen

On the tilted World Map, opening dialogue or menus freezes the perspective view
onto a static **still image** layer so UI windows have a free BG layer. Pressing
`R` opens the flat **map screen** showing visited town/dungeon markers (`L`/`R`
cycles markers, `Select` zooms out to the whole world).

### Actor and actor script

An **actor** (`ActorsWork`, up to **64** per scene; 80 scene actor IDs) is any
independent field entity: party leader, NPCs, chests, water splashes, Sand
grains, Psynergy sparks (**field effects**), and camera target. Each runs a
non-blocking `SC_*` **actor script** bytecode table (with `SC_WAIT` counters, 11
stock NPC behaviors, and movement-mode scripts for foot, ropes, Sand, Hover, and
ship), with targeting orders acting on the actor's **watched actor**.

### Cue

One row of a scene's interaction table binding a trigger (`CUE_TALK`,
`CUE_STEP`, `CUE_EXAMINE`, `PSYNERGY_ON_*`, `CUE_EXIT`), target actor or
metatile behavior, flag condition, and action. Scanned top-down; first match
wins.

### Script and script command

A **script** (`sc*`) is a blocking C cutscene or interaction function in a scene
overlay (between `fdScriptStart` and `fdScriptEnd`), built from **script
commands** (`fdScript*`, `fdActor*`, `fdCamera*`) that either return immediately
or block in `sySynch(1)` (`*AndWait`). Distinct from an
[actor script](#actor-and-actor-script) or an [event](#event).

### Entrance, exit, and destination

An **exit** is a conditional doorway/edge row (with TLA's `EXIT_FLAG_NONE`
fallback) mapping to a **destination** `(scene, entrance)`. An **entrance**
specifies arrival coordinates, facing, and camera bounds.

### Field request

A prioritized request recorded in `FIELD_STATE` (`RamHeapSlots->fieldState`) by
the leader's control script, `fdModeRun`, scripts, or menus, serviced cleanly
between ticks by `fdModeRun` (12 request kinds; step cues and pushes precede
random battles in TLA).

### Game flag

One of **4,096** boolean flags (`flags.h`, accessed through `syGameFlag*` in
`system/system_flags.c`, including byte/nibble counter helpers). Includes 256
**scene temp flags** (wiped every scene entry) and 256 **area temp flags**
(wiped on entering a new area); battles wipe neither.

### Debug menus

Hidden developer tools gated by `DebugMode`: `Start + B` scene selector,
4,096-flag editor, `Start + L` palette editor, walk-through-walls, single-tick
freeze/step, four `gmMainRoutineRun` debug starts, and 12 test scenes across 5
overlays in `src/debug/` ([Debug scenes](../../games/tla/src/debug/README.md)).

## Battle & Game Data

### Battle and Battle Arena

A **battle** is one fight between the party (4 active front line + up to 4
reserves) and a [formation](#formation) ([Battle](battle.md)). The **Battle
Arena** lobby (`scene/lobby.c`) handles 3-vs-3 link-cable PvP, monster battles,
and the track selector.

### Unit

The unified 332-byte fighter struct (`UNIT`: stats, HP/PP, class, Djinn,
Psynergy, 15 packed inventory slots, ailments) shared by all 8 playable
characters (`CharacterUnits`) and active enemies, fetched via `syUnitGet`
([Game logic](../../games/tla/src/game/README.md)).

### Formation

One encounter template in `Formations` (**660** rows) specifying up to 5 enemy
species with min/max spawn counts (up to 6 screen slots; large enemies take 2).

### Turns and actions

A **turn** gathers commands from all fighters (plus Switch and reserve swap-in),
sorts by Agility/priority, and executes each **action** through three steps:
build, **staging**, and resolve. Select enemies can act multiple times per turn.

### Staging

How an action is presented visually — attacker movement, cast glow, announcement
text, and battle effect launch — separated from combat math
(`btStagingDispatchAction`).

### Playback queue

The queue of hit reactions, HP bar drops, and combat log lines (`btPlaybackPush`
/ `btPlaybackRun`) populated during action resolution and drained concurrently
by a tick-pass event once the battle effect calls `btPlaybackStart()`.

### Battle effect and mote

A **battle effect** (`battle_effect_*.c`) is a blocking C routine animating an
ability onto a 128×128 6-bit brightness canvas using palette ramps, VBlank trail
decay, blitters, **motes**/particles, and — new in TLA — **3D
software-rasterized polygon models** (`btRenderDrawModelList` in IWRAM).

### Psynergy, elements, Power/Resist, Djinn, and Summons

Golden Sun's magic system (spending **PP**) across four ordered elements:
**Venus** (earth), **Mercury** (water), **Mars** (fire), and **Jupiter** (wind).
Elemental **Power** boosts offense/healing; **Resist** reduces damage. **Djinn**
(**72** named across both games) boost stats and element levels (determining
class) while Set, or unleash and go on Standby to fuel **Summons** (**29** in
TLA, adding 13 multi-element summons such as Zagan and Iris).

![Jenna casts Fire at Felix, Piers, and Sheba](https://alchemy.pascalpixel.com/tla/abilities/fire.gif)

![Felix unleashes the Venus Djinni Echo against Sheba](https://alchemy.pascalpixel.com/tla/abilities/echo.gif)

![Felix summons Zagan against Jenna, Sheba, and Piers](https://alchemy.pascalpixel.com/tla/abilities/zagan.gif)

## Interface, Graphics & Sound

### Window and message

A **window** is a bordered UI box animated by `mnWindowSystemUpdate` (12
simultaneous windows in all TLA editions; distinct from GBA hardware
`WIN0`/`WIN1`). A **message** is a context-Huffman-compressed string in
`text/<lang>.po` decoded with dynamic placeholders into a 512-entry ring buffer
before typing ([The menu engine](interface.md)).

### Password

A checksummed transfer string entered in the post-Title File Screen
(`scene/clear.c`, alongside link-cable transfer) to import a cleared _Broken
Seal_ party and story flags into _The Lost Age_.

### The forge

Sunshine's smithy in Yallam (`shop/shop_forge.c`), built on the shop item-picker
UI: handing over one of 9 forgeable materials or 11 rusty weapons rolls the
result immediately from `shop_tables.c`, saves it in `MainRoutineStateWork`, and
makes it ready after talking to Yallam's innkeeper
([Shops](../../games/tla/src/shop/README.md)).

### Background layer, sprite (OAM), sprite sheet, picture, texture, palette number, and tileset

GBA display primitives: 4 background layers (`BG0–BG3`) built from 8×8 tiles in
a **tileset**, hardware **sprites** (`OBJ` in **OAM**) showing individual
**pictures** from a vertical **sprite sheet**, 4-bit **palette numbers**
selecting one of sixteen 16-color palettes, and **textures** mapped across TLA's
3D summon models ([Graphics](../../games/tla/src/graphics/README.md)).

### Sound

Numeric audio IDs (`MUS_*`, `SE_*`) dispatched by `sySoundPlay` onto 8
MusicPlayer2000 (m4a) players: music (`0–79` and `700+`), jingles (`80–99`,
which duck BGM and fade it back in over VBlank), and sound effects (`100–699`,
with player fallback on the last SFX player)
([Sound](../../games/tla/src/sound/README.md)).
