#ifndef ALCHEMY_MENU_INTERNAL_H
#define ALCHEMY_MENU_INTERNAL_H

// What every part of the menu object shares: its includes and the declarations
// its parts disagreed on. menu.c includes it before the parts, and each part
// includes it too, so that a part read on its own still resolves.

#include "types.h"
#include "battle/battle.h"
#include "battle/blitter.h"
#include "battle/battle_action_run.h"
#include "battle/battle_unit.h"
#include "game/stubs.h"
#include "debug/debug.h"
#include "djinn_ids.h"
#include "edition.h"
#include "field/field.h"
#include "field/field_engine.h"
#include "field/field_script.h"
#include "field/sprite.h"
#include "fixed_math.h"
#include "flags.h"
#include "game/character.h"
#include "game/game.h"
#include "game/inventory.h"
#include "game/item.h"
#include "shop/stubs.h"
#include "graphics/display_transition.h"
#include "graphics/glyph.h"
#include "window/window_sprite.h"
#include "graphics/render_placement.h"
#include "field/stubs.h"
#include "item_ids.h"
#include "macros.h"
#include "menu/djinn_menu.h"
#include "menu/menu.h"
#include "menu/paged_list.h"
#include "window/select.h"
#include "sound/sound.h"
#include "sounds.h"
#include "static_assert.h"
#include "system.h"
#include "game/main_routine_state.h"
#include "text/msg_ids.h"
#include "edition_values.h"
#include "window/battle_status.h"
#include "window/screens.h"
#include "window/stubs.h"
#include "window/window.h"

#define TEXT_COLOR_NORMAL     TEXT_COLOR_WHITE // the window text's default colour

// WINDOW_SPR.motion as the menu sets it: shown, or hidden but kept.
#define ICON_SHOWN            WINDOW_SPRITE_MOTION_STILL
#define ICON_HIDDEN           WINDOW_SPRITE_MOTION_HIDDEN

// The menus' list entries, each with an icon sprite.
#define MENU_ENTRY_ICONS      32
// Where an entry icon waits, just past the screen's bottom right corner, until
// a screen places it.
#define MENU_ICON_HIDDEN_X    (DISPLAY_WIDTH + 8)
#define MENU_ICON_HIDDEN_Y    (DISPLAY_HEIGHT + 8)
// The y a party or Djinn figure is parked at below the screen, where the
// projected placement does not draw it.
#define MENU_FIGURE_HIDDEN_Y  200
// The bytes of BG character block 1 the Item menu (in every edition but the
// Japanese) and the script's item picker (in the German, Spanish, French and
// Italian editions) keep aside and fill with a pattern while they are open.
#define MENU_SAVED_TILE_BYTES 8192

// The Djinn change mnDjinnMenuDrawStatPreview previews, with the Djinn in the
// state's sides removePairSlot and addPairSlot.
typedef enum DJINN_PREVIEW_MODE
{
    DJINN_PREVIEW_ADD_AND_SET = 0, // the other's Djinni is added and set
    DJINN_PREVIEW_UNSET       = 1, // the chosen Djinni is unset
    DJINN_PREVIEW_TRADE       = 2, // trade: own Djinni unset if set; other's
                                   // added, set if it was
    DJINN_PREVIEW_NO_CHANGE   = 3, // nothing changes; maximum HP and PP shown
    DJINN_PREVIEW_ADD         = 4  // the other's Djinni is added, set if it was
} DJINN_PREVIEW_MODE;

// What the Djinn menu's choosers return.
typedef enum DJINN_MENU_RESULT
{
    DJINN_RESULT_START       = -2, // Start: the Djinn menu closes.
    DJINN_RESULT_BACK        = -1,
    DJINN_RESULT_CHOSEN      = 1,  // A on a Djinni.
    // A on the preview's "Is this OK?".
    DJINN_RESULT_CONFIRMED   = 1,
    DJINN_RESULT_SET         = 1,
    DJINN_RESULT_STANDBY     = 2,
    DJINN_RESULT_GIVE        = 3,
    DJINN_RESULT_TRADE       = 4,
    DJINN_RESULT_SET_NOW     = 5, // The four commands applied without their
                                  // preview, which no chooser returns.
    DJINN_RESULT_STANDBY_NOW = 6,
    // L: the party member's status.
    DJINN_RESULT_STATUS      = 7,
    DJINN_RESULT_GIVE_NOW    = 8,
    DJINN_RESULT_TRADE_NOW   = 9,
    // Select: the help.
    DJINN_RESULT_HELP        = 10
} DJINN_MENU_RESULT;

