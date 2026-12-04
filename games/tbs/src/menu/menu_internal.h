#ifndef ALCHEMY_MENU_INTERNAL_H
#define ALCHEMY_MENU_INTERNAL_H

// What every part of the menu object shares: its includes, and the macros and
// types more than one part uses. menu.c includes it before the parts, and each
// part includes it too, so that a part read on its own resolves. It places no
// bytes.

#include "ability_ids.h"
#include "fixed_math.h"
#include "flags.h"
#include "item_ids.h"
#include "macros.h"
#include "static_assert.h"
#include "system.h"
#include "battle/battle.h"
#include "battle/stubs.h"
#include "field/field.h"
#include "field/engine_stubs.h"
#include "field/sprite.h"
#include "field/stubs.h"
#include "game/game.h"
#include "game/stubs.h"
#include "graphics/graphics.h"
#include "menu/djinn_menu.h"
#include "menu/menu.h"
#include "menu/paged_list.h"
#include "game/main_routine_state.h"
#include "shop/stubs.h"
#include "sound/stubs.h"
#include "text/msg_ids.h"
#include "window/battle_status.h"
#include "window/message_speed.h"

#include "window/screens.h"
#include "window/stubs.h"
#include "window/window.h"
#include "window/window_sprite.h"

// The icons the menus keep for their entries: items, Psynergy and Djinn.
#define MENU_ENTRY_ICONS     32

// Where an entry or category icon waits, just past the screen's bottom right
// corner, until a screen places it.
#define MENU_ICON_HIDDEN_X   (DISPLAY_WIDTH + 8)
#define MENU_ICON_HIDDEN_Y   (DISPLAY_HEIGHT + 8)

// The y a party or Djinni figure is parked at, below the screen, while a screen
// has no place for it.
#define MENU_FIGURE_HIDDEN_Y 200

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

// The item command grid, by row * 3 + column: Use, Equip and Details on top,
// Give, Remove and Drop below (mnItemMenuChooseCommand).
typedef enum ITEM_MENU_COMMAND
{
    ITEM_COMMAND_USE,
    ITEM_COMMAND_EQUIP,
    ITEM_COMMAND_DETAILS, // Details
    ITEM_COMMAND_GIVE,
    ITEM_COMMAND_REMOVE,
    ITEM_COMMAND_DROP
} ITEM_MENU_COMMAND;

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

// Game flags of the menus. Start was pressed: every menu screen unwinds and the
// whole menu closes.
#define FLAG_MENU_START_PRESSED 0x150
// The info window holds a message the next selection must not draw over.
#define FLAG_MENU_INFO_KEPT     0x151

// The target id the Psynergy screen passes for an action whose range is
// ABILITY_RANGE_ALL.
#define MENU_TARGET_WHOLE_PARTY 9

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
    ITEM_USE_RESULT_PP_FULL_UNUSED     = 9,  // a second "Your PP is maxed
                                             // out!", never chosen
    ITEM_USE_RESULT_POISON_PURGED      = 10, // "The poison was purged!"
    ITEM_USE_RESULT_NOT_POISONED       = 11, // "You're not poisoned."
    ITEM_USE_RESULT_REVIVED            = 12, // "You were revived!"
    ITEM_USE_RESULT_NOT_DOWN           = 13, // "You're not down."
    ITEM_USE_RESULT_CURSE_REMOVED      = 14, // "The curse was removed." (never
                                             // chosen)
    ITEM_USE_RESULT_NOT_CURSED         = 15, // "You are not cursed." (never
                                             // chosen)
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

// PSYNERGY_MENU_STATE.mode: what choosing a Psynergy does.
typedef enum PSYNERGY_MENU_MODE
{
    PSYNERGY_MODE_USE   = 0,
    PSYNERGY_MODE_SET_L = 1, // make it the L shortcut
    PSYNERGY_MODE_SET_R = 2  // make it the R shortcut
} PSYNERGY_MENU_MODE;

// The Psynergy shortcuts (mnPsynergyMenuSetShortcut).
typedef enum PSYNERGY_SHORTCUT
{
    PSYNERGY_SHORTCUT_L = 0,
    PSYNERGY_SHORTCUT_R = 1
} PSYNERGY_SHORTCUT;

// Which Psynergy mnPsynergyMenuCollectActions lists.
typedef enum PSYNERGY_LIST_MODE
{
    PSYNERGY_LIST_ALL       = 0, // field effect or usable in the field first,
                                 // then the rest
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
                                      // (fdHasItemCueStub), or its action is
                                      // usable neither in the field nor in
                                      // battle, and is used once the menu
                                      // closes.
    ITEM_USE_MODE_CHOOSE_MEMBER = 1,  // Choose a party member to use it on.
    // ABILITY_RANGE_ALL: the whole party at once.
    ITEM_USE_MODE_WHOLE_PARTY   = 2
} ITEM_USE_MODE;

