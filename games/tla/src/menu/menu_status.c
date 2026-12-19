// The party member chooser and the Status menu: its party member row and its
// status, Psynergy, range and equipment pages.

#include "menu_internal.h"
#include "item_state.h"
#include "psynergy_state.h"
#include "battle/battle.h"
#include "field/field_engine.h"
#include "flags.h"
#include "game/inventory.h"
#include "game/stubs.h"
#include "graphics/display_transition.h"
#include "macros.h"
#include "menu/djinn_menu.h"
#include "menu/menu.h"
#include "menu/paged_list.h"
#include "menu/status.h"
#include "sound/sound.h"
#include "sounds.h"
#include "text/msg_ids.h"
#include "window/screens.h"
#include "window/stubs.h"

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

// The steps of the Status menu (mnStatusScreenRunPages).
typedef enum STATUS_SCREEN_STEP
{
    STATUS_STEP_MEMBER    = 0, // choose a party member
    STATUS_STEP_STATUS    = 1, // their status page
    STATUS_STEP_PSYNERGY  = 2, // their Psynergy page
    STATUS_STEP_EQUIPMENT = 3  // their equipment page
} STATUS_SCREEN_STEP;

// The page modes of mnStatusScreenDrawStatusPage and mnStatusScreenDrawTopRows,
// in the mode's low byte: the party row's summary, or the full status page,
// with the elemental levels, Power and Resist.
enum
{
    STATUS_PAGE_SUMMARY = 0,
    STATUS_PAGE_FULL    = 1
};

// A bit over the page mode: draw without clearing the window first, as for a
// window just opened.
#define STATUS_PAGE_NO_CLEAR          (1 << 8)
#define STATUS_PAGE_MODE_MASK         (STATUS_PAGE_NO_CLEAR - 1)

// The worn items' rows in mnItemMenuDrawEquipment's window, 16 pixels apart:
// weapon, helm, shield and armor from the top. A slot's label stands on its
// row, its item's name a line below, and its icon at EQUIPPED_ICON_X on screen.
#define EQUIPPED_ROW_Y(row)           ((row) * 16)
#define EQUIPPED_ICON_X               216
#define EQUIPPED_ICON_Y(row)          (EQUIPPED_ROW_Y(row) + 32)

// The Djinn figures stand in a row 32 pixels apart, at y STATUS_FIGURE_ROW_Y,
// over the status page's Djinn counts. On the full status page those stand
// three tiles higher, and the figures at STATUS_FIGURE_FULL_PAGE_ROW_Y; the
// pages after it put them above the screen.
#define STATUS_FIGURE_X(index)        (130 + (index) * 32)
#define STATUS_FIGURE_ROW_Y           128
#define STATUS_FIGURE_FULL_PAGE_ROW_Y 104
#define STATUS_FIGURE_HIDDEN_Y        -16

// The Djinn list (mnStatusScreenShowDjinnList): a column for each element, its
// Djinni figure standing over it.
#define DJINN_LIST_COLUMN_WIDTH       56
#define DJINN_LIST_FIGURE_X(element)  (32 + (element) * DJINN_LIST_COLUMN_WIDTH)
#define DJINN_LIST_FIGURE_Y           56
// The rows of each element's column on a page of the Djinn list.
#define DJINN_LIST_PAGE_ROWS          9
// The rows a page of the Psynergy and item lists shows: Japanese fits six, the
// other editions five.
#define STATUS_LIST_PAGE_ROWS         JAPANESE_OR(6, 5)
// The window map entry of the first element icon, in STATUS_COLORS_PALETTE as
// TILEMAP_ENTRY_ICON gives it; the four elements follow it in order.
#define STATUS_ELEMENT_TILE           (BG_TILE_PALETTE(STATUS_COLORS_PALETTE) | 1)

// The status page's four element columns, 4 tiles apart from tile 15, where
// each element's icon stands; its figures end left of it.
#define STATUS_ELEMENT_X(element)     (((element) * 4 + 15) * 8)

// The info window under the Psynergy and item lists describes the row under the
// cursor: Japanese draws its text as text and takes it away to clear it, the
// other editions draw it as tiles and redraw the window over them.
#if LANGUAGE == LANGUAGE_JAPANESE
#    define mnStatusScreenClearInfo mnWindowSpriteClearListStub
#    define mnStatusScreenDrawInfo  mnTextDrawMessageStub
#else
#    define mnStatusScreenClearInfo mnWindowSpriteRedrawSavedRectStub
#    define mnStatusScreenDrawInfo  mnTextDrawMessageAsTilesStub
#endif

void   mnStatusScreenInit(Sint32 unusedA,
                          Sint32 unusedB,
                          Sint32 unusedC,
                          Sint32 unusedD);

Sint32 mnPartyMemberChooserRun(void);

// Lets the player choose one party member, over the field. Returns the chosen
// party member's id, or -1 when the player backs out. Owns the menu state
// (HEAP_SLOT_MENU) while it runs and frees it before returning.
Sint32 mnPartyMemberChooserOpen(void)
{
    STATUS_SCREEN_STATE *state = (STATUS_SCREEN_STATE *)slHeapSlotAllocate(
        HEAP_SLOT_MENU, MENU_STATE_SIZE);
    Sint32 result;
    Sint32 index;

    RamHeapSlots->actorSystem->suspended = 1;
    mnWindowDrawBorderStub(0, 0, 30, 20);
    slSynch(1);
    mnInitState(0);

    state->partyCount = gmPartyListMembersStub(state->memberIds);
    mnStatusScreenInit(0, 3, 0, 7);
    state->selectorWindow =
        mnWindowCreateStub(13, 0, 17, 5, WINDOW_FLAG_INSTANT);
    for (index = 0; index < 4; index++)
        state->memberY[index] = MENU_MEMBER_Y;
    state->page = STATUS_SCREEN_PAGE_CHOOSER;

    result      = mnPartyMemberChooserRun();

    mnWindowSpriteClearListStub(state->statusWindow);
    mnItemMenuClose();
    RamHeapSlots->actorSystem->suspended = 0;
    slSynch(1);
    slHeapSlotRelease(HEAP_SLOT_MENU);
    return result;
}

Sint32 mnStatusScreenSelectMember(Sint32 slot);

// The party member chooser's loop. Returns the chosen party member's id, or -1.
Sint32 mnPartyMemberChooserRun(void)
{
    STATUS_SCREEN_STATE *state  = RamHeapSlots->menuState;
    Sint32               result = 0;

    do
    {
        state->selectedSlots[0] = 0;
        if (mnStatusScreenSelectMember(0) == -1)
        {
            result = -1;
            break;
        }
        result = state->selectedIds[0];
    } while (0);
    return result;
}

Sint32 mnStatusScreenRunPages(void);

void   mnIconLoadSlots(void);
void   mnIconReleaseSlots(void);

// The window tiles the Status menu saves and restores.
#define STATUS_SAVED_TILE_BYTES 10240

// The Status screen, the field menu's Status, over the field: saves the
// background palettes and the window tiles it draws over, sets up the party
// row, the five command icons and, when the party has Djinn, the Djinn figures,
// runs the status pages, then puts everything back.
Sint32 mnStatusScreenRun(void)
{
    STATUS_SCREEN_STATE *state = (STATUS_SCREEN_STATE *)slHeapSlotAllocate(
        HEAP_SLOT_MENU, MENU_STATE_SIZE);
    void       *palette = slHeapAllocateEWRAM(64);
    void       *tiles   = slHeapAllocateEWRAM(STATUS_SAVED_TILE_BYTES);
    Sint32      result  = -1;
    HEAP_SLOTS *heap;
    SCREEN_TRANSITION_STATE *transition;
    Uint32                   saved;
    Uint16                  *page;

    heap                         = RamHeapSlots;
    transition                   = heap->screenTransition;
    heap->actorSystem->suspended = 1;
    mnWindowDrawBorderStub(0, 0, 30, 20);
    slSynch(1);
    saved                     = (Uint16)transition->outsideLayers;
    // Window 0 shows only the windows' layer and the sprites.
    transition->outsideLayers = WININ_WIN0_BG0 | WININ_WIN0_OBJ;
    mnSuspendFieldEvents();
    mnInitState(0);
    page              = &state->page;
    *page             = 0;
    state->partyCount = gmPartyListMembersStub(state->memberIds);
    mnStatusScreenInit(0, 3, 0, 7);
    slWordsCopy(palette, (void *)BG_PLTT, 64);
    slWordsCopy(tiles, (void *)BG_CHAR_BLOCK(1), STATUS_SAVED_TILE_BYTES);
    mnPaletteLightenHighlight(HIGHLIGHT_PALETTE);
    slDMAXCopy(
        (void *)OBJ_PLTT, (void *)BG_PLTT, DMA_COPY_HALFWORDS(16), REG_DMA3);
    slDMAXCopy(
        (void *)&BG_PLTT_COLOR(HIGHLIGHT_PALETTE, WINDOW_BACKGROUND_COLOR),
        (void *)&BG_PLTT_COLOR(0, TEXT_BACKGROUND_COLOR),
        DMA_COPY_HALFWORDS(1),
        REG_DMA3);
    slDMAXCopy((void *)OBJ_PLTT,
               (void *)&BG_PLTT_COLOR(STATUS_COLORS_PALETTE, 0),
               DMA_COPY_HALFWORDS(16),
               REG_DMA3);
    slDMAXCopy(
        (void *)&BG_PLTT_COLOR(WINDOW_PALETTE, WINDOW_BACKGROUND_COLOR),
        (void *)&BG_PLTT_COLOR(STATUS_COLORS_PALETTE, TEXT_BACKGROUND_COLOR),
        DMA_COPY_HALFWORDS(1),
        REG_DMA3);
    mnTextUseExtraTilesStub(1);
    state->selectorWindow =
        mnWindowCreateStub(13, 0, 17, 5, WINDOW_FLAG_INSTANT);
    if (gmPartySumDjinnCountsStub(result) != 0)
        mnDjinnFiguresInitTopRow();
    mnPageArrowsDrawStub(PAGE_ARROW_VRAM);
    mnIconLoadSlots();
    mnStartWatchingStart();
    *page  = 0;

    result = mnStatusScreenRunPages();

    mnStopWatchingStart();
    mnIconReleaseSlots();
    mnWindowSpriteClearListStub(state->statusWindow);
    mnDjinnFiguresReleaseTopRow();
    mnResumeFieldEvents();
    mnWindowDrawBorderStub(0, 0, 30, 20);
    slSynch(1);
    mnWindowMarkVisibleTextTilesStub();
    mnTextUseExtraTilesStub(0);
    slWordsCopy((void *)BG_PLTT, palette, 64);
    slWordsCopy((void *)BG_CHAR_BLOCK(1), tiles, STATUS_SAVED_TILE_BYTES);
    slHeapRelease(tiles);
    slHeapRelease(palette);
    ((WIN_STATE *)heap->windowState)->holdTilemapUpload = 1;
    mnItemMenuClose();
    mnWindowDrawBorderStub(0, 0, 30, 20);
    slHeapSlotRelease(HEAP_SLOT_MENU);
    heap->actorSystem->suspended = 0;
    transition->outsideLayers    = saved;
    slSynch(1);
    mnWindowEraseBorderRectStub(0, 0, 30, 20);
    ((WIN_STATE *)heap->windowState)->holdTilemapUpload = 0;
    return result;
}

void   mnIconSetActive(Sint32 active);
Sint32 mnStatusScreenRunStatusPage(void);
Sint32 mnStatusScreenRunPsynergyPage(void);
Sint32 mnStatusScreenRunEquipmentPage(void);

