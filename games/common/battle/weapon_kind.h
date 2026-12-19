#ifndef ALCHEMY_WEAPON_KIND_H
#define ALCHEMY_WEAPON_KIND_H

// BattleUnitWeaponKinds stores the weapon's item ID in the low nine bits
// and the kind shown during the attack above it.
#define WEAPON_ITEM_MASK  0x1ff
#define WEAPON_KIND_SHIFT 9

// Each game lists its own items in battle_unit_tables.c.
typedef enum BATTLE_WEAPON_KIND
{
    WEAPON_KIND_LONG_SWORD,
    WEAPON_KIND_LIGHT_BLADE,
    WEAPON_KIND_AXE,
    WEAPON_KIND_MACE,
    WEAPON_KIND_STAFF,
    WEAPON_KIND_ANKH,
    WEAPON_KIND_NONE // an item the list lacks
} BATTLE_WEAPON_KIND;

// A row of BattleUnitWeaponKinds: the item and its kind.
#define WEAPON(item, kind) ((item) | (kind) << WEAPON_KIND_SHIFT)

#endif