// Whom mnItemMenuSelectTarget chooses.
typedef enum ITEM_TARGET_MODE
{
    ITEM_TARGET_USE  = 0, // the party member to use the item on
    ITEM_TARGET_GIVE = 1  // the party member to give it to
} ITEM_TARGET_MODE;

// The bytes of the menu state, heap block HEAP_SLOT_MENU. Each screen's run
// function takes the block as it opens and releases it as it closes.
#define MENU_STATE_SIZE        2672

// Inventory icons occupy five columns in the fifteen-slot list.
#define MENU_ITEM_GRID_COLUMNS 5
// The icon grids are eight wide: mnSpawnIconEntries and
// mnPsynergyMenuCreateEntryGrid make their icons a row at a time.
#define ICON_GRID_ROW          8
// The tile of the Item and Psynergy list windows' top border where the page
// numbers end, with their right arrow (mnPagedListDrawPageNumbers).
#define PAGE_NUMBERS_RIGHT     15

// What mnStatusPanelDraw shows below the name and statuses: the low byte of its
// mode.
typedef enum STAT_PANEL_KIND
{
    STATUS_PANEL_EXPERIENCE = 0, // class, HP, PP and experience
    STATUS_PANEL_EQUIP      = 2, // stats if equipped (or removed if
                                 // equipPreview); +1 draws same
    STATUS_PANEL_LEARN      = 4, // the Psynergy a Psynergy item teaches
    STATUS_PANEL_CLASS      = 6, // class, HP and PP; no call passes it
    STATUS_PANEL_STATS      = 8, // Attack, Defense, Agility and Luck (R held on
                                 // Item screen)
} STAT_PANEL_KIND;

// The panel kind in mnStatusPanelDraw's mode; the bits above it are
// STATUS_PANEL_LOWER_ONLY.
#define STATUS_PANEL_KIND_MASK  0xff
// Keeps the open window, the name and the statuses, and redraws only the part
// below them.
#define STATUS_PANEL_LOWER_ONLY 0x100

// The information side's text: outside Japanese it is drawn character by
// character into the window's tiles, so clearing it redraws the empty window;
// the Japanese edition decodes it into the text canvas (mnTextDrawMessage), so
// clearing it releases the canvas's window sprites.
#define MENU_RESET_DESCRIPTION_WINDOW                                          \
    JAPANESE_OR(mnWindowSpriteClearListStub, mnWindowSpriteRedrawSavedRectStub)
#define MENU_DRAW_DESCRIPTION                                                  \
    JAPANESE_OR(mnTextDrawMessageStub, mnTextDrawMessageAsTilesStub)

// Status labels use the Latin font's pixel positions or the Japanese tile grid.
#define MENU_DRAW_STATUS_LABEL                                                 \
    JAPANESE_OR(mnTextDrawStringInWindowStub, mnTextDrawStringAtOffsetStub)

// Text colours of the status panel's numbers.
#define TEXT_COLOR_LOW_HP TEXT_COLOR_YELLOW // HP under a quarter of the maximum
#define TEXT_COLOR_NO_HP  TEXT_COLOR_RED    // HP 0
#define TEXT_COLOR_NORMAL TEXT_COLOR_WHITE  // the window text's default colour

// WINDOW_SPR.motion as the menu sets it: shown, or hidden but kept.
#define ICON_SHOWN        1  // WINDOW_SPRITE_MOTION_STILL
#define ICON_HIDDEN       13 // WINDOW_SPRITE_MOTION_HIDDEN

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

// mnDjinnMenuRunPreview's pages for a give or trade, which R cycles; the first
// two also index its per-member page counts.
typedef enum DJINN_COMPARE_PAGE
{
    DJINN_COMPARE_PAGE_GIVER    = 0, // the giver's stats and Psynergy
    DJINN_COMPARE_PAGE_RECEIVER = 1, // the receiver's stats and Psynergy
    DJINN_COMPARE_PAGE_BOTH     = 2  // both party members' stats, shown first
} DJINN_COMPARE_PAGE;

