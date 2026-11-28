# Battle & Effects

Battle mode (`btRun` in `battle/`) runs every fight in Golden Sun: The Lost Age
— random land/sea encounters, Mimics, bosses, and Battle Arena matches — scaling
The Broken Seal's turn-and-action pipeline up to an **8-member party** (4 active
front line + 4 reserves), **660 formations**, multi-action enemies, and an
**IWRAM 3D software-rasterized polygon engine** for summons and spells
(`battle_effect/`).

## Entering a battle, formations, and 8-member Switch

![Felix walks through a cave of the Kandorean Temple until a random battle with an Angle Worm starts, wins, and returns to the cave](https://alchemy.pascalpixel.com/tla/guides/overworld/battle-return.gif)

Random encounters, Mimics, and story scripts all trigger battle the same way:
write a **[formation](glossary.md#unit-and-formation)** ID (`Formations`, **660
rows**) into `MainRoutineStateWork`, snapshot field actors into
`SnapshotObjects`, request `MODE_BATTLE`, and return to `gmMainRoutineRun`.

Formations spawn up to **6 screen slots** (large enemies occupy two slots) into
the same 332-byte `UNIT` struct as party members. Up to 4 heroes fight in the
front row while up to 4 wait in reserve: the **Switch** command swaps front and
back members mid-turn, and if the entire front row falls, living reserves
automatically enter to continue the fight.

## Turn loop and the three-step action pipeline

![One turn against a Wild Wolf, Punch Ant, and Giant Bat: Sheba and Felix fell the Giant Bat, Jenna defends, and the remaining enemies act in Agility order](https://alchemy.pascalpixel.com/tla/guides/battle/turn-order.gif)

Each turn collects commands (with select bosses and monsters allowed multiple
actions per turn), sorts by Agility and priority, and runs every action through
three stages:

```mermaid
%%{init: {"theme": "base", "themeVariables": {"lineColor": "#9AA3AE", "edgeLabelBackground": "#FFFFFF"}, "flowchart": {"curve": "basis", "padding": 12}}}%%
flowchart TD
  input(["Collect player commands (incl. Switch) & multi-action enemy AI"]) --> sort(["Sort active fighters by Agility & priority"])
  sort --> build(["1. Build action (targets, AoE spread, unleashes)"])
  build --> stage(["2. Stage action (movement, glow, launch 2D/3D battle effect)"])
  stage --> resolve(["3. Resolve math & push hit/HP/log events to playback queue"])
  resolve --> next{"More actions & both sides alive?"}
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
  class sort,build,stage,resolve,endturn,reserve mode
  class next request
```

1. **Build (`battle_action.c`):** Resolves final targets, dead-target
   redirection, spread decay, and weapon unleashes.
2. **Stage (`battle_staging.c`):** Animates camera motion, attacker movement,
   cast glow, announcement text, and launches the ability's **battle effect**.
3. **Resolve (`battle_resolve.c`):** Runs combat math and pushes hit reactions,
   HP bar drops, and combat log entries onto the **playback queue**.

## Decoupled battle effects, the playback queue, and 3D models

- **2D brightness canvas + 3D IWRAM rasterizer (`battle_effect/`):** Every
  battle effect is a blocking C routine painting onto a 128×128 6-bit brightness
  canvas (palette ramps, VBlank trail decay, blitters, particle motes) — and,
  new in TLA, **software-rasterized 3D polygon models** (`btRenderDrawModelList`
  in IWRAM) with perspective projection, textured/shaded faces, and depth
  sorting powering summons like Zagan, Catastrophe, Charon, and Iris.
- **Concurrent playback queue (`battle_playback.c`):** At the impact frame, the
  battle effect calls **`btPlaybackStart()`**, releasing a tick-pass event that
  shakes targets, drops HP bars, prints damage lines, and dissolves defeated
  enemies concurrently while the spell effect finishes.

## Zoomed backgrounds, spoils, and per-action link battles

- **Zoomed 2-half backgrounds:** 82 battle backdrops scale smoothly via HBlank
  DMA across the orbiting battle camera.
- **Spoils & link battles:** Victory distributes XP, coins, Djinn-kill bonuses,
  and drops across the active roster; link-cable Battle Arena matches sync
  deterministic `gmBattleRandom` turns per action across both consoles.

## Code references

- **[Battle engine (`games/tla/src/battle/`)](../../games/tla/src/battle/README.md)**
  — File map, 8-member Switch & reserve swap-in, multi-action enemy AI,
  action/staging/resolve/playback modules, backgrounds, spoils, and link
  battles.
- **[Battle effects (`games/tla/src/battle_effect/`)](../../games/tla/src/battle_effect/README.md)**
  — 128×128 brightness canvas, blitters, motes, 29 summons (25 dedicated
  handlers), and TLA's IWRAM 3D software polygon rasterizer.
