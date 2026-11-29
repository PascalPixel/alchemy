# World, Scenes & Maps

One shared field engine runs everything outside battle and menus in Golden Sun:
The Broken Seal.

Towns, houses, dungeons, the World Map, and even the Title Screen, File Screen,
and Battle Arena all run on the exact same engine in `field/`. When you walk
through Vale or solve a puzzle in Mercury Lighthouse, the field engine handles
your movement, collision, camera, and input while querying the active scene
overlay in `scene/` for local people, dialogue cues, doorways, and cutscenes.

This page traces how the field engine boots a scene and answers requests cleanly
between ticks, how scenes pair overlays with maps and areas, how actors run
their own non-blocking scripts, and how height-based collision and the tilted
World Map work.

## Field engine and the request loop

![In Vault, Isaac walks up to a villager and talks to him; the two turn to face each other, the villager speaks, and both resume walking](https://alchemy.pascalpixel.com/guides/field/talk-walk.gif)

The field engine is a single function, `fdEngineRun` in
`field/field_engine_run.c`. It boots a scene in a fixed dependency order: load
the map and tilesets, choose encounter zones, clear the 64-actor table, query
the scene overlay, spawn the party, NPCs, and chests, run `scInit`, and fade in.
Once the scene is live, it enters a tight poll-and-dispatch loop:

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
  classDef engine fill:#D2EEF3,stroke:#7FC3D0,color:#1E5966
  classDef request fill:#FBE7C6,stroke:#E0B46A,color:#7A5212
  class setup,leave mainRoutine
  class tick,probe,dispatch engine
  class req request
```

Nothing interrupts a tick mid-flight. Pressing `A` during a tick only records a
prioritized **[field request](glossary.md#field-request)** in `FieldStateWork`.
Stepping onto a doorstep or crossing an encounter threshold sets a request right
after `sySynch(1)` returns. Every interaction starts cleanly between ticks and
can block for as long as it needs, whether it is one villager line or a
multi-minute cutscene.

Starting a battle is just another exit from the field engine. `fdEngineRun`
snapshots all actors into `ActorSnapshotWork`, requests `ENGINE_BATTLE`, and
returns to `gmMainRoutineRun`.

## Scenes, areas, overlays, and maps

The world divides into **201 scenes** listed in `ScenesWork` (`field/scenes.s`).
Each row binds four things independently: its **overlay**, its **map**, its
**area** (71 areas total), and its **flags** (such as town versus dungeon).
Because those pieces stay decoupled:

- Two story phases of Vault can pair different overlays with the exact same map.
- Five towns' Sanctums share one scene by branching on entrance ID.
- Building interiors pack side by side onto a shared 128×128 **rooms map**,
  separated strictly by entrance camera bounds.

Areas govern the arrival banner, default music rules, and the 256-bit **area
temp flags**
([RPG Data & Rules](rpg-data.md#game-flags-and-auto-clearing-puzzle-state)).

## Top-down cues, scripts, exits, and entrances

![In Vault's mayor's house after Kalay, talking to the mayor once plays his welcome; talking again falls through to his warning about the thieves](https://alchemy.pascalpixel.com/guides/map/talk-twice.gif)

Whenever you talk, examine something, step on a trigger tile, or cast field
Psynergy, `fdEngineRun` scans the overlay's
**[cue](glossary.md#cue-script-and-script-command) table** from top to bottom
and runs the **first matching row**. Each row binds a trigger (`CUE_TALK`,
`CUE_STEP`, `CUE_EXAMINE`, `PSYNERGY_ON_ACTOR`, and so on), a target actor or
metatile behavior ID, a flag condition, and an action (a blocking C `sc*`
cutscene script, a single message ID, or an exit).

Story progression needs no NPC state machines. Once a script sets its completion
flag, earlier rows stop matching and later rows take over naturally. Conditional
**exits** work the exact same way, mapping a doorway to a `(scene, entrance)`
destination based on story flags (for example, Sol Sanctum's exit leading to
either pre-eruption or post-eruption Vale). Each **entrance** specifies arrival
coordinates, facing, and camera bounds.

## Actors, movement, and actor scripts

![Isaac walks through Imil's snow, leaving footprints that are each short-lived actors fading out on their own timers](https://alchemy.pascalpixel.com/guides/field/snow.gif)

Every independent moving or animated entity on the field is an
**[actor](glossary.md#actor-and-actor-script)** in `ActorsWork`, up to **64**
per scene. That includes Isaac, villagers, chests, snow footprints, Move's
floating hand, Psynergy sparks, and even the invisible camera target.

Each actor runs a non-blocking `SC_*` bytecode **actor script** stepped once per
tick by `fdActorUpdateAllOnField`. This is separate from a blocking C scene
script (`sc*`). Even player control is an actor script. While you walk around,
Isaac runs `SC_PLAYER`, which eases acceleration and braking smoothly, probes
**8 pixels** ahead and at angled offsets to slide past corners, and looks for
talk targets **within 32 px** (beyond 11 px, the target must lie roughly in
front). Taking control away for a cutscene simply swaps Isaac's actor script and
restores `SC_PLAYER` when the cutscene ends.

## Maps and height-based collision

![Isaac walks behind the roof of a house in Vale using metatile actor-priority overrides](https://alchemy.pascalpixel.com/guides/world/behind-roof.gif)

A map is a 128×128 grid of 16×16-pixel
**[metatiles](glossary.md#map-and-metatile)** drawn across three GBA background
layers: ground, walls, and roofs. Hardware priority overrides interleave actors
between those layers so Isaac walks cleanly behind house roofs purely from map
data.

Each metatile combines three values: 2×2 tiles, a ground height shape, and a
**metatile behavior** ID (`240+` for universal walls, ledges, ladders, and
searchable jars; lower numbers for scene-specific cue triggers). Collision is
primarily **height-based**. Isaac can step up at most **8 pixels** and down at
most **12 pixels**, so cliffs and most walls work automatically without needing
explicit wall flags.

## Field Psynergy, random encounters, and the World Map

![Isaac walks and runs on the World Map near Vale as the terrain tilts toward the horizon](https://alchemy.pascalpixel.com/guides/field/world-map-walk.gif)

- **Field Psynergy:** Casting Move, Frost, Reveal, or another field spell closes
  the menu, plays the cast animation, and checks the active scene's cue table in
  priority order. It tests the faced metatile first, then the nearest in-reach
  actor target, and finally any scene-wide row, playing harmlessly if nothing
  matches.
- **Random battles:** Each walking tick adds distance traveled, weighted by the
  terrain's encounter rate, to a running counter that triggers a battle on
  overflow. Running reaches battles sooner in real time, after covering the same
  distance.
- **The World Map:** The World Map is an ordinary scene on a 4× larger map
  streamed in compressed 512×512 chunks, keeping 4 chunks resident at a time. On
  every scanline, HBlank DMA (`world_map_lines.c` in IWRAM) stretches the GBA's
  affine background layer differently: lines near the bottom show a short strip
  of ground drawn large, while lines near the top show a long strip squeezed
  small. Stack all 160 scanlines together and the flat map leans away toward the
  horizon. Because that perspective mode leaves no free background layer for UI
  boxes, opening dialogue or menus freezes the view onto a static **still
  image** layer first. Pressing `R` opens the flat **map screen**, which places
  each visited area's marker directly from its World Map coordinates with no
  separate dot table.

## Code references

- **[Field engine (`games/tbs/src/field/`)](../../games/tbs/src/field/README.md):**
  `fdEngineRun` setup and event priority table, the 12 field requests, actor
  scripts, World Map HBlank math, encounters, Lucky Dice, and Lucky Wheels.
- **[Scene overlays (`games/tbs/src/scene/`)](../../games/tbs/src/scene/README.md):**
  The 6-stub `entry.s`, annotated real cue, exit, and script examples, rooms
  maps, Clear Data passwords, and the Battle Arena.
- **[Maps & tilesets (`games/tbs/src/map/`)](../../games/tbs/src/map/README.md):**
  The `.tsv` grid format, height shapes, three-layer priority, treasure spots,
  tileset animations, and blend scripts.
