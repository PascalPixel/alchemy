#ifndef ALCHEMY_MENU_PSYNERGY_STATE_H
#define ALCHEMY_MENU_PSYNERGY_STATE_H

#include "types.h"
#include "fixed_math.h"
#include "static_assert.h"
#include "menu/list_layout.h"
#include "window/window_sprite.h"
#include "field/sprite.h"

// The Psynergy menu: its windows, icons and cursors, the party members' tabs
// and the Psynergy listed for the chosen party member.
typedef struct PSYNERGY_MENU_STATE
{
    Uint8          unused[8];      // No view of the menu state names it (see
                                   // menu/README.md).
    Sint32         selectedMember; // The party member chosen.
    struct WINDOW *moneyWindow;    // SHOP_STATE's; not named here.
    struct WINDOW *auxiliaryWindow;
    WINDOW_SPR    *sideIcon[2];    // Each side's cursor.
    Sint8          tabIndex[2];    // Each side's party member, in memberTable.
    // Party members each side chooses from.
    Sint8          sideMemberCount[2];
    struct WINDOW *psynergyWindow;
    struct WINDOW *statusWindow;
    struct WINDOW *shortcutWindow;
    struct WINDOW *infoWindow;
    struct WINDOW *equipWindow; // ITEM_MENU_STATE's; not named here.
    struct WINDOW *listWindow;
    // ITEM_MENU_STATE's modalWindow and the two windows it never opens; not
    // named here.
    Uint8          itemWindows[12];
    WINDOW_SPR    *entryGridCursor;
    WINDOW_SPR    *entryIcons[32];
    WINDOW_SPR    *statusIcons[8];       // ITEM_MENU_STATE's; not named here.
    Uint8          unusedAfterIcons[36]; // No view of the menu state names it.
    struct WINDOW *msgWindow;
    // The cursor grid: its place and its size.
    Uint8          selectedColumn;
    Uint8          selectedRow;
    Uint8          columnCount;
    Uint8          rowCount;
    struct SPR    *memberSprites[8];   // The party members' figures.
    Sint16         memberX[8];         // Screen pixels.
    Sint16         memberY[8];         // Screen pixels.
    FIXED          memberScale[8];     // 16.16 fixed point, toFIXED(1) full
                                       // size.
    Uint16         sideRow[2];         // Each side's Psynergy row chosen.
    Uint16         sideAction[2];      // Each side's Psynergy chosen, as a
                                       // party member action entry.
    WINDOW_SPR    *cursor;             // ITEM_MENU_STATE's; not named here.
    Uint8          aroundBackdrop[72]; // DJINN_MENU_STATE's backdrop pointer at
                                       // 388; no view names the rest.
    Uint16         psynergies[32];     // The chosen party member's Psynergy
                                       // listed.
    // The party in order (gmPartyListMembers).
    Uint16         memberTable[8];
    Uint8          psynergyCount;
    Uint8          memberCount;
    Uint8          memberIds[2];             // The user and the target: [1] is
                                             // MENU_TARGET_WHOLE_PARTY for
                                             // Psynergy on the whole party.
    WINDOW_SPR    *cursorIcon;
    Uint16         flags;                    // bits: 1 the list shows the
                                             // shortcut help | 0 set after a
                                             // use or a cancelled target
    Uint16         skipSlide;                // 1 skips the cursor's next slide
                                             // once.
    Uint8          figureRow[24];            // ITEM_MENU_STATE's figures and
                                             // figureX, the row of four
                                             // figures; not named here.
    Sint16         slotY[4];                 // Screen pixels.
    Uint8          figurePhases[22];         // ITEM_MENU_STATE's figureScales
                                             // and DJINN_MENU_STATE's pair; not
                                             // named here.
    Sint16         useResult;                // The use's result message, after
                                             // MsgItemUseResult.
    Sint8          equipPreview;             // ITEM_MENU_STATE's; not named
                                             // here.
    Uint8          listMode;                 // ITEM_MENU_STATE's; not named
                                             // here.
    Uint8          unusedAfterListMode[2];   // No view of the menu state names
                                             // it.
    Sint8          selectedIndexByMember[8]; // Each party member's entry chosen
                                             // last.
    Uint8          mode;                     // 0 to use Psynergy; 1 or 2 to set
                                             // the L or R shortcut.
} PSYNERGY_MENU_STATE;

STATIC_ASSERT(offsetof(PSYNERGY_MENU_STATE, auxiliaryWindow) == 16);
STATIC_ASSERT(offsetof(PSYNERGY_MENU_STATE, psynergyWindow) == 32);
STATIC_ASSERT(offsetof(PSYNERGY_MENU_STATE, entryGridCursor) == 68);
STATIC_ASSERT(offsetof(PSYNERGY_MENU_STATE, entryIcons) == 72);
STATIC_ASSERT(offsetof(PSYNERGY_MENU_STATE, msgWindow) == 268);
STATIC_ASSERT(offsetof(PSYNERGY_MENU_STATE, selectedColumn) == 272);
STATIC_ASSERT(offsetof(PSYNERGY_MENU_STATE, selectedRow) == 273);
STATIC_ASSERT(offsetof(PSYNERGY_MENU_STATE, columnCount) == 274);
STATIC_ASSERT(offsetof(PSYNERGY_MENU_STATE, rowCount) == 275);
STATIC_ASSERT(offsetof(PSYNERGY_MENU_STATE, sideAction[0]) == 376);
STATIC_ASSERT(offsetof(PSYNERGY_MENU_STATE, psynergies) == 456);
STATIC_ASSERT(offsetof(PSYNERGY_MENU_STATE, psynergyCount) == 536);
STATIC_ASSERT(offsetof(PSYNERGY_MENU_STATE, memberIds) == 538);
STATIC_ASSERT(offsetof(PSYNERGY_MENU_STATE, selectedIndexByMember) == 608);
STATIC_ASSERT(offsetof(PSYNERGY_MENU_STATE, skipSlide) == 546);
STATIC_ASSERT(offsetof(PSYNERGY_MENU_STATE, memberSprites) == 276);
STATIC_ASSERT(offsetof(PSYNERGY_MENU_STATE, memberScale) == 340);

#endif
