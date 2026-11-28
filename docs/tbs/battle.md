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

## Turn loop and the three-step action pipeline

![One turn against a Lizard King, a Harridan, and two Stone Soldiers: Ivan, Isaac, Garet, and Mia execute their chosen commands in Agility order](https://alchemy.pascalpixel.com/guides/battle/turn-order.gif)

Each turn follows a fixed loop:

```mermaid
%%{init: {"theme": "base", "themeVariables": {"lineColor": "#9AA3AE", "edgeLabelBackground": "#FFFFFF"}, "flowchart": {"curve": "basis", "padding": 12}}}%%
flowchart TD
  input(["Collect player commands & enemy AI picks"]) --> sort(["Sort active fighters by Agility & priority"])
  sort --> build(["1. Build action (target list & modifiers)"])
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

1. **Build (`battle_action.c`):** Resolves the final target set (handling
   dead-target retargeting, area-of-effect spread, and equipment unleashes).
2. **Stage (`battle_staging.c`):** Handles visual presentation — camera swing,
   attacker lunge, cast glow, announcement text, and launching the ability's
   **battle effect**.
3. **Resolve (`battle_resolve.c`):** Computes damage, healing, ailments, and
   deaths using shared `game/` math, pushing visual hit reactions onto the
   **playback queue**.

## Decoupled battle effects and the playback queue

The cleanest architectural boundary in battle mode separates **visual spell
animations** from **combat outcomes**:

- A **battle effect** (`battle_effect_*.c`) is a blocking C routine painting
  flashes, projectiles, motes, and summons onto a **128×128 6-bit brightness
  canvas** (rendered via palette ramps and VBlank trail decay) while calling
  `sySynch(1)`. At the exact impact frame, it calls **`btPlaybackStart()`**.
- The **playback queue** (`battle_playback.c`) is a tick-pass event that knows
  nothing about Quake or Judgment. Once released by `btPlaybackStart()`, it
  drains queued reactions concurrently — shaking targets, dropping HP bars,
  printing damage numbers, and dissolving defeated enemies — while the spell
  animation finishes fading out.

## Zoomed backgrounds, spoils, and link battles

- **Zoomed 2-half backgrounds:** Battle backdrops render across two halves
  positioned and scaled smoothly via HBlank DMA as the orbiting camera swings
  between front and back monster poses.
- **End of battle:** Victory awards XP, coins, Djinn-kill bonuses, and random
  drops, running level-up windows inline; defeat returns the party to the last
  Sanctum (unless a cutscene set a custom loss destination).
- **Link battles:** Both GBAs seed `gmBattleRandom` identically and trade
  commands over the link cable so both consoles simulate the exact same turn
  deterministically.

## Code references

- **[Battle engine (`games/tbs/src/battle/`)](../../games/tbs/src/battle/README.md)**
  — File map, turn/AI/action/staging/resolve/playback modules, background
  renderer, spoils, auto-battle, and link battles.
- **[Battle effects (`games/tbs/src/battle_effect/`)](../../games/tbs/src/battle_effect/README.md)**
  — 128×128 brightness canvas, palette ramps, VBlank trail decay, assembly
  blitters, motes, and all 16 single-element summons.
