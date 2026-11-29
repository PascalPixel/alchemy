# World, Scenes & Maps

The field engine runs everything outside battle and menus in Golden Sun: The
Lost Age: towns, dungeons, the World Map, sailing and flying the Lemurian Ship,
the Title and File Screens, and the Battle Arena lobby. One shared engine
(`field/`) drives all 325 scenes identically, querying the active scene overlay
(`scene/`) for local NPCs, cues, exits, and cutscenes.

## Field mode and the request loop

![In Daila, Felix walks up to the man by the pond, talks to him, and walks on](https://alchemy.pascalpixel.com/tla/guides/field/talk-walk.gif)

Field mode is a single function, `fdModeRun` (`field/field_mode_run.c`). It
boots the scene in fixed dependency order — load map and tilesets, run TLA's new
**`scPrepareMap`** hook right after map load (before camera setup) to mutate
tiles or palettes from story flags, pick encounter zones, spawn up to 64 actors,
run `scInit`, and fade in — then loops on `sySynch(1)` and services prioritized
**[field requests](glossary.md#field-request)** recorded in `FIELD_STATE`
(`RamHeapSlots->fieldState`):

```mermaid
%%{init: {"theme": "base", "themeVariables": {"lineColor": "#9AA3AE", "edgeLabelBackground": "#FFFFFF"}, "flowchart": {"curve": "basis", "padding": 12}}}%%
flowchart TD
  setup(["Load map, run scPrepareMap, spawn actors, scInit, fade in"]) --> tick(["sySynch(1): tick events step actors, carriers, camera, windows"])
  tick --> probe(["Inspect leader position (steps, pushes, random encounters)"])
  probe --> req{"Any field request set?"}
  req -- "No" --> tick
  req -- "Step / Push / Talk / Examine / Menu / Psynergy" --> dispatch(["Handle highest-priority request (blocking)"])
  dispatch --> req
  req -- "Exit or ⚔️ Battle" --> leave(["Snapshot actors (if battle) and return to gmMainRoutineRun"])
  classDef mainRoutine fill:#DDE3EC,stroke:#8FA0B8,color:#2E3C50
  classDef mode fill:#D2EEF3,stroke:#7FC3D0,color:#1E5966
  classDef request fill:#FBE7C6,stroke:#E0B46A,color:#7A5212
  class setup,leave mainRoutine
  class tick,probe,dispatch mode
  class req request
```

Every interaction starts cleanly between ticks and can block as long as it
needs. Unlike _The Broken Seal_, TLA services **step cues and push triggers
before random battles**, preventing random encounters from interrupting pressure
plates or doorways mid-step.

## Scenes, areas, cues, and exits

![Talking to Daila's healer twice across the counter: the first talk triggers her quest prompt; the second falls through to her welcome](https://alchemy.pascalpixel.com/tla/guides/map/talk-twice.gif)

The world spans **325 scenes** in `ScenesWork` (`field/scenes.s`), grouped into
**97 areas** and backed by **114 `-Os` overlays**. Each scene row binds its
overlay, map, area, and flags independently; building interiors pack
side-by-side onto shared 128×128 **rooms maps** (e.g., `champa_rooms.c`, which
even holds islet houses reached via entrances 8–9) isolated strictly by entrance
camera bounds.

- **Top-down cues:** Whenever Felix talks, searches, steps on a trigger tile, or
  casts field Psynergy, `fdModeRun` scans the overlay's
  **[cue](glossary.md#cue-script-and-script-command) table** top-down and runs
  the **first matching row**, so setting a story flag advances NPC dialogue
  without explicit state machines.
- **Conditional exits (`EXIT_FLAG_NONE`):** Exit rows map doorways to
  `(scene, entrance)` destinations (e.g., the Lemurian Ship's cabin exit
  resolving to three destinations as the story progresses), terminated by TLA's
  `EXIT_FLAG_NONE` (`-1`) default row.

## Actors, carrier-rider physics, and movement modes

![Felix walks along a stream in a Kandorean Temple cave, spawning a short-lived splash actor on every step](https://alchemy.pascalpixel.com/tla/guides/field/wading.gif)

Every independent entity on the field is an
**[actor](glossary.md#actor-and-actor-script)** in `ActorsWork` (up to **64**
per scene; 80 scene actor IDs). Each actor runs a non-blocking `SC_*` bytecode
**actor script** stepped once per tick by `fdActorUpdateAllOnField` — followed
in TLA by **`fdActorMoveWithCarriers`**, which carries riding actors smoothly
atop moving platforms and logs.

Player control itself is the leader's actor script, with eased
acceleration/braking, an **8-pixel** collision probe with angled wall sliding,
and talk targeting **within 32 px** (beyond 11 px, roughly in front). TLA
expands `SC_PLAYER` into dedicated movement-mode scripts
(`fdActorStartMovementModeScript`) for walking, crossing ropes and tightropes,
burrowing as Sand, Hovering, walking the World Map, and sailing or flying the
Lemurian Ship.

## Four-grid maps and height-based collision

![Felix walks behind the roof of a house in Daila using metatile actor-priority overrides](https://alchemy.pascalpixel.com/tla/guides/world/behind-roof.gif)

Maps are 128×128 grids of 16×16-pixel
**[metatiles](glossary.md#map-and-metatile)** drawn across three GBA background
layers (ground, walls, roofs), interleaving actors behind roofs via hardware
priority overrides. TLA adds a **fourth grid** per map (`grid_shape.tsv`) for
dedicated terrain flags alongside tile pictures (`grid_picture.tsv`), metatile
behaviors (`grid_behavior.tsv`), and ground height shapes (`shape_grid.tsv`).
Collision remains primarily height-based (step up ≤ 8 px, down ≤ 12 px).

## Twelve new field Psynergies, the World Map, and the Lemurian Ship

![Felix walks and runs on the World Map outside Daila as the terrain tilts toward the horizon](https://alchemy.pascalpixel.com/tla/guides/field/world-map-walk.gif)

- **Field Psynergies:** On top of TBS's field spells, TLA adds **12 new field
  Psynergies** — Lash, Pound, Tremor, Scoop, Cyclone, Parch, Sand, Burst, Grind,
  Hover, Blaze, and Teleport — all matched against the scene's `PSYNERGY_ON_*`
  cue rows in priority order: faced metatile (or underfoot for Teleport) →
  nearest in-reach actor target → scene-wide row.
- **The World Map & Lemurian Ship:** Streams compressed 512×512 chunks while
  HBlank DMA rewrites affine scaling on all 160 scanlines (`world_map_lines.c`
  in IWRAM): lines near the bottom show a short strip of ground drawn large,
  lines near the top show a long strip squeezed small, tilting the flat plane
  toward the horizon. Because that perspective mode leaves no free background
  layer for UI boxes, opening dialogue or menus freezes the view onto a static
  **still image** first; pressing `R` opens the flat flag-driven **map screen**.
  Boarding Piers's **Lemurian Ship** swaps the leader for the ship actor with
  dedicated sea encounter zones; once Hamma attaches wings at Atteka Inlet, the
  ship flies over land with zero random encounters.
- **Contigo's three minigames:** Alongside Lucky Dice and Lucky Wheels,
  Contigo's tent adds **Super Lucky Dice** (`MODE_SUPER_DICE` in its own
  resident module).

## Code references

- **[Field engine (`games/tla/src/field/`)](../../games/tla/src/field/README.md)**
  — `fdModeRun` setup/event priority table, the 12 field requests, carrier-rider
  physics, movement modes, the 12 new field Psynergies, World Map & ship,
  encounters, and Contigo's minigames.
- **[Scene overlays (`games/tla/src/scene/`)](../../games/tla/src/scene/README.md)**
  — 7-stub `entry.s` (`scPrepareMap`), annotated TLA cue/exit/script examples,
  rooms maps, Clear Data import (`clear.c`), and Battle Arena lobby.
- **[Maps & tilesets (`games/tla/src/map/`)](../../games/tla/src/map/README.md)**
  — 4-grid `.tsv` format, height shapes, 3-layer priority, anchor points,
  tileset animations, and blend scripts.
