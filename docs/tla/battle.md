# Battle & Effects

Battle mode (`btRun`) runs every fight in Golden Sun: The Lost Age through one
turn-and-action pipeline decoupled from its 2D and 3D visual effects. Random
land and sea encounters, Mimics, bosses, and Battle Arena matches all scale The
Broken Seal's engine (`battle/`) to an 8-member roster, 660 formations,
multi-action enemies, and an IWRAM 3D software polygon rasterizer
(`battle_effect/`).

## Entering a battle, formations, and 8-member Switch

![A battle opens in the Kandorean Temple: watch the camera swing in as a Punch Ant, Giant Bat, and Wild Wolf are announced and the Fight menu opens](https://alchemy.pascalpixel.com/tla/guides/battle/opening.gif)

Random encounters, Mimics, and story scripts all trigger battle identically:
write a **[formation](glossary.md#unit-and-formation)** ID (`Formations`, **660
rows**) into `MainRoutineStateWork`, snapshot field actors into
`SnapshotObjects`, request `MODE_BATTLE`, and return to `gmMainRoutineRun`.

Formations spawn up to **6 screen slots** (large enemies occupy two slots) into
the same 332-byte `UNIT` struct as party members. Up to 4 heroes fight in the
front row while up to 4 wait in reserve: the **Switch** command swaps front and
back members mid-turn, and if the entire front row falls, living reserves
automatically enter to continue the fight.

## Turn loop, two-phase & multi-action AI, and the action pipeline

![One turn against a Wild Wolf, Punch Ant, and Giant Bat: watch Sheba and Felix fell the Giant Bat, Jenna defend, and the remaining enemies act in Agility order](https://alchemy.pascalpixel.com/tla/guides/battle/turn-order.gif)

Each turn collects commands (with select bosses and monsters acting multiple
times per turn), sorts by Agility and priority, and checks for victory or defeat
after every action. Just as in _The Broken Seal_, **enemies choose twice**: an
enemy's turn-start pick counts only for guarding or fleeing; otherwise the AI
picks again at execution time so it never wastes an attack on a target that just
fell.

```mermaid
%%{init: {"theme": "base", "themeVariables": {"lineColor": "#9AA3AE", "edgeLabelBackground": "#FFFFFF"}, "flowchart": {"curve": "basis", "padding": 12}}}%%
flowchart TD
  input(["Collect player commands (incl. Switch) & enemy guard/flee AI picks"]) --> sort(["Sort active fighters by Agility & priority"])
  sort --> build(["1. Build plan: btActionRunBuild (re-pick enemy target, roll unleashes & spread)"])
  build --> stage(["2. Stage action: btStagingDispatchAction (lunge/glow, install btPlaybackRun, launch 2D/3D effect)"])
  stage --> impact(["3. Impact hand-off: effect fires btPlaybackStart() while still animating"])
  impact --> playback(["4. Resolve & drain: btPlaybackRun calls btAbilityApplyToTarget per target & plays hit/HP/log queue"])
  playback --> next{"More actions & both sides alive?"}
  next -- "Yes" --> build
  next -- "Front row downed" --> reserve(["Swap in living reserve party members"])
  reserve --> input
  next -- "Turn over" --> endturn(["Regen, ailments, Djinn recovery"])
  endturn --> input
  next -- "Battle over" --> finish(["Spoils & level-ups (or defeat/flee) -> return to gmMainRoutineRun"])
  classDef mainRoutine fill:#DDE3EC,stroke:#8FA0B8,color:#2E3C50
  classDef mode fill:#D2EEF3,stroke:#7FC3D0,color:#1E5966
  classDef request fill:#FBE7C6,stroke:#E0B46A,color:#7A5212
  class input,finish mainRoutine
  class sort,build,stage,impact,playback,endturn,reserve mode
  class next request
```

1. **Build (`battle_action.c`):** `btActionRunBuild` decides final targets,
   dead-target redirection, spread decay, dodges, crits, and weapon unleashes up
   front.
2. **Stage (`battle_staging.c`):** `btStagingDispatchAction` animates camera
   motion, attacker movement, and cast glow, installs `btPlaybackRun` on the
   tick pass, and launches the foreground **battle effect**.
3. **Impact & resolution (`battle_playback.c`, `battle_ability.c`):** At the
   impact tick, the battle effect signals `btPlaybackStart()`. `btPlaybackRun`
   resolves each target via `btAbilityApplyToTarget` (applying HP/status math
   instantly and queueing reactions via `btPlaybackPush`) and drains flinches,
   damage numbers, and combat log entries concurrently while the effect
   finishes.

## Decoupled battle effects, the playback queue, and 3D models

![Felix casts Quake Sphere at Jenna, Sheba, and Piers. Watch the targets flinch while the rock pillars are still shaking the screen.](https://alchemy.pascalpixel.com/tla/abilities/quake-sphere.gif)

- **2D brightness canvas + 3D IWRAM rasterizer (`battle_effect/`):** Every
  battle effect is foreground blocking C painting onto a 128×128 6-bit
  brightness canvas (palette ramps, VBlank trail decay, blitters, particle
  motes) — and, new in TLA, **software-rasterized 3D polygon models**
  (`btRenderDrawModelList` in IWRAM) with perspective projection,
  textured/shaded faces, and depth sorting powering summons like Zagan,
  Coatlicue, Catastrophe, Charon, and Iris.
- **Concurrent playback queue (`battle_playback.c`):** At the impact frame, the
  battle effect calls **`btPlaybackStart()`**, releasing a tick-pass event that
  resolves targets and drains hit shakes, HP drops, damage lines, and enemy
  dissolves concurrently while the spell animation finishes.

## Zoomed backgrounds, spoils, and per-action link battles

![A random battle in the Kandorean Temple ends: watch the final enemy dissolve, experience and coins tally up, and the cave return where the party stood](https://alchemy.pascalpixel.com/tla/guides/battle/won.gif)

- **Zoomed 2-half backgrounds:** 82 battle backdrops scale smoothly on the GBA's
  single affine background layer via HBlank DMA as the camera orbits.
- **Spoils & link battles:** Victory distributes 100% XP to surviving front-row
  fighters and 50% to conscious reserves, plus coins and drops; link-cable
  Battle Arena matches sync deterministic `gmBattleRandom` turns per action
  across both consoles.

## Code references

- **[Battle engine (`games/tla/src/battle/`)](../../games/tla/src/battle/README.md)**
  — File map, 8-member Switch & reserve swap-in, multi-action enemy AI, weapon
  unleashes, action/staging/ability/playback modules, zoomed backgrounds,
  spoils, and link battles.
- **[Battle effects (`games/tla/src/battle_effect/`)](../../games/tla/src/battle_effect/README.md)**
  — 128×128 brightness canvas, blitters, motes, 29 summons (25 dedicated
  handlers), and TLA's IWRAM 3D software polygon rasterizer.