// DJINN_MENU_BACKDROP.tutorialStep: where the Djinn tutorial is. The tutorial
// plays the menu itself, one scripted press a step, after a wait counted in
// ticks (mnDjinnMenuSelectDjinn and, on the preview screens,
// mnDjinnMenuRunPreview).
typedef enum DJINN_TUTORIAL_STEP
{
    DJINN_TUTORIAL_OFF               = 0,
    DJINN_TUTORIAL_GIVE              = 1,  // Giving a Djinni and setting it:
                                           // "To give your Djinni to someone
                                           // else, move it like this."
    DJINN_TUTORIAL_GIVE_PICK         = 2,  // A on the Djinni.
    DJINN_TUTORIAL_GIVE_MOVE         = 3,  // Right, to the next party member.
    DJINN_TUTORIAL_GIVE_DROP         = 4,  // A there.
    DJINN_TUTORIAL_GIVE_PREVIEW      = 5,  // A on the preview.
    DJINN_TUTORIAL_SET               = 6,  // "After choosing who gets the
                                           // Djinni, you can "set" it."
    DJINN_TUTORIAL_SET_SPARE         = 7,  // As DJINN_TUTORIAL_SET; no step
                                           // leads here.
    DJINN_TUTORIAL_SET_PICK          = 8,  // A on the Djinni.
    DJINN_TUTORIAL_SET_CHOOSE        = 9,  // A on its own column.
    DJINN_TUTORIAL_SET_CHANGES       = 10, // The preview: "Setting a Djinni
                                           // changes your attributes and
                                           // sometimes even your class."
    DJINN_TUTORIAL_CLASS_PSYNERGY    = 11, // The preview: "When your class
                                           // changes, the Psynergy you can use
                                           // may also change."
    DJINN_TUTORIAL_SET_PREVIEW       = 12, // A on the preview.
    DJINN_TUTORIAL_SET_DONE          = 13, // B, out of the menu.
    // The Djinn's powers: a wait, then "Each Djinni has different, unique
    // powers." and the two lines after it.
    DJINN_TUTORIAL_POWERS            = 14,
    DJINN_TUTORIAL_POWERS_TALK       = 15,
    DJINN_TUTORIAL_POWERS_WAIT       = 16,
    DJINN_TUTORIAL_POWERS_WAIT_MORE  = 17,
    DJINN_TUTORIAL_POWERS_PICK       = 18, // A on the Djinni.
    DJINN_TUTORIAL_POWERS_PICK_SPARE = 20, // As DJINN_TUTORIAL_POWERS_PICK; no
                                           // step leads here.
    DJINN_TUTORIAL_POWERS_MOVE       = 21, // Left.
    DJINN_TUTORIAL_POWERS_CHOOSE     = 22, // A there.
    DJINN_TUTORIAL_POWERS_PREVIEW    = 23, // A on the preview.
    DJINN_TUTORIAL_POWERS_DONE       = 24, // B, out of the menu.
    DJINN_TUTORIAL_POWERS_END        = 25, // Nothing more is pressed.
    DJINN_TUTORIAL_RECOVERY          = 27, // Recovery after a summon.
    // Waits for the player's A, then presses B.
    DJINN_TUTORIAL_CLOSE             = 28
} DJINN_TUTORIAL_STEP;

// What mnDjinnMenuGetEntryState says of a Djinni in the list.
typedef enum DJINNI_STATE
{
    DJINNI_STATE_STANDBY    = 0, // on standby: R sets it
    DJINNI_STATE_SET        = 1, // set: R puts it on standby
    DJINNI_STATE_RECOVERING = 2  // neither: recovering from a summon
} DJINNI_STATE;

// mnDjinnMenuSelectDjinn's two choosers.
typedef enum DJINN_SELECT_MODE
{
    DJINN_SELECT_DJINNI = 0, // a Djinni in any party member's column
    DJINN_SELECT_ACTION = 1  // what to do with the Djinni chosen
} DJINN_SELECT_MODE;

