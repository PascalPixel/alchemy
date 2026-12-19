#ifndef ALCHEMY_SHOP_FORGE_H
#define ALCHEMY_SHOP_FORGE_H

#include "types.h"

// What the forge does with a material, its recipe's second column; the item
// list shows it from MsgItemCondition on, after "----------" for an item the
// forge has no recipe for.
typedef enum FORGE_CONDITION
{
    FORGE_CONDITION_PROCESSED = 0, // "Processed": a rare material
    FORGE_CONDITION_RUSTED    = 1  // "Rusted": a rusty weapon
} FORGE_CONDITION;

// What the forge makes of one material: one of its results, by weight out of
// 100. A rusted weapon has one result.
typedef struct FORGE_RECIPE
{
    Sint16 item;       // the material
    Sint16 condition;  // FORGE_CONDITION
    Sint16 results[8]; // the items it may become, ended by 0 when fewer
    Sint16 weights[8]; // each result's chance, in percent
} FORGE_RECIPE;

extern const FORGE_RECIPE ForgeRecipes[];

const FORGE_RECIPE       *mnForgeFindRecipe(Sint32 itemId);
Bool                      mnForgeUnitHasMaterial(Sint32 unitId);

#endif
