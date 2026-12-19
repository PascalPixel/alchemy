#ifndef ALCHEMY_MENU_ITEM_STATE_H
#define ALCHEMY_MENU_ITEM_STATE_H

#include "types.h"
#include "fixed_math.h"
#include "static_assert.h"
#include "menu/list_layout.h"
#include "window/window_sprite.h"
#include "window/window.h"

struct SPR;

// The item menu's state, RamHeapSlots->menuState (HEAP_SLOT_MENU): its windows,
// the party figures, the items listed and the two choices a command makes. The
// Broken Seal's ITEM_MENU_STATE, whose names its members take: from itemWindow
// to the entry icons it lies 4 bytes further on than The Broken Seal's, and
// from questionWindow on 28 bytes closer, with the figures' ids after their
// scales. The status, Psynergy and Djinn screens read the members they share
// with it through it too.
typedef struct ITEM_MENU_STATE
{
    Uint8       unused[8];      // No view of the menu state names it.
    Sint32      selectedMember; // The party member chosen.
    WINDOW     *moneyWindow;    // SHOP_STATE's; not named here.
    WINDOW     *mainWindow;
    WINDOW_SPR *sideIcons[2];   // The two sides: the party member whose items
                                // are shown, and the one an item is given to.
    Sint8       sideIndex[2];   // The party member chosen, in memberIds.
    Sint8       sideCount[2];   // Party members to choose from.
    // No view of the menu state names it.
    Uint8       unusedAfterSides[4];
    WINDOW     *itemWindow;
    WINDOW     *statusWindow;
    WINDOW     *buttonHelpWindow;
    WINDOW     *infoWindow;
    WINDOW     *equipWindow;
    WINDOW     *listWindow;
    WINDOW     *unopenedWindow; // Never given a window; only closed.
    WINDOW     *modalWindow;
    // Never given a window; only closed.
    WINDOW     *secondUnopenedWindow;
    WINDOW_SPR *gridCursor;
    WINDOW_SPR *entryIcons[MENU_ENTRY_ICONS];
    Uint8       unusedAfterIcons[36]; // No view of the menu state names it.
    WINDOW     *questionWindow;
    // The cursor grid: its place and its size.
    Uint8       selectedColumn;
    Uint8       selectedRow;
    Uint8       columnCount;
    Uint8       rowCount;
    struct SPR *memberSprites[8];      // The party members' figures.
    Sint16      memberX[8];            // Screen pixels.
    Sint16      memberY[8];
    FIXED       memberScale[8];        // 16.16 fixed point, toFIXED(1) full
                                       // size.
    Sint16      memberSpriteIds[8];    // The party member each figure shows, -1
                                       // for none (mnCreatePartyFigures).
    Uint16      selectedSlots[2];      // Each side's inventory slot chosen.
    Uint16      selectedItems[2];      // Each side's inventory entry chosen.
    WINDOW_SPR *cursor;
    Uint8       unusedBeforeArrows[4]; // No view of the menu state names it.
    WINDOW_SPR *pageArrows[2];         // The up and down arrows beside the
                                       // party row (mnCursorCreate).
    Uint8       aroundBackdrop[68];    // DJINN_MENU_STATE's backdrop pointer at
                                       // offset 384; no view names the rest.
    Uint16      items[32];             // The inventory entries listed.
    // The party in order (gmPartyListMembersStub).
    Uint16      memberIds[8];
    Uint8       itemCount;
    Uint8       partyCount;
    Uint8       sideMember[2];  // Each side's party member.
    WINDOW_SPR *selectedItemIcon;
    Uint16      flags;          // 1 while the item's name and command grid stay
                                // on screen, so mnItemMenuChooseCommand skips
                                // their redraw (Japanese Details sets it).
    Sint16      completionFlag; // 1 skips the hand cursor's next slide once
                                // (mnCursorSlide); the item commands and
                                // mnItemMenuShowMessage set it.
    // The row of four figures the Djinn and status screens and the file list
    // show (mnDjinnFiguresInitTopRow): each one's sprite, place in screen
    // pixels and depth, and its scale in 16.16, which closes a quarter of its
    // gap to toFIXED(1) each tick, or holds -scale while negative.
    struct SPR *figures[4];
    Sint16      figureX[4];
    Sint16      figureY[4];
    FIXED       figureScales[4];
    Uint16      figureFacings[4];
    Uint8       unusedAfterFigures[6];    // DJINN_MENU_STATE's pair; not named
                                          // here.
    Sint16      msgOffset;                // The item use's result, after
                                          // MsgItemUseResult.
    Sint8       equipPreview;             // 1 while the stats preview a
                                          // removal, not an equip.
    Sint8       listMode;                 // The command chosen last; -1 for
                                          // none.
    Uint8       unusedAfterListMode[2];   // No view of the menu state names it.
    Sint8       selectedIndexByMember[8]; // Each party member's entry chosen
                                          // last.
    Uint8       mode;                     // PSYNERGY_MENU_STATE's; not named
                                          // here.
    Uint8       unusedAfterMode[3];       // No view of the menu state names it.
    Uint8       shopStock[638];           // SHOP_STATE's stock and party; not
                                          // named here.
    Uint16      resourceSlots[2];         // VRAM cache slots of the two arrow
                                          // pictures (mnLoadDjinnArrows).
    Uint8       shopKeeper[23];           // SHOP_STATE's cursor and keeper; not
                                          // named here.
    Sint8       memberSpritesShown;       // Nonzero while mnUpdatePartyFigures
                                          // places the party figures
                                          // (memberSprites); the shops clear it
                                          // while a details window covers them.
    Sint8       figuresShown;             // Nonzero while the row of four
                                          // figures is drawn
                                          // (mnDjinnFiguresSetShown).
    Uint8       shopEffects[1729];        // SHOP_STATE's particles; not named
                                          // here.
    // The five menu icons (mnIconLoadSlots): a sprite and a VRAM cache slot
    // each, queued while menuIconsShown is nonzero.
    ICON_SPR    menuIcons[5];
    Uint16      menuIconSlots[5];
    Sint8       menuIconsShown;
} ITEM_MENU_STATE;

