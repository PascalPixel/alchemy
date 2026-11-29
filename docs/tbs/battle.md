# Battle & Effects

Battle mode (`btRun` in `battle/`) runs every fight in Golden Sun: The Broken
Seal — random encounters, Mimics, story bosses, Colosso, and link-cable Battle
Arena matches — through one clean turn-and-action pipeline decoupled from its
visual spell effects (`battle_effect/`).

## Entering a battle and spawning formations

![Isaac walks through Goma Cave until a random battle starts, wins the battle, and returns to the same spot in the cave](https://alchemy.pascalpixel.com/guides/overworld/battle-return.gif)

Random encounters, Mimics, and cutscene scripts all start a battle identically:
write a **[formation](glossary.md#unit-and-formation)** ID (`Formations`, **380
rows**) into `MainRoutineStateWork`, snapshot field actors, request
`MODE_BATTLE`, and return to `gmMainRoutineRun`.

Each formation specifies up to 5 enemy species with min/max spawn counts (up to
**5 screen slots**; giant bosses occupy two slots). Spawned enemies instantiate
into the same 332-byte `UNIT` struct as party members
([RPG Data & Rules](rpg-data.md#unified-unit-records-and-from-scratch-stat-recalculation)).

## Turn loop, two-phase enemy AI, and the three-step action pipeline

![One turn against a Lizard King, a Harridan, and two Stone Soldiers: Ivan, Isaac, Garet, and Mia execute their chosen commands in Agility order](https://alchemy.pascalpixel.com/guides/battle/turn-order.gif)

Each turn collects commands, sorts active fighters by Agility and priority, and
checks for victory or defeat after every single action so a fight can end
mid-turn.

One subtle design choice is easy to miss: **enemies choose twice.** An enemy's
turn-start pick counts only if it decides to guard or flee (which must take
effect before the first blow). Otherwise, the AI picks again right at execution
time — so an enemy never wastes an attack on a party member who just went down
earlier in the turn.

```mermaid
%%{init: {"theme": "base", "themeVariables": {"lineColor": "#9AA3AE", "edgeLabelBackground": "#FFFFFF"}, "flowchart": {"curve": "basis", "padding": 12}}}%%
flowchart TD
  input(["Collect player commands & enemy guard/flee AI picks"]) --> sort(["Sort active fighters by Agility & priority"])
  sort --> build(["1. Build action (enemy re-picks live target; roll unleashes & spread)"])
  build --> stage(["2. Stage action (movement, glow, launch battle effect)"])
  stage --> resolve(["3. Resolve math & push hit/HP/log events to playback queue"])
  resolve --> next{"More actions & both sides alive?"}
  next -- "Yes" --> build
  next -- "Turn over" --> endturn(["Regen, poison/ailments, Djinn recovery"])
  endturn --> input
  next -- "Battle over" --> finish(["Spoils & level-ups (or defeat/flee) -> return to gmMainRoutineRun"])
  classDef mainRoutine fill:#DDE3EC,stroke:#8FA0B8,color:#2E3C50
  classDef mode fill:#D2EEF3,stroke:#7FC3D0,color:#1E5966
  classDef request fill:#FBE7C6,stroke:#E0B46A,color:#7A5212
  class input,finish mainRoutine
  class sort,build,stage,resolve,endturn mode
  class next request
```

1. **Build (`battle_action.c`, `battle_targeting.c`):** Decides everything
   uncertain up front — weapon unleashes, area-of-effect target spread, critical
   hits, and dodges — because each animates differently.
2. **Stage (`battle_staging.c`):** Handles visual presentation — camera swing,
   attacker lunge, cast glow, announcement text, and launching the ability's
   **battle effect**.
3. **Resolve (`battle_ability.c`):** Applies damage, healing, ailments, and
   deaths target by target in memory, pushing visual reactions onto the
   **playback queue**.

## Decoupled battle effects and the playback queue

![Isaac casts Quake: rock pillars rise under Garet, Ivan, and Mia and sink again. Watch the targets flinch before the screen has stopped shaking.](https://alchemy.pascalpixel.com/abilities/quake.gif)

Watch the end of Quake above: the first target flinches while the ground is
still shaking. That overlap comes from the cleanest architectural boundary in
battle mode:

- The **battle effect** (`battle_effect_*.c`) is foreground blocking C painting
  onto a **128×128 6-bit brightness canvas** (using palette ramps and VBlank
  trail decay) while looping on `sySynch(1)`. It knows nothing about damage.
- The **playback queue** (`battle_playback.c`) is a tick-pass event that knows
  nothing about rocks or fire.

They meet at one hand-off: at the exact impact frame (for Quake, **16 ticks
before its end**), the effect calls **`btPlaybackStart()`**. From that tick
onward, the playback event drains queued reactions concurrently — shaking
targets, dropping HP bars, printing damage numbers, and dissolving defeated
enemies — while the spell animation finishes fading out.

## Zoomed backgrounds, spoils, and link battles

- **Zoomed 2-half backgrounds:** The battlefield is one flat backdrop on the
  GBA's single affine layer that can zoom and slide smoothly via HBlank DMA as
  the camera swings between front and back monster poses; units are sprites over
  it and UI windows sit in front on a non-zooming layer.
- **End of battle:** Victory awards XP, coins, Djinn-kill bonuses, and random
  drops, running level-up windows inline; defeat returns the party to the last
  Sanctum (unless a cutscene set a custom loss destination).
- **Link battles:** Both GBAs seed `gmBattleRandom` identically and trade
  commands over the link cable so both consoles simulate the exact same turn
  deterministically.

## Code references

- **[Battle engine (`games/tbs/src/battle/`)](../../games/tbs/src/battle/README.md)**
  — File map, turn/AI/action/staging/ability/playback modules, background
  renderer, spoils, auto-battle, and link battles.
- **[Battle effects (`games/tbs/src/battle_effect/`)](../../games/tbs/src/battle_effect/README.md)**
  — 128×128 brightness canvas, palette ramps, VBlank trail decay, assembly
  blitters, motes, and all 16 single-element summons.
