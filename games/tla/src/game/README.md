# Game logic

This folder holds The Lost Age's top-level mode switcher (`gmMainRoutineRun`),
all core RPG data tables, 332-byte `UNIT` stat recalculation
(`gmUnitCalculate`), class derivation (`gmClassDetermine`),
Djinn/leveling/inventory/party rules, rare-item counters, and shared combat
math. _(Unlike TBS, `syUnitGet` and `syGameFlag*` moved to
[`../system/system_flags.c`](../system/README.md) in TLA.)_

## Index-based definition tables

Entities are identified by dense integer row indices (`include/*_ids.h`) —
structs never store their own names. `ITEM_HEALING_RING` (265) pulls stats from
`ItemDefinitionTable[265]` and its display name from offset `265` past the first
item name:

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

| File                | Table & TLA details                                                                                                                                                                                  |
| ------------------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| `item_table.c`      | `ItemDefinitionTable` (516 rows; 374 named in `item_ids.h`; includes per-item rare counters in the same object)                                                                                      |
| `ability_table.c`   | `AbilityDefinitions` (734 rows; 624 named in `ability_ids.h`)                                                                                                                                        |
| `enemy_table.c`     | `EnemyDefinitions` (380 enemy rows)                                                                                                                                                                  |
| `class_table.c`     | `ClassDefinitionTable` (244 classes; learned Psynergy stored as **16-bit halfwords** since ability IDs exceed 255)                                                                                   |
| `djinn_table.c`     | `DjinnDefinitionTable` (80 slots, 20/element; **72 named Djinn**, 18/element — all TBS + TLA Djinn)                                                                                                  |
| `summon_table.c`    | `SummonDefinitionTable` (**29 summons**: 16 single-element + 13 multi-element)                                                                                                                       |
| `character_table.c` | `CharacterDefinitionTable` (all 8 characters: Felix/Jenna/Sheba start at Lv 5, Piers at Lv 18 with Spring & Shade, Isaac's party at Lv 28 unless imported from Clear Data; 5 native affinity points) |

## Unified `UNIT` records and recalculating stats from scratch

![Felix opens the Status screen in Daila showing his class, stats, Echo set on him, and elemental levels](https://alchemy.pascalpixel.com/tla/guides/menu/summary-screen.gif)

Every fighter — all 8 playable characters in `CharacterUnits` and up to 6 active
battle enemies — uses the same 332-byte
[`UNIT`](../../../../docs/tla/glossary.md#unit) struct with **15 packed
inventory slots** (item ID, equipped, broken, and stack count packed into one
integer).

**Core invariant (`gmUnitCalculate`):** Derived stats are **never incrementally
patched**. Whenever equipment, Djinn, levels, or buffs change, `gmUnitCalculate`
discards effective stats and recomputes everything from scratch from base stats,
class multipliers, equipment, and set Djinn — eliminating bonus drift and
powering the Djinn menu's live-copy preview. Current HP and PP rescale
proportionally when max HP/PP changes.

## Djinn, classes, levels, party, and battle arithmetic

![In Mikasalla, Felix collects the Mars Djinni Spark; setting its game flag removes it when the room reloads](https://alchemy.pascalpixel.com/tla/guides/game/djinni-flag.gif)

- **Classes (`gmClassDetermine`):** Derived from the character's four element
  levels (5 innate points in their native element + 1 per Set Djinni). Jenna and
  Piers have dedicated class series, and holding the Mysterious Card, Trainer's
  Whip, or Tomegathericon switches into special item-class series.
- **Levels & New Game:** 99-level XP tables and growth curves (a point every 20
  levels). Starting a New Game runs the exact same level-up loop from level 1 to
  each character's starting level (unless Clear Data imports Isaac's party).
- **Party, coins & rare counters:** Membership stored as flags `0–7` plus an
  ordered roster (first 4 fight in front, next 4 wait in reserve; 200 starting
  coins). Global rare-item counters let sold artifacts appear for repurchase in
  matching shops and General Stores.
- **Battle arithmetic:** `gmBattleGetElementMultiplier` and shared combat
  formulas serve both `battle/` and `menu/`, backed by a dedicated battle RNG
  (`gmBattleRandom`) seeded identically on both consoles for link battles.
- **Layout:** `main_routine.c` (`gmMainRoutineRun`), the split game-logic object
  (`gmUnitCalculate`, `gmClassDetermine`, Djinn, levels, inventory, party,
  arithmetic), the `*_table.c` files, and `stubs.s`.