// The tile of BG character block 1 the Djinn backdrop's border tile is copied
// to (menu_djinn.c); the preview screens blink it (menu_djinn_preview.c).
#define DJINN_BACKDROP_BORDER_TILE 150
#define DJINN_BACKDROP_BORDER_VRAM                                             \
    (BG_CHAR_BLOCK(1) + DJINN_BACKDROP_BORDER_TILE * TILE_SIZE_4BPP)

// The preview loop's four operations, as its confirmation text describes them
// (mnDjinnMenuRunPreview's mode).
typedef enum DJINN_COMPARE_OPERATION
{
    DJINN_COMPARE_TRADE   = 0,
    DJINN_COMPARE_GIVE    = 1,
    DJINN_COMPARE_STANDBY = 2,
    DJINN_COMPARE_SET     = 3
} DJINN_COMPARE_OPERATION;

// A Djinn list entry's party member, element and index, shifted down.
#define DJINN_MEMBER(entry)                                                    \
    (((entry) & DJINN_ENTRY_MEMBER) >> DJINN_ENTRY_MEMBER_SHIFT)
#define DJINN_ENTRY_ELEMENT_OF(entry)                                          \
    (((entry) & DJINN_ENTRY_ELEMENT) >> DJINN_ENTRY_ELEMENT_SHIFT)
#define DJINN_NUMBER(entry) ((entry) & DJINN_ENTRY_INDEX)

// Placing the lists' entry icons in their grids, and a window's bounds, which
// several screens share.
void mnPlaceEntryIconInGrid(WINDOW_SPR *icon,
                            Sint32      index,
                            Sint32      originX,
                            Sint32      originY,
                            Sint32      columns);
void mnPsynergyMenuPlaceEntryIcon(
    WINDOW_SPR **icons, Sint32 index, Sint32 x, Sint32 y, Sint32 columns);
void mnItemMenuPlaceIcon(
    WINDOW_SPR **icons, Sint32 index, Sint32 x, Sint32 y, Sint32 columns);
void mnWindowSetBounds(
    WINDOW *window, Sint32 x, Sint32 y, Sint32 width, Sint32 height);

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
    void       *memberSprites[8];      // The party members' figures.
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
    void       *figures[4];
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

// The state of the party member chooser and the Status menu (HEAP_SLOT_MENU),
// which each takes as it opens and frees before it returns. The Broken Seal's
// STATUS_SCREEN_STATE, laid out as ITEM_MENU_STATE is here.
typedef struct STATUS_SCREEN_STATE
{
    Uint8       unused[8];      // No view of the menu state names it.
    Sint32      selectedMember; // The party member chosen.
    // SHOP_STATE's; not named here.
    WINDOW     *moneyWindow;
    WINDOW     *memberWindow;
    WINDOW_SPR *memberCursors[2];
    Sint8       memberIndex[2]; // Each side's party member, in memberIds.
    Sint8       memberCount[2]; // Party members each side chooses from.
    // No view of the menu state names it.
    Uint8       unusedAfterSides[4];
    WINDOW     *actionWindow;
    WINDOW     *statusWindow;
    WINDOW     *unopenedWindow;  // Never given a window; only cleared.
    WINDOW     *helpWindow;
    Uint8       itemWindows[24]; // ITEM_MENU_STATE's equipWindow to gridCursor;
                                 // not named here.
    WINDOW_SPR *entryIcons[MENU_ENTRY_ICONS];
    // No view of the menu state names it.
    Uint8       unusedAfterIcons[36];
    WINDOW     *selectorWindow;
    Uint8       selectedColumn;
    Uint8       selectedRow;
    Uint8       columnCount;
    Uint8       rowCount;
    void       *memberSprites[8];
    Sint16      memberX[8];     // Screen pixels.
    Sint16      memberY[8];
    FIXED       memberScale[8]; // 16.16 fixed point, toFIXED(1) full size.
    // ITEM_MENU_STATE's; not named here.
    Sint16      memberSpriteIds[8];
    Uint16      selectedSlots[2];
    Uint16      selectedActions[2];
    WINDOW_SPR *statusCursor;
    Uint8       unusedBeforeArrows[4]; // No view of the menu state names it.
    WINDOW_SPR *pageArrows[2];         // The up and down arrows beside the
                                       // party row (mnCursorCreate).
    Uint8       aroundBackdrop[68];    // DJINN_MENU_STATE's backdrop pointer at
                                       // offset 384; no view names the rest.
    Uint16      entries[32];
    // The party in order (gmPartyListMembersStub).
    Uint16      memberIds[8];
    Uint8       entryCount;
    Uint8       partyCount;
    Uint8       selectedIds[2]; // Each side's party member.
    WINDOW_SPR *selectedIcon;
    Uint16      page;           // 3 for the party member chooser, 0 for the
                                // Status menu.
    Sint16      completionFlag; // ITEM_MENU_STATE's; not named here.
    void       *rowSprites[4];
    Sint16      rowX[4];        // Screen pixels.
    Sint16      rowY[4];
} STATUS_SCREEN_STATE;

