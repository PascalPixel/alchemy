# RPG Data & Rules

Every item, spell, enemy, class, Djinni, summon, and story flag in Golden Sun:
The Lost Age lives in dense index-based C tables. One clean invariant ties them
together: derived stats are always recomputed from scratch rather than patched
incrementally.

## Dense index-based tables

Game structs never store their own names or duplicate static metadata. Every
entity is identified by a dense integer row index defined in `include/*_ids.h`
(`item_ids.h`, `ability_ids.h`, `enemy_ids.h`, `djinn_ids.h`, plus
`include/game/character_ids.h`):

- `ITEM_HEALING_RING` (265) reads stats from `ItemDefinitionTable[265]` and its
  display name from offset `265` past the first item name in `text/<lang>.po`.
- Because ability IDs exceed 255 in TLA, `ClassDefinitionTable` widens learned
  Psynergy IDs from bytes to **16-bit halfwords**.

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

## Unified `UNIT` records and from-scratch stat recalculation

![Felix opens the Status screen in Daila: watch his class, derived stats, Echo set on him, and elemental levels update together from one UNIT record](https://alchemy.pascalpixel.com/tla/guides/menu/summary-screen.gif)

Every fighter — all 8 playable characters in `CharacterUnits` and up to 6 active
battle enemies — uses the same **332-byte `UNIT` struct** (fetched via
`syUnitGet`, moved into `system/system_flags.c` in TLA), storing base stats,
effective stats, HP/PP, class, Djinn, learned Psynergy, ailments, and **15
packed inventory slots**. Each slot packs item ID, equipped bit, broken bit, and
stack count into one integer, so moving an item between characters preserves all
of its state automatically.

**The recalculation invariant (`gmUnitCalculate`):** Derived stats are _never_
incrementally patched. Whenever equipment, Djinn, levels, or battle buffs
change, `gmUnitCalculate` discards effective stats and recomputes everything
from scratch from base stats, class multipliers, equipped gear, set Djinn, and
active buffs — eliminating bonus drift and powering the Djinn menu's live-copy
preview. Current HP and PP rescale proportionally when max HP/PP changes.

## Djinn, classes, item-class series, and summons

![Felix opens the Djinn screen and puts Echo on standby: watch the stat arrows preview his exact recalculated HP, PP, and Attack before Is this OK? confirms](https://alchemy.pascalpixel.com/tla/guides/menu/djinn-standby.gif)

- **Elemental levels & classes (`gmClassDetermine`):** Each character starts
  with **5 innate elemental points** in their native element plus **+1 per Set
  Djinni**. Jenna and Piers receive dedicated class series, and holding the
  **Mysterious Card**, **Trainer's Whip**, or **Tomegathericon** switches a
  character into special item-class series.
- **72 named Djinn & 29 summons:** `DjinnDefinitionTable` expands to 80 slots
  (20 per element, 72 named — covering both TBS and TLA Djinn).
  `SummonDefinitionTable` grows from 16 single-element summons to **29**, adding
  **13 multi-element summons** (Zagan, Megaera, Flora, Moloch, Ulysses, Haures,
  Coatlicue, Daedalus, Azul, Catastrophe, Charon, Iris, and Eclipse). Fightable
  field Djinn still spawn on the _party_ side of `UNIT` slots so defeating them
  plays the kneel pose instead of dissolving like monsters.

## Eight-member party, leveling, and global rare counters

- **Levels & New Game / Clear Data:** 99-level XP tables and growth curves
  (defined every 20 levels). New Game runs the exact same level-up loop from
  level 1 to each character's starting level (Felix/Jenna/Sheba at Lv 5, Piers
  at Lv 18 with Spring and Shade, Isaac's party at Lv 28 unless imported from a
  TBS Clear Data password or link transfer).
- **8-member roster:** Membership is stored in party flags `0–7` plus an ordered
  roster (200 starting coins): the first 4 fight in the front line and the
  remaining 4 wait in reserve (reordered via `L`/`R` on Status or swapped
  mid-battle via Switch).
- **Global rare-item counters:** Stored in the same object as
  `ItemDefinitionTable`, letting sold artifacts appear for repurchase in
  matching town shops and General Stores across Weyard.
- **Deterministic battle RNG:** Shared combat math
  (`gmBattleGetElementMultiplier`, damage/heal formulas) serves both `battle/`
  and `menu/`, backed by `gmBattleRandom` seeded identically across linked
  consoles.

## Game flags and auto-clearing puzzle state

![In Mikasalla, Felix collects the Mars Djinni Spark; watch the room reload afterward with Spark gone because its game flag is now set](https://alchemy.pascalpixel.com/tla/guides/game/djinni-flag.gif)

World persistence lives in **4,096 boolean flags** (`GameFlags`). In TLA,
`syGameFlag*` moved from `game/` into `system/system_flags.c` (wrapping flag
indices modulo 4,096 and adding 8-bit byte and 4-bit nibble counter helpers).
Just as in TBS, two 256-bit temporary ranges clean themselves up automatically:

- **256 scene temp flags** clear on every scene entry (e.g., Frost pillars).
- **256 area temp flags** clear only when entering a _different_ area.
- **Battles clear neither range.**

## Code reference

- **[Game logic & tables (`games/tla/src/game/`)](../../games/tla/src/game/README.md)**
  — File map, exact row counts across all seven `*_table.c` files,
  `gmMainRoutineRun`, `gmUnitCalculate`, `gmClassDetermine`, and shared combat
  math.