// The Status menu's pages: choose a party member, then their status page, A for
// their Psynergy page and A again for their equipment page, whose A goes back
// round to the status page; B on any page goes back to the party member row.
// Returns -1 when the player backs out of the party member row or presses
// Start.
Sint32 mnStatusScreenRunPages(void)
{
    STATUS_SCREEN_STATE *state = (STATUS_SCREEN_STATE *)RamHeapSlots->menuState;
    Sint32               step  = STATUS_STEP_MEMBER;
    Sint32               finished = step;
    Sint32               result   = 0;

    while (!finished && !slGameFlagGet(FLAG_MENU_START_PRESSED))
    {
        switch (step)
        {
            case STATUS_STEP_MEMBER:
                state->selectedSlots[0] = finished;
                slSetEvent(mnUpdatePartyFigures, EVENT_PASS_TICK);
                mnIconSetActive(1);
                step = mnStatusScreenSelectMember(0);
                slCloseEvent(mnUpdatePartyFigures);
                if (step == -1)
                {
                    result   = step;
                    finished = 1;
                }
                step = STATUS_STEP_STATUS;
                break;
            case STATUS_STEP_STATUS:
                mnIconSetActive(1);
                result = mnStatusScreenRunStatusPage();
                step = result == -1 ? STATUS_STEP_MEMBER : STATUS_STEP_PSYNERGY;
                break;
            case STATUS_STEP_PSYNERGY:
                mnIconSetActive(0);
                result = mnStatusScreenRunPsynergyPage();
                step   = STATUS_STEP_MEMBER;
                if (result != -1)
                    step = STATUS_STEP_EQUIPMENT;
                break;
            case STATUS_STEP_EQUIPMENT:
                mnIconSetActive(0);
                result = mnStatusScreenRunEquipmentPage();
                if (result == -1)
                    step = STATUS_STEP_MEMBER;
                else
                    step = STATUS_STEP_STATUS;
                break;
            default: finished = 1; break;
        }
    }

    if (slGameFlagGet(FLAG_MENU_START_PRESSED))
        result = -1;

    return result;
}

Sint32 mnPartyMemberChooserChooseMember(void);
Sint32 mnStatusScreenRunPartyRow(void);

// Lets the player choose a party member in slot, from the one chosen last: the
// party member chooser on the chooser page, else the Status menu's party row.
Sint32 mnStatusScreenSelectMember(Sint32 slot)
{
    STATUS_SCREEN_STATE *menu;
    WINDOW_SPR          *cursor;
    Sint32               result;
    Sint32               index;

    menu                  = (STATUS_SCREEN_STATE *)RamHeapSlots->menuState;
    index                 = menu->memberIndex[slot];
    result                = 0;
    cursor                = menu->memberCursors[slot];
    cursor->motion        = ICON_SHOWN;
    cursor->animationStep = 0;
    mnWindowSpriteRedrawSavedRectStub(menu->memberWindow);
    if (slGameFlagGet(FLAG_LINK_BATTLE_ARRANGED))
        mnWindowDrawDividerLineStub(menu->memberWindow, 9, 1, 9, 3);
    mnWindowDrawDividerLineStub(menu->memberWindow, 0, 3, 12, 3);
    if (index == -1)
        menu->memberIndex[slot] = 0;
    else
        mnCursorSlide(index * 24 - 10, 16);
    if (menu->page == STATUS_SCREEN_PAGE_CHOOSER)
        result = mnPartyMemberChooserChooseMember();
    else
        result = mnStatusScreenRunPartyRow();
    cursor = menu->memberCursors[slot];
    mnIconShow(cursor);
    slSynch(1);
    return result;
}

// The Djinn list Select opens from the party row: every Djinni the party has
// found, a column for each element, nine a page over two pages, The Lost Age's
// own first and The Broken Seal's after them, until A, B or Select.
void mnStatusScreenShowDjinnList(void)
{
    DJINN_MENU_STATE *menu = RamHeapSlots->menuState;
    Sint32            page;
    Sint32            redraw;
    WINDOW           *window;
    Sint32            element;
    Sint32            row;
    Sint32            djinn;
    Sint32            i;
    Sint32            pages;

    page  = 0;
    pages = 2;
    slSoundPlayStub(SE_MENU_CONFIRM);
    redraw = 1;
    mnWindowSpriteRedrawSavedRectStub(menu->helpWindow);
    mnTextDrawMessageAsTilesStub(MsgButtonReturn, menu->helpWindow, 0, 16);
    mnTextDrawMessageStub(MsgCurrentDjinn, menu->helpWindow, -96, 132);
    menu->pageArrows[0]->motion = ICON_HIDDEN;
    menu->pageArrows[1]->motion = ICON_HIDDEN;
    mnIconSetActive(0);
    menu->cursor->motion       = ICON_HIDDEN;
    menu->secondCursor->motion = ICON_HIDDEN;
    for (i = 0; i < 4; i++)
    {
        menu->slotX[i]   = DJINN_LIST_FIGURE_X(i);
        menu->slotY[i]   = DJINN_LIST_FIGURE_Y;
        menu->memberY[i] = MENU_MEMBER_Y;
    }
    slSynch(1);
    while (!slGameFlagGet(FLAG_MENU_START_PRESSED))
    {
        if (redraw)
        {
            window = menu->window;
            mnWindowSpriteRedrawSavedRectStub(window);
            slSynch(1);
            mnWindowDrawDividerLineStub(window, 0, 11, 28, 11);
            mnPagedListDrawPageNumbers(window, pages, 1, page, 28);
            for (element = 0; element < 4; element++)
            {
                for (row = 0; row < DJINN_LIST_PAGE_ROWS; row++)
                {
                    // page * 9: a page of DJINN_LIST_PAGE_ROWS.
                    djinn = element * DJINN_PER_ELEMENT
                          + (row + (page * 8 + page) + DJINN_OWN_FIRST)
                                % DJINNI_SPARE_FIRST;
                    if (slGameFlagGet(FLAG_DJINNI(djinn)))
                    {
                        mnWindowSetTilemapEntryStub(
                            window,
                            STATUS_ELEMENT_TILE + element,
                            element * (DJINN_LIST_COLUMN_WIDTH / 8) + 1,
                            row + 1,
                            0);
                        mnTextDrawMessageAsTilesStub(
                            djinn + MsgDjinnName,
                            window,
                            element * DJINN_LIST_COLUMN_WIDTH + 16,
                            row * 8 + 8);
                    }
                }
            }
            ((WIN_STATE *)RamHeapSlots->windowState)->dirty = 1;
            redraw                                          = 0;
        }
        mnPageArrowsDrawStub(PAGE_ARROW_VRAM);
        slSynch(1);
        if (PerWork.push & (KEY_A | KEY_B | KEY_SELECT))
            break;
        if (PerWork.repeat & KEYS_HORIZONTAL)
        {
            if (PerWork.repeat & KEY_RIGHT)
                page++;
            else
                page--;
            page = (page + pages) % pages;
            slSoundPlayStub(SE_MENU_CURSOR_MOVE);
            slInputResetKeyRepeat();
            redraw = 1;
        }
    }
    mnWindowSpriteRedrawSavedRectStub(menu->window);
    mnWindowSpriteClearListStub(menu->helpWindow);
    for (i = 0; i < 4; i++)
    {
        menu->slotX[i] = STATUS_FIGURE_X(i);
        menu->slotY[i] = STATUS_FIGURE_ROW_Y;
    }
    menu->cursor->motion       = ICON_SHOWN;
    menu->secondCursor->motion = ICON_SHOWN;
    mnIconSetActive(1);
    slSoundPlayStub(SE_MENU_CANCEL);
}

void   mnStatusScreenShowMemberStatus(Sint32 ownerId, Sint32 page);

Bool   mnStatusScreenMovePartyMember(Sint32 selection, Sint32 direction);

// The Status menu's party row: Left and Right choose a party member, showing
// their status; L and R move the party member one place along the party order;
// Select lists the Djinn found (once Echo, the first Djinni, has joined); A
// chooses the party member and B backs out.
Sint32 mnStatusScreenRunPartyRow(void)
{
    STATUS_SCREEN_STATE *menu;
    Sint32               ownerIndex;
    Sint32               ownerCount;
    Sint32               page;
    Sint32               redraw;
    Sint32               result;
    Sint32               rowIndex;

    menu       = RamHeapSlots->menuState;
    ownerIndex = menu->memberIndex[0];
    ownerCount = menu->memberCount[0];
    redraw     = 2;
    result     = 0;
    page       = menu->page;
    // DEAD: gmUnitGet's result is not used; the ROM keeps the call.
    gmUnitGet(menu->memberIds[ownerIndex]);
    for (rowIndex = 0; rowIndex < 4; rowIndex++)
    {
        menu->rowX[rowIndex] = STATUS_FIGURE_X(rowIndex);
        menu->rowY[rowIndex] = STATUS_FIGURE_ROW_Y;
    }
    mnPaletteLightenHighlight(HIGHLIGHT_PALETTE);
    slDMAXCopy(
        (void *)OBJ_PLTT, (void *)BG_PLTT, DMA_COPY_HALFWORDS(16), REG_DMA3);
    slDMAXCopy(
        (void *)&BG_PLTT_COLOR(HIGHLIGHT_PALETTE, WINDOW_BACKGROUND_COLOR),
        (void *)&BG_PLTT_COLOR(0, TEXT_BACKGROUND_COLOR),
        DMA_COPY_HALFWORDS(1),
        REG_DMA3);
    slDMAXCopy((void *)OBJ_PLTT,
               (void *)&BG_PLTT_COLOR(STATUS_COLORS_PALETTE, 0),
               DMA_COPY_HALFWORDS(16),
               REG_DMA3);
    slDMAXCopy(
        (void *)&BG_PLTT_COLOR(WINDOW_PALETTE, WINDOW_BACKGROUND_COLOR),
        (void *)&BG_PLTT_COLOR(STATUS_COLORS_PALETTE, TEXT_BACKGROUND_COLOR),
        DMA_COPY_HALFWORDS(1),
        REG_DMA3);
    while (!slGameFlagGet(FLAG_MENU_START_PRESSED))
    {
        if (redraw)
        {
            mnWindowSpriteRedrawSavedRectStub(menu->selectorWindow);
            mnTextDrawMessageAsTilesStub(
                MsgRearrangeHelp, menu->selectorWindow, 0, 0);
            // The Djinn list opens once Echo, the first Djinni the party meets,
            // has joined.
            if (slGameFlagGet(FLAG_DJINNI(DJINNI_ECHO)))
                mnTextDrawMessageAsTilesStub(
                    MsgDjinnListHelp, menu->selectorWindow, 0, 16);
            // "A:Details"
            mnTextDrawMessageAsTilesStub(
                (Sint32)MsgRearrangeHelp - 3, menu->selectorWindow, 0, 8);
            ownerIndex = (ownerIndex + ownerCount) % ownerCount;
            // DEAD: gmUnitGet's result is not used; the ROM keeps the call.
            gmUnitGet(menu->memberIds[ownerIndex]);
            page = (page + 3) % 3;
            mnStatusScreenShowMemberStatus(menu->memberIds[ownerIndex], page);
            mnReloadMemberPortrait(menu, menu->memberIds[ownerIndex]);
            if (redraw == 2)
            {
                mnCreatePartyFigures(ownerIndex / 4 * 4);
                slSynch(1);
            }
            mnMarkChosenMember(menu->memberWindow, ownerIndex, ownerCount);
            redraw = 0;
        }
        mnCursorPos((ownerIndex % 4) * 24 - 10, 16);
        slSynch(1);
        if (PerWork.push & KEY_A)
        {
            slSoundPlayStub(SE_MENU_CONFIRM);
            result = 1;
            break;
        }
        if (PerWork.push & KEY_B)
        {
            slSoundPlayStub(SE_MENU_CANCEL);
            result = -1;
            break;
        }
        if (PerWork.repeat & KEY_R)
        {
            if (mnStatusScreenMovePartyMember(ownerIndex, 1))
            {
                slSoundPlayStub(SE_MENU_CONFIRM);
                ownerIndex++;
                mnCreatePartyFigures(ownerIndex / 4 * 4);
                mnMarkChosenMember(menu->memberWindow, ownerIndex, ownerCount);
            }
            else
            {
                slSoundPlayStub(SE_MENU_ERROR);
            }
            slSynch(1);
        }
        else if (PerWork.repeat & KEY_L)
        {
            if (mnStatusScreenMovePartyMember(ownerIndex, 0))
            {
                slSoundPlayStub(SE_MENU_CONFIRM);
                ownerIndex--;
                mnCreatePartyFigures(ownerIndex / 4 * 4);
                mnMarkChosenMember(menu->memberWindow, ownerIndex, ownerCount);
            }
            else
            {
                slSoundPlayStub(SE_MENU_ERROR);
            }
            slSynch(1);
        }
        else if ((PerWork.push & KEY_SELECT)
                 && slGameFlagGet(FLAG_DJINNI(DJINNI_ECHO)))
        {
            mnStatusScreenShowDjinnList();
            redraw = 1;
        }
        else
        {
            redraw = mnMoveGridCursor(&ownerIndex, ownerCount, 4);
        }
    }
    menu->memberIndex[0]        = ownerIndex;
    menu->selectedMember        = menu->memberIds[ownerIndex];
    menu->selectedIds[0]        = menu->memberIds[ownerIndex];
    menu->pageArrows[0]->motion = ICON_HIDDEN;
    menu->pageArrows[1]->motion = ICON_HIDDEN;
    return result;
}

