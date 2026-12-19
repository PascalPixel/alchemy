# Game Logic & Tables (`games/tbs/src/game/`)

This page is a guide to the `games/tbs/src/game/` folder of the Alchemy project.
It holds the core RPG rules, data tables, and top-level engine switcher that
drive Golden Sun: The Broken Seal.

The seven master definition tables for items, abilities, enemies, classes,
Djinn, summons, and characters all live here. Alongside them sit `UNIT` stat
recalculation, all 4,096 game flags, and the shared combat math used across
battles and menus. This folder also houses `gmMainRoutineRun`, which switches
between the game's engines.

When Isaac gains a level, a Djinni is swapped to reach a new class, or the
strength of a weapon's hit is examined, the numbers come from these files. The
sections below give the seven definition tables and a complete file map. The
conceptual model is described in
[RPG Data & Rules](../../../../docs/tbs/rpg-data.md).

## Definition tables

Every table uses dense integer indices matching enums in `include/*_ids.h`
(`item_ids.h`, `ability_ids.h`, `enemy_ids.h`, `djinn_ids.h`, plus
`include/game/character_ids.h`) and message offsets in `text/<lang>.po`:

| File                                     | Symbol & TBS row counts                                                                                                                                                                                                    |
| ---------------------------------------- | -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| [`item_table.c`](item_table.c)           | `ItemDefinitionTable` (items plus spare slots `269–323`)                                                                                                                                                                   |
| [`ability_table.c`](ability_table.c)     | `AbilityDefinitions` (519 rows; 339 named in `ability_ids.h`: Psynergy, unleashes, Djinn, and enemy skills)                                                                                                                |
| [`enemy_table.c`](enemy_table.c)         | `EnemyDefinitions` (165 enemies: base stats, elemental Power and Resist, 8-move AI list, and XP, coins, and drops)                                                                                                         |
| [`class_table.c`](class_table.c)         | `ClassDefinitionTable` (203 classes: series, stat multipliers, and Psynergy learning lists)                                                                                                                                |
| [`djinn_table.c`](djinn_table.c)         | `DjinnDefinitionTable` (28 named TBS Djinn, 7 per element)                                                                                                                                                                 |
| [`summon_table.c`](summon_table.c)       | `SummonDefinitionTable` (16 single-element summons)                                                                                                                                                                        |
| [`character_table.c`](character_table.c) | `CharacterDefinitionTable` (8 rows: Isaac through Mia populated, an early row for Jenna, and empty slots for Felix, Sheba, and Piers; see [How The Lost Age Evolved from The Broken Seal](../../../../docs/tla/sequel.md)) |

## File map

| File(s)                                             | Role                                                                                                                                                                                                 |
| --------------------------------------------------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| [`main_routine.c`](main_routine.c)                  | `gmMainRoutineRun` and `gmReturnFromEngine` top-level engine dispatcher                                                                                                                              |
| `game_units.c`                                      | `gmUnitGet` (contains an unused return-address read removed in TLA) and `gmUnitCalculate` from-scratch stat recalculation                                                                            |
| `game_snapshot.c`                                   | Equipment set aside for the Colosso and restored afterwards                                                                                                                                          |
| `game_djinn.c`, `game_classes.c`                    | Djinn state transitions and `gmClassDetermine` (the highest two element levels select class series and tier)                                                                                         |
| `game_levels.c`, `game_party.c`, `game_inventory.c` | 99-level XP curves (reused at New Game so future party members like Mia roll starting stats up front), party flags `0–7`, roster and coins, 15 packed inventory slots, and global rare-item counters |
| `game_flags.c`                                      | `gmFlag*` helpers over the 4,096-bit `GameFlags` array (`include/flags.h`, including the two 256-bit auto-clearing temp ranges). Moved to `system/sl_flags.c` in TLA, as `slGameFlag*`.              |
| `game_battle_arithmetic.c`                          | Shared hit, unleash, status, damage, elemental multiplier, and healing formulas, plus the deterministic `gmBattleRandom` PRNG                                                                        |
| `stubs.s`                                           | Jump-table stubs exported to other modules and scene overlays                                                                                                                                        |
