# World, Scenes & Maps

The field engine runs everything outside battle and menus in Golden Sun: The
Broken Seal: towns, houses, dungeons, the World Map, and even the Title Screen,
File Screen, and Battle Arena. One shared engine (`field/`) drives every place
identically, querying the currently loaded scene overlay (`scene/`) for local
NPCs, cues, exits, and cutscenes.

## Field mode and the request loop

![In Vault, Isaac walks up to a villager and talks to him; the two turn to face each other, the villager speaks, and both resume walking](https://alchemy.pascalpixel.com/guides/field/talk-walk.gif)

Field mode is a single function, `fdModeRun` (`field/field_mode_run.c`). It
boots the scene in fixed dependency order — load map and tilesets, pick
encounter zones, clear the 64-actor table, query the scene overlay, spawn
party/NPCs/chests, run `scInit`, and fade in — then enters a tight foreground
poll-and-dispatch loop:

```mermaid
%%{init: {"theme": "base", "themeVariables": {"lineColor": "#9AA3AE", "edgeLabelBackground": "#FFFFFF"}, "flowchart": {"curve": "basis", "padding": 12}}}%%
flowchart TD
  setup(["Initialize scene & fade in"]) --> tick(["sySynch(1): tick events move actors, camera, sprites, windows"])
  tick --> probe(["Inspect leader position (steps, pushes, random encounters)"])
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

Nothing interrupts a tick mid-flight. Pressing `A` during a tick only records a
prioritized **[field request](glossary.md#field-request)** in `FieldStateWork`;
stepping onto a doorstep or crossing an encounter threshold sets a request right
after `sySynch(1)` returns. Every interaction starts cleanly between ticks and
can block as long as it needs (one villager line or a multi-minute cutscene).

Starting a battle is just another exit from field mode: `fdModeRun` snapshots
all actors into `ActorSnapshotWork`, requests `MODE_BATTLE`, and returns to
`gmMainRoutineRun`.

## Scenes, areas, overlays, and maps

The world divides into **201 scenes** listed in `ScenesWork` (`field/scenes.s`).
Each row binds four things independently: its **overlay**, its **map**, its
**area** (71 areas total), and its **flags** (town vs. dungeon, etc.). Because
they are decoupled:

- Two story phases of Vault can pair different overlays with the same map.
- Five towns' Sanctums share one scene by branching on entrance ID.
- Building interiors pack side-by-side onto a shared 128×128 **rooms map**,
  isolated strictly by entrance camera bounds.

Areas govern the arrival banner, default music rules, and the 256-bit **area
temp flags**
([RPG Data & Rules](rpg-data.md#game-flags-and-auto-clearing-puzzle-state)).

## Top-down cues, scripts, exits, and entrances

![In Vault's mayor's house after Kalay, talking to the mayor once plays his welcome; talking again falls through to his warning about the thieves](https://alchemy.pascalpixel.com/guides/map/talk-twice.gif)

Whenever the player talks, searches, steps on a trigger tile, or casts field
Psynergy, `fdModeRun` scans the overlay's
**[cue](glossary.md#cue-script-and-script-command) table** top to bottom and
executes the **first matching row**. Each row binds a trigger (`CUE_TALK`,
`CUE_STEP`, `CUE_EXAMINE`, `PSYNERGY_ON_ACTOR`, etc.), a target actor or
metatile behavior ID, a flag condition, and an action (a blocking C `sc*`
cutscene script, a single message ID, or an exit).

Story progression needs no NPC state machines: once a script sets its completion
flag, earlier rows stop matching and later rows take over. Conditional **exits**
work identically — mapping a doorway to a destination `(scene, entrance)` based
on story flags (e.g., Sol Sanctum's exit leading to pre- or post-eruption Vale).
Each **entrance** specifies arrival coordinates, facing, and camera bounds.

## Actors, movement, and actor scripts

![Isaac walks through Imil's snow, leaving footprints that are each short-lived actors fading out on their own timers](https://alchemy.pascalpixel.com/guides/field/snow.gif)

Every independent moving or animated entity on the field is an
**[actor](glossary.md#actor-and-actor-script)** in `ActorsWork` (up to **64**
per scene): Isaac, NPCs, chests, snow footprints, Move's floating hand, Psynergy
sparks, and the invisible camera target.

Each actor runs a non-blocking `SC_*` bytecode **actor script** stepped once per
tick by `fdActorUpdateAllOnField` — never confused with a blocking C scene
script (`sc*`). Even player control is an actor script: while you walk around,
Isaac runs `SC_PLAYER`, which eases acceleration and braking smoothly, probes
**8 pixels** ahead and at angled offsets to slide along walls, and finds talk
targets **within 32 px** (beyond 11 px, the target must lie roughly in front).
Taking control away for a cutscene simply swaps Isaac's actor script and
restores `SC_PLAYER` afterward.

## Maps and height-based collision

![Isaac walks behind the roof of a house in Vale using metatile actor-priority overrides](https://alchemy.pascalpixel.com/guides/world/behind-roof.gif)

A map is a 128×128 grid of 16×16-pixel
**[metatiles](glossary.md#map-and-metatile)** drawn across three GBA background
layers (ground, walls, roofs), with actors interleaved via hardware priority
overrides so Isaac walks cleanly behind roofs purely from map data.

Each metatile combines three values: 2×2 tiles, a ground height shape, and a
**metatile behavior** ID (`240+` for universal walls, ledges, ladders, and
searchable jars; lower numbers for scene-specific cue triggers). Collision is
primarily **height-based**: Isaac can step up at most **8 pixels** and down **12
pixels**, so cliffs and most walls need no wall flags.

## Field Psynergy, random encounters, and the World Map

![Isaac walks and runs on the World Map near Vale as the terrain tilts toward the horizon](https://alchemy.pascalpixel.com/guides/field/world-map-walk.gif)

- **Field Psynergy:** Casting Move, Frost, Reveal, etc. closes the menu, plays
  the cast animation, and checks the active scene's cue table in priority order:
  faced metatile first, then nearest in-reach actor target, then any scene-wide
  row (playing harmlessly if none matches).
- **Random battles:** Each walking tick adds distance traveled (weighted by
  terrain encounter rate) to a counter, triggering a battle on overflow. Running
  reaches encounters sooner in real time, after the same distance.
- **The World Map:** An ordinary scene with a 4× larger map streamed in
  compressed 512×512 chunks (4 resident at a time). The GBA can stretch an
  affine background layer differently on every scanline via HBlank DMA
  (`world_map_lines.c` in IWRAM): lines near the bottom show a short strip of
  ground drawn large, lines near the top show a long strip squeezed small —
  stack all 160 scanlines and the flat map leans away toward the horizon.
  Because that perspective mode leaves no free background layer for UI boxes,
  opening dialogue or menus freezes the view onto a static **still image** layer
  first; pressing `R` opens the flat **map screen** (scaling each visited area's
  own World Map coordinates onto the chart with no separate dot table).

## Code references

- **[Field engine (`games/tbs/src/field/`)](../../games/tbs/src/field/README.md)**
  — `fdModeRun` setup/event priority table, the 12 field requests, actor
  scripts, World Map HBlank math, encounters, Lucky Dice, and Lucky Wheels.
- **[Scene overlays (`games/tbs/src/scene/`)](../../games/tbs/src/scene/README.md)**
  — 6-stub `entry.s`, annotated real cue/exit/script examples, rooms maps, Clear
  Data passwords, and Battle Arena.
- **[Maps & tilesets (`games/tbs/src/map/`)](../../games/tbs/src/map/README.md)**
  — `.tsv` grid format, height shapes, 3-layer priority, treasure spots, tileset
  animations, and blend scripts.