void   mnPlaceEntryIconsInGrid(Sint32 x, Sint32 y, Sint32 columns);

// The party member chooser (STATUS_SCREEN_PAGE_CHOOSER): Left and Right choose
// a party member, showing their status and Psynergy icons; A chooses and B
// backs out.
Sint32 mnPartyMemberChooserChooseMember(void)
{
    STATUS_SCREEN_STATE *menu = (STATUS_SCREEN_STATE *)RamHeapSlots->menuState;
    Sint32               selection = menu->memberIndex[0];
    Sint32               count     = menu->memberCount[0];
    Sint32               redraw    = 2;
    Sint32               page      = menu->page;
    Sint32               result;

    // DEAD: gmUnitGet's result is not used; the ROM keeps the call.
    gmUnitGet(menu->memberIds[selection]);
    mnWindowSpriteRedrawSavedRectStub(menu->selectorWindow);
    mnTextDrawMessageAsTilesStub(
        (Sint32)MsgChooseCharacter, menu->selectorWindow, 0, 0);
    mnTextDrawMessageAsTilesStub(
        (Sint32)MsgChooseCharacter + 1, menu->selectorWindow, 0, 16);
    while (1)
    {
        if (redraw)
        {
            selection = (selection + count) % count;
            // DEAD: gmUnitGet's result is not used; the ROM keeps the call.
            gmUnitGet(menu->memberIds[selection]);
            page = (page + 3) % 3;
            mnStatusScreenShowMemberStatus(menu->memberIds[selection], page);
            mnReloadMemberPortrait(menu, menu->memberIds[selection]);
            menu->entryCount = mnPsynergyMenuCollectActions(
                gmUnitGet(menu->memberIds[selection]),
                menu->entries,
                PSYNERGY_LIST_ALL);
            mnPsynergyMenuDrawPsynergyIcons(menu->entries);
            mnPlaceEntryIconsInGrid(96, 96, 8);
            mnHideEmptyEntryIcons(menu->entries);
            if (redraw == 2)
            {
                mnCreatePartyFigures(selection / 4 * 4);
                slSynch(1);
            }
            mnMarkChosenMember(menu->memberWindow, selection, count);
        }
        mnCursorPos((selection % 4) * 24 - 10, 16);
        slSynch(1);
        if (PerWork.push & KEY_A)
        {
            slSoundPlayStub(SE_MENU_CONFIRM);
            result = 1;
            break;
        }
        if (PerWork.push & KEY_B)
        {
            slSoundPlayStub(SE_MENU_CANCEL);
            result = -1;
            break;
        }
        redraw = mnMoveGridCursor(&selection, count, 4);
    }
    menu->memberIndex[0] = selection;
    menu->selectedMember = menu->memberIds[selection];
    menu->selectedIds[0] = menu->memberIds[selection];
    return result;
}

// Moves the party member at selectedIndex one place later (direction 1) or
// earlier (0) in the party order. Returns 1, or 0 when it cannot move.
Bool mnStatusScreenMovePartyMember(Sint32 selectedIndex, Sint32 direction)
{
    STATUS_SCREEN_STATE *menu = RamHeapSlots->menuState;
    Uint32               reordered[14];
    Sint32               index;

    if (menu->partyCount <= 1)
        return FALSE;
    if (direction == 1)
    {
        if (selectedIndex == menu->partyCount - 1)
            return FALSE;
    }
    else
    {
        if (selectedIndex == 0)
            return FALSE;
    }

    for (index = 0; index < (Sint32)ARRAY_COUNT(reordered); index++)
        reordered[index] = 0;
    for (index = 0; index < *(Uint8 *)&menu->partyCount; index++)
        reordered[index] = menu->memberIds[index];

    if (direction == 1)
    {
        index                        = reordered[selectedIndex];
        reordered[selectedIndex]     = reordered[selectedIndex + 1];
        reordered[selectedIndex + 1] = index;
    }
    else
    {
        index                        = reordered[selectedIndex];
        reordered[selectedIndex]     = reordered[selectedIndex - 1];
        reordered[selectedIndex - 1] = index;
    }

    for (index = 0; index < menu->partyCount; index++)
        gmPartyRemoveMemberStub(menu->memberIds[index]);
    for (index = 0; index < menu->partyCount; index++)
        gmPartyAddMemberStub(reordered[index]);
    menu->partyCount = gmPartyListMembersStub(menu->memberIds);
    return TRUE;
}

// Sets up the party row of the Status menu and the party member chooser: the
// top-left window with the hand cursor and the party's figures, no other window
// yet, and an 8 by 2 cursor grid. Its callers pass four values it does not
// read.
void mnStatusScreenInit(Sint32 unusedA,
                        Sint32 unusedB,
                        Sint32 unusedC,
                        Sint32 unusedD)
{
    STATUS_SCREEN_STATE *state = RamHeapSlots->menuState;

    mnShowPartyFigures(mnCursorCreate(state), 2, 2);
    state->unopenedWindow = 0;
    state->statusWindow   = 0;
    state->helpWindow     = 0;
    state->actionWindow   = 0;
    state->selectedColumn = 0;
    state->selectedRow    = 0;
    state->columnCount    = 8;
    state->rowCount       = 2;
}

void mnStatusScreenDrawStatusPage(WINDOW *window, Sint32 ownerId, Sint32 mode);

// Shows party member ownerId's status in the party row's status window, opening
// it the first time with the party member's portrait (and, for the party member
// chooser, the Psynergy icons). page is not used.
void mnStatusScreenShowMemberStatus(Sint32 ownerId, Sint32 page)
{
    Sint32               created;
    WINDOW              *window;
    void                *portrait;
    STATUS_SCREEN_STATE *state;

    state   = RamHeapSlots->menuState;
    created = 0;
    window  = state->statusWindow;
    if (window == 0)
    {
        created = mnWindowUpdateOrCreate(
            &state->statusWindow, 0, 5, 30, 15, WINDOW_FLAG_INSTANT);
        window = state->statusWindow;
    }
    if (created != 0)
    {
        portrait            = mnPortraitCreateStub(ownerId, 0, 0, window, 0, 0);
        state->statusCursor = portrait;
        ((WINDOW_SPR *)portrait)->depth = OAM_DEPTH_WINDOW;
        if (state->page == STATUS_SCREEN_PAGE_CHOOSER)
        {
            mnSpawnIconEntries(state, window);
        }
        mnStatusScreenDrawStatusPage(window, ownerId, STATUS_PAGE_NO_CLEAR);
        return;
    }
    mnStatusScreenDrawStatusPage(window, ownerId, STATUS_PAGE_SUMMARY);
}

// The switch-characters help follows the A-button label on the help line:
// Japanese starts it 64 pixels in, the other editions 80.
#define SWITCH_CHARACTER_HELP_X JAPANESE_OR(64, 80)

void   mnStatusScreenDrawSelectionCursor(Sint32 column,
                                         Sint32 selected,
                                         Uint8 *entries,
                                         Sint32 clear);

void   mnStatusScreenDrawSelectionLabels(WINDOW      *window,
                                         Sint32       selected,
                                         const Uint8 *entries);
void   mnStatusScreenShowMemberProgressMessage(void  *window,
                                               Sint32 help,
                                               Sint32 hasDjinn);

// The Status menu's status page: Up and Down choose one of the party member's
// statuses, whose advice the help window gives, Right the other column, its
// entries explained in turn; L and R change party member. Returns 1 for A, -1
// for B.
Sint32 mnStatusScreenRunStatusPage(void)
{
    STATUS_SCREEN_STATE *menu;
    Sint32               column;
    Sint32               result;
    Sint32               selected;
    Sint8                count;
    Bool                 hasAilments;
    Bool                 done;
    Bool                 hasDjinn;
    Bool                 redraw;
    Sint32               member;
    WINDOW              *window;
    WINDOW              *helpWindow;
    Sint32               i;
    Uint8                entries[8];

    menu     = RamHeapSlots->menuState;
    column   = 0;
    selected = 0;
    result   = 0;
    window   = menu->statusWindow;
    mnWindowUpdateOrCreate(&menu->helpWindow, 0, 0, 30, 5, WINDOW_FLAG_INSTANT);
    helpWindow = menu->helpWindow;
    if (gmPartySumDjinnCountsStub(-1) != 0)
        hasDjinn = TRUE;
    else
        hasDjinn = FALSE;
    for (i = 3; i >= 0; i--)
        menu->rowY[i] = STATUS_FIGURE_FULL_PAGE_ROW_Y;
    done = FALSE;
    mnCursorSlide(-10, 88);

    while (done == 0 && !slGameFlagGet(FLAG_MENU_START_PRESSED))
    {
        // DEAD: gmUnitGet's result is not used; the ROM keeps the call.
        gmUnitGet(menu->selectedIds[0]);
        mnStatusScreenDrawStatusPage(
            window, menu->selectedIds[0], STATUS_PAGE_FULL);
        count = mnStatusScreenListStatuses(entries, 1, menu->selectedIds[0]);
        hasAilments = FALSE;
        if (count == 0)
            count = 1;
        else
            hasAilments = TRUE;
        redraw = TRUE;

        while (!slGameFlagGet(FLAG_MENU_START_PRESSED))
        {
            if (redraw)
            {
                Sint32 limit;

                redraw = FALSE;
                limit  = count;
                column = (column + 2) % 2;
                mnWindowSpriteRedrawSavedRectStub(helpWindow);
                if (column == 0)
                {
                    selected = (selected + limit) % limit;
                    if (hasAilments == 0)
                    {
                        // "A:Psynergy" and "L-R:Switch characters"
                        mnTextDrawMessageAsTilesStub(
                            MsgSwitchCharacterHelp + 1, window, 0, -24);
                        mnTextDrawMessageAsTilesStub(MsgSwitchCharacterHelp,
                                                     window,
                                                     SWITCH_CHARACTER_HELP_X,
                                                     -24);
                    }
                }
                else
                {
                    if (hasDjinn != 0)
                        selected = (selected + 8) % 8;
                    else
                        selected = (selected + 7) % 7;
                }
                mnStatusScreenDrawSelectionCursor(column, selected, entries, 0);
                mnWindowSpriteClearListStub(helpWindow);
                slSynch(1);
                if (column == 0)
                    mnStatusScreenDrawSelectionLabels(
                        helpWindow, selected, entries);
                else
                    mnStatusScreenShowMemberProgressMessage(
                        helpWindow, selected, hasDjinn);
            }
            if (column == 0)
                mnCursorPos(-10, selected * 16 + 88);
            else if (selected <= 3)
                mnCursorPos(24, selected * 8 + 48);
            else
                mnCursorPos(48, selected * 8 + 80);
            slSynch(1);
            if (PerWork.repeat & KEYS_DPAD)
                mnStatusScreenDrawSelectionCursor(column, selected, entries, 1);
            if (PerWork.push & KEY_A)
            {
                slSoundPlayStub(SE_MENU_CONFIRM);
                done   = TRUE;
                result = 1;
                break;
            }
            if (PerWork.push & KEY_B)
            {
                slSoundPlayStub(SE_MENU_CANCEL);
                done   = TRUE;
                result = -1;
                break;
            }
            if (PerWork.repeat & KEY_UP)
            {
                slSoundPlayStub(SE_MENU_CURSOR_MOVE);
                redraw = TRUE;
                selected--;
            }
            if (PerWork.repeat & KEY_DOWN)
            {
                slSoundPlayStub(SE_MENU_CURSOR_MOVE);
                redraw = TRUE;
                selected++;
            }
            if (PerWork.repeat & KEY_RIGHT)
            {
                slSoundPlayStub(SE_MENU_CURSOR_MOVE);
                redraw = TRUE;
                column++;
            }
            if (PerWork.repeat & KEY_LEFT)
            {
                slSoundPlayStub(SE_MENU_CURSOR_MOVE);
                redraw = TRUE;
                column--;
            }
            if ((PerWork.repeat & KEY_R) || (PerWork.repeat & KEY_L))
            {
                slSoundPlayStub(SE_MENU_CURSOR_MOVE);
                member = menu->memberIndex[0];
                if (PerWork.repeat & KEY_R)
                    member++;
                else
                    member--;
                member = (member + menu->partyCount) % menu->partyCount;
                menu->selectedMember = menu->memberIds[member];
                menu->selectedIds[0] = menu->memberIds[member];
                menu->memberIndex[0] = member;
                mnReloadMemberPortrait(menu, menu->memberIds[member]);
                break;
            }
        }
    }
    mnWindowSpritePrepareForRedrawStub(menu->helpWindow);
    mnWindowSpriteRedrawSavedRectStub(window);
    for (i = 3; i >= 0; i--)
        menu->rowY[i] = STATUS_FIGURE_HIDDEN_Y;
    return result;
}