STATIC_ASSERT(offsetof(STATUS_SCREEN_STATE, memberWindow) == 16);
STATIC_ASSERT(offsetof(STATUS_SCREEN_STATE, actionWindow) == 36);
STATIC_ASSERT(offsetof(STATUS_SCREEN_STATE, entryIcons) == 76);
STATIC_ASSERT(offsetof(STATUS_SCREEN_STATE, selectorWindow) == 240);
STATIC_ASSERT(offsetof(STATUS_SCREEN_STATE, selectedColumn) == 244);
STATIC_ASSERT(offsetof(STATUS_SCREEN_STATE, memberY) == 296);
STATIC_ASSERT(offsetof(STATUS_SCREEN_STATE, selectedSlots) == 360);
STATIC_ASSERT(offsetof(STATUS_SCREEN_STATE, statusCursor) == 368);
STATIC_ASSERT(offsetof(STATUS_SCREEN_STATE, pageArrows) == 376);
STATIC_ASSERT(offsetof(STATUS_SCREEN_STATE, memberIds) == 516);
STATIC_ASSERT(offsetof(STATUS_SCREEN_STATE, selectedIds) == 534);
STATIC_ASSERT(offsetof(STATUS_SCREEN_STATE, page) == 540);
STATIC_ASSERT(offsetof(STATUS_SCREEN_STATE, rowSprites) == 544);
STATIC_ASSERT(offsetof(STATUS_SCREEN_STATE, rowX) == 560);
STATIC_ASSERT(sizeof(STATUS_SCREEN_STATE) == 576);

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
    void       *memberSprites[8];     // The party members' figures.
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

// The menu object's functions its parts call before their definitions, or with
// declarations of their own that disagree.
void mnStatusPanelDrawHpPp(UNIT *unit, WINDOW *window);
void mnTextDrawStatComparison(const UNIT *after,
                              const UNIT *before,
                              WINDOW     *window);

// Tags the parts name in prototypes before the part that defines them.
struct DJINN_MENU_BACKDROP;

// What several parts call, declared once here for all of them.
Sint32 gmInventoryEquipStub(Sint32 unitId, Sint32 slot);
void   mnMarkChosenMember(void *unused, Sint32 index, Sint32 count);
Sint32 mnMoveGridCursor(Sint32 *selection, Sint32 count, Sint32 columns);
Sint32 fdSpriteStartAnimationStub(void *object, Sint32 argument);
Sint32
mnStatusScreenListStatuses(Uint8 *ailments, Sint32 requested, Sint32 memberId);
void   mnItemMenuDrawEquipment(WINDOW *window, Sint32 memberId, Sint32 mode);
Sint32 mnAbilityApplyToTargets(Sint32 abilityId,
                               Sint32 userId,
                               Sint32 targetId,
                               Sint32 plainPower);
void   mnAbilityPlayUseSound(Sint32 abilityId);
void   mnFreeArrows(void);
// One 4-bit tile (class_change_arrow.4bpp) the Djinn menus copy into the
// backdrop's frame; the Djinn preview blinks it, drawing it and a fill of the
// window background in turn every four ticks.
extern Uint8 MenuBackdropBorderTile[];
// The draw slot of the party and Djinn figures the menus place, among the
// windows' sprites.
#define MENU_FIGURE_DEPTH (OAM_DEPTH_WINDOW + 10)
// Places a sprite through the field's projected placement, facing as an actor
// faces, into draw slot `depth`.
void fdRenderApplyProjectedPlacementAtDepthStub(SPR           *object,
                                                SPR_PLACEMENT *pos,
                                                SPR_SCALE     *scale,
                                                Sint32         facing,
                                                Sint32         depth);

