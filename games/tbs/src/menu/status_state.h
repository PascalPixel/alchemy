#ifndef ALCHEMY_MENU_STATUS_STATE_H
#define ALCHEMY_MENU_STATUS_STATE_H

#include "types.h"
#include "fixed_math.h"
#include "static_assert.h"
#include "menu/list_layout.h"
#include "window/window_sprite.h"
#include "field/sprite.h"
#include "window/window.h"

// The state of the party member chooser and the Status menu, in the
// HEAP_SLOT_MENU heap slot, which each takes as it opens and frees before it
// returns.
typedef struct STATUS_SCREEN_STATE
{
    Uint8       unused[8];      // No view of the menu state names it (see
                                // menu/README.md).
    Sint32      selectedMember; // The party member chosen.
    // SHOP_STATE's; not named here.
    WINDOW     *moneyWindow;
    WINDOW     *memberWindow;
    WINDOW_SPR *memberCursors[2];
    Sint8       memberIndex[2]; // Each side's party member, in memberIds.
    // Party members each side chooses from.
    Sint8       memberCount[2];
    WINDOW     *actionWindow;
    WINDOW     *statusWindow;
    WINDOW     *unopenedWindow; // Never given a window; only cleared.
    WINDOW     *helpWindow;
    // ITEM_MENU_STATE's equipWindow to gridCursor; not named here.
    Uint8       itemWindows[24];
    WINDOW_SPR *entryIcons[32];
    WINDOW_SPR *statusIcons[8];
    // No view of the menu state names it.
    Uint8       unusedAfterIcons[36];
    WINDOW     *selectorWindow;
    Uint8       selectedColumn;
    Uint8       selectedRow;
    Uint8       columnCount;
    Uint8       rowCount;
    SPR        *memberSprites[8];
    Sint16      memberX[8]; // Screen pixels.
    Sint16      memberY[8]; // Screen pixels.
    // 16.16 fixed point, toFIXED(1) full size.
    FIXED       memberScale[8];
    Uint16      selectedSlots[2];
    Uint16      selectedActions[2];
    WINDOW_SPR *statusCursor;
    Uint8       aroundBackdrop[72]; // DJINN_MENU_STATE's backdrop pointer at
                                    // 388; no view names the rest.
    Uint16      entries[32];
    // The party in order (gmPartyListMembers).
    Uint16      memberIds[8];
    Uint8       entryCount;
    Uint8       partyCount;
    Uint8       selectedIds[2]; // Each side's party member.
    WINDOW_SPR *selectedIcon;
    Uint16      page;           // 3 for the party member chooser, 0 for the
                                // Status menu.
    Sint16      completionFlag; // ITEM_MENU_STATE's; not named here.
    SPR        *rowSprites[4];
    Sint16      rowX[4];        // Screen pixels.
    Sint16      rowY[4];        // Screen pixels.
} STATUS_SCREEN_STATE;

STATIC_ASSERT(offsetof(STATUS_SCREEN_STATE, memberWindow) == 16);
STATIC_ASSERT(offsetof(STATUS_SCREEN_STATE, memberCursors) == 20);
STATIC_ASSERT(offsetof(STATUS_SCREEN_STATE, statusWindow) == 36);
STATIC_ASSERT(offsetof(STATUS_SCREEN_STATE, entryIcons) == 72);
STATIC_ASSERT(offsetof(STATUS_SCREEN_STATE, selectorWindow) == 268);
STATIC_ASSERT(offsetof(STATUS_SCREEN_STATE, selectedColumn) == 272);
STATIC_ASSERT(offsetof(STATUS_SCREEN_STATE, memberSprites) == 276);
STATIC_ASSERT(offsetof(STATUS_SCREEN_STATE, memberY) == 324);
STATIC_ASSERT(offsetof(STATUS_SCREEN_STATE, selectedSlots) == 372);
STATIC_ASSERT(offsetof(STATUS_SCREEN_STATE, statusCursor) == 380);
STATIC_ASSERT(offsetof(STATUS_SCREEN_STATE, memberIds) == 520);
STATIC_ASSERT(offsetof(STATUS_SCREEN_STATE, selectedIds) == 538);
STATIC_ASSERT(offsetof(STATUS_SCREEN_STATE, page) == 544);
STATIC_ASSERT(offsetof(STATUS_SCREEN_STATE, rowSprites) == 548);
STATIC_ASSERT(offsetof(STATUS_SCREEN_STATE, rowX) == 564);
STATIC_ASSERT(sizeof(STATUS_SCREEN_STATE) == 580);

#endif
