# Field

The field engine runs everything outside a battle and outside a menu: towns,
building interiors, dungeons, sailing and flying across the World Map, and UI
scenes like the Title Screen, File Screen, and Battle Arena lobby. One shared
engine (`field/`) runs every place identically, querying the active scene
overlay (`scene/`) for local NPCs, dialogue, cues, exits, and scripts.

## The field mode

![In Daila, Felix walks up to the man by the pond, talks to him, and walks on](https://alchemy.pascalpixel.com/tla/guides/field/talk-walk.gif)

[Field mode](glossary.md#field-and-field-mode) is a single function, `fdModeRun`
(`field/field_mode_run.c`). It sets up the scene in fixed dependency order —
load map and tilesets, run `scPrepareMap`, pick encounter zones, clear the
64-actor table, query the scene overlay, place party/NPCs/chests, run `scInit`,
and fade in — then enters its foreground polling loop:

```mermaid
%%{init: {"theme": "base", "themeVariables": {"lineColor": "#9AA3AE", "edgeLabelBackground": "#FFFFFF"}, "flowchart": {"curve": "basis", "padding": 12}}}%%
flowchart TD
  setup(["Initialize scene & fade in"]) --> tick(["sySynch(1): advance 1 tick (events move actors, riders, camera, sprites, windows)"])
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

No request is handled mid-tick. Pressing `A` sets a
[field request](glossary.md#field-request) inside the leader's control script;
steps, pushes, and encounters are detected right after `sySynch(1)` returns.
Every interaction starts cleanly between ticks and blocks until finished. Unlike
_The Broken Seal_, TLA dispatches **step cues and pushes before random battles**
so triggers aren't preempted by encounters.

A battle is simply another exit from field mode: the engine captures
`SnapshotObjects`, requests `MODE_BATTLE`, and returns to `gmMainRoutineRun`.
Afterwards, the scene is rebuilt from scratch and the snapshot restores every
actor (with `fdDjinnRestoreActorAfterBattle` finishing wild Djinni captures).

## Scenes and areas

The world spans **325 [scenes](glossary.md#scene-and-area)** in `ScenesWork`
(`field/scenes.s`), grouped into **97 areas**. Each scene row binds its overlay,
map, area, and flags independently — so Daila uses one overlay across two maps,
and a rooms map like Champa's can also host distant islet houses.

Areas govern the area name, default music, and two auto-clearing temporary flag
ranges out of the 4,096 game flags:

- **256 scene temp flags** wipe on every scene entry (e.g., freezing a puddle in
  Daila into an ice pillar).
- **256 area temp flags** wipe only when entering a _different_ area (e.g.,
  scooping up Daila's Psy Crystal stays dug while entering houses, resetting
  when exiting to the World Map).
- Battles clear neither range.

## Cues, scripts, exits, and entrances

![Talking to Daila's healer twice across the counter: the first talk triggers her quest prompt; the second falls through to her welcome](https://alchemy.pascalpixel.com/tla/guides/map/talk-twice.gif)

The field engine queries the overlay's **[cue](glossary.md#cue) table** for what
can happen here. Each row specifies a trigger kind (`CUE_TALK`, `CUE_STEP`,
`CUE_EXAMINE`, `PSYNERGY_ON_ACTOR`, `CUE_EXIT`, etc.), target actor or metatile
behavior ID, a flag condition, and an action (a C
[script](glossary.md#script-and-script-command) or a single message ID). The
table is scanned top-down and the **first matching row wins**, letting story
flags drive NPC progression without explicit state machines.

Conditional **[exit](glossary.md#entrance-exit-and-destination)** rows map exits
to destination `(scene, entrance)` pairs — for example, letting the Lemurian
Ship's cabins exit resolve to three different destinations as the story
advances, terminated by TLA's new `EXIT_FLAG_NONE` (`-1`) fallback. Each
**[entrance](glossary.md#entrance-exit-and-destination)** provides spawn
coordinates, facing, and camera bounds.

## Actors and actor scripts

![Felix walks along a stream in a Kandorean Temple cave, spawning a short-lived splash actor on every step](https://alchemy.pascalpixel.com/tla/guides/field/wading.gif)

Every independent moving or animated entity is an
**[actor](glossary.md#actor-and-actor-script)** in `ActorsWork` (up to **64**
per scene; 80 scene actor IDs cover the 8 characters, placed NPCs, and treasure
spots). Each actor runs a non-blocking `SC_*` bytecode **actor script** stepped
once per tick by `fdActorUpdateAllOnField` — followed in TLA by
`fdActorMoveWithCarriers`, which carries riding actors along with platforms or
logs.

Player control itself is just the leader's actor script. _The Lost Age_ expands
`SC_PLAYER` into dedicated movement-mode control scripts
(`fdActorStartMovementModeScript`) for walking, crossing ropes and tightropes,
burrowing as Sand, Hovering, walking the World Map, and sailing or flying the
Lemurian Ship.

## Maps and height-based collision

Maps are 128×128 grids of 16×16-pixel **[metatiles](glossary.md#metatile)**
rendered across three GBA background layers (ground, walls, roofs) with actors
layered between them via priority overrides.

Whereas TBS packs 3 grids per map, TLA uses **4 metatile grids**: appearance
(`grid_picture.tsv`), behavior (`grid_behavior.tsv`), dedicated terrain flags
(`grid_shape.tsv` — wadeable water, ledges, ladders, secondary encounter zone),
and terrain height shape (`shape_grid.tsv`). Collision remains height-based:
Felix steps up at most **8 pixels** and down at most **12 pixels**, sliding
smoothly around angled walls.

## Field Psynergy, random encounters, and the World Map

![Felix walks and runs on the World Map outside Daila as the terrain tilts toward the horizon](https://alchemy.pascalpixel.com/tla/guides/field/world-map-walk.gif)

- **Field Psynergy:** TLA adds **12 new field Psynergies** (Lash, Pound, Tremor,
  Scoop, Cyclone, Parch, Sand, Burst, Grind, Hover, Teleport, Blaze), all built
  on the same pattern: the field engine plays the cast and searches the active
  scene's cue table for a matching `PSYNERGY_ON_*` row (checking facing metatile
  or underfoot for Teleport, then nearest target in reach, then scene-wide
  rows).
- **Random encounters:** Distance walked fills an encounter counter weighted by
  terrain zone. On the World Map, the [Lemurian Ship](glossary.md#the-ship) uses
  its own sea encounter table while sailing and encounters no battles at all
  once winged and flying. Walking distance also regenerates PP, ticks poison,
  and recovers Standby/Recovery Djinn.
- **World Map & map screen:** Flat terrain streamed in 512×512 compressed chunks
  (`world/blocks.tsv`, 4 resident at a time), tilted toward the horizon via
  HBlank per-scanline affine scaling (`world_map_lines.c` in IWRAM; holding `L`
  pulls the camera back). Opening dialogue freezes the view onto a static
  [still image](glossary.md#still-image-and-map-screen), and `R` opens the
  flag-driven [map screen](glossary.md#still-image-and-map-screen) (`L`/`R`
  cycles visited markers, `Select` zooms out to the whole world).

## Folder guides in this division

- [Field code](../../games/tla/src/field/README.md) — `fdModeRun`, carrier
  riders, 12 requests, movement modes, TLA's 12 new field Psynergies, World Map,
  and Contigo's three minigames.
- [Scenes](../../games/tla/src/scene/README.md) — 7-stub overlay entry table
  (`scPrepareMap`), real TLA cue/exit/script examples, `shared/` puzzle headers,
  and Clear Data import.
- [Maps](../../games/tla/src/map/README.md) — 4-grid `.tsv` metatile format,
  `points.tsv` treasure spots, `world/` blocks, tile animations, and blend
  scripts.
