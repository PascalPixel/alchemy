# Battles

This folder implements The Broken Seal's battle mode (`btRun`): formation
spawning, turn ordering, enemy AI, action building/staging/resolution, the
concurrent playback queue, zoomed battle background rendering, spoils,
auto-battle, and link-cable battles. For the high-level flow, see
[Battle](../../../../docs/tbs/battle.md).

## Starting a battle and turns

![A battle opens in The Broken Seal as a Lizard King, a Harridan, and two Stone Soldiers are announced before the command menu appears](https://alchemy.pascalpixel.com/guides/battle/opening.gif)

A battle starts from a single
[formation](../../../../docs/tbs/glossary.md#formation) ID (`formations.c`, 380
rows). Each formation specifies up to five enemy species with min/max spawn
counts (`battle_formation.c`, `battle_setup.c`), hydrating each enemy into a
`UNIT` from `EnemyDefinitions`.

### Turns

![One turn against a Lizard King, a Harridan, and two Stone Soldiers acted in Agility order](https://alchemy.pascalpixel.com/guides/battle/turn-order.gif)

`battle_turn.c` collects party commands (putting placeholder actions for
asleep/stunned members so their status message prints in turn order), rolls
enemy actions from each enemy's weighted 8-move table (`battle_enemy_ai.c`),
sorts by Agility (plus small party jitter and high-priority overrides like
Defend or protective Djinn), and plays top to bottom.

- **Enemy empty-item quirk (`battle_enemy_ai.c`):** If an enemy rolls an item
  move while holding no items, it receives `ABILITY_CANT_USE` (`509`), which the
  item path indexes as inventory slot `509` (far past the unit's 15 slots). For
  enemy slots 0–2 that lands inside another enemy's empty inventory; for slots
  3–4 (only Rat Fighters in Ape/Grub/Orc formations ever hit this), it reads
  past the enemy unit array (zeroes or a Claymore when measured), and either way
  the enemy safely defends.

## Building, staging, resolving, and playback

![Isaac attacks and his Swift Sword unleashes Sonic Smash](https://alchemy.pascalpixel.com/guides/battle/unleash.gif)

![Ivan casts Plasma at Garet, Isaac, and Mia while damage messages stream one target at a time via the playback queue](https://alchemy.pascalpixel.com/abilities/plasma.gif)

### How outcomes reach the screen

1. **Build (`battle_action.c`, `battle_targeting.c`):** Translates the command
   into a final ability ID (rolling weapon unleashes up front), determines all
   targets along the line (`range` 1 = single target; each step more fans
   outward), and rolls dodge/crit checks.
2. **Stage (`battle_staging.c`):** Plays attacker movement, cast glow,
   announcement, and launches the ability's
   [battle effect](../battle_effect/README.md) at the sync tick.
3. **Resolve (`battle_ability.c`):** Resolves each target in 7 steps immediately
   in memory (snapshot + distance falloff + elemental Power/Resist → Djinni
   weakness-kill bonus & hit check → ally summoning → special modifiers like
   Ground/Torch/Severe Blow/Psy Drain → primary damage/healing by ability kind →
   added effects like status/buffs/Break/revival → 25% wake-on-damage, stat
   recalc, Haunt recoil) while queueing visual reactions into
   `battle_playback_queue.c`.
4. **Playback (`battle_playback.c`):** Once the battle effect calls
   `btPlaybackStart`, a tick-pass event drains the queued flinches, HP bar
   drops, and messages concurrently while the effect finishes drawing. Damage
   lines end in `!!!` for the target's weakest element and `.` for its
   strongest.

## Rendering, spoils, and file map

![A random battle in Goma Cave pulled apart into its background layers and sprite layers](https://alchemy.pascalpixel.com/guides/battle/layers-3d.gif)

![A random battle in Goma Cave ends and experience and coins are awarded](https://alchemy.pascalpixel.com/guides/battle/won.gif)

- **Zoomed backdrop (`battle_background.c`):** Switches between upper and lower
  halves of the 256×120 affine backdrop mid-frame so the camera can zoom and
  orbit smoothly.
- **Spoils & other modes:** `battle_spoils.c` distributes XP, level-ups, coins,
  and drops; `battle_transition.c` runs the battle curtain and Venus Lighthouse
  storm intros; `battle_auto_battle.c` plays scripted/automatic turns;
  `battle_link.c` exchanges parties and syncs the battle RNG once per turn over
  the link cable.
- **Structure:** [`battle.c`](battle.c) is the parent translation unit
  `#include`ing all `battle_*.c` parts in ROM order, paired with lookup tables
  (`formations.c`, `ability_staging.c`, `battle_tables.c`, `battle_sprites.c`,
  `battle_unit_tables.c`, `debug_parameter_sets.c`) and `stubs.s`. Combat math
  lives in [The game logic](../game/README.md).
