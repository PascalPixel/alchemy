# Game Logic & Tables (`games/tla/src/game/`)

This page is a guide to the `games/tla/src/game/` folder of the Alchemy project,
where the RPG database, character stat calculations, and top-level engine
switcher for Golden Sun: The Lost Age are kept.

Whenever the game recalculates Felix's class after a Djinni is set, rolls a
weapon unleash, tracks rare artifact stock, or switches between the field,
combat, and Contigo's minigames, it calls code here. Compared with The Broken
Seal, these tables expand to eight party members, 72 named Djinn, 29 summons,
and 16-bit ability IDs, while `gmUnitGet` and `syGameFlag*` moved into
`../system/system_flags.c` ([System library](../system/README.md)).

The sections below give the seven RPG definition tables with their exact row
counts, followed by a file map of every source file in the module. The
conceptual model is described in
[RPG Data & Rules](../../../../docs/tla/rpg-data.md).

## Definition tables

Every table uses dense integer indices matching enums in `include/*_ids.h`
(`item_ids.h`, `ability_ids.h`, `enemy_ids.h`, `djinn_ids.h`, plus
`include/game/character_ids.h`) and message offsets in `text/<lang>.po`:

| File                                     | Symbol and TLA row counts                                                                                                                                                                                                       |
| ---------------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| [`item_table.c`](item_table.c)           | `ItemDefinitionTable` (516 rows, 374 named in `item_ids.h`, paired with `rare_item_stock.c`)                                                                                                                                    |
| [`ability_table.c`](ability_table.c)     | `AbilityDefinitions` (734 rows, 624 named in `ability_ids.h`)                                                                                                                                                                   |
| [`enemy_table.c`](enemy_table.c)         | `EnemyDefinitions` (380 enemy rows, with element presets in `element_table.c`)                                                                                                                                                  |
| [`class_table.c`](class_table.c)         | `ClassDefinitionTable` (244 classes; learned Psynergy stored as **16-bit halfwords** because ability IDs exceed 255)                                                                                                            |
| [`djinn_table.c`](djinn_table.c)         | `DjinnDefinitionTable` (80 slots, 20 per element; **72 named Djinn**, 18 per element, covering every TBS and TLA Djinni)                                                                                                        |
| [`summon_table.c`](summon_table.c)       | `SummonDefinitionTable` (**29 summons**: 16 single-element and 13 multi-element)                                                                                                                                                |
| [`character_table.c`](character_table.c) | `CharacterDefinitionTable` (all 8 characters: Felix, Jenna, and Sheba start at Lv 5; Piers starts at Lv 18 with Spring and Shade; Isaac's party starts at Lv 28 unless imported from Clear Data; 5 native affinity points each) |

## File map

| File(s)                                               | Role                                                                                                                                                              |
| ----------------------------------------------------- | ----------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| [`main_routine.c`](main_routine.c)                    | `gmMainRoutineRun` and `gmReturnFromEngine` across all 5 gameplay engines (plus four hidden `DebugMode` boot shortcuts)                                           |
| [`game.c`](game.c), `game_internal.h`                 | Parent translation unit `#include`ing the `game_*.c` parts below in ROM order                                                                                     |
| `game_units.c`, `game_snapshot.c`                     | `gmUnitCalculate` from-scratch recalculation over `CharacterUnits` and active enemies, plus actor snapshot helpers                                                |
| `game_djinn.c`, `game_classes.c`                      | Djinn state transitions and `gmClassDetermine` (including Jenna and Piers series, plus item-class series for Mysterious Card, Trainer's Whip, and Tomegathericon) |
| `game_levels.c`, `experience_table.c`, `game_party.c` | 99-level XP curves, starting-level initialisation, 8-member roster and party flags `0–7`, and coins (200 at New Game)                                             |
| `game_inventory.c`, `rare_item_stock.c`               | 15 packed inventory slots and global per-item rare artifact stock counters                                                                                        |
| `game_battle_arithmetic.c`, `element_table.c`         | `gmBattleGetElementMultiplier`, enemy elemental presets, hit, unleash, status, and heal formulas, and per-action synced `gmBattleRandom`                          |
| `stubs.s`                                             | Jump-table stubs exported to other modules and scene overlays                                                                                                     |
