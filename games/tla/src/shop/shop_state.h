#ifndef ALCHEMY_SHOP_STATE_H
#define ALCHEMY_SHOP_STATE_H

#include "types.h"
#include "fixed_math.h"
#include "stddef.h"
#include "static_assert.h"
#include "field/field_particle.h"
#include "game/item.h"
#include "window/cursor.h"
#include "window/window_sprite.h"

// The sanctum's particle slots (SHOP_STATE.effects), and the sparkles a burst
// sends of them.
#define SANCTUM_PARTICLE_COUNT 24
#define SANCTUM_BURST_SPARKLES 18

// The shop's state (heap slot 220, the menus' state), as The Broken Seal's
// SHOP_STATE, its lists longer here: the windows, the party row, the stock, the
// hand cursor and its icons, what the player chose, the sanctum service's
// particles and the item icon grid.
typedef struct SHOP_STATE
{
    Uint8          unused[8];           // No view of the menu state names it.
    Sint32         selectedMember;      // The menu screens' chosen party
                                        // member; not named here.
    void          *moneyWindow;         // The coins window.
    Uint8          menuSides[20];       // The menu screens' first window and
                                        // their two sides; not named here.
    void          *itemWindow;
    Uint8          menuWindows[208];    // The menu screens' windows, icons and
                                        // cursor grid; not named here.
    void          *partyMemberIcons[8]; // The party row's sprites.
    Sint16         partyMemberX[8];     // Pixels.
    Sint16         partyMemberY[8];
    FIXED          partyMemberScale[8]; // 16.16 fixed point, toFIXED(1) full
                                        // size.
    Uint8          menuLists[280];      // The menu screens' choices, entries
                                        // and party and the row of figures; not
                                        // named here.
    Sint16         stockItemIds[301];   // The items on sale, ended by 0.
    Sint16         partyMemberIds[9];   // The party in order.
    MENU_CURSOR    cursor;              // The hand cursor.
    // VRAM cache slots of the six cursor icons, loaded when the state is set up
    // and freed with it.

    // The hand.
    Uint16         cursorIcon;
    Uint16         prevPageIcon;
    Uint16         nextPageIcon;
    Uint16         gemIcon;
    Uint16         statUpIcon;
    Uint16         statDownIcon;
    Uint8          unusedBeforeKeeper[2]; // No view of the menu state names it.
    Uint16         keeperGraphics;        // The shopkeeper's animation; picks
                                          // the portrait.
    Uint16         selectedItem;          // The item being bought, sold or
                                          // repaired.
    // No view of the menu state names it.
    Uint8          unusedAfterSelection[4];
    Sint16         stockCount;
    Sint8          partyMemberCount;
    Uint8          cursorFrame;                     // The ticks the hand cursor
                                                    // takes to its next place.
    Sint8          shopType;                        // The stock row's type
                                                    // (SHOP_TYPE).
    Sint8          action;                          // The counter or service
                                                    // chosen (SHOP_ACTION or
                                                    // SANCTUM_SERVICE).
    Sint8          burstMember;                     // The sanctum's party
                                                    // member whose pose is
                                                    // randomized; -1 for none.
    Uint8          memberSpritesShown;              // ITEM_MENU_STATE's:
                                                    // nonzero while
                                                    // mnUpdatePartyFigures
                                                    // places the party figures;
                                                    // cleared while a details
                                                    // window covers them.
    Uint8          figuresShown;                    // ITEM_MENU_STATE's; not
                                                    // named here.
    Sint8          itemMode;                        // The item picker's check:
                                                    // 0 for an item to drop, 1
                                                    // for one to remove.
    FIELD_PARTICLE effects[SANCTUM_PARTICLE_COUNT]; // The sanctum service's
                                                    // particles.
    Uint8          menuIcons[72];                   // ITEM_MENU_STATE's five
                                                    // menu icons; not named
                                                    // here.
    ICON_SPR       iconSprites[INVENTORY_SLOTS];    // The item icon grid
                                           // (mnItemIconGridShowInventory): a
                                           // sprite and a VRAM cache slot
                                           // (ICON_NONE when empty) for each
                                           // inventory slot.
    Uint16         iconSlots[INVENTORY_SLOTS];
    Sint8 iconsVisible; // Nonzero while mnItemIconGridDraw queues the icons.
    void *listWindow;   // The party row's window at the sell and forge
                        // counters.
} SHOP_STATE;

STATIC_ASSERT(offsetof(SHOP_STATE, itemWindow) == 36);
STATIC_ASSERT(offsetof(SHOP_STATE, partyMemberIcons) == 248);
STATIC_ASSERT(offsetof(SHOP_STATE, partyMemberScale) == 312);
STATIC_ASSERT(offsetof(SHOP_STATE, stockItemIds) == 624);
STATIC_ASSERT(offsetof(SHOP_STATE, partyMemberIds) == 1226);
STATIC_ASSERT(offsetof(SHOP_STATE, cursor) == 1244);
STATIC_ASSERT(offsetof(SHOP_STATE, keeperGraphics) == 1274);
STATIC_ASSERT(offsetof(SHOP_STATE, stockCount) == 1282);
STATIC_ASSERT(offsetof(SHOP_STATE, action) == 1287);
STATIC_ASSERT(offsetof(SHOP_STATE, effects) == 1292);
STATIC_ASSERT(offsetof(SHOP_STATE, iconSprites) == 3092);
STATIC_ASSERT(offsetof(SHOP_STATE, iconsVisible) == 3302);
STATIC_ASSERT(offsetof(SHOP_STATE, listWindow) == 3304);
STATIC_ASSERT(sizeof(SHOP_STATE) == 3308);

#endif
