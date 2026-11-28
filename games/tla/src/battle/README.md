# Battle Engine (`games/tla/src/battle/`)

Code reference for The Lost Age's battle mode (`btRun`): 660 enemy formations,
8-member Switch and reserve swap-in, multi-action enemy AI, action
building/staging/resolution, the concurrent playback queue, zoomed 2-half
backgrounds, spoils, auto-battle, and per-action link battles. For the
conceptual flow, see [Battle & Effects](../../../../docs/tla/battle.md).

## Key TLA combat behaviors

![A battle opens in the Kandorean Temple as a Punch Ant, Giant Bat, and Wild Wolf are announced](https://alchemy.pascalpixel.com/tla/guides/battle/opening.gif)

![Felix attacks a copy of Sheba and his Gaia Blade unleashes Titan Blade](https://alchemy.pascalpixel.com/tla/guides/battle/unleash.gif)

![Sheba casts Plasma at Jenna, Felix, and Piers as damage lines stream one target at a time](https://alchemy.pascalpixel.com/tla/abilities/plasma.gif)

- **660 formations (`formations.c`):** `btFormationBuildEnemyList` spawns up to
  5 species across 6 screen slots (large enemies take 2). With its
  level-matching trigger flag set, TLA ignores the requested formation ID, picks
  one near the party's average level, and scales enemy levels by the difference.
- **8-member Switch & reserves (`mnBattleCollectPartyCommands`,
  `btPartySwapInReserves`):** First 4 fight, up to 4 wait in reserve; **Switch**
  swaps members mid-turn (`B` undoes the last switch). When the front row falls,
  living reserves step in at the next turn (link battles are 3 vs. 3 with no
  reserves).
- **Multi-action AI (`btAIChooseAction`):** Enemies pick from weighted 8-move
  tables and can act multiple times per turn (each subsequent action slightly
  slower), sorted by `btActionOrderSort`.
- **Pipeline:** `btActionRunBuild` → `btStagingDispatchAction` (launches
  [battle effect](../battle_effect/README.md)) → `btAbilityApplyToTarget`
  (pushes reactions via `btPlaybackPush`, drained concurrently by
  `btPlaybackRun` after `btPlaybackStart`). Damage lines end in `!!!` for
  weakest element and `.` for strongest.
- **Zoomed backdrop, spoils & link sync:** `btCameraSetRange` /
  `btBackgroundShowZoomedPage` switch the upper/lower halves of the 256×120
  backdrop mid-frame. `btAwardSpoils` gives 100% XP to surviving front-line
  members and 50% to conscious reserves. `btLinkBattleSyncTurn` handshakes after
  every **action** in link battles.

## File map

![A random battle in the Kandorean Temple caves pulled apart into its background and sprite layers](https://alchemy.pascalpixel.com/tla/guides/battle/layers-3d.gif)

![A random battle in the Kandorean Temple ends as the final enemy falls and experience and coins are handed out](https://alchemy.pascalpixel.com/tla/guides/battle/won.gif)

[`battle.c`](battle.c) (`battle_internal.h`) `#include`s all `battle_*.c` parts
in ROM order (`battle_run.c`, `battle_setup.c`, `battle_formation.c`,
`battle_turn.c`, `battle_enemy_ai.c`, `battle_action.c`, `battle_staging.c`,
`battle_ability.c`, `battle_playback.c`, `battle_spoils.c`,
`battle_transition.c`, `battle_auto_battle.c`, `battle_link.c`,
`battle_strongest_unit.c`, plus `model_*.s` and `color_scale_*.s`), paired with
lookup tables (`formations.c`, `ability_staging.c`, `battle_tables.c`,
`battle_sprites.c`, `scripted_battle_units.c`, `debug_parameter_sets.c`),
`transition/curtain*.png`, and `stubs.s`. Combat math lives in
[Game logic & tables](../game/README.md).
