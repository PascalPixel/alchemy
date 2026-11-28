# Battle

A battle is a self-contained [mode](system.md#the-main-routine) (`btRun` in
`battle/battle_run.c`). It knows nothing about the cave or sea it was launched
from: it reads the party, formation ID, background, and music from persistent
state, runs turns until one side falls or the party flees, and writes back one
outcome (`won`, `fled`, or `lost`).

## Entering and leaving battle

![Felix walks through a cave of the Kandorean Temple until a random battle with an Angle Worm starts, wins, and returns to the cave](https://alchemy.pascalpixel.com/tla/guides/overworld/battle-return.gif)

Random encounters, field Djinn, and boss
[scripts](glossary.md#script-and-script-command) (such as Obaba's Avimander
above Champa) all enter battle the exact same way: write a
[formation](glossary.md#formation) ID (out of **660**) into
`MainRoutineStateWork` and exit field mode.

## Unified units, 8-member roster, and abilities

Both party members and monsters use the exact same 332-byte C struct,
[`UNIT`](glossary.md#unit) — storing HP, PP, Attack, Defense, Agility, Luck,
elemental Power/Resist, class, Djinn, Psynergy, statuses, and 15 packed
inventory slots. All **8** playable characters live persistently in
`CharacterUnits`; up to **6** active enemies are hydrated from
`EnemyDefinitions` when battle begins.

Everything a unit can do maps to an **ability ID** (`AbilityDefinitions`, 734
rows). Combat formulas and visual animations live in separate tables
(`ability_table.c` vs. `AbilityBattleEffects` in `ability_staging.c`), so Quake,
Earthquake, and Quake Sphere share one effect handler at scaled variants (`0`,
`1`, `2`).

## Turn loop, Switch, and reserves

![One turn against a Wild Wolf, Punch Ant, and Giant Bat: Sheba and Felix fell the Giant Bat, Jenna defends, and the remaining enemies act in Agility order](https://alchemy.pascalpixel.com/tla/guides/battle/turn-order.gif)

```mermaid
%%{init: {"theme": "base", "themeVariables": {"lineColor": "#9AA3AE", "edgeLabelBackground": "#FFFFFF"}, "flowchart": {"curve": "basis", "padding": 12}}}%%
flowchart TD
  choose(["Collect commands (4 active party members + Switch; enemies via AI)"]) --> sort(["Sort actions by Agility + overrides"])
  sort --> act(["Build → Stage → Resolve next unit's action"])
  act --> check{"Side defeated or fled?"}
  check -- "No, actions left" --> act
  check -- "No, turn complete" --> endturn(["Tick turn-end statuses & swap in reserves if front line fell"]) --> choose
  check -- "Yes" --> spoils(["Award XP (100% front / 50% reserve), coins & drops"])
  classDef mainRoutine fill:#DDE3EC,stroke:#8FA0B8,color:#2E3C50
  classDef mode fill:#D2EEF3,stroke:#7FC3D0,color:#1E5966
  classDef request fill:#FBE7C6,stroke:#E0B46A,color:#7A5212
  class choose,sort,act,endturn mode
  class check request
  class spoils mainRoutine
```

Up to **4** party members fight in front while up to **4** wait in reserve.
While more than four travel together, the party menu offers **Switch** (`B`
undoes the last swap). If the entire front line falls, surviving reserves
automatically step forward at the start of the next turn
(`btPartySwapInReserves`); the party loses only when all members are down. (Link
battles are 3 vs. 3 with no reserves.)

Enemies choose from an 8-move weighted table (`btAIChooseAction`), and select
bosses/enemies can schedule multiple actions per turn, each slightly slower than
the previous one. Victory and defeat are checked after _every single action_, so
a fight can end mid-turn.

## Three-stage action pipeline

1. **Build (`btActionRunBuild`):** Resolves the final ability ID (rolling weapon
   unleashes up front), determines every affected target along the line, and
   rolls pre-animation outcomes (dodge, critical hits).
2. **[Stage](glossary.md#staging) (`btStagingDispatchAction`):** Plays attacker
   movement, cast glows, summon dimming, announcements, and launches the battle
   effect at the exact sync tick.
3. **Resolve (`btAbilityApplyToTarget`):** Computes damage, healing, and status
   ailments immediately in memory target-by-target while pushing visual
   reactions into the playback queue (`btPlaybackPush`).

## Concurrent battle effects and playback queue

![Felix casts Quake Sphere at Jenna, Sheba, and Piers as rock pillars throw them upward](https://alchemy.pascalpixel.com/tla/abilities/quake-sphere.gif)

Watch Quake Sphere: targets begin flinching and showing damage messages _while_
the rock pillars are still shaking. This pairs the two execution contexts from
[The system library](system.md#waiting-and-events):

- The **[battle effect](glossary.md#battle-effect-and-mote)**
  (`battle_effect_*.c`) is foreground code looping on `sySynch(1)` to draw onto
  its 128×128 brightness canvas. It knows nothing about damage numbers.
- The **[playback queue](glossary.md#playback-queue)** (`btPlaybackRun`) is a
  tick-pass [event](glossary.md#event) draining queued flinches, HP drops, and
  log lines inside `sySynch(1)`.

At the impact tick (16 ticks before Quake ends), the effect calls
`btPlaybackStart()`, running playback concurrently through the rest of the
animation. _The Lost Age_ pushes this decoupling hard: **29 summons** (adding 13
multi-element summons, with 25 dedicated handlers) plus **IWRAM 3D
software-rasterized polygon models** (`btRenderDrawModelList`) drawn directly
onto the battle canvas.

## Rendering and spoils

The battlefield is a zoomed 256×120 (128-color) affine bitmap split into upper
and lower halves switched mid-frame (`btCameraSetRange`,
`btBackgroundShowZoomedPage`). Fighters are hardware sprites, and effects draw
onto a 128×128 6-bit brightness canvas blended additively (or opaquely) over the
battle.

Winning awards **100% XP** to surviving front-line members and **50% XP** to
conscious reserves, followed by coins and drops (`btAwardSpoils`). Fleeing fades
out. Defeat revives the leader at 1 HP and returns the party to its restart
point unless a story [script](glossary.md#script-and-script-command) registered
another destination.

## Folder guides in this division

- [Battles](../../games/tla/src/battle/README.md) — `btRun`, 660 formations,
  Switch & reserve swap-in, multi-action AI, staging, playback, spoils, and
  per-action link battles.
- [Game logic](../../games/tla/src/game/README.md) — Expanded TLA definition
  tables (516 items, 734 abilities, 380 enemies, 244 classes, 72 named Djinn, 29
  summons), `gmUnitCalculate`, `gmClassDetermine`, and shared battle math.
- [Battle effects](../../games/tla/src/battle_effect/README.md) — 128×128
  brightness canvas, VBlank trail decay, blitters, 29 summons, and IWRAM 3D
  software rasterizer kernels.
