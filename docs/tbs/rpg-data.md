# RPG Data & Rules

Every item, spell, enemy, class, Djinni, and story flag in Golden Sun: The
Broken Seal lives in dense index-based C tables.

Rather than scattering game stats across objects or scripts, Camelot keeps every
rule in plain C arrays and ties them together with one clean invariant: derived
stats are always recomputed from scratch instead of patched in place. When you
equip a new sword, set Flint on standby, or catch a Poison status in Goma Cave,
one function rebuilds every effective number on the character cleanly.

This page walks through how those tables link up with localized text, how every
hero and enemy shares the same 332-byte fighter record, how Djinn derive
classes, and how two slices of the 4,096 game flags clean themselves up for
dungeon puzzles.

## Dense index-based tables

Game structs never embed display names or copy static metadata around. Every
entity has a dense integer row index defined in `include/*_ids.h` (`item_ids.h`,
`ability_ids.h`, `enemy_ids.h`, `djinn_ids.h`, and
`include/game/character_ids.h`). That single number indexes both its stats table
and its localized name catalog:

- `ITEM_HEALING_RING` (265) pulls its stats from `ItemDefinitionTable[265]` and
  its display name from offset `265` past the first item name in
  `text/<lang>.po`.
- `ABILITY_*`, `ENEMY_*`, `CLASS_*`, `DJINN_*`, and `SUMMON_*` all follow the
  exact same rule.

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

Rebalancing an item, ability, enemy, class, or Djinni only takes editing its row
in `games/tbs/src/game/*_table.c`
([Debugging & Modding](modding.md#3-edit-an-item-enemy-ability-or-shop)).

## Unified `UNIT` records and from-scratch stat recalculation

![Isaac opens the Status screen in Xian: watch his class, derived stats, Flint and Granite set on him, and elemental levels update together from one UNIT record](https://alchemy.pascalpixel.com/guides/menu/summary-screen.gif)

Every fighter uses the exact same **332-byte `UNIT` struct**, fetched through
`syUnitGet`. That covers both the 4 playable characters in
`MainRoutineStateWork` and up to 5 active enemies in battle. Each `UNIT` stores
base stats, effective stats, HP and PP, class, Djinn, learned Psynergy, status
ailments, and **15 packed inventory slots**.

Each inventory slot packs the item ID, equipped bit, broken bit, and stack count
into a single integer. Handing an item to another party member or dropping it
moves its entire state in one copy.

**The recalculation invariant (`gmUnitCalculate`):** Derived stats are _never_
patched incrementally when gear, Djinn, buffs, or levels change. Instead,
`gmUnitCalculate` wipes effective stats and recomputes everything from scratch
using five inputs:

1. Base stats (level growth curves plus stat-boosting items).
2. Class multipliers (derived from current elemental levels).
3. Equipped weapons, armor, and rings.
4. Set Djinn bonuses.
5. Active battle buffs.

Current HP and PP rescale proportionally whenever max HP or PP changes. That
single rule makes stat drift impossible. It also lets the Djinn menu show an
exact live preview: it clones the `UNIT`, applies the real change to the clone,
runs `gmUnitCalculate`, draws the stat arrows, and throws the clone away if you
cancel ([Dialogue, Menus & Shops](ui.md#call-stack-field-menus)).

## Djinn, elemental levels, and class derivation

![Isaac opens the Djinn screen and puts Flint on standby: watch the stat arrows preview his exact recalculated HP, PP, and Attack before Is this OK? confirms](https://alchemy.pascalpixel.com/guides/menu/djinn-standby.gif)

Every playable character starts with **5 innate elemental points** in their
native element: Venus for Isaac, Mars for Garet, Jupiter for Ivan, and Mercury
for Mia. Each Set Djinni adds **+1 point** to its element.

Whenever Djinn change, `gmClassDetermine` reads the character's four element
levels and picks the matching class series and highest eligible tier from
`ClassDefinitionTable`. That class supplies stat multipliers and learned
Psynergy. **28 named Djinn** (7 per element) fuel **16 single-element summons**
(4 tiers across 4 elements). When you fight a wild field Djinni, the engine
actually puts it on the _party_ side of `UNIT` slots so defeating it plays the
party kneel pose and `"goes down!"` instead of an enemy dissolve animation.

## Leveling, party roster, and global rare counters

- **Levels and New Game:** Leveling uses 99-level XP tables and growth curves
  defined at 20-level anchor points. Starting a New Game runs the exact same
  level-up loop from level 1 to each character's starting level. That is why
  future party members like Mia already have their starting stats rolled the
  moment you start a new file.
- **Party and coins:** Membership is tracked in party flags `0–7` alongside an
  ordered active roster sharing one coin purse (200 starting coins).
  Interestingly, `character_ids.h` and `character_table.c` already allocate
  slots for all eight GBA characters, including Felix, Jenna, Sheba, and Piers
  from _The Lost Age_.
- **Global rare-item counters:** Artifacts sold to shops increment global
  per-item counters rather than per-shop inventories. Selling a rare weapon in
  Vault immediately makes it available under Artifacts in any matching weapon
  shop across Weyard.
- **Deterministic battle RNG:** Shared combat math
  (`gmBattleGetElementMultiplier` plus damage and heal formulas) serves both
  battles and field healing. It uses a dedicated battle PRNG (`gmBattleRandom`)
  seeded identically on both consoles for link-cable PvP.

## Game flags and auto-clearing puzzle state

![In Kolima, Isaac collects the Venus Djinni Granite; watch the room reload afterward with Granite gone because its game flag is now set](https://alchemy.pascalpixel.com/guides/game/djinni-flag.gif)

World persistence lives in **4,096 boolean flags** (`GameFlags`), accessed
through `syGameFlag*` in `game/game_flags.c`. Two special 256-bit slices clean
themselves up automatically so dungeon puzzles need no manual reset scripts:

- **Scene temp flags (256 bits):** Cleared automatically on every scene load.
  These fit single-room puzzles like rolling a log into Kolima Forest's river.
- **Area temp flags (256 bits):** Cleared only when entering a _different_ area.
  A pushed pillar in Vale stays pushed while you step inside houses and resets
  only when you walk back onto the World Map.
- **Battles clear neither range:** Fighting a random encounter never resets the
  puzzle you were solving.

## Code reference

- **[Game logic & tables (`games/tbs/src/game/`)](../../games/tbs/src/game/README.md):**
  File map, exact row counts for all seven `*_table.c` files,
  `gmMainRoutineRun`, `gmUnitCalculate`, `gmClassDetermine`, `syGameFlag*`, and
  combat math.
