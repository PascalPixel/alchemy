#ifndef ALCHEMY_GAME_INVENTORY_SLOTS_H
#define ALCHEMY_GAME_INVENTORY_SLOTS_H

#include "types.h"
#include "game/item.h"

// Keep occupied slots in order and clear the unused tail after removing
// an item or saving an inventory snapshot. An empty slot is zero.
static inline void gmInventoryCompactSlots(Sint16 *inventory)
{
    Sint32 usedSlots = 0;
    Sint32 slot;

    for (slot = 0; slot < INVENTORY_SLOTS; slot++)
    {
        if (inventory[slot] != 0)
            inventory[usedSlots++] = inventory[slot];
    }
    for (; usedSlots < INVENTORY_SLOTS; usedSlots++)
        inventory[usedSlots] = 0;
}

#endif
