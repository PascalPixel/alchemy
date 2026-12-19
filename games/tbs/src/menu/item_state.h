#ifndef ALCHEMY_MENU_ITEM_STATE_H
#define ALCHEMY_MENU_ITEM_STATE_H

#include "types.h"
#include "fixed_math.h"
#include "static_assert.h"
#include "menu/list_layout.h"
#include "window/window_sprite.h"
#include "field/sprite.h"

// The item menu's state, in the HEAP_SLOT_MENU heap slot: its windows, the
// party figures, the items listed and the two choices a command makes.
typedef struct ITEM_MENU_STATE
{
    Uint8          unused[8];      // No view of the menu state names it (see
                                   // menu/README.md).
    Sint32         selectedMember; // The party member chosen.
    struct WINDOW *moneyWindow;    // SHOP_STATE's; not named here.
    struct WINDOW *mainWindow;
    WINDOW_SPR    *sideIcons[2];   // The two sides: the party member whose
                                   // items are shown, and the one an item is
                                   // given to.
    Sint8          sideIndex[2];   // The party member chosen, in memberIds; -1
                                   // for none at first.
    // Party members to choose from; 1 at first.
    Sint8          sideCount[2];
    struct WINDOW *itemWindow;
    struct WINDOW *statusWindow;
    struct WINDOW *buttonHelpWindow;
    struct WINDOW *descriptionWindow;
    struct WINDOW *equipWindow;
    struct WINDOW *listWindow;
    struct WINDOW *unopenedWindow;       // Never given a window; only closed.
    struct WINDOW *modalWindow;
    struct WINDOW *secondUnopenedWindow; // Never given a window; only closed.
    // Only prepared by name.
    WINDOW_SPR    *gridCursor;
    WINDOW_SPR    *entryIcons[MENU_ENTRY_ICONS];
    WINDOW_SPR    *statusIcons[8];
    Uint8          unusedAfterIcons[36]; // No view of the menu state names it.
    struct WINDOW *questionWindow;
    // The cursor grid: its place and its size, 1 by 1 at first.
    Uint8          selectedColumn;
    Uint8          selectedRow;
    Uint8          columnCount;
    Uint8          rowCount;
    struct SPR    *memberSprites[8];   // The party members' figures.
    Sint16         memberX[8];         // Screen pixels.
    Sint16         memberY[8];         // Screen pixels.
    FIXED          memberScale[8];     // 16.16 fixed point, toFIXED(1) full
                                       // size.
    Uint16         selectedSlots[2];   // Each side's inventory slot chosen.
    Uint16         selectedItems[2];   // Each side's inventory entry chosen.
    WINDOW_SPR    *cursor;
    Uint8          aroundBackdrop[72]; // DJINN_MENU_STATE's backdrop pointer at
                                       // 388; no view names the rest.
    Uint16         items[32];          // The inventory entries listed.
    // The party in order (gmPartyListMembers).
    Uint16         memberIds[8];
    Uint8          itemCount;
    Uint8          partyCount;
    Uint8          sideMember[2];  // Each side's party member.
    WINDOW_SPR    *selectedItemIcon;
    Uint16         flags;          // 1 while the item's name and command grid
                                   // are drawn.
    Sint16         completionFlag; // Set to 1 as item commands end; not read by
                                   // name.
    // The row of four figures the Djinn and status screens show
    // (menu_djinn_figures.c): each one's sprite and place in screen pixels, and
    // its scale in 16.16, which closes a third of its gap to toFIXED(1) each
    // tick, or holds -scale while negative.
    struct SPR    *figures[4];
    Sint16         figureX[4];
    Sint16         figureY[4];
    Sint32         figureScales[4];
    Uint8          unusedAfterFigures[6];    // DJINN_MENU_STATE's pair; not
                                             // named here.
    Sint16         msgOffset;                // The item use's result, after
                                             // MsgItemUseResult.
    Sint8          equipPreview;             // 1 while the stats preview a
                                             // removal, not an equip.
    Uint8          listMode;                 // The command chosen last
                                             // (ITEM_MENU_COMMAND); -1 for
                                             // none.
    Uint8          unusedAfterListMode[2];   // No view of the menu state names
                                             // it.
    Sint8          selectedIndexByMember[8]; // Each party member's entry chosen
                                             // last.
    Uint8          mode;                     // Not named through this struct;
                                             // PSYNERGY_MENU_STATE.mode.
    Uint8          shopStock[297];           // SHOP_STATE's stock, party and
                                             // cursor; not named here.
    Uint16         resourceSlots[2];         // VRAM cache slots of two arrow
                                             // pictures.
} ITEM_MENU_STATE;

