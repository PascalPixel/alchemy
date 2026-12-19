# Battle Engine (`games/tbs/src/battle/`)

This page is a guide to the `games/tbs/src/battle/` folder of the Alchemy
project. The battle engine in it runs every turn-based fight in Golden Sun: The
Broken Seal, from spawning monster formations to awarding spoils at the end.

Inside this folder, `btRun` drives the entire combat loop. It sets up all 380
enemy formations, runs the two-phase enemy AI, and stages and resolves every
action in seven steps. It also streams hit reactions through the playback queue,
zooms the battle backdrop, and handles link-cable battles.

On screen, this is everything between the battle curtain sweeping in and the XP
screen closing. The sections below cover turns and AI quirks, ability
resolution, concurrent playback, backdrops and spoils, and a full file map. The
conceptual architecture is described in
[Battle & Effects](../../../../docs/tbs/battle.md).

## Spawning, turns, and enemy AI quirks

- **Formation spawning (`formations.c`, `battle_formation.c`,
  `battle_setup.c`):** 380 rows specify up to 5 enemy species with minimum and
  maximum spawn counts, hydrating each enemy into a `UNIT` from
  `EnemyDefinitions`.
- **Turns and two-phase AI (`battle_turn.c`, `battle_enemy_ai.c`):** Asleep or
  stunned party members receive placeholder actions so status messages print in
  Agility order. Enemies roll from weighted 8-move tables at turn start (kept
  only for guard or flee), then re-pick at execution time so that they do not
  attack a newly downed ally.
  - _Empty-item quirk:_ If an enemy rolls an item move while holding no items,
    it receives `ABILITY_CANT_USE` (`509`), which indexes inventory slot `509`,
    far past the 15-slot array. For enemy slots `0–2`, that reads another
    enemy's empty inventory. For slots `3–4` (only Rat Fighters in Ape, Grub,
    and Orc formations ever reach this), it reads past the enemy array (zeroes
    or a Claymore) and safely falls back to Defend.

## Weapon unleashes and 7-step ability resolution

![Isaac attacks and his Swift Sword unleashes Sonic Smash](https://alchemy.pascalpixel.com/guides/battle/unleash.gif)

`btActionRunBuild` (`battle_action.c`, `battle_targeting.c`) pre-rolls
unleashes, area-of-effect spread (`range` 1 is a single target, fanning outward
per step), dodges, and crits. Then `btStagingDispatchAction`
(`battle_staging.c`) installs `btPlaybackRun` and launches the
[battle effect](../battle_effect/README.md).

Once the effect calls `btPlaybackStart()`, `btPlaybackRun` invokes
`btAbilityApplyToTarget` (`battle_ability.c`) per target across seven steps,
queuing reactions in `battle_playback_queue.c`:

1. Snapshot state, distance falloff, and elemental Power and Resist. Attack-kind
   abilities fold in Attack vs. Defense, while Damage-kind abilities scale
   purely from base power and elemental Power and Resist.
2. Djinni weakness-kill bonus and hit check.
3. Ally summoning.
4. Special modifiers (Ground, Torch, Severe Blow, Psy Drain).
5. Primary damage or healing.
6. Status ailments, buffs, Break, and revival.
7. 25% wake-on-damage, stat recalculation, and Haunt recoil.

## Concurrent playback queue

![Ivan casts Plasma at Garet, Isaac, and Mia: watch damage messages stream one target at a time while lightning stays on screen](https://alchemy.pascalpixel.com/abilities/plasma.gif)

`battle_playback.c` drains queued flinches, HP drops, and damage lines tick by
tick while the battle effect finishes drawing. For Quake, `btPlaybackStart`
fires 16 ticks before the animation ends. Damage lines end in `!!!` for the
target's weakest element and `.` for its strongest.

## Zoomed backdrops, spoils, and link battles

![A random battle in Goma Cave pulled apart into its zoomed background layers and sprite layers](https://alchemy.pascalpixel.com/guides/battle/layers-3d.gif)

`battle_background.c` switches mid-frame between the upper and lower halves of
the 256×120 affine backdrop so the camera can zoom and orbit smoothly.
`battle_transition.c` runs the battle curtain and Venus Lighthouse storm intros.
After a win, `battle_spoils.c` distributes XP, level-ups, coins, and drops. For
special fights, `battle_auto_battle.c` plays scripted and automatic turns, and
`battle_link.c` trades parties and syncs `gmBattleRandom` once per turn over the
link cable.

## File map

| File(s)                                                                                                                                 | Role                                                                                                    |
| --------------------------------------------------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------------------------- |
| `battle_internal.h`                                                                                                                     | State and constants used across turns, actions and battle presentation                                  |
| `battle/staging.h` in `games/common/`                                                                                                   | Camera angles, blending and cast modes shared by both games                                             |
| `battle_run.c`, `battle_setup.c`, `battle_formation.c`, `battle_placement.c`, `battle_objects.c`                                        | Engine entry, formation spawning, slot layout, and battle scene objects                                 |
| `battle_turn.c`, `battle_turn_end.c`, `battle_enemy_ai.c`, `battle_debug.c`                                                             | Command collection, Agility sorting, end-of-turn regen, ailments, Djinn recovery, and enemy AI          |
| `battle_action.c`, `battle_targeting.c`, `battle_staging.c`, `battle_ability.c`, `battle_motion.c`, `battle_element_glow.c`             | Action building, target spread, staging movement and glows, and 7-step combat resolution                |
| `battle_playback_queue.c`, `battle_playback.c`                                                                                          | Queuing and concurrent per-tick playback of hit reactions, HP drops, and combat log lines               |
| `battle_background.c`, `battle_transition.c`, `battle_sprite.c`, `battle_sprite_slots.c`                                                | Zoomed 2-half affine backdrop, battle transitions, and unit sprite rendering                            |
| `battle_spoils.c`, `battle_auto_battle.c`, `battle_link.c`                                                                              | XP, coin, and drop awards, scripted and automatic turns, and link-cable sync                            |
| `formations.c`, `ability_staging.c`, `battle_tables.c`, `battle_sprites.c`, `battle_unit_tables.c`, `debug_parameter_sets.c`, `stubs.s` | Lookup tables and module jump-table stubs (shared combat math lives in [`../game/`](../game/README.md)) |