#undef SWITCH_CHARACTER_HELP_X

// Highlights (clear 0) or unhighlights (clear 1) the selected entry of the
// status page: in column 0 the selected status row, as wide as its label
// (StatusScreenCursorWidths); in column 1 one of the first four rows or of the
// rows below.
void mnStatusScreenDrawSelectionCursor(Sint32 column,
                                       Sint32 selected,
                                       Uint8 *entries,
                                       Sint32 clear)
{
    STATUS_SCREEN_STATE *menu = RamHeapSlots->menuState;
    Sint32               count;
    Sint32               index;
    Sint32               x;
    Sint32               y;
    Sint32               palette;
    Uint8                width;

    if (column == 0)
    {
        y     = selected * 2 + 5;
        x     = 0;
        width = 5;
        count = 0;
        for (index = 0; index < CHARACTER_AILMENT_COUNT; index++)
        {
            if (entries[index] != 0)
            {
                if (selected == count)
                {
                    width = StatusScreenCursorWidths[index];
                    break;
                }
                count++;
            }
        }
    }
    else if (selected <= 3)
    {
        y     = selected;
        x     = 5;
        width = 13;
    }
    else
    {
        y     = selected + 4;
        x     = 8;
        width = 20;
    }

    if (clear == 1)
        palette = WINDOW_PALETTE;
    else
        palette = HIGHLIGHT_PALETTE;
    mnWindowSetHighlightRect(menu->statusWindow, x, y, width, 1, palette);
}

// Writes the advice for the selected status (two lines, for example how to
// revive a party member who is down) into window, or that the party member is
// well when they have no status.
void mnStatusScreenDrawSelectionLabels(WINDOW      *window,
                                       Sint32       selected,
                                       const Uint8 *entries)
{
    Sint32 labelCount = 0;
    Sint32 labelIndex;

    for (labelIndex = 0; labelIndex < CHARACTER_AILMENT_COUNT; labelIndex++)
    {
        if (entries[labelIndex] != 0)
        {
            if (selected == labelCount)
            {
                Sint32 msg = MsgStatusAdvice + labelIndex * 2;
                mnTextDrawMessageStub(msg, window, 0, -1);
                mnTextDrawMessageStub(msg + 1, window, 0, 15);
            }
            labelCount++;
        }
    }

    if (labelCount == 0)
        mnTextDrawMessageStub(MsgStatusNormal, window, 0, 0);
}

// The help line's length, in characters: longer in the European editions.
#if (LANGUAGE == LANGUAGE_GERMAN) || (LANGUAGE == LANGUAGE_SPANISH)            \
    || (LANGUAGE == LANGUAGE_FRENCH) || (LANGUAGE == LANGUAGE_ITALIAN)
#    define HELP_LENGTH 80
#else
#    define HELP_LENGTH 64
#endif

// Returns the experience party member memberId needs for level.
Uint32 gmUnitGetExperienceForLevelStub(Sint32 memberId, Sint32 level);

// The help lines of the status page's right-hand column, counted from
// MsgYourNameAndLevelExperience.
typedef enum STATUS_HELP_LINE
{
    STATUS_HELP_NAME_AND_LEVEL    = 0, // "Your name and level. Experience..."
    STATUS_HELP_EXPERIENCE        = 1, // "Experience points. You need ... more
                                       // to reach..."
    STATUS_HELP_HP                = 2, // "Your current and max Hit Points..."
    STATUS_HELP_PP                = 3, // "Your Psynergy Points..."
    STATUS_HELP_DJINN             = 4, // "Your Djinn. This also shows which
                                       // ones are set."
    STATUS_HELP_LEVELS            = 5, // "Elemental Levels indicate..."
    STATUS_HELP_POWER             = 6, // "Power reflects the damage you..."
    STATUS_HELP_RESIST            = 7, // "Resist reflects your defensive..."
    STATUS_HELP_EXPERIENCE_AT_MAX = 8  // "These are your experience points."
                                       // (at max level)
} STATUS_HELP_LINE;

// Writes help line help of the status page's right-hand column into window,
// skipping the Djinn line unless hasDjinn says the party has Djinn. The
// experience line says how many points the next level needs, or at the highest
// level only what they are.
void mnStatusScreenShowMemberProgressMessage(void  *window,
                                             Sint32 help,
                                             Sint32 hasDjinn)
{
    STATUS_SCREEN_STATE *menu = RamHeapSlots->menuState;
    Uint8               *buf;

    if (hasDjinn == 0 && help > STATUS_HELP_PP)
        help++;
    if (help == STATUS_HELP_EXPERIENCE)
    {
        Uint8 *owner = &menu->selectedIds[0];
        UNIT  *unit  = gmUnitGet(*owner);

        if (unit->level == UNIT_LEVEL_MAX)
            help = STATUS_HELP_EXPERIENCE_AT_MAX;
        else
            mnMessageArgumentPushStub(
                gmUnitGetExperienceForLevelStub(*owner, unit->level + 1)
                    - unit->experience,
                MESSAGE_ARGUMENT_NUMBER);
    }
    buf = slHeapAllocate(HELP_LENGTH * 2);
    mnMessageCopyExpandedStub(
        help + (Sint32)MsgYourNameAndLevelExperience, buf, HELP_LENGTH);
    mnTextDrawWideStringAtOffsetStub(buf, window, 0, -1);
    slHeapRelease(buf);
}

#undef HELP_LENGTH

// The Status screen's level label: `Lv`; `Nv.` in Spanish, `Niv` in French.
extern const Uint8 MenuLvString[];
// `/` between a current and a maximum HP or PP, and between a set and a held
// Djinn count.
extern const Uint8 MenuSlashString[];

void mnStatusScreenDrawTopRows(WINDOW *window, Sint32 owner, Sint32 flags);

void mnPanelDrawEntryList(WINDOW      *panel,
                          Sint32       x,
                          Sint32       y,
                          const Uint8 *enabled);

// Draws party member memberId's status page into window: the top rows
// (mnStatusScreenDrawTopRows), the status list or "Normal", and except on the
// chooser page the Djinn counts by element and, on the full page
// (STATUS_PAGE_FULL), the elemental levels, Power and Resist. With
// STATUS_PAGE_NO_CLEAR in mode the window is not cleared first.
void mnStatusScreenDrawStatusPage(WINDOW *window, Sint32 ownerId, Sint32 mode)
{
    STATUS_SCREEN_STATE *menu = RamHeapSlots->menuState;
    UNIT                *unit;
    Sint32               element;
    Sint32               djinnRow;
    Sint32               keepDrawn;
    Sint32               hasDjinn;
    Uint8                ailments[8];

    if (gmPartySumDjinnCountsStub(-1) != 0)
        hasDjinn = 1;
    else
        hasDjinn = 0;
    unit = gmUnitGet(ownerId);
    // The Djinn row, in tiles: higher on the full page, which has the elemental
    // rows below it.
    if ((mode & STATUS_PAGE_MODE_MASK) == STATUS_PAGE_FULL)
        djinnRow = 7;
    else
        djinnRow = 10;
    menu->statusCursor->motion = ICON_SHOWN;
    mnStatusScreenDrawTopRows(window, ownerId, mode);
    mnStatusScreenListStatuses(ailments, 1, ownerId);
    keepDrawn = mode & STATUS_PAGE_NO_CLEAR;
    if (keepDrawn == 0)
        mnWindowClearInteriorTilesStub(window, 0, 40, 96, 96);
    mnPanelDrawEntryList(window, 0, 40, ailments);
    if (menu->page == STATUS_SCREEN_PAGE_CHOOSER)
        return;
    if (keepDrawn == 0)
    {
        slSynch(1);
        mnWindowClearInteriorTilesStub(window, 64, 56, 224, 96);
    }
    // The four element icons, then the Djinn counts and, on the full page, the
    // elemental levels, Power and Resist.
    mnTextSetColorStub(TEXT_COLOR_NORMAL);
    if (mode == STATUS_PAGE_FULL || hasDjinn == 1)
    {
        mnWindowSetTilemapEntryStub(
            window, 1, 15, djinnRow, TILEMAP_ENTRY_ICON);
        mnWindowSetTilemapEntryStub(
            window, 2, 19, djinnRow, TILEMAP_ENTRY_ICON);
        mnWindowSetTilemapEntryStub(
            window, 3, 23, djinnRow, TILEMAP_ENTRY_ICON);
        mnWindowSetTilemapEntryStub(
            window, 4, 27, djinnRow, TILEMAP_ENTRY_ICON);
    }
    if (hasDjinn)
        mnTextDrawMessageAsTilesStub(
            MsgDjinnLabel, window, 64, (djinnRow + 1) * 8);
    if (mode == STATUS_PAGE_FULL)
    {
        if (!hasDjinn)
            djinnRow--;
        MENU_DRAW_STATUS_LABEL(MenuLvString, window, 64, (djinnRow + 2) * 8);
        mnTextDrawMessageAsTilesStub(
            MsgPowerLabel, window, 64, (djinnRow + 3) * 8);
        mnTextDrawMessageAsTilesStub(
            MsgPowerLabel + 1, window, 64, (djinnRow + 4) * 8);
    }
    for (element = 0; element <= 3; element++)
    {
        if (hasDjinn)
            mnTextDrawNumberInWindowStub(unit->djinnHeldCounts[element],
                                         1,
                                         window,
                                         STATUS_ELEMENT_X(element),
                                         (djinnRow + 1) * 8);
        if ((mode & STATUS_PAGE_MODE_MASK) == STATUS_PAGE_FULL)
        {
            if (hasDjinn)
            {
                mnTextDrawNumberInWindowStub(unit->djinnSetCounts[element],
                                             1,
                                             window,
                                             STATUS_ELEMENT_X(element) - 16,
                                             (djinnRow + 1) * 8);
                mnTextDrawStringInWindowStub(MenuSlashString,
                                             window,
                                             STATUS_ELEMENT_X(element) - 8,
                                             (djinnRow + 1) * 8);
            }
            mnTextDrawNumberInWindowStub(
                gmUnitGetElementLevelStub(ownerId, element),
                2,
                window,
                STATUS_ELEMENT_X(element) - 8,
                (djinnRow + 2) * 8);
            mnTextDrawNumberInWindowStub(unit->element[element].power,
                                         3,
                                         window,
                                         STATUS_ELEMENT_X(element) - 16,
                                         (djinnRow + 3) * 8);
            mnTextDrawNumberInWindowStub(unit->element[element].resistance,
                                         3,
                                         window,
                                         STATUS_ELEMENT_X(element) - 16,
                                         (djinnRow + 4) * 8);
        }
    }
}