// What the Djinn menu's choosers return.
typedef enum DJINN_MENU_RESULT
{
    DJINN_RESULT_START       = -2, // Start: the Djinn menu closes.
    DJINN_RESULT_BACK        = -1,
    DJINN_RESULT_CHOSEN      = 1,  // A on a Djinni.
    // A on the preview's "Is this OK?"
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

// DJINN_MENU_BACKDROP.tutorialStep: where the Djinn tutorial is. Each lesson's
// own steps follow it: each waits its ticks, then presses a key for the player
// and goes on to the next. mnDjinnMenuSelectDjinn runs most;
// mnDjinnMenuRunPreview presses A on each preview.
typedef enum DJINN_TUTORIAL_STEP
{
    DJINN_TUTORIAL_OFF               = 0,
    DJINN_TUTORIAL_GIVE              = 1,  // Giving a Djinni and setting it:
                                           // "To give your Djinni to someone
                                           // else..."
    DJINN_TUTORIAL_GIVE_PICK         = 2,  // A, taking the Djinni.
    DJINN_TUTORIAL_GIVE_MOVE         = 3,  // Right, to the next party member.
    DJINN_TUTORIAL_GIVE_DROP         = 4,  // A there.
    DJINN_TUTORIAL_GIVE_PREVIEW      = 5,  // A on the give preview.
    DJINN_TUTORIAL_SET_AFTER_GIVE    = 6,  // "After choosing who will take the
                                           // Djinni, you can set it."
    DJINN_TUTORIAL_SET_SPARE         = 7,  // As DJINN_TUTORIAL_SET_AFTER_GIVE;
                                           // no step leads here.
    DJINN_TUTORIAL_SET_PICK          = 8,  // A, taking the Djinni.
    DJINN_TUTORIAL_SET_CHOOSE        = 9,  // A on its own column.
    DJINN_TUTORIAL_SET_CHANGES       = 10, // "Setting a Djinni changes your
                                           // attributes and maybe even your
                                           // class."
    DJINN_TUTORIAL_CLASS_PSYNERGY    = 11, // "When your class changes, the
                                           // Psynergy you can use may also
                                           // change."
    DJINN_TUTORIAL_SET_PREVIEW       = 12, // A on the set preview.
    DJINN_TUTORIAL_SET_DONE          = 13, // B, out of the menu.
    DJINN_TUTORIAL_POWERS            = 14, // The Djinn's powers: "Each Djinni
                                           // has different powers."
    DJINN_TUTORIAL_POWERS_TALK       = 15, // Flint's three lines on the powers.
    DJINN_TUTORIAL_POWERS_WAIT       = 16, // A wait.
    DJINN_TUTORIAL_POWERS_WAIT_MORE  = 17, // Another wait.
    DJINN_TUTORIAL_POWERS_PICK       = 18, // A, taking the Djinni.
    DJINN_TUTORIAL_POWERS_PICK_SPARE = 20, // As DJINN_TUTORIAL_POWERS_PICK; no
                                           // step leads here.
    DJINN_TUTORIAL_POWERS_MOVE       = 21, // Left.
    DJINN_TUTORIAL_POWERS_CHOOSE     = 22, // A there.
    DJINN_TUTORIAL_POWERS_PREVIEW    = 23, // A on the preview.
    DJINN_TUTORIAL_POWERS_DONE       = 24, // B, out of the menu.
    DJINN_TUTORIAL_POWERS_END        = 25, // Nothing more is pressed.
    DJINN_TUTORIAL_RECOVERY          = 27, // Recovery after a summon: "After a
                                           // Djinni has been used to summon..."
    // Waits for the player's A, then presses B.
    DJINN_TUTORIAL_CLOSE             = 28
} DJINN_TUTORIAL_STEP;

// mnDjinnMenuSelectDjinn's two choosers.
typedef enum DJINN_SELECT_MODE
{
    DJINN_SELECT_DJINNI = 0, // a Djinni in any party member's column
    DJINN_SELECT_ACTION = 1  // what to do with the Djinni chosen
} DJINN_SELECT_MODE;

// The window map entry of the first element icon, in BASIC_COLORS_PALETTE; the
// four elements follow it in order (ELEMENT).
#define DJINN_ELEMENT_TILE      (BG_TILE_PALETTE(BASIC_COLORS_PALETTE) | 1)

// The tile of BG character block 1 the Djinn backdrop's border tile is copied
// to (menu_djinn.c); the preview screens blink it (menu_djinn_preview.c).
#define DJINN_CHANGE_ARROW_TILE 150
#define DJINN_CHANGE_ARROW_VRAM                                                \
    (BG_CHAR_BLOCK(1) + DJINN_CHANGE_ARROW_TILE * TILE_SIZE_4BPP)

// A Djinn list entry's party member, element and index (DJINN_ENTRY_MEMBER,
// _ELEMENT and _INDEX), shifted down.
#define DJINN_MEMBER(v)  (((v) & 0xf00) >> 8)
#define DJINN_ELEMENT(v) (((v) & 0xe0) >> 5)
#define DJINN_NUMBER(v)  ((v) & 0x1f)

// The preview loop's four operations, as its confirmation text describes them
// (mnDjinnMenuRunPreview's mode).
typedef enum DJINN_COMPARE_OPERATION
{
    DJINN_COMPARE_TRADE   = 0,
    DJINN_COMPARE_GIVE    = 1,
    DJINN_COMPARE_STANDBY = 2,
    DJINN_COMPARE_SET     = 3
} DJINN_COMPARE_OPERATION;

// Which of the two arrows a menu loaded into its resourceSlots
// (mnLoadStatArrows, or mnLoadDjinnArrows in the Djinn menu) stands beside a
// stat that would change.
typedef enum STAT_ARROW
{
    STAT_ARROW_UP,
    STAT_ARROW_DOWN
} STAT_ARROW;

#endif
