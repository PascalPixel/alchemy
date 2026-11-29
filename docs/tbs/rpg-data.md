# RPG Data & Rules

Every item, spell, enemy, class, Djinni, and story flag in Golden Sun: The
Broken Seal lives in dense index-based C tables. One clean invariant ties them
together: derived stats are always recomputed from scratch rather than patched
incrementally.

## Dense index-based tables

Game structs never embed display names or duplicate static metadata. Every
entity is identified by a dense integer row index defined in `include/*_ids.h`
(`item_ids.h`, `ability_ids.h`, `enemy_ids.h`, `djinn_ids.h`, plus
`include/game/character_ids.h`) that indexes both its stats table and its
localized name catalog:

- `ITEM_HEALING_RING` (265) pulls stats from `ItemDefinitionTable[265]` and its
  display name from offset `265` past the first item name in `text/<lang>.po`.
- `ABILITY_*`, `ENEMY_*`, `CLASS_*`, `DJINN_*`, and `SUMMON_*` follow the exact
  same rule.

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

Editing an item, ability, enemy, class, or Djinni's balance only requires
editing its row in `games/tbs/src/game/*_table.c`
([Debugging & Modding](modding.md#3-edit-an-item-enemy-ability-or-shop)).

## Unified `UNIT` records and from-scratch stat recalculation

![Isaac opens the Status screen in Vale: watch his class, derived stats, Flint set on him, and elemental levels update together from one UNIT record](https://alchemy.pascalpixel.com/guides/menu/summary-screen.gif)

Every fighter — both the 4 playable characters (`MainRoutineStateWork`) and up
to 5 active battle enemies — uses the exact same **332-byte `UNIT` struct**
(`syUnitGet`), holding base stats, effective stats, HP/PP, class, Djinn, learned
Psynergy, status ailments, and **15 packed inventory slots**. Each slot packs
item ID, equipped bit, broken bit, and stack count into one integer, so handing
an item to another character or dropping it moves its entire state in a single
copy.

**The recalculation invariant (`gmUnitCalculate`):** Derived stats are _never_
incrementally patched when gear, Djinn, buffs, or levels change. Instead,
`gmUnitCalculate` discards effective stats and recomputes everything from
scratch from:

1. Base stats (level growth curves + stat-boosting items)
2. Class multipliers (derived from current elemental levels)
3. Equipped weapons, armor, and rings
4. Set Djinn bonuses
5. Active battle buffs

Current HP and PP rescale proportionally whenever max HP/PP changes. That single
invariant makes bonus drift impossible — and lets the Djinn menu show an exact
live preview by cloning the `UNIT`, applying the real change to the clone,
running `gmUnitCalculate`, drawing the stat arrows, and discarding the clone if
canceled ([Dialogue, Menus & Shops](ui.md#call-stack-field-menus)).

## Djinn, elemental levels, and class derivation

![Isaac opens the Djinn screen and puts Flint on standby: watch the stat arrows preview his exact recalculated HP, PP, and Attack before Is this OK? confirms](https://alchemy.pascalpixel.com/guides/menu/djinn-standby.gif)

Every playable character starts with **5 innate elemental points** in their
native element (Venus for Isaac, Mars for Garet, Jupiter for Ivan, Mercury for
Mia) plus **+1 point per Set Djinni** of each element.

Whenever Djinn change, `gmClassDetermine` inspects the character's four element
levels and picks the matching class series and highest eligible tier from
`ClassDefinitionTable`, which supplies stat multipliers and learned Psynergy.
**28 named Djinn** (7 per element) fuel **16 single-element summons** (4 tiers ×
4 elements). When you fight a wild field Djinni, the engine puts it on the
_party_ side of `UNIT` slots so defeating it plays the party kneel pose and
`"goes down!"` instead of an enemy dissolve animation.

## Leveling, party roster, and global rare counters

- **Levels & New Game:** Leveling uses 99-level XP tables and growth curves
  (defined at 20-level anchor points). Starting a New Game runs the exact same
  level-up loop from level 1 to each character's starting level — which is why
  future party members like Mia already have their starting stats rolled at New
  Game.
- **Party & coins:** Membership is tracked in party flags `0–7` plus an ordered
  active roster sharing one coin purse (200 starting coins). Notably,
  `character_ids.h` and `character_table.c` already allocate slots for all eight
  GBA characters (including Felix, Jenna, Sheba, and Piers from _The Lost Age_).
- **Global rare-item counters:** Artifacts sold to shops increment global
  per-item counters rather than per-shop tables, so selling a rare weapon in
  Vault makes it available under Artifacts in any matching weapon shop across
  Weyard.
- **Deterministic battle RNG:** Shared combat arithmetic
  (`gmBattleGetElementMultiplier`, damage/heal formulas) serves both battles and
  field healing, using a dedicated battle PRNG (`gmBattleRandom`) seeded
  identically on both consoles for link-cable PvP.

## Game flags and auto-clearing puzzle state

![In Kolima, Isaac collects the Venus Djinni Granite; watch the room reload afterward with Granite gone because its game flag is now set](https://alchemy.pascalpixel.com/guides/game/djinni-flag.gif)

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