// The HP label: `HP`; `KP` in German, `PV` in Spanish and French, `PS` in
// Italian.
extern const Uint8 MenuHpString[];
// The PP label: `PP`; `EP` in German.
extern const Uint8 MenuPpString[];

// The stat column of the status page's top rows: three digits from 200 or four
// from 192, both ending at pixel 224.
#define STATUS_STAT_DIGITS JAPANESE_OR(4, 3)
#define STATUS_STAT_X      JAPANESE_OR(192, 200)

// Stat label `stat`, 0 to 3, of "Attack", "Defense", "Agility" and "Luck",
// MsgStatLabel and the three after it, counted back from MsgExpLabel.
#define STAT_LABEL(stat)                                                       \
    ((Sint32)MsgExpLabel - (MSGNO(MsgExpLabel) - MSGNO(MsgStatLabel) - (stat)))

// Draws the top rows of party member owner's status page into window: name,
// class, level, experience, HP and PP on the left, Attack, Defense, Agility and
// Luck on the right.
void mnStatusScreenDrawTopRows(WINDOW *window, Sint32 owner, Sint32 flags)
{
    ITEM_MENU_STATE *menu;
    UNIT            *unit;

    menu                  = RamHeapSlots->menuState;
    unit                  = gmUnitGet(owner);
    menu->cursor->motion  = ICON_SHOWN;
    flags                &= STATUS_PAGE_NO_CLEAR;
    if (flags == 0)
        mnWindowClearInteriorTilesStub(window, 0, 0, 128, 40);
    mnTextDrawStringAtOffsetStub(unit->name, window, 40, 0);
    mnTextDrawMessageAsTilesStub(
        unit->classId + (Sint32)MsgClassName, window, 0, 32);
    MENU_DRAW_STATUS_LABEL(MenuLvString, window, 104, 0);
    mnTextSetColorStub(TEXT_COLOR_NORMAL);
    mnTextDrawNumberInWindowStub(unit->level, 2, window, 128, 0);
    MENU_DRAW_STATUS_LABEL(MenuHpString, window, 40, 16);
    mnTextDrawNumberInWindowStub(unit->hp, 4, window, 72, 16);
    mnTextDrawNumberInWindowStub(unit->hpMax, 4, window, 112, 16);
    mnTextDrawStringInWindowStub(MenuSlashString, window, 104, 16);
    MENU_DRAW_STATUS_LABEL(MenuPpString, window, 40, 24);
    mnTextDrawNumberInWindowStub(unit->pp, 4, window, 72, 24);
    mnTextDrawNumberInWindowStub(unit->ppMax, 4, window, 112, 24);
    mnTextDrawStringInWindowStub(MenuSlashString, window, 104, 24);
    mnTextDrawMessageAsTilesStub((Sint32)MsgExpLabel, window, 40, 8);
    mnTextDrawNumberInWindowStub(unit->experience, 8, window, 80, 8);
    if (flags == 0)
    {
        slSynch(1);
        mnWindowClearInteriorTilesStub(window, 144, 0, 224, 40);
    }
    // "Attack", "Defense", "Agility" and "Luck".
    mnTextDrawMessageAsTilesStub(STAT_LABEL(0), window, 152, 0);
    mnTextDrawMessageAsTilesStub(STAT_LABEL(1), window, 152, 8);
    mnTextDrawMessageAsTilesStub(STAT_LABEL(2), window, 152, 16);
    mnTextDrawMessageAsTilesStub(STAT_LABEL(3), window, 152, 24);
    mnTextDrawNumberInWindowStub(
        unit->attack, STATUS_STAT_DIGITS, window, STATUS_STAT_X, 0);
    mnTextDrawNumberInWindowStub(
        unit->defense, STATUS_STAT_DIGITS, window, STATUS_STAT_X, 8);
    mnTextDrawNumberInWindowStub(
        unit->agility, STATUS_STAT_DIGITS, window, STATUS_STAT_X, 16);
    mnTextDrawNumberInWindowStub(
        unit->luck, STATUS_STAT_DIGITS, window, STATUS_STAT_X, 24);
}

#undef STATUS_STAT_DIGITS
#undef STATUS_STAT_X
#undef STAT_LABEL

// Fills list with the item list of the party member in side for the equipment
// pages: their unit, the menu's item count, and the page and row of the item
// chosen last for them, STATUS_LIST_PAGE_ROWS items to a page. Returns 1.
Sint32 mnPagedListBuild(PAGED_LIST *list, Sint32 side)
{
    ITEM_MENU_STATE *menu = RamHeapSlots->menuState;
    void            *owner;
    Sint32           count;
    Sint32           selected;
    Sint32           page;
    Sint32           row;
    Sint32           pages;

    owner    = gmUnitGet(menu->sideMember[side]);
    count    = menu->itemCount;
    selected = menu->selectedIndexByMember[menu->sideMember[side]];

    if (selected + 1 > count)
        selected = count - 1;
    if (count == 0)
        selected = 0;
    page  = selected / STATUS_LIST_PAGE_ROWS;
    row   = selected % STATUS_LIST_PAGE_ROWS;
    pages = count / STATUS_LIST_PAGE_ROWS;
    if (count % STATUS_LIST_PAGE_ROWS != 0)
        pages++;
    list->memberState   = (Sint32)owner;
    list->page          = page;
    list->pageCount     = pages;
    list->row           = row;
    list->entryCount    = count;
    list->selectedIndex = selected;
    return 1;
}

// Pairs of 4-bit rows of dots in colour 5, each reaching further right than the
// last, that mnBuildPatternTiles XORs into its tile pairs
// (menu_pattern_masks.c).
extern const Uint32 MenuPatternRowMasks[][2];

// The words of one range icon's two tiles.
#define RANGE_PATTERN_PAIR_WORDS     16
// The first of the Status menu's range icon BG tiles, which
// mnPsynergyMenuDrawRange draws as tilemap entries; the battle menu builds its
// own elsewhere (mnRangeIconBuildTiles).
#define STATUS_RANGE_ICON_FIRST_TILE 768

// Builds the twelve range icons mnPsynergyMenuDrawRange draws, as the 24 BG
// tiles from STATUS_RANGE_ICON_FIRST_TILE: icon n is a centre tile and an end
// tile, filled with WINDOW_BACKGROUND_COLOR, then marked row by row by XOR with
// MenuPatternRowMasks, the first set's marks growing row by row, the second
// set's leaving row 1 bare.
void mnBuildPatternTiles(void)
{
    Sint32 patternSet;
    Sint32 patternIndex;

    for (patternSet = 0; patternSet < RANGE_PATTERN_SET_COUNT; patternSet++)
    {
        for (patternIndex = 0; patternIndex < RANGE_PATTERN_COUNT;
             patternIndex++)
        {
            Uint32 *tile =
                (Uint32 *)(BG_CHAR_BLOCK(0)
                           + STATUS_RANGE_ICON_FIRST_TILE * TILE_SIZE_4BPP)
                + patternSet * (RANGE_PATTERN_COUNT * RANGE_PATTERN_PAIR_WORDS)
                + patternIndex * RANGE_PATTERN_PAIR_WORDS;
            Sint32 row;

            slWordsFillEntry(
                tile, 2 * TILE_SIZE_4BPP, TEXT_CANVAS_BACKGROUND_WORD);
            for (row = 1; row <= 7; row++)
            {
                Sint32 srcPattern = patternIndex;

                if (patternSet == 1 && row <= 1)
                    continue;
                if (patternSet == 0 && patternIndex > row - 2)
                {
                    srcPattern = row - 2;
                    if (srcPattern < 0)
                        srcPattern = 0;
                }
                tile[row] =
                    mnXorWord(tile[row], MenuPatternRowMasks[srcPattern][0]);
                tile[row + 8] = mnXorWord(tile[row + 8],
                                          MenuPatternRowMasks[srcPattern][1]);
            }
        }
    }
}

// Draws a Psynergy range icon at tile (x, y) of window: three tiles from pair
// range of the range icon tiles (mnBuildPatternTiles), the side tile on both
// ends, mirrored on the left, and the centre tile between. range is the
// ability's range less one (0 for the aimed unit alone), or RANGE_ICON_ALL for
// ABILITY_RANGE_ALL (mnStatusScreenDrawPsynergyPage).
void mnPsynergyMenuDrawRange(
    WINDOW *window, Sint32 x, Sint32 y, Sint32 range, Sint32 unused)
{
    Sint32 pairOffset;
    Sint32 tile;

    pairOffset = range * 2;
    tile       = pairOffset + WINDOW_TILE(STATUS_RANGE_ICON_FIRST_TILE) + 1;
    mnWindowSetTilemapEntryStub(window, TILE_HFLIP | tile, x, y, 0);
    mnWindowSetTilemapEntryStub(window,
                                pairOffset
                                    + WINDOW_TILE(STATUS_RANGE_ICON_FIRST_TILE),
                                x + 1,
                                y,
                                0);
    mnWindowSetTilemapEntryStub(window, tile, x + 2, y, 0);
}

// The Japanese page lists six abilities rather than five, a row higher, and
// says where the chosen ability can be used in short lines stacked at the
// window's left edge rather than in one sentence across it. FIRST_TILE_ROW is
// the tile row of the page's first ability; USABLE_TOP, USABLE_RIGHT and
// USABLE_BOTTOM bound that text in pixels inside the window.
#if LANGUAGE == LANGUAGE_JAPANESE
#    define FIRST_TILE_ROW           1
#    define USABLE_TOP               72
#    define USABLE_RIGHT             64
#    define USABLE_BOTTOM            96
// まちやダンジョン ("towns and dungeons"), the message two after
// MsgExpLabel.
#    define USABLE_IN_FIELD_MESSAGE  ((Sint32)MsgExpLabel + 2)
// せんとう ("battle"), the message after MsgExpLabel.
#    define USABLE_IN_BATTLE_MESSAGE ((Sint32)MsgExpLabel + 1)
// でつかえます ("can be used"), the message before MsgDjinnListHelp.
#    define CAN_BE_USED_MESSAGE      ((Sint32)MsgDjinnListHelp - 1)
#else
#    define FIRST_TILE_ROW  2
#    define USABLE_TOP      96
#    define USABLE_RIGHT    224
#    define USABLE_BOTTOM   104
// Where an ability works, as bits: the sentence says the field, battle, or
// anywhere.
#    define WORKS_IN_BATTLE 1
#    define WORKS_IN_FIELD  2
#endif

