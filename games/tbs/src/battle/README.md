# Battle Engine (`games/tbs/src/battle/`)

Code reference for The Broken Seal's battle mode (`btRun`): 380 formations, turn
ordering, enemy AI, the build → stage → resolve pipeline, the concurrent
playback queue, zoomed battle backgrounds, spoils, auto-battle, and link-cable
battles. For the conceptual architecture, see
[Battle & Effects](../../../../docs/tbs/battle.md).

## Action resolution and combat quirks

![A battle opens in The Broken Seal as a Lizard King, a Harridan, and two Stone Soldiers are announced before the command menu appears](https://alchemy.pascalpixel.com/guides/battle/opening.gif)

![Isaac attacks and his Swift Sword unleashes Sonic Smash](https://alchemy.pascalpixel.com/guides/battle/unleash.gif)

![Ivan casts Plasma at Garet, Isaac, and Mia while damage messages stream one target at a time via the playback queue](https://alchemy.pascalpixel.com/abilities/plasma.gif)

- **Formation spawning (`formations.c`, `battle_formation.c`,
  `battle_setup.c`):** 380 formation rows specify up to 5 species with min/max
  spawn counts, hydrating enemies into `UNIT` structs from `EnemyDefinitions`.
- **Turns & AI (`battle_turn.c`, `battle_enemy_ai.c`):** Asleep/stunned members
  receive placeholder actions so their status messages print in Agility order.
  Enemies roll from weighted 8-move tables.
  - _Empty-item quirk:_ If an enemy rolls an item move while holding no items,
    it receives `ABILITY_CANT_USE` (`509`), which indexes inventory slot `509`
    (past the 15-slot array). For enemy slots 0–2 that lands in another enemy's
    empty inventory; for slots 3–4 (only Rat Fighters in Ape/Grub/Orc formations
    ever hit this), it reads past the enemy array and safely falls back to
    Defend.
- **7-step ability resolution (`battle_ability.c`):** Resolves each target
  immediately in memory (1. snapshot + distance falloff + elemental Power/Resist
  → 2. Djinni weakness-kill bonus & hit check → 3. ally summoning → 4. special
  modifiers like Ground/Torch/Severe Blow/Psy Drain → 5. primary damage/healing
  → 6. status/buffs/Break/revival → 7. 25% wake-on-damage, stat recalc, Haunt
  recoil), pushing reactions into `battle_playback_queue.c`.
- **Playback cue (`battle_playback.c`):** Drained by a tick-pass event once the
  [battle effect](../battle_effect/README.md) calls `btPlaybackStart`. Damage
  lines end in `!!!` for the target's weakest element and `.` for its strongest.

## File map

![A random battle in Goma Cave pulled apart into its background layers and sprite layers](https://alchemy.pascalpixel.com/guides/battle/layers-3d.gif)

![A random battle in Goma Cave ends and experience and coins are awarded](https://alchemy.pascalpixel.com/guides/battle/won.gif)

| File(s)                                                                                                                                 | Role                                                                                                         |
| --------------------------------------------------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------------------------------ |
| [`battle.c`](battle.c)                                                                                                                  | Parent translation unit `#include`ing all `battle_*.c` parts in ROM order                                    |
| `battle_formation.c`, `battle_setup.c`, `battle_turn.c`, `battle_enemy_ai.c`                                                            | Spawning, command input, AI picks, and Agility sorting                                                       |
| `battle_action.c`, `battle_targeting.c`, `battle_staging.c`, `battle_ability.c`                                                         | Build, spread/target resolution, staging presentation, and 7-step combat math                                |
| `battle_playback_queue.c`, `battle_playback.c`                                                                                          | Queuing and concurrent per-tick playback of hit reactions, HP drops, and messages                            |
| `battle_background.c`, `battle_transition.c`                                                                                            | Zoomed 2-half affine backdrop renderer (mid-frame switch) and battle curtain / Venus Lighthouse storm intros |
| `battle_spoils.c`, `battle_auto_battle.c`, `battle_link.c`                                                                              | XP/coin/drop awards, scripted/auto turns, and per-turn link-cable RNG/party sync                             |
| `formations.c`, `ability_staging.c`, `battle_tables.c`, `battle_sprites.c`, `battle_unit_tables.c`, `debug_parameter_sets.c`, `stubs.s` | Lookup tables and module jump-table stubs (combat math lives in [`../game/`](../game/README.md))             |