// The result of using an item or Psynergy from the menu: its message, counted
// from MsgItemUseResult (mnAbilityApplyToTargets).
typedef enum ITEM_USE_RESULT
{
    ITEM_USE_RESULT_HP_FULLY_RECOVERED = 0,  // "You recovered all HP!"
    ITEM_USE_RESULT_HP_RECOVERED       = 1,  // "You recovered HP!"
    ITEM_USE_RESULT_HP_NOT_RECOVERED   = 2,  // "You couldn't recover HP."
    ITEM_USE_RESULT_PARTY_HP_RECOVERED = 3,  // "Everyone recovered HP!"
    ITEM_USE_RESULT_HP_FULL            = 4,  // "Your HP is maxed out!"
    ITEM_USE_RESULT_PP_FULLY_RECOVERED = 5,  // "You recovered all PP!"
    ITEM_USE_RESULT_PP_RECOVERED       = 6,  // "You recovered some PP!"
    ITEM_USE_RESULT_PP_FULL            = 7,  // "Your PP is maxed out!"
    ITEM_USE_RESULT_PARTY_PP_RECOVERED = 8,  // "Everyone recovered PP!"
    ITEM_USE_RESULT_PP_FULL_UNUSED     = 9,  // second "Your PP is maxed out!"
                                             // (no use chooses it)
    ITEM_USE_RESULT_POISON_PURGED      = 10, // "The poison was purged!"
    ITEM_USE_RESULT_NOT_POISONED       = 11, // "You're not poisoned."
    ITEM_USE_RESULT_REVIVED            = 12, // "You were revived!"
    ITEM_USE_RESULT_NOT_DOWN           = 13, // "You're not down."
    ITEM_USE_RESULT_CURSE_REMOVED      = 14, // "The curse was removed." (no use
                                             // chooses it)
    ITEM_USE_RESULT_NOT_CURSED         = 15, // "You are not cursed." (no use
                                             // chooses it)
    ITEM_USE_RESULT_MAX_HP_UP          = 16, // "Your maximum HP increased!"
    ITEM_USE_RESULT_MAX_PP_UP          = 17, // "Your maximum PP increased!"
    ITEM_USE_RESULT_AGILITY_UP         = 18, // "Your Agility increased!"
    ITEM_USE_RESULT_LUCK_UP            = 19, // "Your Luck increased!"
    ITEM_USE_RESULT_ATTACK_UP          = 20, // "Your Attack increased!"
    ITEM_USE_RESULT_DEFENSE_UP         = 21  // "Your Defense increased!"
} ITEM_USE_RESULT;

// STATUS_SCREEN_STATE.page: which screen the party member row belongs to.
typedef enum STAT_SCREEN_PAGE
{
    STATUS_SCREEN_PAGE_STATUS  = 0, // the Status menu (mnStatusScreenRun)
    STATUS_SCREEN_PAGE_CHOOSER = 3  // The party member chooser
                                    // (mnPartyMemberChooserOpen)
} STAT_SCREEN_PAGE;

// Which Psynergy mnPsynergyMenuCollectActions lists.
typedef enum PSYNERGY_LIST_MODE
{
    PSYNERGY_LIST_ALL       = 0, // those with a field effect or field-usable
                                 // first, then the rest
    PSYNERGY_LIST_SHORTCUTS = 1, // only those that work on the field
    PSYNERGY_LIST_FIELD     = 2  // those with a field effect or usable in the
                                 // field
} PSYNERGY_LIST_MODE;

// How the item menu can use an item (mnItemClassifyUseMode).
typedef enum ITEM_USE_MODE
{
    ITEM_USE_MODE_UNUSABLE      = -1, // It cannot be used here: it has no
                                      // action, it is equipment the party
                                      // member cannot wear or that teaches
                                      // Psynergy, or its action is usable only
                                      // in battle.
    ITEM_USE_MODE_FROM_FIELD    = 0,  // It works on the field
                                      // (fdHasPsynergyCueStub), or its action
                                      // is usable neither in the field nor in
                                      // battle, and is used once the menu
                                      // closes.
    ITEM_USE_MODE_CHOOSE_MEMBER = 1,  // Choose a party member to use it on.
    // ABILITY_RANGE_ALL: the whole party at once.
    ITEM_USE_MODE_WHOLE_PARTY   = 2
} ITEM_USE_MODE;

