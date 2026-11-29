# Game Logic & Tables (`games/tla/src/game/`)

Every number behind The Lost Age's RPG rules lives in this folder: the top-level
mode switcher (`gmMainRoutineRun`), seven expanded C definition tables, 332-byte
`UNIT` stat recalculation (`gmUnitCalculate`), class derivation
(`gmClassDetermine`), Djinn/leveling/inventory/party rules, rare-item counters,
and shared combat math. Unlike The Broken Seal, `syUnitGet` and `syGameFlag*`
moved into [`../system/system_flags.c`](../system/README.md). For the conceptual
model, see [RPG Data & Rules](../../../../docs/tla/rpg-data.md).

## Dense definition tables

Everything is indexed by row position, matching enums in `include/game/*_ids.h`
and message offsets in `text/<lang>.po` (Healing Ring is item 265, so its name
is 265 messages past the first item name). A row in
[`item_table.c`](item_table.c) reads as plain C:

```c
    [ITEM_LONG_SWORD] = {
        .price = 200,
        .type = ITEM_TYPE_WEAPON,
        .equipMask = EQUIP_CHARACTER(ISAAC) | EQUIP_CHARACTER(GARET) | EQUIP_CHARACTER(FELIX) | EQUIP_CHARACTER(PIERS),
        .icon = 1,
        .attack = 14,
        .element = ELEMENT_NONE,
    },
```

| File                                     | Table & TLA row counts                                                                                                                                                                               |
| ---------------------------------------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| [`item_table.c`](item_table.c)           | `ItemDefinitionTable` (516 rows; 374 named in `item_ids.h`; includes per-item rare counters in the same object)                                                                                      |
| [`ability_table.c`](ability_table.c)     | `AbilityDefinitions` (734 rows; 624 named in `ability_ids.h`)                                                                                                                                        |
| [`enemy_table.c`](enemy_table.c)         | `EnemyDefinitions` (380 enemy rows)                                                                                                                                                                  |
| [`class_table.c`](class_table.c)         | `ClassDefinitionTable` (244 classes; learned Psynergy stored as **16-bit halfwords** since ability IDs exceed 255)                                                                                   |
| [`djinn_table.c`](djinn_table.c)         | `DjinnDefinitionTable` (80 slots, 20/element; **72 named Djinn**, 18/element — all TBS + TLA Djinn)                                                                                                  |
| [`summon_table.c`](summon_table.c)       | `SummonDefinitionTable` (**29 summons**: 16 single-element + 13 multi-element)                                                                                                                       |
| [`character_table.c`](character_table.c) | `CharacterDefinitionTable` (all 8 characters: Felix/Jenna/Sheba start at Lv 5, Piers at Lv 18 with Spring & Shade, Isaac's party at Lv 28 unless imported from Clear Data; 5 native affinity points) |

## From-scratch `UNIT` recalculation and classes

![Felix opens Status in Daila, displaying his derived class, stats, Echo set, and element levels](https://alchemy.pascalpixel.com/tla/guides/menu/summary-screen.gif)

All eight characters get a 332-byte `UNIT` at new-game creation (each leveled up
one level at a time to their starting level unless imported from TBS Clear Data,
and carrying 15 packed inventory slots). Whenever equipment, Djinn, or levels
change, `gmUnitCalculate` discards derived stats and recomputes everything from
base stats — keeping only current HP and PP as ratios of their maxima so bonuses
never leak or double-apply.

`gmClassDetermine` maps each character's four element levels (5 native affinity
points plus 1 per set Djinni) to a class series — giving Jenna and Piers
dedicated series and supporting the three item-class series unlocked by holding
the **Mysterious Card**, **Trainer's Whip**, or **Tomegathericon**.

## Game flags, rare counters, and shared combat math

![In Mikasalla Felix recruits Mars Djinni Spark, setting its flag so leaving and returning removes Spark from the scene](https://alchemy.pascalpixel.com/tla/guides/game/djinni-flag.gif)

- **Party & flags:** Party membership is stored both in flags `0–7` and in an
  ordered active roster list (front 4 fight, up to 4 wait in reserve; 200
  starting coins). Two 256-flag scratch ranges clear automatically on scene
  entry and area change.
- **Rare-item counters:** Global per-item stock counters decrement on purchase
  and increment on sale so artifacts sold in one town appear worldwide.
- **Battle arithmetic:** `gmBattleGetElementMultiplier`, weapon unleash checks,
  status rolls, and the dedicated battle RNG (`gmBattleRandom`, synchronized
  after every action in link battles) live here so field menus and battles share
  identical healing and damage math.

## File map

- **`main_routine.c`:** `gmMainRoutineRun` and `gmReturnFromMode` across all 5
  gameplay modes (plus four hidden `DebugMode` boot shortcuts).
- **Split game-logic object:** `gmUnitCalculate`, `gmClassDetermine`, Djinn
  state, 99-level XP curves, packed inventory, party management, rare counters,
  and combat math.
- **`stubs.s`:** Exported jump-table stubs for other modules and overlays.