// Updates the Psynergy page for the row under the cursor: the Psynergy's
// description in the info window, where it can be used (in the field, in
// battle, or anywhere), and the row highlights with the range icons.
Sint32
mnStatusScreenShowPsynergyRow(WINDOW *window, Sint32 unused, PAGED_LIST *list)
{
    PSYNERGY_MENU_STATE *menu;
    ABILITY_DEFINITION  *ability;
    Sint32               row;
    Sint32               base;

    menu                = (PSYNERGY_MENU_STATE *)RamHeapSlots->menuState;
    list->selectedIndex = list->page * STATUS_LIST_PAGE_ROWS + list->row;
    mnStatusScreenClearInfo(menu->infoWindow);
    slSynch(1);
    if (menu->psynergies[list->selectedIndex] != 0)
    {
        mnStatusScreenDrawInfo(
            (menu->psynergies[list->selectedIndex] & ACTION_ID_MASK)
                + (Sint32)MsgAbilityDescription,
            menu->infoWindow,
            0,
            0);
        ability = gmAbilityGetDefinitionStub(
            menu->psynergies[list->selectedIndex] & ACTION_ID_MASK);
        mnWindowClearInteriorTilesStub(
            window, 0, USABLE_TOP, USABLE_RIGHT, USABLE_BOTTOM);
        row = 0;
#if LANGUAGE == LANGUAGE_JAPANESE
        // One line for each place the ability works, then the end of the
        // sentence on the line below them.
        if (ability->fieldPsynergy != 0
            || (ability->flags & ABILITY_USABLE_IN_FIELD) != 0)
        {
            mnTextDrawMessageAsTilesStub(
                USABLE_IN_FIELD_MESSAGE, window, 0, USABLE_TOP);
            row = 1;
        }
        if ((ability->flags & ABILITY_USABLE_IN_BATTLE) != 0)
        {
            mnTextDrawMessageAsTilesStub(
                USABLE_IN_BATTLE_MESSAGE, window, 0, row * 8 + USABLE_TOP);
            row++;
        }
        mnTextDrawMessageAsTilesStub(
            CAN_BE_USED_MESSAGE, window, 0, row * 8 + USABLE_TOP);
#else
        // row holds where it works for now.
        if (ability->fieldPsynergy != 0
            || (ability->flags & ABILITY_USABLE_IN_FIELD) != 0)
        {
            row = WORKS_IN_FIELD;
        }
        if ((ability->flags & ABILITY_USABLE_IN_BATTLE) != 0)
        {
            row |= WORKS_IN_BATTLE;
        }
        if (row == (WORKS_IN_FIELD | WORKS_IN_BATTLE))
        {
            mnTextDrawMessageAsTilesStub(
                (Sint32)MsgUsableAnywhere, window, 0, USABLE_TOP);
        }
        else if (row == WORKS_IN_FIELD)
        {
            mnTextDrawMessageAsTilesStub(
                (Sint32)MsgUsableInField, window, 0, USABLE_TOP);
        }
        else if (row == WORKS_IN_BATTLE)
        {
            mnTextDrawMessageAsTilesStub(
                (Sint32)MsgUsableInBattle, window, 0, USABLE_TOP);
        }
#endif
    }

    base = list->page * STATUS_LIST_PAGE_ROWS;
    for (row = 0; row <= STATUS_LIST_PAGE_ROWS - 1; row++)
    {
        if (row == list->row)
        {
            ability = gmAbilityGetDefinitionStub(menu->psynergies[base + row]
                                                 & ACTION_ID_MASK);
            if (ability->element != ELEMENT_NONE)
            {
                mnWindowSetTilemapEntryStub(window,
                                            ability->element + 1,
                                            24,
                                            row * 2 + FIRST_TILE_ROW,
                                            0);
                mnWindowSetHighlightRect(window,
                                         9,
                                         row * 2 + FIRST_TILE_ROW,
                                         15,
                                         1,
                                         HIGHLIGHT_PALETTE);
                mnWindowSetHighlightRect(window,
                                         25,
                                         row * 2 + FIRST_TILE_ROW,
                                         3,
                                         1,
                                         HIGHLIGHT_PALETTE);
            }
            else
            {
                mnWindowSetHighlightRect(window,
                                         9,
                                         row * 2 + FIRST_TILE_ROW,
                                         19,
                                         1,
                                         HIGHLIGHT_PALETTE);
            }
        }
        else
        {
            ability = gmAbilityGetDefinitionStub(menu->psynergies[base + row]
                                                 & ACTION_ID_MASK);
            if (ability->element != ELEMENT_NONE)
            {
                mnWindowSetTilemapEntryStub(window,
                                            ability->element + 1,
                                            24,
                                            row * 2 + FIRST_TILE_ROW,
                                            TILEMAP_ENTRY_ICON);
                mnWindowSetHighlightRect(
                    window, 9, row * 2 + FIRST_TILE_ROW, 15, 1, WINDOW_PALETTE);
                mnWindowSetHighlightRect(
                    window, 25, row * 2 + FIRST_TILE_ROW, 3, 1, WINDOW_PALETTE);
            }
            else
            {
                mnWindowSetHighlightRect(
                    window, 9, row * 2 + FIRST_TILE_ROW, 19, 1, WINDOW_PALETTE);
            }
        }
    }
    slSynch(1);
    return 1;
}

#undef USABLE_RIGHT
#undef USABLE_BOTTOM
#undef WORKS_IN_BATTLE
#undef WORKS_IN_FIELD

// The Japanese page lists six abilities rather than five, a row higher, and
// lays its heading, names, costs, page icons and "no Psynergy" message out on
// its own columns.
#define PAGE_ICONS_X                 JAPANESE_OR(86, 80)
#define PAGE_ICONS_Y                 JAPANESE_OR(53, 58)
#define STATUS_PSYNERGY_PP_HEADING_X JAPANESE_OR(144, 176)
#define FIRST_ROW_Y                  JAPANESE_OR(8, 16)
#define STATUS_PSYNERGY_NAME_X       JAPANESE_OR(96, 88)
#define STATUS_PSYNERGY_COST_X       JAPANESE_OR(168, 176)
#define FIRST_RANGE_ROW              JAPANESE_OR(1, 2)
#define EMPTY_MESSAGE_Y              JAPANESE_OR(8, 17)

// Draws one page of the Status menu's Psynergy page into window: each ability's
// name, PP cost and range, "You have no Psynergy." when there is none, then the
// party member's name, class and level.
Sint32 mnStatusScreenDrawPsynergyPage(WINDOW           *window,
                                      Sint32            unused,
                                      const PAGED_LIST *list)
{
    PSYNERGY_MENU_STATE *menu = RamHeapSlots->menuState;
    UNIT                *member;
    Uint32               firstEntry;
    Uint32               rows;
    Uint8                row;
    Sint32               entryIndex;

    member = gmUnitGet(menu->memberIds[0]);

    mnWindowSpriteRedrawSavedRectStub(window);

    firstEntry = list->page * STATUS_LIST_PAGE_ROWS;
    rows       = (Uint8)(list->entryCount - firstEntry);
    if (rows > STATUS_LIST_PAGE_ROWS)
    {
        rows = STATUS_LIST_PAGE_ROWS;
    }

    mnSetPageIcons(
        STATUS_LIST_PAGE_ROWS, firstEntry, window, PAGE_ICONS_X, PAGE_ICONS_Y);
    mnPagedListDrawPageNumbers(
        window, list->entryCount, STATUS_LIST_PAGE_ROWS, list->page, 28);

    // "PP"
    mnTextDrawMessageAsTilesStub((Sint32)MsgPsynergyChooseTarget + 2,
                                 window,
                                 STATUS_PSYNERGY_PP_HEADING_X,
                                 0);

    row = 0;
    if (rows > row)
    {
        entryIndex = firstEntry;
        do
        {
            ABILITY_DEFINITION *action;
            Sint32              msg;
            Sint32              y;
            Sint32              range;
            action = gmAbilityGetDefinitionStub(PSYNERGY_ABILITY_MASK
                                                & menu->psynergies[entryIndex]);
            msg    = (menu->psynergies[entryIndex] & PSYNERGY_ABILITY_MASK)
                + (Sint32)MsgAbilityName;
            y = row * 16 + FIRST_ROW_Y;

            mnTextDrawMessageAsTilesStub(
                msg, window, STATUS_PSYNERGY_NAME_X, y);
            mnTextDrawNumberAtOffsetStub(
                action->ppCost, 2, window, STATUS_PSYNERGY_COST_X, y);

            // ABILITY_RANGE_ALL takes the last range icon; range n takes n - 1.
            range = action->range;
            if (range == ABILITY_RANGE_ALL)
            {
                range = RANGE_ICON_ALL;
            }
            else
            {
                range--;
            }
            mnPsynergyMenuDrawRange(
                window, 25, row * 2 + FIRST_RANGE_ROW, range, 0);

            row++;
            entryIndex++;
        } while (rows > row);
    }

    if (menu->psynergyCount == 0)
    {
        // "You have no Psynergy."
        mnTextDrawMessageAsTilesStub(
            (Sint32)MsgPsynergyChooseForR - 1, window, 96, EMPTY_MESSAGE_Y);
    }

    mnTextDrawStringAtOffsetStub(member->name, window, 40, 0);
    mnTextDrawMessageAsTilesStub(
        member->classId + (Sint32)MsgClassName, window, 0, 32);
    // Spanish and French draw the level label at an offset, as the owner's
    // name.
#if LANGUAGE == LANGUAGE_SPANISH || LANGUAGE == LANGUAGE_FRENCH
    mnTextDrawStringAtOffsetStub(MenuLvString, window, 0, 48);
#else
    mnTextDrawStringInWindowStub(MenuLvString, window, 0, 48);
#endif
    mnTextDrawNumberInWindowStub(member->level, 2, window, 24, 48);

    return 1;
}

#undef PAGE_ICONS_X
#undef STATUS_PSYNERGY_PP_HEADING_X
#undef STATUS_PSYNERGY_NAME_X
#undef STATUS_PSYNERGY_COST_X
#undef FIRST_RANGE_ROW
#undef EMPTY_MESSAGE_Y

// Where the cursor points at the list's first row: a row higher on the Japanese
// page.
#define STATUS_PSYNERGY_CURSOR_X JAPANESE_OR(58, 55)
#define CURSOR_Y                 JAPANESE_OR(52, 60)

// What the Psynergy and equipment pages redraw on their next pass: nothing, the
// rows for the cursor's new place, or everything for a new party member.
typedef enum STATUS_PAGE_REFRESH
{
    STATUS_PAGE_REFRESH_NONE   = 0,
    STATUS_PAGE_REFRESH_ROWS   = 1,
    STATUS_PAGE_REFRESH_MEMBER = 2
} STATUS_PAGE_REFRESH;

