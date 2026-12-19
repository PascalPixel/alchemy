#ifndef ALCHEMY_MENU_PSYNERGY_STATE_H
#define ALCHEMY_MENU_PSYNERGY_STATE_H

#include "types.h"
#include "fixed_math.h"
#include "static_assert.h"
#include "menu/list_layout.h"
#include "window/window_sprite.h"
#include "window/window.h"

struct SPR;

// The Psynergy menu's state (HEAP_SLOT_MENU): its windows, icons and cursors,
// the party members' tabs and the Psynergy listed for the chosen party member.
// The Broken Seal's PSYNERGY_MENU_STATE, laid out as ITEM_MENU_STATE is here.
// The menu's shared functions (mnCursorCreate, mnCursorSlide,
// mnPlacePartyFigures) read their cursor and figures through it, as The Broken
// Seal's do.
typedef struct PSYNERGY_MENU_STATE
{
    Uint8       unused[8];          // No view of the menu state names it.
    Sint32      selectedMember;     // The party member chosen.
    WINDOW     *moneyWindow;        // SHOP_STATE's; not named here.
    WINDOW     *auxiliaryWindow;
    WINDOW_SPR *sideIcon[2];        // Each side's cursor.
    Sint8       tabIndex[2];        // Each side's party member, in memberTable.
    Sint8       sideMemberCount[2]; // Party members each side chooses from.
    // No view of the menu state names it.
    Uint8       unusedAfterSides[4];
    WINDOW     *psynergyWindow;
    WINDOW     *statusWindow;
    WINDOW     *shortcutWindow;
    WINDOW     *infoWindow;
    WINDOW     *equipWindow; // ITEM_MENU_STATE's; not named here.
    WINDOW     *listWindow;
    // ITEM_MENU_STATE's modal window and the words around it; not named here.
    Uint8       modalWindows[12];
    WINDOW_SPR *entryGridCursor;
    WINDOW_SPR *entryIcons[MENU_ENTRY_ICONS];
    Uint8       unusedAfterIcons[36]; // No view of the menu state names it.
    WINDOW     *msgWindow;
    Uint8       cursorGrid[4];        // ITEM_MENU_STATE's cursor grid; not
                                      // named here.
    struct SPR *memberSprites[8];     // The party members' figures.
    Sint16      memberX[8];           // Screen pixels.
    Sint16      memberY[8];
    FIXED       memberScale[8];       // 16.16 fixed point, toFIXED(1) full
                                      // size.
    Sint16      memberSpriteIds[8];   // ITEM_MENU_STATE's; not named here.
    Uint16      sideRow[2];           // Each side's Psynergy row chosen.
    Uint16      sideAction[2];        // Each side's Psynergy chosen, as a party
                                      // member action entry.
    Uint8       itemCursor[8];        // ITEM_MENU_STATE's cursor and the word
                                      // after it; not named here.
    WINDOW_SPR *pageArrows[2];        // The up and down arrows beside the party
                                      // row (mnCursorCreate).
    Uint8       aroundBackdrop[68];   // DJINN_MENU_STATE's backdrop pointer at
                                      // offset 384; no view names the rest.
    Uint16      psynergies[32];       // The chosen party member's Psynergy
                                      // listed.
    // The party in order (gmPartyListMembersStub).
    Uint16      memberTable[8];
    Uint8       psynergyCount;
    Uint8       memberCount;
    Uint8       memberIds[2];             // The user and the target: [1] is
                                          // MENU_TARGET_WHOLE_PARTY for
                                          // Psynergy on the whole party.
    WINDOW_SPR *cursorIcon;
    Uint16      flags;                    // Bit 0 is set after a use or a
                                          // cancelled target.
    Uint16      skipSlide;                // 1 skips the cursor's next slide
                                          // once.
    Uint8       figureRow[62];            // ITEM_MENU_STATE's row of figures
                                          // and the pair after it; not named
                                          // here.
    Sint16      useResult;                // The use's result message, after
                                          // MsgItemUseResult.
    Uint8       listState[4];             // ITEM_MENU_STATE's equipPreview and
                                          // listMode; not named here.
    Sint8       selectedIndexByMember[8]; // Each party member's entry chosen
                                          // last.
    Uint8       mode;                     // 0 to use Psynergy; 1 or 2 to set
                                          // the L or R shortcut.
    Uint8       unusedAfterMode[3];       // No view of the menu state names it.
} PSYNERGY_MENU_STATE;

STATIC_ASSERT(offsetof(PSYNERGY_MENU_STATE, auxiliaryWindow) == 16);
STATIC_ASSERT(offsetof(PSYNERGY_MENU_STATE, psynergyWindow) == 36);
STATIC_ASSERT(offsetof(PSYNERGY_MENU_STATE, entryGridCursor) == 72);
STATIC_ASSERT(offsetof(PSYNERGY_MENU_STATE, msgWindow) == 240);
STATIC_ASSERT(offsetof(PSYNERGY_MENU_STATE, memberSprites) == 248);
STATIC_ASSERT(offsetof(PSYNERGY_MENU_STATE, memberScale) == 312);
STATIC_ASSERT(offsetof(PSYNERGY_MENU_STATE, sideAction) == 364);
STATIC_ASSERT(offsetof(PSYNERGY_MENU_STATE, pageArrows) == 376);
STATIC_ASSERT(offsetof(PSYNERGY_MENU_STATE, psynergies) == 452);
STATIC_ASSERT(offsetof(PSYNERGY_MENU_STATE, memberIds) == 534);
STATIC_ASSERT(offsetof(PSYNERGY_MENU_STATE, skipSlide) == 542);
STATIC_ASSERT(offsetof(PSYNERGY_MENU_STATE, useResult) == 606);
STATIC_ASSERT(offsetof(PSYNERGY_MENU_STATE, selectedIndexByMember) == 612);
STATIC_ASSERT(offsetof(PSYNERGY_MENU_STATE, mode) == 620);

#endif
