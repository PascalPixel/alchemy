# Game Logic & Tables (`games/tbs/src/game/`)

Code reference for The Broken Seal's top-level mode switcher
(`gmMainRoutineRun`), all seven RPG definition tables, `UNIT` stat
recalculation, Djinn/class/leveling rules, the 4,096 game flags, rare-item
counters, and shared combat math. For the conceptual model, see
[RPG Data & Rules](../../../../docs/tbs/rpg-data.md).

## Definition tables

Every table uses dense indices matching enums in `include/game/*_ids.h` and
message offsets in `text/<lang>.po`:

| File                                     | Symbol & TBS row counts                                                                                                                                                                  |
| ---------------------------------------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| [`item_table.c`](item_table.c)           | `ItemDefinitionTable` (items + spare slots `269–323`)                                                                                                                                    |
| [`ability_table.c`](ability_table.c)     | `AbilityDefinitions` (339 abilities: Psynergy, unleashes, Djinn, enemy skills)                                                                                                           |
| [`enemy_table.c`](enemy_table.c)         | `EnemyDefinitions` (165 enemies: base stats, elemental Power/Resist, 8-move AI list, XP/coins/drops)                                                                                     |
| [`class_table.c`](class_table.c)         | `ClassDefinitionTable` (203 classes: series, stat multipliers, Psynergy learning lists)                                                                                                  |
| [`djinn_table.c`](djinn_table.c)         | `DjinnDefinitionTable` (28 named TBS Djinn: 7 per element)                                                                                                                               |
| [`summon_table.c`](summon_table.c)       | `SummonDefinitionTable` (16 single-element summons)                                                                                                                                      |
| [`character_table.c`](character_table.c) | `CharacterDefinitionTable` (8 rows: Isaac–Mia populated, Jenna early row, Felix/Sheba/Piers empty — see [How The Lost Age Evolved from The Broken Seal](../../../../docs/tla/sequel.md)) |

## File map and implementation notes

![Isaac opens the Djinn menu and previews setting Flint on Standby, displaying recalculated class and stat diffs](https://alchemy.pascalpixel.com/guides/menu/djinn-standby.gif)

| File(s)                                             | Role                                                                                                                                                                         |
| --------------------------------------------------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| [`main_routine.c`](main_routine.c)                  | `gmMainRoutineRun` and `gmReturnFromMode` top-level mode dispatcher                                                                                                          |
| `game_units.c`                                      | `syUnitGet` (note: contains an unused return-address read removed in TLA) and `gmUnitCalculate` from-scratch stat recalculation                                              |
| `game_djinn.c`, `game_classes.c`                    | Djinn state transitions and `gmClassDetermine` (highest two element levels select class series and tier)                                                                     |
| `game_levels.c`, `game_party.c`, `game_inventory.c` | 99-level XP curves (reused at New Game), party flags `0–7` + roster/coins, 15 packed inventory slots, and global rare-item counters                                          |
| `game_flags.c`                                      | `syGameFlag*` helpers over the 4,096-bit `GameFlags` array (`include/flags.h`, including the two 256-bit auto-clearing temp ranges; moved to `system/system_flags.c` in TLA) |
| `game_battle_arithmetic.c`                          | Shared hit, unleash, status, damage, elemental multiplier, healing formulas, and deterministic `gmBattleRandom` PRNG                                                         |
| `stubs.s`                                           | Jump-table stubs exported to other modules and scene overlays                                                                                                                |

- **Field Djinni quirk:** Fightable field Djinn spawn on the _party_ side of
  `UNIT` slots so defeating them plays the party kneel pose and `"goes down!"`
  instead of enemy dissolve animations.
