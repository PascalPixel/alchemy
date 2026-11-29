# Battle Engine (`games/tla/src/battle/`)

One fight in The Lost Age — from its opening curtain and 660 enemy formations
through 8-member Switch commands, multi-action enemy AI, concurrent playback,
and victory spoils — runs inside `btRun` in this folder. For the conceptual
flow, see [Battle & Effects](../../../../docs/tla/battle.md).

## Formations and battle start

![A battle opens in the Kandorean Temple as a Punch Ant, Giant Bat, and Wild Wolf are announced](https://alchemy.pascalpixel.com/tla/guides/battle/opening.gif)

`btRun` starts from a single formation ID in `Formations`
([`formations.c`](formations.c), 660 entries). `btFormationBuildEnemyList`
spawns up to 5 species across 6 screen slots (large enemies take 2). When TLA's
level-matching trigger flag is set, the battle ignores the requested formation
ID, chooses a formation near the party's average level, and shifts enemy levels
by the difference.

## Turns, 8-member Switch, and multi-action AI

![One turn in the Kandorean Temple: Sheba and Felix fell the Giant Bat, Jenna defends, and the remaining enemies strike](https://alchemy.pascalpixel.com/tla/guides/battle/turn-order.gif)

- **8-member party & Switch (`mnBattleCollectPartyCommands`,
  `btPartySwapInReserves`):** The first 4 members in roster order fight while up
  to 4 wait in reserve. Choosing **Switch** swaps front and back members
  mid-turn (`B` on the party row undoes the last switch). If the entire front
  row falls, living reserves step in at the start of the next turn (link battles
  are 3 vs. 3 with no reserves).
- **Turn order & multi-action AI (`btGatherActions`, `btAIChooseAction`,
  `btActionOrderSort`):** Enemies draw from weighted 8-move tables and may act
  multiple times per turn, each subsequent action slightly slower. Priority
  sorts by Agility (plus small luck jitter for allies, or priority overrides for
  guarding Djinn). Stunned or sleeping allies still receive blank actions so the
  turn explains why they skipped.

## Staging, unleashes, and Attack vs. Damage kinds

![Felix attacks a copy of Sheba and his Gaia Blade unleashes Titan Blade](https://alchemy.pascalpixel.com/tla/guides/battle/unleash.gif)

Just before a unit acts, `btActionRunBuild` resolves the command (ordinary
attack, weapon unleash, Psynergy, item, Djinni, summon) into a single ability
ID, target list, and staging rule from [`ability_staging.c`](ability_staging.c).
`btStagingDispatchAction` then choreographs the leap, glow, or summon fade-out
and triggers the [battle effect](../battle_effect/README.md) at the exact impact
frame. In `btAbilityApplyToTarget`, **Attack-kind** abilities add power onto a
physical strike (using Attack), while **Damage-kind** abilities scale purely by
elemental Power vs. target Resistance (ending the damage line in `!!!` for the
target's weakest element and `.` for its strongest).

## Decoupled resolution and the playback queue

![Sheba casts Plasma at Jenna, Felix, and Piers as damage lines stream one target at a time](https://alchemy.pascalpixel.com/tla/abilities/plasma.gif)

Damage math finishes in a single tick inside `btAbilityApplyToTarget` and pushes
reactions onto the playback queue (`btPlaybackPush`). Once the visual effect
fires `btPlaybackStart`, `btPlaybackRun` drains flinches, damage numbers, and
text lines tick by tick while lightning and sparks keep animating on screen.
`btUnitProcessActionEnd` settles per-action state and `btProcessTurnEnd` counts
down buffs and statuses.

## Zoomed two-half backdrops

![A random battle in the Kandorean Temple caves pulled apart into its background and sprite layers](https://alchemy.pascalpixel.com/tla/guides/battle/layers-3d.gif)

The 256×120 backdrop sits on a zoomable affine layer split into upper and lower
halves switched mid-frame — `btCameraSetRange` computes the split scanline each
tick and `btBackgroundShowZoomedPage` arms it.

## Spoils, auto-battle, and link battles

![A random battle in the Kandorean Temple ends as the final enemy falls and experience and coins are handed out](https://alchemy.pascalpixel.com/tla/guides/battle/won.gif)

`btAwardSpoils` awards **100% XP** to surviving front-line members and **50%
XP** to conscious reserves, followed by coins, drops, and level-up prompts.
`btAutoBattleBuildActions` / `btAutoBattleRunAction` drive unprompted turns,
`btTransitionRun` runs tile-curtain/mosaic transitions, and
`btLinkBattleSyncTurn` handshakes after every **action** so both GBAs keep
identical battle RNG rolls.

## File map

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
