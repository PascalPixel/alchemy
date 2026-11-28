# Battle

A battle is a self-contained [mode](system.md#the-main-routine) (`btRun` in
`battle/battle_run.c`). It knows nothing about the town or dungeon it was
launched from: it reads the party, enemy formation, background, and music from
`MainRoutineStateWork`, runs turns until one side is defeated or the party
flees, and writes back one outcome (`won`, `fled`, or `lost`).

## Entering and leaving battle

![Isaac walks through Goma Cave until a random battle starts, wins the battle for experience and coins, and returns to the same spot](https://alchemy.pascalpixel.com/guides/overworld/battle-return.gif)

Random encounters, Mimics, and story cutscene
[scripts](glossary.md#script-and-script-command) all trigger battle the exact
same way: write a [formation](glossary.md#formation) ID (out of **380**) into
`MainRoutineStateWork` and exit field mode. Because the battle interacts with
the field strictly through that state struct, a Mimic chest in Mercury
Lighthouse and a random fight in Goma Cave execute the exact same engine.

## Unified units and abilities

Both party members and monsters use the exact same C struct,
[`UNIT`](glossary.md#unit) — storing HP, PP, Attack, Defense, Agility, Luck,
elemental Power and Resist, Psynergy, Djinn, statuses, and 15 packed inventory
slots. Party units persist across modes; enemy units are hydrated from
`EnemyDefinitions` at battle start.

Every combat action — Attack, Quake, a Djinni unleash, a Summon, using an Herb,
or a Gryphon's Wing Flutter — maps to an **ability ID**. Ability combat rules
(`game/ability_table.c`) and visual animations (`battle_effect/`) live in
separate tables, so Quake, Earthquake, and Quake Sphere share one effect handler
at scaled strengths (`variant` 0, 1, 2).

## Turn loop and enemy AI

![One turn against a Lizard King, a Harridan, and two Stone Soldiers: party members and enemies act in Agility order](https://alchemy.pascalpixel.com/guides/battle/turn-order.gif)

```mermaid
%%{init: {"theme": "base", "themeVariables": {"lineColor": "#9AA3AE", "edgeLabelBackground": "#FFFFFF"}, "flowchart": {"curve": "basis", "padding": 12}}}%%
flowchart TD
  choose(["Collect commands (party via menu, enemies via AI)"]) --> sort(["Sort actions by Agility + overrides"])
  sort --> act(["Build → Stage → Resolve next unit's action"])
  act --> check{"Side defeated or fled?"}
  check -- "No, actions left" --> act
  check -- "No, turn complete" --> endturn(["Tick turn-end statuses"]) --> choose
  check -- "Yes" --> spoils(["Award XP / coins / drops and return outcome"])
  classDef mainRoutine fill:#DDE3EC,stroke:#8FA0B8,color:#2E3C50
  classDef mode fill:#D2EEF3,stroke:#7FC3D0,color:#1E5966
  classDef request fill:#FBE7C6,stroke:#E0B46A,color:#7A5212
  class choose,sort,act,endturn mode
  class check request
  class spoils mainRoutine
```

Each [turn](glossary.md#turns-and-actions) collects every fighter's action,
sorts the list by effective Agility (plus priority overrides for moves like
Defend or protective Djinn), and executes top to bottom — checking for victory
or defeat after _every single action_.

Enemies actually roll twice: an initial roll at turn start only sticks if they
pick **Defend** or **Flee** (which must take effect before faster units strike).
Otherwise, the enemy re-rolls right when its turn arrives so it never wastes a
spell on an already-downed ally or target
([Turns](../../games/tbs/src/battle/README.md#turns)).

## Three-stage action pipeline

Every action goes through three stages:

1. **Build (`battle_action.c`, `battle_targeting.c`):** Resolves the final
   ability ID (rolling weapon unleashes before animation starts), computes all
   affected targets along the line, and rolls pre-animation outcomes like dodge
   and critical hits.
2. **[Stage](glossary.md#staging) (`battle_staging.c`):** Animates the attacker
   running/leaping or the caster glowing, displays the announcement, and
   launches the battle effect at the exact sync tick.
3. **Resolve (`battle_ability.c`):** Applies damage, healing, and status
   ailments immediately in memory target-by-target while pushing visual
   reactions into the playback queue.

## Concurrent battle effects and playback queue

![Isaac casts Quake: rock pillars rise under Garet, Ivan, and Mia, who begin flinching before the screen stops shaking](https://alchemy.pascalpixel.com/abilities/quake.gif)

Watch Quake carefully: the targets flinch and print damage lines _while_ the
rock pillars are still shaking. This works by pairing the two execution contexts
from [The system library](system.md#waiting-and-events):

- The **[battle effect](glossary.md#battle-effect-and-mote)**
  (`battle_effect_*.c`) is foreground code that loops tick by tick drawing onto
  its 128×128 brightness canvas and calling `sySynch(1)`. It knows nothing about
  damage numbers.
- The **[playback queue](glossary.md#playback-queue)** (`battle_playback.c`) is
  a tick-pass [event](glossary.md#event) that knows nothing about drawing rocks;
  it drains queued flinches, HP drops, and damage messages inside `sySynch(1)`.

At the exact impact tick (16 ticks before Quake ends), the effect calls
`btPlaybackStart()`. From that tick onward, playback runs concurrently inside
the effect's remaining `sySynch(1)` calls, completely decoupling visual
choreography from combat math
([How outcomes reach the screen](../../games/tbs/src/battle/README.md#how-outcomes-reach-the-screen)).

## Rendering and spoils

The battlefield is a 256×120 bitmap (128 colors) on the GBA's affine background
layer so the camera can zoom and orbit, switched between upper and lower halves
mid-frame (`battle_background.c`). Fighters are hardware sprites, status/menu
boxes sit on a non-zooming UI layer, and battle effects draw onto a 128×128
6-bit brightness canvas blended additively (or opaquely) over the battle.

Winning awards experience to surviving party members, coins, and enemy item
drops (`battle_spoils.c`). Fleeing fades back to the field. Defeat revives the
leader at 1 HP and routes `gmMainRoutineRun` to the last Sanctum restart point
unless a story [script](glossary.md#script-and-script-command) set a custom
defeat destination.

## Folder guides in this division

- [Battles](../../games/tbs/src/battle/README.md) — `btRun`, formations, turns,
  AI (including the empty-item slot-509 quirk), staging, playback, spoils, and
  link battles.
- [The game logic](../../games/tbs/src/game/README.md) — Definition tables,
  `UNIT` stat recalculation from scratch, Djinn/classes, 4,096 game flags,
  rare-item counters, and shared battle arithmetic.
- [Battle effects](../../games/tbs/src/battle_effect/README.md) — The 128×128
  brightness canvas, VBlank trail decay, assembly blitters, motes/particles,
  HBlank line effects, and effect families.