// Inventory icons occupy five columns in the fifteen-slot list.
#define MENU_ITEM_GRID_COLUMNS 5

// The item and Psynergy lists' page numbers end, with their right arrow, at
// tile 15 of the list window's top border.
#define PAGE_NUMBERS_RIGHT     15

// The x of the item and Psynergy lists' help line, "L R: Change Char"
// (MsgChangeCharacterHelp), on the list window's bottom row: the Japanese line
// starts further in.
#define CHANGE_HELP_X          JAPANESE_OR(16, 0)

// The statuses the Status screens show, as mnStatusScreenListStatuses fills
// them: one byte each, nonzero while the party member has it.
typedef enum UNIT_STAT
{
    CHARACTER_DOWN,   // HP 0; listed only when the caller asks for it
    CHARACTER_POISON, // UNIT.poison 1
    CHARACTER_VENOM,  // UNIT.poison any other nonzero value
    CHARACTER_CURSE,  // UNIT.curse nonzero
    CHARACTER_HAUNT,  // UNIT.haunt nonzero
    CHARACTER_AILMENT_COUNT
} UNIT_STAT;

// Status labels use the Latin font's pixel positions or the Japanese tile grid.
#define MENU_DRAW_STATUS_LABEL                                                 \
    JAPANESE_OR(mnTextDrawStringInWindowStub, mnTextDrawStringAtOffsetStub)

// mnDjinnMenuRunPreview's pages for a give or trade, which R cycles; the first
// two also index its per-member page counts.
typedef enum DJINN_COMPARE_PAGE
{
    DJINN_COMPARE_PAGE_GIVER    = 0, // the giver's stats and Psynergy
    DJINN_COMPARE_PAGE_RECEIVER = 1, // the receiver's stats and Psynergy
    DJINN_COMPARE_PAGE_BOTH     = 2  // both party members' stats, shown first
} DJINN_COMPARE_PAGE;

// The Japanese status panel's PP row, "EP    /": label and slash in one string,
// drawn by the unit summary.
extern const Uint8 StatusPanelPpRowString[];
// The Japanese status panel's HP row, "HP    /", the slash already in its cell
// at 48.
extern const Uint8 StatusPanelHpRowString[];
// The HP label outside Japan, in each language's form ("KP" in German, "PV" in
// Spanish and French, "PS" in Italian).
extern const Uint8 StatusPanelHpString[];
// The PP label outside Japan, which every language writes "PP".
extern const Uint8 StatusPanelPpString[];
// The slash between a current and maximum figure on the status panel, outside
// Japan.
extern const Uint8 StatusPanelSlashString[];
// Draws a number right-aligned in a field ending at pixel x of a window: the HP
// and PP figures outside Japan.
void               mnTextDrawNumberRightAligned(Sint32  number,
                                                WINDOW *window,
                                                Sint32  x,
                                                Sint32  y);

// A status panel request: the panel's kind in the low byte, and a bit to draw
// only its lower part.
#define STATUS_PANEL_LOWER_ONLY 0x100
#define STATUS_PANEL_KIND_MASK  0xff

// What the status panel shows in its lower part (STATUS_PANEL_KIND_MASK's
// bits): the experience, the equipment, the Psynergy learned, the class, the
// stats, or the equipment with the class it would give.
typedef enum STATUS_PANEL_KIND
{
    STATUS_PANEL_EXPERIENCE  = 0,
    STATUS_PANEL_EQUIP       = 2,
    STATUS_PANEL_LEARN       = 4,
    STATUS_PANEL_CLASS       = 6,
    STATUS_PANEL_STATS       = 8,
    STATUS_PANEL_EQUIP_CLASS = 9
} STATUS_PANEL_KIND;

// What mnPagedListHandleInput did with the keys this tick.
typedef enum PAGED_LIST_MOVE
{
    PAGED_LIST_UNMOVED     = -1, // nothing moved, or the list is empty
    PAGED_LIST_ROW_MOVED   = 0,  // the cursor moved on the page
    PAGED_LIST_PAGE_TURNED = 1
} PAGED_LIST_MOVE;

