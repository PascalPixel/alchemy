# The game logic

This folder holds The Broken Seal's top-level mode switcher
(`gmMainRoutineRun`), all core RPG data tables, `UNIT` stat recalculation, Djinn
and class rules, leveling, the 4,096 game flags, rare-item counters, and shared
combat math. Keeping these rules here guarantees that casting Cure in town heals
by the exact same formula as casting Cure in battle.

## Index-based definition tables

Entities are identified by dense integer indices equal to their row positions —
structs never store their own names or IDs. For example, `ITEM_HEALING_RING`
(265) pulls stats from `ItemDefinitionTable[265]` and its display name from
offset `265` past the first item name. Enums from `include/*_ids.h` make every
row readable:

```c
[ITEM_LONG_SWORD] = {
    .price = 200,
    .type = ITEM_TYPE_WEAPON,
    .equipMask = EQUIP_CHARACTER(ISAAC) | EQUIP_CHARACTER(GARET) | EQUIP_CHARACTER(FELIX),
    .icon = 1,
    .attack = 14,
    .element = ELEMENT_NONE,
},
```

| File                | Table & contents                                                                                                                                                              |
| ------------------- | ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| `item_table.c`      | `ItemDefinitionTable` (items + spare slots `269–323`)                                                                                                                         |
| `ability_table.c`   | `AbilityDefinitions` (339 abilities: Psynergy, unleashes, Djinn, enemy skills)                                                                                                |
| `enemy_table.c`     | `EnemyDefinitions` (165 enemies: base stats, elemental Power/Resist, 8-move AI list, XP/coins/drops)                                                                          |
| `class_table.c`     | `ClassDefinitionTable` (203 classes: series, stat multipliers, Psynergy learning lists)                                                                                       |
| `djinn_table.c`     | `DjinnDefinitionTable` (28 named TBS Djinn: 7 per element)                                                                                                                    |
| `summon_table.c`    | `SummonDefinitionTable` (16 single-element summons)                                                                                                                           |
| `character_table.c` | `CharacterDefinitionTable` (all 8 characters: Isaac–Mia populated, Jenna early row, Felix/Sheba/Piers empty — see [How the two games relate](../../../../docs/tla/sequel.md)) |

## Unified `UNIT` records and recalculating stats from scratch

![Isaac opens the Status screen in Vale showing his class, recalculated stats, equipped Djinn, and elemental levels, Power, and Resist](https://alchemy.pascalpixel.com/guides/menu/summary-screen.gif)

Every fighter — party member or battle enemy — is a
[`UNIT`](../../../../docs/tbs/glossary.md#unit) holding HP, PP, base/effective
stats, class, Djinn, Psynergy, statuses, and **15 packed inventory slots** (each
slot packs item ID, equipped flag, broken flag, and count into one integer so
moving items preserves all state). Fightable field Djinn are placed on the
_party_ side so defeating them plays the party kneel pose and `"goes down!"`
instead of enemy dissolve animations.

**Core invariant (`game_units.c`):** Derived stats are **never incrementally
patched**. Whenever gear, Djinn, levels, or buffs change, the engine discards
effective stats and recalculates everything from scratch from base stats, class
multipliers, equipment, and set Djinn — eliminating bonus drift and powering the
Djinn menu's live-copy preview. Current HP and PP scale proportionally when max
HP/PP changes.

## Djinn, classes, levels, flags, and battle arithmetic

![Isaac opens the Djinn menu and previews setting Flint on Standby, displaying recalculated class and stat diffs](https://alchemy.pascalpixel.com/guides/menu/djinn-standby.gif)

![In Kolima, Isaac collects the Venus Djinni Granite; setting its game flag ensures it is gone when the scene reloads](https://alchemy.pascalpixel.com/guides/game/djinni-flag.gif)

- **Djinn & classes (`game_djinn.c`, `game_classes.c`):** Set Djinn add direct
  stat bonuses and increment element levels (above the character's innate
  affinity). The two highest element levels choose a class series and highest
  eligible tier, setting stat multipliers and learned Psynergy.
- **Leveling (`game_levels.c`):** Starting a New Game runs the exact same
  level-up loop from level 1 to each character's starting level — so future
  party members' base stats are rolled at New Game.
- **Party & coins (`game_party.c`):** Stored both as flags `0–7` and an ordered
  roster list, sharing one coin purse.
- **4,096 game flags (`game_flags.c`):** Tracks all story state, chests, and
  Djinn (`include/flags.h`), including the two 256-flag auto-clearing temp
  ranges ([Scenes](../scene/README.md#state-that-cleans-itself-up)). _(Moved to
  `system/system_flags.c` in TLA.)_
- **Rare item counters:** Global per-item stock counters let artifacts sold in
  one town appear for repurchase in another.
- **Battle arithmetic (`game_battle_arithmetic.c`):** Shared hit, unleash,
  status, damage, elemental multiplier, and healing formulas, backed by a
  dedicated battle RNG stream synced between consoles in link battles.
- **Other files:** `main_routine.c` (`gmMainRoutineRun`), `game_inventory.c`,
  and `stubs.s`.
