# Battle Engine (`games/tla/src/battle/`)

This page is a guide to the `games/tla/src/battle/` folder of the Alchemy
project. Its code runs the turn-based combat engine behind every fight in Golden
Sun: The Lost Age.

When Felix's party meets a random encounter on land or at sea, faces a boss, or
enters the Battle Arena, `btRun` takes over the screen. Compared with The Broken
Seal, this engine expands to 660 enemy formations, an eight-member party with
mid-turn Switch and reserve swap-ins, multi-action enemy AI, and per-action link
battle syncing.

The sections below cover formation spawning, command collection, action staging,
the concurrent playback queue, and post-battle spoils, followed by a file map of
the whole module. The conceptual flow is described in
[Battle & Effects](../../../../docs/tla/battle.md).

## Formations, 8-member Switch, and multi-action AI

- **660 formations (`formations.c`, `battle_formation.c`):**
  `btFormationBuildEnemyList` spawns up to 5 species across 6 screen slots
  (large enemies take 2). When TLA's level-matching trigger flag is set, the
  battle ignores the requested formation ID, picks a formation near the party's
  average level, and shifts enemy levels by the difference.
- **8-member Switch and reserves (`mnBattleCollectPartyCommands`,
  `btPartySwapInReserves`):** The first 4 roster members fight while up to 4
  wait in reserve. **Switch** swaps front and back members mid-turn, and
  pressing `B` on the party row undoes the last switch. When the front row
  falls, living reserves step in at the next turn. Link battles stay 3 vs. 3
  with no reserves.
- **Turn order and multi-action AI (`btGatherActions`, `btAIChooseAction`,
  `btActionOrderSort`):** Enemies draw from weighted 8-move tables and may act
  multiple times per turn, with each follow-up action running slightly slower.
  Stunned or sleeping allies receive placeholder actions so status messages
  print in Agility order.

## Staging, unleashes, and Attack vs. Damage kinds

![Felix attacks a copy of Sheba and his Gaia Blade unleashes Titan Blade](https://alchemy.pascalpixel.com/tla/guides/battle/unleash.gif)

`btActionRunBuild` (`battle_action.c`) turns the chosen command into a single
ability ID, a target list, and pre-rolled unleash or miss outcomes.
`btStagingDispatchAction` (`battle_staging.c`) then runs actor movement and
glows, installs `btPlaybackRun`, and launches the
[battle effect](../battle_effect/README.md) from
[`ability_staging.c`](ability_staging.c).

In `btAbilityApplyToTarget` (`battle_ability.c`), **Attack-kind** abilities fold
in Attack against Defense. **Damage-kind** abilities scale only from elemental
Power against target Resistance, ending the damage line in `!!!` for the
target's weakest element and `.` for its strongest.

## Concurrent playback queue

![Sheba casts Plasma at Jenna, Felix, and Piers: watch damage lines stream one target at a time while lightning stays on screen](https://alchemy.pascalpixel.com/tla/abilities/plasma.gif)

Once the visual effect fires `btPlaybackStart()`, `btPlaybackRun`
(`battle_playback.c`) resolves each target through `btAbilityApplyToTarget` and
queues reactions with `btPlaybackPush`. Flinches, damage numbers, and text lines
then drain concurrently while the visual effect finishes animating. After that,
`btUnitProcessActionEnd` settles per-action state and `btProcessTurnEnd` counts
down buffs and statuses.

## Zoomed backdrops, spoils, and per-action link battles

![A random battle in the Kandorean Temple caves pulled apart into its background and sprite layers](https://alchemy.pascalpixel.com/tla/guides/battle/layers-3d.gif)

`btCameraSetRange` and `btBackgroundShowZoomedPage` switch the upper and lower
halves of the 256×120 affine backdrop mid-frame. At victory, `btAwardSpoils`
awards **100% XP** to surviving front-line fighters and **50% XP** to conscious
reserves.

Elsewhere in the module, `btTransitionRun` drives curtain and mosaic openings,
and `btAutoBattle*` handles automatic turns. In multiplayer fights,
`btLinkBattleSyncTurn` handshakes after every **action** so both GBAs keep
identical `gmBattleRandom` rolls.

## File map

| File(s)                                                                                                                                    | Role                                                                                       |
| ------------------------------------------------------------------------------------------------------------------------------------------ | ------------------------------------------------------------------------------------------ |
| `battle_internal.h`                                                                                                                        | State and constants used across turns, actions and battle presentation                     |
| `battle/staging.h` in `games/common/`                                                                                                      | Camera angles, blending and cast modes shared by both games                                |
| `battle_run.c`, `battle_setup.c`, `battle_formation.c`, `battle_targeting.c`                                                               | Engine entry, formation spawning, level-matching setup, and target selection               |
| `battle_turn.c`, `battle_enemy_ai.c`                                                                                                       | 8-member command collection, Agility sorting, turn-end recovery, and multi-action enemy AI |
| `battle_action.c`, `battle_staging.c`, `battle_ability.c`, `battle_playback.c`                                                             | Build, staging, target resolution, and concurrent playback queue                           |
| `battle_transition.c`, `battle_spoils.c`, `battle_auto_battle.c`, `battle_link.c`                                                          | Transitions, 100% and 50% XP spoils, auto-battle, and per-action link sync                 |
| `background_decode.s`, [`games/common/engine/background_decode.inc`](../../../common/engine/background_decode.inc), `color_scale.s`, `transition/curtain*.png` | Battle background decoder, colour-scale helpers, and battle curtain graphics |
| `formations.c`, `ability_staging.c`, `battle_tables.c`, `battle_sprites.c`, `scripted_battle_units.c`, `debug_parameter_sets.c`, `stubs.s` | Lookup tables and jump-table stubs (combat math lives in [`../game/`](../game/README.md))  |