// The stat arrows: the small up and down arrows the menu loads into its two
// VRAM cache slots (mnLoadStatArrows).
typedef enum STAT_ARROW
{
    STAT_ARROW_UP,
    STAT_ARROW_DOWN
} STAT_ARROW;

#define MENU_TARGET_WHOLE_PARTY 9 // memberIds[1] for the whole party

// Cross-unit internal prototypes shared by the split translation units.
WINDOW *mnCursorCreate(void *state);
void    mnCursorPos(Sint32 xOffset, Sint32 yOffset);
void    mnCursorSlide(Sint32 x, Sint32 y);
void    mnDjinnMenuDrawEntry(WINDOW *window, Sint32 x, Sint32 y, Sint32 entry);
Sint32  mnDjinnMenuDrawPairPreview(Sint32 mode, Sint32 pageIndex);
Sint32  mnDjinnMenuDrawStatPreview(void  *window,
                                   Sint32 x,
                                   Sint32 y,
                                   Sint32 memberId,
                                   Sint32 removePairSlot,
                                   Sint32 addPairSlot,
                                   Sint32 previewMode,
                                   Sint32 page,
                                   Sint32 side);
void    mnDrawCoins(WINDOW *window);
Sint32  mnGetDjinnGiveMessage(void);
void    mnHideEmptyEntryIcons(const Uint16 *items);
void    mnInitState(Sint32 unused);
void    mnItemMenuClose(void);
Sint32  mnItemMenuCollectItems(UNIT *owner, Uint16 *items, Sint32 mode);
void    mnItemMenuDrawIcons(Uint16 *inventoryEntries, Sint32 iconStyle);
void    mnItemMenuDrawMessage(Sint32 unused, Sint32 msg);
void    mnItemMenuHideAllIcons(void);
void    mnItemMenuInit(Sint32 x, Sint32 y, Sint32 mode, Sint32 columns);
void    mnItemMenuPlaceIcons(Sint32 layout);
void    mnItemMenuShowMessage(Sint32 msg, Sint32 x, Sint32 y);
Sint32  mnItemMenuSort(Uint16 *inventory, Sint32 mode);
void    mnPagedListDrawPageNumbers(WINDOW *window,
                                   Sint32  itemCount,
                                   Sint32  pageSize,
                                   Sint32  selectedPage,
                                   Sint32  rightEdge);
Sint32  mnPagedListHandleInput(Sint32  horizontal,
                               Sint32  count,
                               Sint32  pageSize,
                               Sint32 *cursor,
                               Sint32 *page);
void    mnPaletteLightenHighlight(Sint32 paletteNumber);
Sint32  mnPsynergyListDifference(PSYNERGY_ENTRY *before,
                                 PSYNERGY_ENTRY *after,
                                 Uint16         *actionsOut,
                                 Sint32         *gainedCountOut,
                                 Sint32         *lostCountOut);
Sint32  mnPsynergyMenuCollectActions(UNIT *unit, Uint16 *actions, Sint32 mode);
void    mnPsynergyMenuDrawPsynergyIcons(Uint16 *psynergies);
void    mnPsynergyMenuPlaceEntryIcons(Sint32 originX,
                                      Sint32 originY,
                                      Sint32 columns);
void    mnReloadMemberPortrait(void *menu, Sint32 unit);
void    mnSetPageIcons(
       Sint32 pageSize, Sint32 first, WINDOW *window, Sint32 x, Sint32 y);
void mnSpawnIconEntries(void *rawMenu, WINDOW *window);
void mnStartWatchingStart(void);
void mnStatusPanelDraw(WINDOW *unused, Sint32 owner, Sint32 slot, Sint32 mode);
void mnStopWatchingStart(void);
Sint32 mnUseSoundPlay(Sint32 sound);
void   mnWindowCloseIfOpen(void *handle, Sint32 release);
void   mnWindowSetHighlightRect(const WINDOW *window,
                                Sint32        x,
                                Sint32        y,
                                Sint32        width,
                                Sint32        height,
                                Uint32        palette);
Sint32 mnWindowUpdateOrCreate(
    void *handle, Sint32 x, Sint32 y, Sint32 w, Sint32 h, Sint32 flags);
Sint32 mnWrapIndex(Sint32 value, Sint32 modulus);

#endif