// The Status menu's Psynergy page: the party member's Psynergy,
// STATUS_LIST_PAGE_ROWS to a page, each with its PP cost and range icon; the
// cursor's Psynergy is described in the info window with where it can be used.
Sint32 mnStatusScreenRunPsynergyPage(void)
{
    PSYNERGY_MENU_STATE *menu;
    Sint32               result;
    WINDOW              *window;
    Sint32               refresh;
    Bool                 listNeedsRedraw;
    Sint32               navigation;
    Sint32               ownerIndex;
    PAGED_LIST           list;

    menu            = RamHeapSlots->menuState;
    window          = menu->statusWindow;
    result          = 0;
    refresh         = STATUS_PAGE_REFRESH_MEMBER;
    listNeedsRedraw = TRUE;
    mnWindowUpdateOrCreate(&menu->infoWindow, 0, 0, 30, 5, WINDOW_FLAG_INSTANT);
    mnSpawnIconEntries(menu, menu->msgWindow);
    // "A:Item" and "L-R:Switch characters"
    mnTextDrawMessageAsTilesStub(MsgSwitchCharacterHelp + 2, window, 0, -24);
    mnTextDrawMessageAsTilesStub(MsgSwitchCharacterHelp, window, 64, -24);
    mnBuildPatternTiles();
    while (!slGameFlagGet(FLAG_MENU_START_PRESSED))
    {
        if (refresh)
        {
            if (refresh == STATUS_PAGE_REFRESH_MEMBER)
            {
                menu->psynergyCount =
                    mnPsynergyMenuCollectActions(gmUnitGet(menu->memberIds[0]),
                                                 menu->psynergies,
                                                 PSYNERGY_LIST_ALL);
                mnPagedListBuild(&list, 0);
                mnItemMenuHideAllIcons();
                mnPsynergyMenuDrawPsynergyIcons(menu->psynergies);
                listNeedsRedraw = TRUE;
                slSynch(1);
            }
            if (listNeedsRedraw)
            {
                listNeedsRedraw = FALSE;
                mnStatusScreenDrawPsynergyPage(window, 0, &list);
            }
            mnStatusScreenShowPsynergyRow(window, 0, &list);
#if PSYNERGY_PAGE_REDRAWS_HELP
            // German, Spanish, French and Italian draw the help again after
            // each page.
            mnTextDrawMessageAsTilesStub(
                MsgSwitchCharacterHelp + 2, window, 0, -24);
            mnTextDrawMessageAsTilesStub(
                MsgSwitchCharacterHelp, window, 64, -24);
#endif
            refresh = STATUS_PAGE_REFRESH_NONE;
        }
        slSynch(1);
        navigation = mnPagedListHandleInput(
            0, list.entryCount, STATUS_LIST_PAGE_ROWS, &list.row, &list.page);
        mnCursorPos(STATUS_PSYNERGY_CURSOR_X, list.row * 16 + CURSOR_Y);
        if (navigation == PAGED_LIST_PAGE_TURNED)
        {
            refresh         = STATUS_PAGE_REFRESH_ROWS;
            listNeedsRedraw = TRUE;
        }
        if (navigation == PAGED_LIST_ROW_MOVED)
            refresh = STATUS_PAGE_REFRESH_ROWS;
        if (navigation == PAGED_LIST_UNMOVED)
            refresh = STATUS_PAGE_REFRESH_NONE;
        if (PerWork.push & KEY_A)
        {
            slSoundPlayStub(SE_MENU_CONFIRM);
            result = 1;
            break;
        }
        if (PerWork.push & KEY_B)
        {
            slSoundPlayStub(SE_MENU_CANCEL);
            result = -1;
            break;
        }
        if ((PerWork.repeat & KEY_R) || (PerWork.repeat & KEY_L))
        {
            slSoundPlayStub(SE_MENU_CURSOR_MOVE);
            ownerIndex = menu->tabIndex[0];
            menu->selectedIndexByMember[menu->memberTable[ownerIndex]] =
                list.selectedIndex;
            if (PerWork.repeat & KEY_R)
                ownerIndex++;
            else
                ownerIndex--;
            ownerIndex = (ownerIndex + menu->memberCount) % menu->memberCount;
            menu->selectedMember = menu->memberTable[ownerIndex];
            menu->memberIds[0]   = menu->memberTable[ownerIndex];
            menu->tabIndex[0]    = ownerIndex;
            mnReloadMemberPortrait(menu, menu->memberTable[ownerIndex]);
            refresh = STATUS_PAGE_REFRESH_MEMBER;
        }
    }
    mnWindowSpritePrepareForRedrawStub(menu->infoWindow);
    mnWindowSpriteRedrawSavedRectStub(window);
    mnWindowSpriteClearListStub(menu->msgWindow);
    return result;
}

#undef STATUS_PSYNERGY_CURSOR_X
#undef CURSOR_Y

// The tile column the equipment slots' highlight starts at.
#define EQUIP_SLOT_X     2
// The equipment slots' highlight is a tile wider in the European editions.
#define EQUIP_SLOT_WIDTH BY_LANGUAGE(9, 9, 10, 10, 10, 10)

// Updates the Status menu's equipment page for the row under the cursor: the
// item's description in the info window, the row highlights, and in the
// equipment window the highlight of the slot the item is worn in, if it is.
Sint32
mnStatusScreenShowEquipmentRow(WINDOW *window, Sint32 unused, PAGED_LIST *list)
{
    ITEM_MENU_STATE *menu;
    ITEM_DEFINITION *item;
    Sint32           base;
    Sint32           row;
    Uint32           entry;
    Uint32           mask;

    menu                = RamHeapSlots->menuState;
    base                = list->page * STATUS_LIST_PAGE_ROWS;
    list->selectedIndex = base + list->row;
    mnStatusScreenClearInfo(menu->infoWindow);
    slSynch(1);
    if (menu->items[list->selectedIndex] != 0)
    {
        mnStatusScreenDrawInfo(
            (menu->items[list->selectedIndex] & INVENTORY_ITEM_ID_MASK)
                + (Sint32)MsgItemDescription,
            menu->infoWindow,
            0,
            0);
    }

    for (row = 0; row < STATUS_LIST_PAGE_ROWS; row++)
    {
        if (row == list->row)
        {
            entry  = menu->items[list->selectedIndex];
            mask   = INVENTORY_ITEM_ID_MASK;
            mask  &= entry;
            item   = gmItemGetDefinitionStub(mask);
            if (item->element != ELEMENT_NONE)
            {
                mnWindowSetTilemapEntryStub(
                    window, item->element + 1, 27, row * 2 + 1, 0);
                mnWindowSetHighlightRect(
                    window, 14, row * 2 + 1, 13, 1, HIGHLIGHT_PALETTE);
            }
            else
            {
                mnWindowSetHighlightRect(
                    window, 14, row * 2 + 1, 14, 1, HIGHLIGHT_PALETTE);
            }
        }
        else
        {
            entry  = menu->items[base + row];
            mask   = INVENTORY_ITEM_ID_MASK;
            mask  &= entry;
            item   = gmItemGetDefinitionStub(mask);
            if (item->element != ELEMENT_NONE)
            {
                mnWindowSetTilemapEntryStub(window,
                                            item->element + 1,
                                            27,
                                            row * 2 + 1,
                                            TILEMAP_ENTRY_ICON);
                mnWindowSetHighlightRect(
                    window, 14, row * 2 + 1, 13, 1, WINDOW_PALETTE);
            }
            else
            {
                mnWindowSetHighlightRect(
                    window, 14, row * 2 + 1, 14, 1, WINDOW_PALETTE);
            }
        }
    }

    for (row = 0; row <= 3; row++)
        mnWindowSetHighlightRect(menu->equipWindow,
                                 EQUIP_SLOT_X,
                                 row * 2 + 1,
                                 EQUIP_SLOT_WIDTH,
                                 1,
                                 WINDOW_PALETTE);

    if (menu->items[list->selectedIndex] & INVENTORY_EQUIPPED)
    {
        item = gmItemGetDefinitionStub(menu->items[list->selectedIndex]
                                       & INVENTORY_ITEM_ID_MASK);
        switch (item->type)
        {
            case ITEM_TYPE_WEAPON:
                mnWindowSetHighlightRect(menu->equipWindow,
                                         EQUIP_SLOT_X,
                                         1,
                                         EQUIP_SLOT_WIDTH,
                                         1,
                                         HIGHLIGHT_PALETTE);
                break;
            case ITEM_TYPE_HELM:
                mnWindowSetHighlightRect(menu->equipWindow,
                                         EQUIP_SLOT_X,
                                         3,
                                         EQUIP_SLOT_WIDTH,
                                         1,
                                         HIGHLIGHT_PALETTE);
                break;
            case ITEM_TYPE_SHIELD:
                mnWindowSetHighlightRect(menu->equipWindow,
                                         EQUIP_SLOT_X,
                                         5,
                                         EQUIP_SLOT_WIDTH,
                                         1,
                                         HIGHLIGHT_PALETTE);
                break;
            case ITEM_TYPE_ARMOR:
                mnWindowSetHighlightRect(menu->equipWindow,
                                         EQUIP_SLOT_X,
                                         7,
                                         EQUIP_SLOT_WIDTH,
                                         1,
                                         HIGHLIGHT_PALETTE);
                break;
        }
    }
    slSynch(1);
    return 1;
}

#undef EQUIP_SLOT_WIDTH

// The page icons, the item names, the "no items" message and the Attack and
// Defense figures, as each translation lays them out.
#define PAGE_ICONS_X    BY_LANGUAGE(123, 123, 123, 119, 123, 119)
#define ITEM_NAME_X     BY_LANGUAGE(136, 136, 136, 128, 136, 128)
#define EMPTY_MESSAGE_X GERMAN_OR(112, 120)
#define STAT_X          BY_LANGUAGE(72, 72, 72, 80, 80, 72)

// Draws one page of the member's items into window: STATUS_LIST_PAGE_ROWS
// names, or "no items", then the member's name, Attack and Defense.
Sint32
mnStatusScreenDrawEquipmentPage(WINDOW *window, Sint32 unused, PAGED_LIST *list)
{
    ITEM_MENU_STATE *menu = RamHeapSlots->menuState;
    UNIT            *unit;
    Uint16          *inventoryEntry;
    Sint32           firstEntry;
    Uint32           rowCount;
    Uint32           rowIndex;
    Sint32           msg;

    unit = gmUnitGet(menu->sideMember[0]);
    mnWindowClearInteriorTilesStub(window, 128, 8, 224, 96);
    firstEntry = list->page * STATUS_LIST_PAGE_ROWS;
    rowCount   = (Uint8)(list->entryCount - firstEntry);
    if (rowCount > STATUS_LIST_PAGE_ROWS)
        rowCount = STATUS_LIST_PAGE_ROWS;
    mnSetPageIcons(STATUS_LIST_PAGE_ROWS, firstEntry, window, PAGE_ICONS_X, 52);
    mnPagedListDrawPageNumbers(
        window, list->entryCount, STATUS_LIST_PAGE_ROWS, list->page, 28);
    if (menu->itemCount == 0)
    {
        mnTextDrawMessageAsTilesStub(
            MsgItemMenuEmpty, window, EMPTY_MESSAGE_X, 8);
    }
    else
    {
        rowIndex = 0;
        if (rowCount > rowIndex)
        {
            inventoryEntry = &menu->items[firstEntry];
            do
            {
                mnTextDrawMessageAsTilesStub(
                    (*inventoryEntry & INVENTORY_ITEM_ID_MASK) + MsgItemName,
                    window,
                    ITEM_NAME_X,
                    (rowIndex << 4) + 8);
                rowIndex = (Uint8)(rowIndex + 1);
                inventoryEntry++;
            } while (rowCount > rowIndex);
        }
    }
    mnTextDrawStringAtOffsetStub(unit->name, window, 40, 0);
    msg = MsgStatLabel;
    mnTextDrawMessageAsTilesStub(msg, window, 32, 16);
    mnTextDrawMessageAsTilesStub(msg + 1, window, 32, 24);
    mnTextDrawNumberInWindowStub(unit->attack, 3, window, STAT_X, 16);
    mnTextDrawNumberInWindowStub(unit->defense, 3, window, STAT_X, 24);
    return 1;
}

#undef EMPTY_MESSAGE_X
#undef STAT_X

// The equip window's width in tiles, narrower in Japanese.
#define EQUIP_WINDOW_WIDTH        JAPANESE_OR(13, 15)

