# Battle Engine (`games/tbs/src/battle/`)

`btRun` runs every fight in The Broken Seal — 380 enemy formations, Agility turn
sorting, two-phase enemy AI, the build → stage → resolve pipeline, the
concurrent playback queue, zoomed 2-half backgrounds, spoils, auto-battle, and
link-cable battles. For the conceptual architecture, see
[Battle & Effects](../../../../docs/tbs/battle.md).

## Spawning, turns, and enemy AI quirks

![A battle opens in The Broken Seal as a Lizard King, a Harridan, and two Stone Soldiers are announced before the command menu appears](https://alchemy.pascalpixel.com/guides/battle/opening.gif)

- **Formation spawning (`formations.c`, `battle_formation.c`,
  `battle_setup.c`):** 380 rows specify up to 5 enemy species with min/max spawn
  counts, hydrating each enemy into a `UNIT` from `EnemyDefinitions`.
- **Turns & two-phase AI (`battle_turn.c`, `battle_enemy_ai.c`):**
  Asleep/stunned party members receive placeholder actions so status messages
  print in Agility order. Enemies roll from weighted 8-move tables at turn start
  (kept only for guard or flee) and re-pick at execution time so they do not
  swing at a newly downed ally.
  - _Empty-item quirk:_ If an enemy rolls an item move while holding no items,
    it receives `ABILITY_CANT_USE` (`509`), which indexes inventory slot `509`
    (far past the 15-slot array). For enemy slots 0–2 that reads another enemy's
    empty inventory; for slots 3–4 (only Rat Fighters in Ape/Grub/Orc formations
    ever hit this), it reads past the enemy array (zeroes or a Claymore) and
    safely falls back to Defend.

## Weapon unleashes and 7-step ability resolution

![Isaac attacks and his Swift Sword unleashes Sonic Smash](https://alchemy.pascalpixel.com/guides/battle/unleash.gif)

`battle_action.c` and `battle_targeting.c` decide unleashes, area-of-effect
spread (`range` 1 = single target, fanning outward per step), dodges, and crits
up front before `battle_staging.c` launches the
[battle effect](../battle_effect/README.md).

`battle_ability.c` then resolves each target immediately in memory across 7
steps: (1) snapshot + distance falloff + elemental Power/Resist (Attack-kind
abilities fold in Attack vs. Defense, while Damage-kind abilities scale purely
from base power and elemental Power/Resist), (2) Djinni weakness-kill bonus &
hit check, (3) ally summoning, (4) special modifiers (Ground, Torch, Severe
Blow, Psy Drain), (5) primary damage or healing, (6) status/buffs/Break/revival,
and (7) 25% wake-on-damage, stat recalc, and Haunt recoil — queuing visual
reactions in `battle_playback_queue.c`.

## Concurrent playback queue

![Ivan casts Plasma at Garet, Isaac, and Mia while damage messages stream one target at a time via the playback queue](https://alchemy.pascalpixel.com/abilities/plasma.gif)

Once the battle effect calls `btPlaybackStart` (16 ticks before Quake's end, for
example), `battle_playback.c` drains queued flinches, HP drops, and damage lines
concurrently while the effect finishes drawing. Damage lines end in `!!!` for
the target's weakest element and `.` for its strongest.

## Zoomed backdrops and end of battle

![A random battle in Goma Cave pulled apart into its zoomed background layers and sprite layers](https://alchemy.pascalpixel.com/guides/battle/layers-3d.gif)

`battle_background.c` switches mid-frame between the upper and lower halves of
the 256×120 affine backdrop so the camera can zoom and orbit smoothly;
`battle_transition.c` runs the battle curtain and Venus Lighthouse storm intros.

![A random battle in Goma Cave ends and experience and coins are awarded](https://alchemy.pascalpixel.com/guides/battle/won.gif)

`battle_spoils.c` distributes XP, level-ups, coins, and random drops;
`battle_auto_battle.c` plays scripted/automatic turns; `battle_link.c` trades
parties and syncs `gmBattleRandom` once per turn over the link cable.

## File map

| File(s)                                                                                                                                 | Role                                                                                                    |
| --------------------------------------------------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------------------------- |
| [`battle.c`](battle.c)                                                                                                                  | Parent translation unit `#include`ing all `battle_*.c` parts in ROM order                               |
| `battle_run.c`, `battle_setup.c`, `battle_formation.c`, `battle_placement.c`, `battle_objects.c`                                        | Mode entry, formation spawning, slot layout, and battle scene objects                                   |
| `battle_turn.c`, `battle_turn_end.c`, `battle_enemy_ai.c`, `battle_debug.c`                                                             | Command collection, Agility sorting, end-of-turn regen/ailments/Djinn recovery, and enemy AI            |
| `battle_action.c`, `battle_targeting.c`, `battle_staging.c`, `battle_ability.c`, `battle_motion.c`, `battle_element_glow.c`             | Build, target spread, staging movement/glows, and 7-step combat resolution                              |
| `battle_playback_queue.c`, `battle_playback.c`                                                                                          | Queuing and concurrent per-tick playback of hit reactions, HP drops, and combat log lines               |
| `battle_background.c`, `battle_transition.c`, `battle_sprite.c`, `battle_sprite_slots.c`                                                | Zoomed 2-half affine backdrop, battle transitions, and unit sprite rendering                            |
| `battle_spoils.c`, `battle_auto_battle.c`, `battle_link.c`                                                                              | XP/coin/drop awards, scripted/auto turns, and link-cable sync                                           |
| `formations.c`, `ability_staging.c`, `battle_tables.c`, `battle_sprites.c`, `battle_unit_tables.c`, `debug_parameter_sets.c`, `stubs.s` | Lookup tables and module jump-table stubs (shared combat math lives in [`../game/`](../game/README.md)) |
