# Game Logic & Tables (`games/tla/src/game/`)

Code reference for The Lost Age's top-level mode switcher (`gmMainRoutineRun`),
expanded RPG definition tables, 332-byte `UNIT` stat recalculation
(`gmUnitCalculate`), class derivation (`gmClassDetermine`),
Djinn/leveling/inventory/party rules, rare-item counters, and shared combat
math. _(Unlike TBS, `syUnitGet` and `syGameFlag*` moved to
[`../system/system_flags.c`](../system/README.md) in TLA.)_ For the conceptual
model, see [RPG Data & Rules](../../../../docs/tla/rpg-data.md).

## Definition tables

Every table uses dense indices matching enums in `include/game/*_ids.h` and
message offsets in `text/<lang>.po`:

| File                                     | Table & TLA row counts                                                                                                                                                                               |
| ---------------------------------------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| [`item_table.c`](item_table.c)           | `ItemDefinitionTable` (516 rows; 374 named in `item_ids.h`; includes per-item rare counters in the same object)                                                                                      |
| [`ability_table.c`](ability_table.c)     | `AbilityDefinitions` (734 rows; 624 named in `ability_ids.h`)                                                                                                                                        |
| [`enemy_table.c`](enemy_table.c)         | `EnemyDefinitions` (380 enemy rows)                                                                                                                                                                  |
| [`class_table.c`](class_table.c)         | `ClassDefinitionTable` (244 classes; learned Psynergy stored as **16-bit halfwords** since ability IDs exceed 255)                                                                                   |
| [`djinn_table.c`](djinn_table.c)         | `DjinnDefinitionTable` (80 slots, 20/element; **72 named Djinn**, 18/element — all TBS + TLA Djinn)                                                                                                  |
| [`summon_table.c`](summon_table.c)       | `SummonDefinitionTable` (**29 summons**: 16 single-element + 13 multi-element)                                                                                                                       |
| [`character_table.c`](character_table.c) | `CharacterDefinitionTable` (all 8 characters: Felix/Jenna/Sheba start at Lv 5, Piers at Lv 18 with Spring & Shade, Isaac's party at Lv 28 unless imported from Clear Data; 5 native affinity points) |

## File map and implementation notes

- **`main_routine.c`:** `gmMainRoutineRun` and `gmReturnFromMode` top-level
  dispatcher across all 5 gameplay modes (plus four hidden `DebugMode` boot
  shortcuts).
- **Split game-logic object:** Implements `gmUnitCalculate` (from-scratch stat
  recalculation over `CharacterUnits` and active battle enemies),
  `gmClassDetermine` (including Jenna/Piers series and item-class series for
  Mysterious Card, Trainer's Whip, and Tomegathericon), Djinn state, 99-level XP
  curves, 15 packed inventory slots, 8-member roster/party flags `0–7`, global
  rare-item counters, and shared combat arithmetic
  (`gmBattleGetElementMultiplier`, `gmBattleRandom`).
- **`stubs.s`:** Jump-table stubs exported to other modules and scene overlays.