// The French list puts its cursor 4 pixels further right.
#define STATUS_EQUIPMENT_CURSOR_X FRENCH_OR(100, 96)

// The Status menu's equipment page: the party member's items,
// STATUS_LIST_PAGE_ROWS to a page, beside the equipment window of what they
// wear.
Sint32 mnStatusScreenRunEquipmentPage(void)
{
    ITEM_MENU_STATE *menu;
    UNIT            *owner;
    Sint32           result;
    WINDOW          *window;
    Sint32           refresh;
    Bool             listNeedsRedraw;
    Sint32           navigation;
    Sint32           ownerIndex;
    Sint32           i;
    PAGED_LIST       list;
    Uint16           savedInventory[INVENTORY_SLOTS];

    menu            = RamHeapSlots->menuState;
    window          = menu->statusWindow;
    result          = 0;
    refresh         = STATUS_PAGE_REFRESH_MEMBER;
    listNeedsRedraw = TRUE;
    owner           = gmUnitGet(menu->sideMember[0]);
    mnWindowUpdateOrCreate(
        &menu->equipWindow, 0, 10, EQUIP_WINDOW_WIDTH, 10, WINDOW_FLAG_INSTANT);
    mnSpawnIconEntries(menu, menu->questionWindow);
    // "A:Status" and "L-R:Switch characters"
    mnTextDrawMessageAsTilesStub(MsgSwitchCharacterHelp + 3, window, 0, -24);
    mnTextDrawMessageAsTilesStub(MsgSwitchCharacterHelp, window, 64, -24);
    while (!slGameFlagGet(FLAG_MENU_START_PRESSED))
    {
        if (refresh)
        {
            if (refresh == STATUS_PAGE_REFRESH_MEMBER)
            {
                owner           = gmUnitGet(menu->sideMember[0]);
                menu->itemCount = mnItemMenuCollectItems(owner, menu->items, 0);
                mnWindowSpriteRedrawSavedRectStub(window);
                for (i = 0; i < INVENTORY_SLOTS; i++)
                    savedInventory[i] = owner->inventory[i];
                mnItemMenuSort(menu->items, 0);
                mnPagedListBuild(&list, 0);
                mnItemMenuDrawIcons(menu->items, 0);
                mnWindowSpriteRedrawSavedRectStub(menu->equipWindow);
                mnItemMenuDrawEquipment(
                    menu->equipWindow, menu->sideMember[0], 1);
                listNeedsRedraw = TRUE;
                slSynch(1);
            }
            if (listNeedsRedraw)
            {
                listNeedsRedraw = FALSE;
                mnStatusScreenDrawEquipmentPage(window, 0, &list);
            }
            mnStatusScreenShowEquipmentRow(window, 0, &list);
#if EQUIPMENT_PAGE_REDRAWS_HELP
            mnTextDrawMessageAsTilesStub(
                MsgSwitchCharacterHelp + 3, window, 0, -24);
            mnTextDrawMessageAsTilesStub(
                MsgSwitchCharacterHelp, window, 64, -24);
#endif
            refresh = STATUS_PAGE_REFRESH_NONE;
        }
        slSynch(1);
        navigation = mnPagedListHandleInput(
            0, list.entryCount, STATUS_LIST_PAGE_ROWS, &list.row, &list.page);
        mnCursorPos(STATUS_EQUIPMENT_CURSOR_X, list.row * 16 + 52);
        if (navigation == PAGED_LIST_PAGE_TURNED)
        {
            refresh         = STATUS_PAGE_REFRESH_ROWS;
            listNeedsRedraw = TRUE;
        }
        if (navigation == PAGED_LIST_ROW_MOVED)
            refresh = STATUS_PAGE_REFRESH_ROWS;
        if (navigation == PAGED_LIST_UNMOVED)
            refresh = STATUS_PAGE_REFRESH_NONE;
        if (PerWork.push & KEY_A)
        {
            slSoundPlayStub(SE_MENU_CONFIRM);
            result = 1;
            break;
        }
        if (PerWork.push & KEY_B)
        {
            slSoundPlayStub(SE_MENU_CANCEL);
            result = -1;
            break;
        }
        if ((PerWork.repeat & KEY_R) || (PerWork.repeat & KEY_L))
        {
            slSoundPlayStub(SE_MENU_CURSOR_MOVE);
            ownerIndex = menu->sideIndex[0];
            menu->selectedIndexByMember[(Uint16)menu->memberIds[ownerIndex]] =
                list.selectedIndex;
            if (PerWork.repeat & KEY_R)
                ownerIndex++;
            else
                ownerIndex--;
            for (i = 0; i < INVENTORY_SLOTS; i++)
                owner->inventory[i] = savedInventory[i];
            ownerIndex = (ownerIndex + menu->partyCount) % menu->partyCount;
            menu->selectedMember = (Uint16)menu->memberIds[ownerIndex];
            menu->sideMember[0]  = (Uint16)menu->memberIds[ownerIndex];
            menu->sideIndex[0]   = ownerIndex;
            mnReloadMemberPortrait(menu, (Uint16)menu->memberIds[ownerIndex]);
            refresh = STATUS_PAGE_REFRESH_MEMBER;
        }
    }
    mnWindowSpritePrepareForRedrawStub(menu->infoWindow);
    mnWindowSpriteRedrawSavedRectStub(window);
    mnWindowSpriteClearListStub(menu->questionWindow);
    return result;
}

#undef STATUS_EQUIPMENT_CURSOR_X

// Writes the four equipment slot labels ("Weapon", "Head", "Shield" and
// "Chest", one a 16-pixel row) and the names of the items worn in them into
// window; mode 0 also shows their icons at the right.
void mnItemMenuDrawEquipment(WINDOW *window, Sint32 ownerId, Sint32 mode)
{
    ITEM_MENU_STATE *menu = RamHeapSlots->menuState;
    Uint16          *items;

    mnHideEntryIcons();
    mnItemMenuHideAllIcons();
    mnTextDrawMessageAsTilesStub(MsgEquipSlotLabels, window, 0, 0);
    mnTextDrawMessageAsTilesStub(MsgEquipSlotLabels + 1, window, 0, 32);
    mnTextDrawMessageAsTilesStub(MsgEquipSlotLabels + 2, window, 0, 16);
    mnTextDrawMessageAsTilesStub(MsgEquipSlotLabels + 3, window, 0, 48);
    items = menu->items;
    mnItemMenuDrawEquippedItemNames(window, items);
    if (mode == 0)
    {
        slSynch(1);
        mnItemMenuDrawIcons(items, 1);
        mnItemMenuArrangeCategoryItemIcons(items);
    }
}

// Writes the name of each equipped item of the inventory into window, below its
// slot's label: the weapon, the helm, the shield, then the armor.
void mnItemMenuDrawEquippedItemNames(WINDOW *window, Uint16 *items)
{
    Sint32 i;
    Sint32 item;

    for (i = 0; i < INVENTORY_SLOTS; i++)
    {
        if (items[i] & INVENTORY_EQUIPPED)
        {
            item = items[i] & INVENTORY_ITEM_ID_MASK;
            switch (gmItemGetDefinitionStub(item)->type)
            {
                case ITEM_TYPE_WEAPON:
                    mnTextDrawMessageAsTilesStub(
                        item + MsgItemName, window, 16, 8);
                    break;
                case ITEM_TYPE_ARMOR:
                    mnTextDrawMessageAsTilesStub(
                        item + MsgItemName, window, 16, 56);
                    break;
                case ITEM_TYPE_SHIELD:
                    mnTextDrawMessageAsTilesStub(
                        item + MsgItemName, window, 16, 40);
                    break;
                case ITEM_TYPE_HELM:
                    mnTextDrawMessageAsTilesStub(
                        item + MsgItemName, window, 16, 24);
                    break;
            }
        }
    }
}

// Places each of the 32 entry icons on the grid.
void mnPlaceEntryIconsInGrid(Sint32 originX, Sint32 originY, Sint32 columns)
{
    Sint32       entryIndex;
    WINDOW_SPR  *icon;
    WINDOW_SPR **icons;

    for (entryIndex = 0,
        icons       = ((ITEM_MENU_STATE *)RamHeapSlots->menuState)->entryIcons;
         entryIndex <= MENU_ENTRY_ICONS - 1;
         entryIndex++)
    {
        icon = *icons++;
        if (icon != NULL)
        {
            mnPlaceEntryIconInGrid(icon, entryIndex, originX, originY, columns);
        }
    }
}

// The side of a cell of the grids mnPlaceEntryIconInGrid places icons in.
#define ENTRY_ICON_CELL_SIZE 16

// Places icon at cell index (an index above 31 is taken as 0) of a grid of
// ENTRY_ICON_CELL_SIZE square cells, columns wide, from (originX, originY), and
// shows it.
void mnPlaceEntryIconInGrid(WINDOW_SPR *icon,
                            Sint32      index,
                            Sint32      originX,
                            Sint32      originY,
                            Sint32      columns)
{
    Sint32 entryIndex;

    entryIndex = index;
    if (entryIndex > MENU_ENTRY_ICONS - 1)
    {
        entryIndex = 0;
    }
    icon->y = (entryIndex / columns * ENTRY_ICON_CELL_SIZE) + originY;
    icon->x = (entryIndex % columns * ENTRY_ICON_CELL_SIZE) + originX;
    mnIconShow(icon);
}

// Places the icon of each worn weapon, armor, shield and helm at x 216, on its
// slot's row of mnItemMenuDrawEquipment's window; the others stay off screen.
void mnItemMenuArrangeCategoryItemIcons(Uint16 *items)
{
    ITEM_MENU_STATE *menu;
    WINDOW_SPR      *icon;
    Sint32           slotIndex;

    menu = RamHeapSlots->menuState;
    mnHideEntryIcons();
    for (slotIndex = 0; slotIndex < INVENTORY_SLOTS; slotIndex++)
    {
        if (items[slotIndex] != 0
            && (items[slotIndex] & INVENTORY_EQUIPPED) != 0)
        {
            icon = menu->entryIcons[slotIndex];
            if (icon != 0)
            {
                switch (gmItemGetDefinitionStub(items[slotIndex]
                                                & INVENTORY_ITEM_ID_MASK)
                            ->type)
                {
                    case ITEM_TYPE_WEAPON:
                        icon->x = EQUIPPED_ICON_X;
                        icon->y = EQUIPPED_ICON_Y(0);
                        break;
                    case ITEM_TYPE_ARMOR:
                        icon->x = EQUIPPED_ICON_X;
                        icon->y = EQUIPPED_ICON_Y(3);
                        break;
                    case ITEM_TYPE_SHIELD:
                        icon->x = EQUIPPED_ICON_X;
                        icon->y = EQUIPPED_ICON_Y(2);
                        break;
                    case ITEM_TYPE_HELM:
                        icon->x = EQUIPPED_ICON_X;
                        icon->y = EQUIPPED_ICON_Y(1);
                        break;
                }
                mnIconShow(icon);
            }
        }
    }
}

// Moves all 32 entry icons off screen, 8 pixels past its right and bottom
// edges, before a screen lays them out again.
void mnHideEntryIcons(void)
{
    ITEM_MENU_STATE *menu  = RamHeapSlots->menuState;
    Sint32           x     = MENU_ICON_HIDDEN_X;
    WINDOW_SPR     **entry = menu->entryIcons;
    Sint32           y     = MENU_ICON_HIDDEN_Y;
    Sint32           i;

    for (i = 0; i < MENU_ENTRY_ICONS; i++)
    {
        WINDOW_SPR *icon = *entry++;

        if (icon != 0)
        {
            icon->x = x;
            icon->y = y;
            mnIconShow(icon);
        }
    }
}
