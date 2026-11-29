# Game Logic & Tables (`games/tla/src/game/`)

This folder holds The Lost Age's top-level mode switcher, expanded RPG
definition tables, `UNIT` stat recalculation, 8-member roster rules, rare-item
counters, and shared combat math. Unlike The Broken Seal, `syUnitGet` and
`syGameFlag*` moved into `../system/system_flags.c`
([System library](../system/README.md)). For the conceptual model, see
[RPG Data & Rules](../../../../docs/tla/rpg-data.md).

## Definition tables

Every table uses dense integer indices matching enums in `include/*_ids.h`
(`item_ids.h`, `ability_ids.h`, `enemy_ids.h`, `djinn_ids.h`, plus
`include/game/character_ids.h`) and message offsets in `text/<lang>.po`:

| File                                     | Symbol & TLA row counts                                                                                                                                                                              |
| ---------------------------------------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| [`item_table.c`](item_table.c)           | `ItemDefinitionTable` (516 rows; 374 named in `item_ids.h`; paired with `rare_item_counters.c`)                                                                                                      |
| [`ability_table.c`](ability_table.c)     | `AbilityDefinitions` (734 rows; 624 named in `ability_ids.h`)                                                                                                                                        |
| [`enemy_table.c`](enemy_table.c)         | `EnemyDefinitions` (380 enemy rows; element presets in `element_table.c`)                                                                                                                            |
| [`class_table.c`](class_table.c)         | `ClassDefinitionTable` (244 classes; learned Psynergy stored as **16-bit halfwords** since ability IDs exceed 255)                                                                                   |
| [`djinn_table.c`](djinn_table.c)         | `DjinnDefinitionTable` (80 slots, 20/element; **72 named Djinn**, 18/element — all TBS + TLA Djinn)                                                                                                  |
| [`summon_table.c`](summon_table.c)       | `SummonDefinitionTable` (**29 summons**: 16 single-element + 13 multi-element)                                                                                                                       |
| [`character_table.c`](character_table.c) | `CharacterDefinitionTable` (all 8 characters: Felix/Jenna/Sheba start at Lv 5, Piers at Lv 18 with Spring & Shade, Isaac's party at Lv 28 unless imported from Clear Data; 5 native affinity points) |

## File map

| File(s)                                               | Role                                                                                                                                                        |
| ----------------------------------------------------- | ----------------------------------------------------------------------------------------------------------------------------------------------------------- |
| [`main_routine.c`](main_routine.c)                    | `gmMainRoutineRun` and `gmReturnFromMode` across all 5 gameplay modes (plus four hidden `DebugMode` boot shortcuts)                                         |
| [`game.c`](game.c), `game_internal.h`                 | Parent translation unit `#include`ing the `game_*.c` parts below in ROM order                                                                               |
| `game_units.c`, `game_snapshot.c`                     | `gmUnitCalculate` from-scratch recalculation over `CharacterUnits` and active enemies, plus actor snapshot helpers                                          |
| `game_djinn.c`, `game_classes.c`                      | Djinn state transitions and `gmClassDetermine` (including Jenna/Piers series and item-class series for Mysterious Card, Trainer's Whip, and Tomegathericon) |
| `game_levels.c`, `experience_table.c`, `game_party.c` | 99-level XP curves, starting-level initialization, 8-member roster/party flags `0–7`, and coins (200 at New Game)                                           |
| `game_inventory.c`, `rare_item_counters.c`            | 15 packed inventory slots and global per-item rare artifact stock counters                                                                                  |
| `game_battle_arithmetic.c`, `element_table.c`         | `gmBattleGetElementMultiplier`, enemy elemental presets, hit/unleash/status/heal formulas, and per-action synced `gmBattleRandom`                           |
| `stubs.s`                                             | Jump-table stubs exported to other modules and scene overlays                                                                                               |