STATIC_ASSERT(offsetof(ITEM_MENU_STATE, sideIcons) == 20);
STATIC_ASSERT(offsetof(ITEM_MENU_STATE, sideIndex) == 28);
STATIC_ASSERT(offsetof(ITEM_MENU_STATE, sideCount) == 30);
STATIC_ASSERT(offsetof(ITEM_MENU_STATE, itemWindow) == 32);
STATIC_ASSERT(offsetof(ITEM_MENU_STATE, descriptionWindow) == 44);
STATIC_ASSERT(offsetof(ITEM_MENU_STATE, gridCursor) == 68);
STATIC_ASSERT(offsetof(ITEM_MENU_STATE, entryIcons) == 72);
STATIC_ASSERT(offsetof(ITEM_MENU_STATE, statusIcons) == 200);
STATIC_ASSERT(offsetof(ITEM_MENU_STATE, questionWindow) == 268);
STATIC_ASSERT(offsetof(ITEM_MENU_STATE, selectedColumn) == 272);
STATIC_ASSERT(offsetof(ITEM_MENU_STATE, selectedRow) == 273);
STATIC_ASSERT(offsetof(ITEM_MENU_STATE, columnCount) == 274);
STATIC_ASSERT(offsetof(ITEM_MENU_STATE, rowCount) == 275);
STATIC_ASSERT(offsetof(ITEM_MENU_STATE, memberSprites) == 276);
STATIC_ASSERT(offsetof(ITEM_MENU_STATE, memberX) == 308);
STATIC_ASSERT(offsetof(ITEM_MENU_STATE, memberY) == 324);
STATIC_ASSERT(offsetof(ITEM_MENU_STATE, memberScale) == 340);
STATIC_ASSERT(offsetof(ITEM_MENU_STATE, selectedSlots) == 372);
STATIC_ASSERT(offsetof(ITEM_MENU_STATE, selectedItems) == 376);
STATIC_ASSERT(offsetof(ITEM_MENU_STATE, cursor) == 380);
STATIC_ASSERT(offsetof(ITEM_MENU_STATE, items) == 456);
STATIC_ASSERT(offsetof(ITEM_MENU_STATE, memberIds) == 520);
STATIC_ASSERT(offsetof(ITEM_MENU_STATE, itemCount) == 536);
STATIC_ASSERT(offsetof(ITEM_MENU_STATE, sideMember) == 538);
STATIC_ASSERT(offsetof(ITEM_MENU_STATE, selectedItemIcon) == 540);
STATIC_ASSERT(offsetof(ITEM_MENU_STATE, figures) == 548);
STATIC_ASSERT(offsetof(ITEM_MENU_STATE, msgOffset) == 602);
STATIC_ASSERT(offsetof(ITEM_MENU_STATE, equipPreview) == 604);
STATIC_ASSERT(offsetof(ITEM_MENU_STATE, selectedIndexByMember) == 608);
STATIC_ASSERT(offsetof(ITEM_MENU_STATE, mode) == 616);
STATIC_ASSERT(offsetof(ITEM_MENU_STATE, resourceSlots) == 914);
STATIC_ASSERT(sizeof(ITEM_MENU_STATE) == 920);

#endif
