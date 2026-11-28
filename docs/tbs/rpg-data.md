# RPG Data & Rules

Golden Sun: The Broken Seal models every RPG system — items, Psynergy, enemies,
classes, Djinn, summons, characters, and game flags — through dense integer
indices and one core invariant: effective stats are always recomputed from
scratch rather than patched incrementally.

## Dense index-based tables

Game structs never embed display names or duplicate static metadata. Every
entity is a small integer index defined in `include/game/*_ids.h` that indexes
both its stats table and its localized name catalog:

- `ITEM_HEALING_RING` (265) pulls stats from `ItemDefinitionTable[265]` and its
  name from offset `265` past the first item name in `text/<lang>.po`.
- `ABILITY_*`, `ENEMY_*`, `CLASS_*`, `DJINN_*`, and `SUMMON_*` work the same
  way.

```c
[ITEM_LONG_SWORD] = {
    .price = 200,
    .type = ITEM_TYPE_WEAPON,
    .equipMask = EQUIP_CHARACTER(ISAAC) | EQUIP_CHARACTER(GARET),
    .icon = 1,
    .attack = 14,
    .element = ELEMENT_NONE,
},
```

Adding or editing an item, ability, enemy, class, or Djinni's balance only
requires editing its row in `games/tbs/src/game/*_table.c` (see
[Debugging & Modding](modding.md#3-edit-an-item-enemy-ability-or-shop)).

## Unified `UNIT` records and from-scratch stat recalculation

![Isaac opens the Status screen in Vale showing his class, stats, Flint set on him, and elemental levels](https://alchemy.pascalpixel.com/guides/menu/summary-screen.gif)

Every fighter — both the 4 playable characters (`MainRoutineStateWork`) and up
to 5 active battle enemies — uses the exact same **332-byte `UNIT` struct**
(`syUnitGet`), holding base stats, effective stats, HP/PP, class, Djinn, learned
Psynergy, status ailments, and **15 packed inventory slots** (item ID, equipped
bit, broken bit, and stack count packed into one integer).

**The recalculation invariant (`gmUnitCalculate`):** Derived stats are _never_
incrementally patched when gear, Djinn, buffs, or levels change. Instead,
`gmUnitCalculate` wipes effective stats and recomputes everything from scratch
from:

1. Base stats (level growth curves + stat-boosting items)
2. Class multipliers (derived from current elemental levels)
3. Equipped weapons, armor, and rings
4. Set Djinn bonuses
5. Active battle buffs

Current HP and PP rescale proportionally whenever max HP/PP changes. That single
invariant eliminates bonus drift everywhere — and lets the Djinn menu show an
exact live preview of class/stat changes by cloning the `UNIT`, running
`gmUnitCalculate` on the clone, displaying the arrows, and discarding the clone
if canceled ([Dialogue, Menus & Shops](ui.md#call-stack-field-menus)).

## Djinn, elemental levels, and class derivation

Every playable character starts with **5 innate elemental points** in their
native element (Venus for Isaac, Mars for Garet, Jupiter for Ivan, Mercury for
Mia) plus **+1 point per Set Djinni** of each element.

Whenever Djinn change, `gmClassDetermine` inspects the character's four element
levels and picks the matching class and tier from `ClassDefinitionTable` — which
in turn supplies stat multipliers and the Psynergy list learned up to the
character's level. **28 named Djinn** (7 per element) fuel **16 single-element
summons** (4 tiers × 4 elements).

## Leveling, party roster, and global rare counters

- **Levels & New Game:** Leveling uses 99-level XP tables and growth curves
  (defined at 20-level anchor points). Starting a New Game runs the exact same
  level-up loop from level 1 to each character's starting level.
- **Party & coins:** Membership is tracked via flags `0–3` plus an ordered
  active roster (with 200 starting coins). Note that `character_ids.h` and
  `character_table.c` already allocate slots for all eight GBA characters
  (including Felix, Jenna, Sheba, and Piers from _The Lost Age_).
- **Global rare-item counters:** Artifacts sold to shops increment global
  per-item counters rather than per-shop tables, so selling a rare weapon in
  Vault makes it available under Artifacts in any matching weapon shop across
  Weyard.
- **Deterministic battle RNG:** Shared combat arithmetic
  (`gmBattleGetElementMultiplier`, damage/heal formulas) serves both battles and
  field healing, using a dedicated battle PRNG (`gmBattleRandom`) seeded
  identically on both consoles for link-cable PvP.

## Game flags and auto-clearing puzzle state

![In Kolima, Isaac collects the Venus Djinni Granite; setting its game flag removes it when the room reloads](https://alchemy.pascalpixel.com/guides/game/djinni-flag.gif)

World persistence lives in **4,096 boolean flags** (`GameFlags`, accessed via
`syGameFlag*` in `game/game_flags.c`). Two special 256-bit slices clean
themselves up automatically so puzzle rooms need zero manual reset scripts:

- **Scene temp flags (256 bits):** Cleared automatically on every scene load —
  ideal for single-room puzzles like rolling a log into Kolima Forest's river.
- **Area temp flags (256 bits):** Cleared only when entering a _different_ area
  — so a pushed pillar in Vale stays pushed while you enter houses and resets
  only when you step onto the World Map.
- **Battles clear neither range**, so a random encounter never resets a dungeon
  puzzle.

## Code reference

- **[Game logic & tables (`games/tbs/src/game/`)](../../games/tbs/src/game/README.md)**
  — File map, exact row counts for all seven `*_table.c` files,
  `gmMainRoutineRun`, `gmUnitCalculate`, `gmClassDetermine`, `syGameFlag*`, and
  combat math.