STATIC_ASSERT(offsetof(ITEM_MENU_STATE, itemWindow) == 36);
STATIC_ASSERT(offsetof(ITEM_MENU_STATE, gridCursor) == 72);
STATIC_ASSERT(offsetof(ITEM_MENU_STATE, entryIcons) == 76);
STATIC_ASSERT(offsetof(ITEM_MENU_STATE, questionWindow) == 240);
STATIC_ASSERT(offsetof(ITEM_MENU_STATE, memberSprites) == 248);
STATIC_ASSERT(offsetof(ITEM_MENU_STATE, memberY) == 296);
STATIC_ASSERT(offsetof(ITEM_MENU_STATE, memberSpriteIds) == 344);
STATIC_ASSERT(offsetof(ITEM_MENU_STATE, selectedSlots) == 360);
STATIC_ASSERT(offsetof(ITEM_MENU_STATE, pageArrows) == 376);
STATIC_ASSERT(offsetof(ITEM_MENU_STATE, items) == 452);
STATIC_ASSERT(offsetof(ITEM_MENU_STATE, sideMember) == 534);
STATIC_ASSERT(offsetof(ITEM_MENU_STATE, flags) == 540);
STATIC_ASSERT(offsetof(ITEM_MENU_STATE, completionFlag) == 542);
STATIC_ASSERT(offsetof(ITEM_MENU_STATE, msgOffset) == 606);
STATIC_ASSERT(offsetof(ITEM_MENU_STATE, listMode) == 609);
STATIC_ASSERT(offsetof(ITEM_MENU_STATE, selectedIndexByMember) == 612);
STATIC_ASSERT(offsetof(ITEM_MENU_STATE, figures) == 544);
STATIC_ASSERT(offsetof(ITEM_MENU_STATE, figureFacings) == 592);
STATIC_ASSERT(offsetof(ITEM_MENU_STATE, resourceSlots) == 1262);
STATIC_ASSERT(offsetof(ITEM_MENU_STATE, memberSpritesShown) == 1289);
STATIC_ASSERT(offsetof(ITEM_MENU_STATE, menuIcons) == 3020);
STATIC_ASSERT(offsetof(ITEM_MENU_STATE, menuIconsShown) == 3090);

#endif
