# Battle & Effects

The battle engine runs every fight in Golden Sun: The Broken Seal through one
turn-and-action pipeline decoupled from its visual spell effects.

Whether you stumble into skeletons in Goma Cave, open a Mimic, fight Saturos
atop Mercury Lighthouse, compete in Colosso, or link two Game Boy Advances in
the Battle Arena, the exact same engine (`btRun` in `battle/`) drives the fight.
Visual animations live beside it in `battle_effect/`, painting glowing spells
and summons onto a 128×128 brightness canvas without knowing anything about HP
or damage formulas.

This page follows a battle from formation setup through turn order, enemy AI,
the four-step action pipeline, the hand-off between spell animations and damage
playback, and zoomed battlefield backdrops.

## Entering a battle and spawning formations

![A battle opens: watch the camera swing in as a Lizard King, a Harridan, and two Stone Soldiers are announced one after another and the Fight menu appears](https://alchemy.pascalpixel.com/guides/battle/opening.gif)

Random encounters, Mimics, and cutscene scripts all start a battle the same way.
They write a **[formation](glossary.md#unit-and-formation)** ID (`Formations`,
**380 rows**) into `MainRoutineStateWork`, snapshot field actors, request
`ENGINE_BATTLE`, and return to `gmMainRoutineRun`.

Each formation specifies up to 5 enemy species with minimum and maximum spawn
counts, fitting into **5 screen slots** (giant bosses occupy two slots). Spawned
enemies instantiate into the exact same 332-byte `UNIT` struct used by party
members
([RPG Data & Rules](rpg-data.md#unified-unit-records-and-from-scratch-stat-recalculation)).

## Turn loop, two-phase enemy AI, and the action pipeline

![One turn against a Lizard King, a Harridan, and two Stone Soldiers: watch Ivan, Isaac, Garet, and Mia execute their commands in Agility order](https://alchemy.pascalpixel.com/guides/battle/turn-order.gif)

Each turn collects commands, sorts active fighters by Agility and priority, and
checks for victory or defeat after every single action so a fight can end right
in the middle of a turn.

One subtle design choice is easy to miss: **enemies choose twice.** An enemy's
turn-start pick only sticks if it chooses to guard or flee, since both must take
effect before the first blow lands. Otherwise, the AI picks again right when its
turn executes, so an enemy never wastes an attack on a party member who already
fell earlier in the round.

```mermaid
%%{init: {"theme": "base", "themeVariables": {"lineColor": "#9AA3AE", "edgeLabelBackground": "#FFFFFF"}, "flowchart": {"curve": "basis", "padding": 12}}}%%
flowchart TD
  input(["Collect player commands & enemy guard/flee AI picks"]) --> sort(["Sort active fighters by Agility & priority"])
  sort --> build(["1. Build plan: btActionRunBuild (re-pick enemy target, roll unleashes & spread)"])
  build --> stage(["2. Stage action: btStagingDispatchAction (lunge/glow, install btPlaybackRun, launch effect)"])
  stage --> impact(["3. Impact hand-off: effect fires btPlaybackStart() while still animating"])
  impact --> playback(["4. Resolve & drain: btPlaybackRun calls btAbilityApplyToTarget per target & plays hit/HP/log queue"])
  playback --> next{"More actions & both sides alive?"}
  next -- "Yes" --> build
  next -- "Turn over" --> endturn(["Regen, poison/ailments, Djinn recovery"])
  endturn --> input
  next -- "Battle over" --> finish(["Spoils & level-ups (or defeat/flee) -> return to gmMainRoutineRun"])
  classDef mainRoutine fill:#DDE3EC,stroke:#8FA0B8,color:#2E3C50
  classDef engine fill:#D2EEF3,stroke:#7FC3D0,color:#1E5966
  classDef request fill:#FBE7C6,stroke:#E0B46A,color:#7A5212
  class input,finish mainRoutine
  class sort,build,stage,impact,playback,endturn engine
  class next request
```

1. **Build (`battle_action.c`, `battle_targeting.c`):** `btActionRunBuild`
   decides everything uncertain up front, including weapon unleashes, target
   spread, critical hits, and dodges, because each animates differently.
2. **Stage (`battle_staging.c`):** `btStagingDispatchAction` runs the camera
   swing and the attacker's lunge or cast glow, installs `btPlaybackRun` on the
   tick pass, and launches the foreground **battle effect**.
3. **Impact and resolution (`battle_playback.c`, `battle_ability.c`):** At the
   impact tick, the battle effect signals `btPlaybackStart()`. `btPlaybackRun`
   then resolves each target via `btAbilityApplyToTarget` (applying HP and
   status math right away and queueing reactions via `btPlaybackPush`) and
   drains flinches, damage numbers, and log lines while the spell finishes
   animating.

## Decoupled battle effects and the playback queue

![Isaac casts Quake: rock pillars rise under Garet, Ivan, and Mia and sink again. Watch the targets flinch before the screen has stopped shaking.](https://alchemy.pascalpixel.com/abilities/quake.gif)

Watch the end of Quake above: the first target flinches while the ground is
still shaking. That overlap comes from the cleanest architectural boundary in
the battle engine:

- The **battle effect** (`battle_effect_*.c`) is foreground blocking C painting
  onto a **128×128 6-bit brightness canvas** with palette ramps and VBlank trail
  decay while looping on `sySynch(1)`. It knows nothing about damage.
- The **playback queue** (`battle_playback.c`) is a tick-pass event that knows
  nothing about rocks or fire.

They meet at one hand-off. At the exact impact frame (for Quake, **16 ticks
before its end**), the effect calls **`btPlaybackStart()`**. From that tick
onward, the playback event resolves each target and drains hit shakes, HP drops,
damage lines, and enemy dissolves concurrently while the spell fades out.

## Zoomed backgrounds, spoils, and link battles

![A battle in Goma Cave ends: watch the last enemy dissolve, experience and coins tally up, and the cave return where the party stood](https://alchemy.pascalpixel.com/guides/battle/won.gif)

- **Zoomed two-half backgrounds:** The battlefield is one flat backdrop on the
  GBA's single affine layer that zooms and slides smoothly via HBlank DMA as the
  camera swings between front and back monster poses. Units sit as sprites over
  it, and UI windows sit in front on a non-zooming layer.
- **End of battle:** Victory awards XP, coins, Djinn-kill bonuses, and random
  drops, running level-up windows inline. Defeat returns the party to the last
  Sanctum unless a cutscene set a custom loss destination.
- **Link battles:** Both GBAs seed `gmBattleRandom` identically and trade
  commands over the link cable so both consoles simulate the exact same turn
  deterministically.

## Code references

- **[Battle engine (`games/tbs/src/battle/`)](../../games/tbs/src/battle/README.md):**
  File map, turn, AI, action, staging, ability, and playback modules, weapon
  unleashes, zoomed backgrounds, spoils, auto-battle, and link battles.
- **[Battle effects (`games/tbs/src/battle_effect/`)](../../games/tbs/src/battle_effect/README.md):**
  The 128×128 brightness canvas, palette ramps, VBlank trail decay, assembly
  blitters, motes, and all 16 single-element summons.
