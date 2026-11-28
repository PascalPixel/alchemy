# Field

The field engine runs everything outside a battle and outside a menu: towns,
building interiors, dungeons, the World Map, and even the Title Screen, File
Screen, and Battle Arena. One shared engine (`field/`) runs every place
identically, querying the currently loaded scene overlay (`scene/`) for local
NPCs, dialogue, cues, exits, and cutscenes.

## The field mode

![In Vault, Isaac walks up to a villager and talks to him; the villager turns, speaks, and resumes walking](https://alchemy.pascalpixel.com/guides/field/talk-walk.gif)

[Field mode](glossary.md#field-and-field-mode) is a single function, `fdModeRun`
(`field/field_mode_run.c`). It sets up the scene in fixed dependency order —
load map and tilesets, pick encounter zones, clear the 64-actor table, query the
scene overlay, place party/NPCs/chests, run `scInit`, and fade in — then enters
a tight foreground polling loop:

```mermaid
%%{init: {"theme": "base", "themeVariables": {"lineColor": "#9AA3AE", "edgeLabelBackground": "#FFFFFF"}, "flowchart": {"curve": "basis", "padding": 12}}}%%
flowchart TD
  setup(["Initialize scene & fade in"]) --> tick(["sySynch(1): advance 1 tick (events move actors, camera, sprites, windows)"])
  tick --> probe(["Inspect leader's position (steps, pushes, random encounters)"])
  probe --> req{"Any field request set?"}
  req -- "No" --> tick
  req -- "Talk / Examine / Step / Menu / Psynergy" --> dispatch(["Handle highest-priority request (blocking)"])
  dispatch --> req
  req -- "Exit or ⚔️ Battle" --> leave(["Snapshot actors (if battle) and return to gmMainRoutineRun"])
  classDef mainRoutine fill:#DDE3EC,stroke:#8FA0B8,color:#2E3C50
  classDef mode fill:#D2EEF3,stroke:#7FC3D0,color:#1E5966
  classDef request fill:#FBE7C6,stroke:#E0B46A,color:#7A5212
  class setup,leave mainRoutine
  class tick,probe,dispatch mode
  class req request
```

Nothing interrupts a tick midway. Pressing `A` during a tick only sets a
[field request](glossary.md#field-request) inside `SC_PLAYER`; stepping onto a
doorstep or hitting an encounter threshold sets a request right after
`sySynch(1)` returns. Every interaction therefore starts cleanly between ticks
and can block as long as it needs (one villager line or an entire multi-minute
cutscene).

A battle is simply another exit from field mode: the engine writes
`ActorSnapshotWork`, requests `MODE_BATTLE`, and returns to `gmMainRoutineRun`.
After the fight, the scene is reconstructed from scratch and the snapshot puts
every actor back where they stood
([Field code](../../games/tbs/src/field/README.md#the-field-mode-serves-requests)).

## Scenes and areas

The world is divided into **201 [scenes](glossary.md#scene-and-area)** listed in
`ScenesWork` (`field/scenes.s`). Each row binds four things independently: its
overlay, its map, its [area](glossary.md#scene-and-area), and its flags (such as
town vs. dungeon). Because they are independent, two story phases of Vault can
pair different overlays with the same map, and five towns' Sanctums share one
scene by branching on entrance ID.

Scenes group into **71 areas** (such as Vale's streets, plaza, houses, and
Sanctum). Areas govern the arrival banner, default music rules, and two
auto-clearing temporary flag ranges out of the 4,096 game flags:

- **256 scene temp flags** reset on every scene entry (e.g., rolling a log into
  Kolima Forest's river).
- **256 area temp flags** reset only when entering a _different_ area (e.g.,
  Vale's pushed pillar stays moved while entering houses, resetting only when
  you exit to the World Map).
- Battles clear neither range
  ([State that cleans itself up](../../games/tbs/src/scene/README.md#state-that-cleans-itself-up)).

## Cues, scripts, exits, and entrances

![In Vault's mayor's house after Kalay, talking to the mayor once plays his welcome; talking again falls through to his warning about the thieves](https://alchemy.pascalpixel.com/guides/map/talk-twice.gif)

When `fdModeRun` needs to know what can happen in a scene, it queries the
overlay's **[cue](glossary.md#cue) table**. Each row specifies a trigger kind
(`CUE_TALK`, `CUE_STEP`, `CUE_EXAMINE`, `PSYNERGY_ON_ACTOR`, etc.), target actor
or metatile behavior ID, a flag condition ("active until this flag is set", or
`CONDITION_ALWAYS`), and an action (a C
[script](glossary.md#script-and-script-command), a single message ID, or an
exit).

The field scans the table top to bottom and executes the **first matching row**.
Story progression needs no explicit NPC state machines: once a script sets its
completion flag, earlier rows stop matching and later rows take over
([How a cue is chosen](../../games/tbs/src/scene/README.md#how-a-cue-is-chosen)).

**Exits and entrances** work the same way. Conditional
[exit](glossary.md#entrance-exit-and-destination) rows map a doorway or map edge
to a destination `(scene, entrance)` pair — letting the path down from Sol
Sanctum lead to pre-eruption Vale before the event and post-eruption Vale after.
Each [entrance](glossary.md#entrance-exit-and-destination) defines spawn
coordinates, initial facing, and optional camera bounds (which keep rooms packed
side-by-side on a shared [rooms map](glossary.md#room-and-rooms-map) out of
sight of one another).

## Actors and actor scripts

![Isaac walks through Imil's snow, leaving footprints that are each short-lived actors fading out on their own timers](https://alchemy.pascalpixel.com/guides/field/snow.gif)

Every independent moving or animated entity on the field is an
**[actor](glossary.md#actor-and-actor-script)** in `ActorsWork` (up to **64**
per scene): Isaac, NPCs, chests, snow footprints, Move's floating hand, Psynergy
sparks, and the invisible camera target.

Each actor runs a non-blocking
**[actor script](glossary.md#actor-and-actor-script)** — a bytecode table of
`SC_*` orders stepped once per tick by `fdActorUpdateAllOnField`. Never confuse
an actor script with a scene script:

- A **scene script** (`sc*`) is blocking C code in an overlay; it calls
  `sySynch()` directly and controls the overall sequence.
- An **actor script** (`SC_*`) is a non-blocking bytecode table; `SC_WAIT(n)`
  simply decrements a counter in that actor's struct so up to 64 actors animate
  in parallel
  ([Blocking waits vs. actor-script waits](system.md#blocking-waits-vs-actor-script-waits)).

Even player control is an actor script: while you walk around, Isaac runs
`SC_PLAYER`, which polls the D-pad and buttons each tick. "Taking control away"
for a cutscene simply swaps Isaac's actor script for another and restores
`SC_PLAYER` afterward.

## Maps and height-based collision

The ground is a 128×128 grid of 16×16-pixel
**[metatiles](glossary.md#map-and-metatile)** split across three GBA background
layers (ground, walls, roofs) with actors layered between them via hardware
priority overrides — allowing Isaac to walk behind roofs purely from map data.

Each metatile stores three values: its 2×2 tiles, its terrain height shape, and
its [metatile behavior](glossary.md#map-and-metatile) (`240+` for universal
walls, ledges, ladders, and searchable jars; lower numbers for scene-specific
cue triggers). Collision is primarily **height-based**: Isaac can step up by at
most **8 pixels** and down by **12 pixels**, so cliffs and most walls need no
wall flags at all.

## Field Psynergy, random encounters, and the World Map

![Isaac walks and runs on the World Map near Vale as the terrain tilts toward the horizon](https://alchemy.pascalpixel.com/guides/field/world-map-walk.gif)

- **Field Psynergy:** Casting Move, Frost, Reveal, etc. closes the menu, plays
  the cast animation, and checks the active scene's cue table for a matching
  `PSYNERGY_ON_*` row (if none matches, the cast plays harmlessly). Palette
  tints like Halt step the hardware palette via `fdPaletteFadeUpdate`.
- **Random battles:** After each walking tick, `fdModeRun` adds distance
  traveled (weighted by terrain encounter rate) to a counter and triggers a
  battle when it overflows. Running triggers encounters sooner in real time,
  after the exact same distance.
- **The World Map:** An ordinary scene with a 4× larger flat map streamed in
  compressed 512×512 chunks (4 resident at a time). HBlank DMA updates affine
  scaling parameters on all 160 scanlines (`world_map_lines.c` in IWRAM) to tilt
  the plane toward the horizon; opening a menu freezes the view onto a static
  [still image](glossary.md#still-image-and-map-screen) so windows have a free
  BG layer, and `R` opens the flat
  [map screen](glossary.md#still-image-and-map-screen).

## Folder guides in this division

- [Field code](../../games/tbs/src/field/README.md) — `fdModeRun`, field events
  and the 12 requests, actors and `SC_*` scripts, World Map perspective,
  encounters, Lucky Dice, and Lucky Wheels.
- [Scenes](../../games/tbs/src/scene/README.md) — Overlay entry table, real TBS
  cue/exit/script examples, auto-clearing temp flags, and Clear Data passwords.
- [Maps](../../games/tbs/src/map/README.md) — `.tsv` metatile grids, height
  shapes, 3-layer layout, treasure spots, tileset animations, and blend scripts.
