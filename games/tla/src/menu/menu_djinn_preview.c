// The Djinn menu's preview of a set, standby, give or trade before it is made,
// the party member's "Char. Status" page, and the check that keeps the party's
// Djinn balanced.

#include "menu_internal.h"
#include "djinn_internal.h"
#include "battle/battle.h"
#include "field/field_engine.h"
#include "game/game.h"
#include "game/main_routine_state.h"
#include "game/stubs.h"
#include "macros.h"
#include "menu/menu.h"
#include "sound/sound.h"
#include "sounds.h"
#include "text/msg_ids.h"
#include "window/screens.h"
#include "window/stubs.h"

void mnCreatePairFigures(Sint32 first, Sint32 second);

// The Djinni figures of a give or trade preview hop across between the two
// party members once every DJINN_PREVIEW_HOP_PERIOD ticks, a few ticks into it:
// a hop takes DJINN_PREVIEW_HOP_TICKS ticks along half a sine wave of
// DJINN_PREVIEW_HOP_SINE_HEIGHT pixels, cut flat at DJINN_PREVIEW_HOP_HEIGHT. A
// figure may sink to DJINN_PREVIEW_HOP_DEPTH below its line, which the half
// sine never does, and its slide would wrap after DJINN_PREVIEW_SLIDE_STEPS
// steps, which a hop never reaches.
#define DJINN_PREVIEW_HOP_PERIOD      60
#define DJINN_PREVIEW_HOP_TICKS       30
#define DJINN_PREVIEW_HOP_DELAY       5
#define DJINN_PREVIEW_HOP_SINE_HEIGHT 16
#define DJINN_PREVIEW_HOP_HEIGHT      6
#define DJINN_PREVIEW_HOP_DEPTH       12
#define DJINN_PREVIEW_SLIDE_STEPS     35

// The Psynergy one page of the preview lists: a row fewer when the change has
// its gains and losses to sum up below them.
#define DJINN_PREVIEW_PSYNERGY_ROWS   6

// The tilemap rows at the top of the screen that a tutorial message covers,
// saved before it opens and put back after it closes.
#define DJINN_TUTORIAL_COVERED_ROWS   8

// The most Psynergy mnPsynergyListDifference lists, gained and lost together.
#define DJINN_DIFFERENCE_ENTRIES      48

// What mnDjinnMenuRunPreview redraws on its next pass: both windows, or both
// windows a tick later.
#define DJINN_PREVIEW_REDRAW          1
#define DJINN_PREVIEW_REDRAW_LATER    2

// Shows or hides the menu's cursor while a line of the Djinn tutorial points at
// the preview.
#define DJINN_TUTORIAL_SET_CURSOR(menu, value)                                 \
    do                                                                         \
    {                                                                          \
        (menu)->cursor->motion = (value);                                      \
    } while (0)

// Previews a give, trade, set or standby (mode, DJINN_COMPARE_OPERATION) before
// it is made: each party member's stats and Psynergy as they would be, the
// given Djinni hopping across, and "Is this OK?". R turns between both members'
// stats and each one's Psynergy, Left and Right their pages. Returns
// DJINN_RESULT_CONFIRMED for Yes, DJINN_RESULT_BACK for No or B, and
// DJINN_RESULT_START for Start.
Sint32 mnDjinnMenuRunPreview(Uint32 mode)
{
    DJINN_MENU_STATE     *menu;
    DJINN_MENU_BACKDROP  *backdrop;
    WIN_STATE            *state;
    DJINN_PREVIEW_WINDOW *list;
    Sint32                pageCounts[2];
    Sint32                selectedPages[2];
    Uint16                members[14];
    Sint32                confirmationChoice;
    Uint32                redraw;
    Sint32                frame;
    Sint32                page;
    WINDOW               *help;
    Sint32                previewMode;
    Bool                  addPairSlot;
    Sint32                step;
    Sint32                result;
    Sint32                index;
    Sint32                memberIndex;
    Sint32                first;
    Sint32                second;
    Uint32                chosenEntry;
    Uint32                otherEntry;
    Sint32                row;

    menu                 = RamHeapSlots->menuState;
    confirmationChoice   = YES;
    result               = 0;
    redraw               = DJINN_PREVIEW_REDRAW;
    frame                = 0;
    page                 = DJINN_COMPARE_PAGE_BOTH;
    help                 = menu->helpWindow;
    menu->cursor->motion = ICON_HIDDEN;
    selectedPages[0]     = 0;
    selectedPages[1]     = 0;
    gmPartyListMembersStub(members);
    first  = members[menu->selectedColumn[0]];
    second = members[menu->selectedColumn[1]];
    mnCreatePairFigures(first, second);
    for (memberIndex = 0; memberIndex < 4; memberIndex++)
        menu->memberY[memberIndex] = MENU_FIGURE_HIDDEN_Y;
    menu->memberX[0] = 16;
    menu->memberY[0] = 32;
    if (first != second)
    {
        menu->memberX[1] = 120;
        menu->memberY[1] = 32;
    }
    mnWindowSpriteClearListStub(menu->listWindow);
    slSynch(1);
    mnWindowCloseIfOpen(&menu->helpWindow, 1);
    mnWindowUpdateOrCreate(&menu->helpWindow, 0, 0, 30, 5, WINDOW_FLAG_INSTANT);
    pageCounts[0] = 1;
    pageCounts[1] = 1;
    if (mode <= DJINN_COMPARE_GIVE)
    {
        Uint16 *differences;
        UNIT   *original;
        UNIT   *unit;
        Sint32  memberId;
        Sint32  firstElement;
        Sint32  firstIndex;
        Sint32  secondElement;
        Sint32  secondIndex;
        Sint32  firstWasSet;
        Sint32  secondWasSet;
        Sint32  lostCount;
        Sint32  gainedCount;
        Sint32  size;

        differences =
            slHeapAllocateEWRAM(DJINN_DIFFERENCE_ENTRIES * sizeof(Uint16));
        size          = sizeof(UNIT);
        original      = slHeapAllocateEWRAM(size);
        secondElement = 0;
        secondIndex   = 0;
        memberId      = menu->shownMember[0];
        firstElement  = menu->pairElement[0];
        firstIndex    = menu->pairIndex[0] & DJINN_ENTRY_INDEX;
        firstWasSet   = (Uint16)(menu->pairEntries[0] & DJINN_ENTRY_IS_SET);
        unit          = gmUnitGet(memberId);
        slWordsCopyEntry(original, unit, size);
        gmDjinnPutOnStandbyStub(memberId, firstElement, firstIndex);
        if (mode == DJINN_COMPARE_TRADE)
        {
            secondElement = menu->pairElement[1];
            secondIndex   = menu->pairIndex[1] & DJINN_ENTRY_INDEX;
            secondWasSet  = (Uint16)(menu->pairEntries[1] & DJINN_ENTRY_IS_SET);
            gmDjinnGiveStub(memberId, secondElement, secondIndex);
            if (secondWasSet != 0)
                gmDjinnSetStub(memberId, secondElement, secondIndex);
        }
        gmUnitCalculateStub(memberId);
        pageCounts[0] = mnPsynergyListDifference(original->psynergy,
                                                 unit->psynergy,
                                                 differences,
                                                 &gainedCount,
                                                 &lostCount);
        slWordsCopyEntry(unit, original, size);

        memberId = menu->shownMember[1];
        unit     = gmUnitGet(memberId);
        slWordsCopyEntry(original, unit, size);
        if (mode == DJINN_COMPARE_TRADE)
            gmDjinnPutOnStandbyStub(memberId, secondElement, secondIndex);
        gmDjinnGiveStub(memberId, firstElement, firstIndex);
        if (firstWasSet != 0)
            gmDjinnSetStub(memberId, firstElement, firstIndex);
        gmUnitCalculateStub(memberId);
        pageCounts[1] = mnPsynergyListDifference(original->psynergy,
                                                 unit->psynergy,
                                                 differences,
                                                 &gainedCount,
                                                 &lostCount);
        slWordsCopyEntry(unit, original, size);
        slHeapRelease(original);
        slHeapRelease(differences);
    }
    else if (mode == DJINN_COMPARE_STANDBY || mode == DJINN_COMPARE_SET)
    {
        Uint16 *differences;
        UNIT   *original;
        UNIT   *unit;
        Sint32  memberId;
        Sint32  firstElement;
        Sint32  firstIndex;
        Sint32  setsDjinni;
        Sint32  lostCount;
        Sint32  gainedCount;

        differences =
            slHeapAllocateEWRAM(DJINN_DIFFERENCE_ENTRIES * sizeof(Uint16));
        original     = slHeapAllocateEWRAM(sizeof(UNIT));
        memberId     = menu->shownMember[0];
        firstElement = menu->pairElement[0];
        firstIndex   = menu->pairIndex[0] & DJINN_ENTRY_INDEX;
        setsDjinni   = (mode == DJINN_COMPARE_SET);
        unit         = gmUnitGet(memberId);
        slWordsCopyEntry(original, unit, sizeof(UNIT));
        gmDjinnPutOnStandbyStub(memberId, firstElement, firstIndex);
        if (setsDjinni != 0)
            gmDjinnSetStub(memberId, firstElement, firstIndex);
        gmUnitCalculateStub(memberId);
        pageCounts[0] = mnPsynergyListDifference(original->psynergy,
                                                 unit->psynergy,
                                                 differences,
                                                 &gainedCount,
                                                 &lostCount);
        slWordsCopyEntry(unit, original, sizeof(UNIT));
        pageCounts[1] = pageCounts[0];
        page          = DJINN_COMPARE_PAGE_GIVER;
        slHeapRelease(original);
        slHeapRelease(differences);
    }
    pageCounts[0] = (pageCounts[0] - 1) / (DJINN_PREVIEW_PSYNERGY_ROWS - 1) + 1;
    if (pageCounts[0] == 0)
        pageCounts[0] = 1;
    pageCounts[1] = (pageCounts[1] - 1) / (DJINN_PREVIEW_PSYNERGY_ROWS - 1) + 1;
    if (pageCounts[1] == 0)
        pageCounts[1] = 1;
    mnWindowUpdateOrCreate(&menu->window, 0, 5, 15, 15, WINDOW_FLAG_INSTANT);
    mnWindowUpdateOrCreate(
        &menu->secondWindow, 15, 5, 15, 15, WINDOW_FLAG_INSTANT);
    mnWindowSpriteRedrawSavedRectStub(help);
    if (mode == DJINN_COMPARE_STANDBY)
    {
        mnTextDrawMessageAsTilesStub(
            (Sint32)MsgDjinnCompareStandby, help, 96, 0);
        mnTextDrawMessageAsTilesStub(
            (Sint32)MsgDjinnCompareConfirm, help, 96, 16);
    }
    else if (mode == DJINN_COMPARE_SET)
    {
        mnTextDrawMessageAsTilesStub((Sint32)MsgDjinnCompareSet, help, 96, 0);
        mnTextDrawMessageAsTilesStub(
            (Sint32)MsgDjinnCompareConfirm, help, 96, 16);
    }
    else if (mode == DJINN_COMPARE_TRADE)
    {
        mnTextDrawMessageAsTilesStub(
            (Sint32)MsgDjinnCompareTrade, help, 128, 0);
        mnTextDrawMessageAsTilesStub(
            (Sint32)MsgDjinnCompareConfirm, help, 128, 8);
    }
    else
    {
        mnTextDrawMessageAsTilesStub((Sint32)MsgDjinnCompareGive, help, 128, 0);
        mnTextDrawMessageAsTilesStub(
            (Sint32)MsgDjinnCompareConfirm, help, 128, 8);
    }
    row         = 0;
    chosenEntry = menu->pairEntries[0];
    otherEntry  = menu->pairEntries[1];
    if (mode == DJINN_COMPARE_GIVE)
        row = 1;
    if ((chosenEntry & DJINN_ENTRY_IS_SET) == 0)
        mnTextSetColorStub(TEXT_COLOR_RED);
    mnDjinnMenuDrawEntry(help, 40, row * 8, chosenEntry);
    if (mode == DJINN_COMPARE_TRADE)
    {
        if ((otherEntry & DJINN_ENTRY_IS_SET) == 0)
            mnTextSetColorStub(TEXT_COLOR_RED);
        mnDjinnMenuDrawEntry(help, 40, 16, otherEntry);
    }
    else if (mode == DJINN_COMPARE_STANDBY || mode == DJINN_COMPARE_SET)
    {
        if ((chosenEntry & DJINN_ENTRY_IS_SET) != 0)
            mnTextSetColorStub(TEXT_COLOR_RED);
        mnDjinnMenuDrawEntry(help, 40, 16, chosenEntry);
        // The blinking down arrow between the two, a tile of BG character block
        // 1, the block after the windows' own.
        mnWindowSetTilemapEntryStub(help,
                                    WINDOW_TILE(BG_CHAR_SIZE / TILE_SIZE_4BPP
                                                + DJINN_BACKDROP_BORDER_TILE),
                                    7,
                                    1,
                                    0);
    }

    for (;;)
    {
        Uint32 pressed;
        Uint32 repeat;

        state    = (WIN_STATE *)RamHeapSlots->windowState;
        backdrop = menu->backdrop;
        pressed  = PerWork.push;
        repeat   = PerWork.repeat;
        if (backdrop->tutorialStep != DJINN_TUTORIAL_OFF)
        {
            Uint8 *saved;
            Sint32 size;

            size    = DJINN_TUTORIAL_COVERED_ROWS * sizeof(state->tilemap[0]);
            saved   = slHeapAllocateEWRAM(size);
            pressed = 0;
            repeat  = 0;
            backdrop->tutorialTimer++;
            switch (backdrop->tutorialStep)
            {
                case DJINN_TUTORIAL_GIVE_PREVIEW:
                case DJINN_TUTORIAL_SET_PREVIEW:
                case DJINN_TUTORIAL_POWERS_PREVIEW:
                    if (backdrop->tutorialTimer == 100)
                    {
                        repeat                  = KEY_A;
                        pressed                 = KEY_A;
                        backdrop->tutorialTimer = 0;
                        backdrop->tutorialStep++;
                    }
                    break;
                case DJINN_TUTORIAL_SET_CHANGES:
                    if (backdrop->tutorialTimer == 60)
                    {
                        WINDOW *window;

                        slWordsCopyEntry(saved, state->tilemap, size);
                        window = mnMessageOpenWindowStub(
                            mnGetDjinnGiveMessage()
                                + DJINN_TUTORIAL_LINE_SET_CHANGES,
                            8,
                            0,
                            MESSAGE_WINDOW_ZOOM);
                        DJINN_TUTORIAL_SET_CURSOR(menu, ICON_SHOWN);
                        mnCursorSlide(2, 96);
                        MainRoutineStateWork.msgSpeed = MESSAGE_SPEED_NORMAL;
                        while (mnMessageAllTypedStub() == 0)
                            slSynch(1);
                        mnWindowCloseStub(window, 1);
                        slWordsCopyEntry(state->tilemap, saved, size);
                        mnWindowMarkVisibleTextTilesStub();
                        state->dirty            = 1;
                        redraw                  = DJINN_PREVIEW_REDRAW;
                        backdrop->tutorialTimer = 0;
                        backdrop->tutorialStep  = DJINN_TUTORIAL_CLASS_PSYNERGY;
                        DJINN_TUTORIAL_SET_CURSOR(menu, ICON_HIDDEN);
                    }
                    break;
                case DJINN_TUTORIAL_CLASS_PSYNERGY:
                    if (backdrop->tutorialTimer == 60)
                    {
                        WINDOW *window;

                        slWordsCopyEntry(saved, state->tilemap, size);
                        window = mnMessageOpenWindowStub(
                            mnGetDjinnGiveMessage()
                                + DJINN_TUTORIAL_LINE_CLASS_PSYNERGY,
                            8,
                            0,
                            MESSAGE_WINDOW_ZOOM);
                        DJINN_TUTORIAL_SET_CURSOR(menu, ICON_SHOWN);
                        mnCursorSlide(106, 56);
                        MainRoutineStateWork.msgSpeed = MESSAGE_SPEED_NORMAL;
                        while (mnMessageAllTypedStub() == 0)
                            slSynch(1);
                        mnWindowCloseStub(window, 1);
                        slWordsCopyEntry(state->tilemap, saved, size);
                        mnWindowMarkVisibleTextTilesStub();
                        state->dirty = 1;
                        slSynch(1);
                        redraw                  = DJINN_PREVIEW_REDRAW;
                        backdrop->tutorialTimer = 0;
                        backdrop->tutorialStep  = DJINN_TUTORIAL_SET_PREVIEW;
                        DJINN_TUTORIAL_SET_CURSOR(menu, ICON_HIDDEN);
                    }
                    break;
            }
            slHeapRelease(saved);
        }

        if (redraw != 0)
        {
            addPairSlot = TRUE;
            if (mode <= DJINN_COMPARE_GIVE)
            {
                mnWindowClearInteriorTilesStub(help, 128, 16, 224, 24);
                if (page == DJINN_COMPARE_PAGE_RECEIVER)
                {
                    mnTextDrawMessageAsTilesStub(
                        (Sint32)MsgDjinnStatusHelp, help, 128, 16);
                }
                else
                {
                    mnMessageArgumentPushStub(
                        menu->shownMember[page != DJINN_COMPARE_PAGE_BOTH],
                        MESSAGE_ARGUMENT_ACTOR);
                    mnTextDrawMessageAsTilesStub(
                        (Sint32)MsgDjinnPsyHelp, help, 128, 16);
                }
            }
            state->holdTilemapUpload = 1;
            mnWindowSpritePrepareForRedrawStub(menu->window);
            mnWindowSpritePrepareForRedrawStub(menu->secondWindow);
            // DJINN_PREVIEW_REDRAW_LATER waits a tick first.
            if ((redraw >> 1) != 0)
                slSynch(1);
            if (mode == DJINN_COMPARE_SET)
            {
                previewMode = DJINN_PREVIEW_ADD_AND_SET;
                addPairSlot = FALSE;
            }
            else if (mode == DJINN_COMPARE_STANDBY)
            {
                previewMode = DJINN_PREVIEW_UNSET;
                addPairSlot = FALSE;
            }
            else
            {
                previewMode = DJINN_PREVIEW_TRADE;
            }
            switch (page)
            {
                default: mnDjinnMenuDrawPairPreview(mode, 0); break;
                case DJINN_COMPARE_PAGE_RECEIVER:
                    if (mode == DJINN_COMPARE_GIVE)
                        previewMode = DJINN_PREVIEW_ADD;
                    mnDjinnMenuDrawStatPreview(menu->window,
                                               0,
                                               0,
                                               menu->shownMember[1],
                                               page,
                                               0,
                                               previewMode,
                                               0,
                                               0);
                    mnDjinnMenuDrawStatPreview(menu->secondWindow,
                                               0,
                                               0,
                                               menu->shownMember[1],
                                               page,
                                               0,
                                               previewMode,
                                               selectedPages[1] + 1,
                                               0);
                    break;
                case DJINN_COMPARE_PAGE_GIVER:
                    if (mode == DJINN_COMPARE_GIVE)
                    {
                        previewMode = DJINN_PREVIEW_UNSET;
                        addPairSlot = FALSE;
                    }
                    mnDjinnMenuDrawStatPreview(menu->window,
                                               0,
                                               0,
                                               menu->pairMember[0],
                                               page,
                                               addPairSlot,
                                               previewMode,
                                               page,
                                               1);
                    mnDjinnMenuDrawStatPreview(menu->secondWindow,
                                               0,
                                               0,
                                               menu->pairMember[0],
                                               page,
                                               addPairSlot,
                                               previewMode,
                                               selectedPages[0] + 1,
                                               1);
                    break;
            }
            state->holdTilemapUpload = 0;
        }

        if (page <= DJINN_COMPARE_PAGE_RECEIVER)
        {
            list = menu->secondWindow;
            if (pageCounts[page] > 1)
            {
                for (index = 0; index < pageCounts[page]; index++)
                {
                    Sint32 tile;

                    tile = WINDOW_TILE('1') + index;
                    if (index > 8)
                        tile = WINDOW_TILE('?');
                    if (index == selectedPages[page])
                        tile -=
                            BG_TILE_PALETTE(WINDOW_PALETTE - HIGHLIGHT_PALETTE);
                    mnWindowSetTilemapEntryStub((WINDOW *)list,
                                                tile,
                                                list->width - pageCounts[page]
                                                    + index - 2,
                                                -1,
                                                0);
                }
                mnWindowSetTilemapEntryStub((WINDOW *)list,
                                            PAGE_ARROW_LEFT,
                                            list->width - pageCounts[page] - 3,
                                            -1,
                                            0);
                mnWindowSetTilemapEntryStub(
                    (WINDOW *)list, PAGE_ARROW_RIGHT, list->width - 2, -1, 0);
                WINDOW_MARK_TILEMAP_ROW(state, list->y);
            }
        }

        frame++;
        step = frame % DJINN_PREVIEW_HOP_PERIOD - DJINN_PREVIEW_HOP_DELAY;
        if (step < 0)
            step = 0;
        if (step > DJINN_PREVIEW_HOP_TICKS - 1)
            step = DJINN_PREVIEW_HOP_TICKS - 1;
        // Both figures held at three quarters of their size.
        mnDjinnFiguresSetSlotPhase(0, -(toFIXED(3) / 4));
        mnDjinnFiguresSetSlotPhase(1, -(toFIXED(3) / 4));
        if (mode <= DJINN_COMPARE_GIVE)
        {
            FIXED  rise;
            Sint32 slide;

            rise = -slMulFX(DJINN_PREVIEW_HOP_SINE_HEIGHT,
                            slSin(step % DJINN_PREVIEW_HOP_TICKS
                                  * (DEGtoANG(180) / DJINN_PREVIEW_HOP_TICKS)));
            if (rise < -DJINN_PREVIEW_HOP_HEIGHT)
                rise = -DJINN_PREVIEW_HOP_HEIGHT;
            // DEAD: rise is never positive, the hop's half sine wave staying
            // above the line, so DJINN_PREVIEW_HOP_DEPTH never applies; the ROM
            // keeps its test.
            if (rise > DJINN_PREVIEW_HOP_DEPTH)
                rise = DJINN_PREVIEW_HOP_DEPTH;
            slide = step % DJINN_PREVIEW_SLIDE_STEPS * 2;
            mnDjinnFiguresSetSlotPos(0, slide + 34, rise + 20);
            if (mode == DJINN_COMPARE_TRADE)
                mnDjinnFiguresSetSlotPos(1, 99 - slide, 36 - rise);
        }
        else
        {
            mnDjinnFiguresSetSlotPos(0, 32, 30);
        }
        if (redraw != 0)
        {
            redraw             = 0;
            confirmationChoice = mnWrapIndex(confirmationChoice, 2);
        }
        mnCursorPos(confirmationChoice * 56 + 80, 16);
        if ((frame & 3) == 0)
        {
            void  *tile;
            Uint32 fill = TEXT_CANVAS_BACKGROUND_WORD;

            tile        = (void *)DJINN_BACKDROP_BORDER_VRAM;
            if ((frame & 4) != 0)
            {
                slWordsCopy(tile, MenuBackdropBorderTile, TILE_SIZE_4BPP);
            }
            else
            {
                slWordsFill(tile, TILE_SIZE_4BPP, fill);
            }
        }

        if ((pressed & KEY_A) != 0)
        {
            if (confirmationChoice == YES)
            {
                result = DJINN_RESULT_CONFIRMED;
                break;
            }
            slSoundPlayStub(SE_MENU_CANCEL);
            result = DJINN_RESULT_BACK;
            break;
        }
        if ((pressed & KEY_START) != 0)
        {
            slSoundPlayStub(SE_MENU_CANCEL);
            result = DJINN_RESULT_START;
            break;
        }
        else if ((pressed & KEY_B) != 0)
        {
            slSoundPlayStub(SE_MENU_CANCEL);
            result = DJINN_RESULT_BACK;
            break;
        }
        else if ((pressed & KEY_R) != 0)
        {
            if (mode <= DJINN_COMPARE_GIVE)
            {
                page   = (page + 1) % 3;
                redraw = DJINN_PREVIEW_REDRAW_LATER;
                slSoundPlayStub(SE_MENU_CURSOR_MOVE);
            }
        }
        else if ((repeat & KEY_LEFT) != 0)
        {
            if (page <= DJINN_COMPARE_PAGE_RECEIVER)
            {
                selectedPages[page]--;
                selectedPages[page] =
                    mnWrapIndex(selectedPages[page], pageCounts[page]);
                slSoundPlayStub(SE_MENU_CURSOR_MOVE);
                slInputResetKeyRepeat();
                redraw = DJINN_PREVIEW_REDRAW;
            }
        }
        else if ((repeat & KEY_RIGHT) != 0)
        {
            if (page <= DJINN_COMPARE_PAGE_RECEIVER)
            {
                slSoundPlayStub(SE_MENU_CURSOR_MOVE);
                slInputResetKeyRepeat();
                selectedPages[page]++;
                redraw = DJINN_PREVIEW_REDRAW;
                selectedPages[page] =
                    mnWrapIndex(selectedPages[page], pageCounts[page]);
            }
        }
        slSynch(1);
    }

    mnDjinnFiguresSetSlotPhase(0, 0);
    mnDjinnFiguresSetSlotPhase(1, 0);
    slSetEvent(mnUpdatePartyFigures, EVENT_PASS_TICK);
    ((WIN_STATE *)RamHeapSlots->windowState)->holdTilemapUpload = 1;
    mnWindowCloseIfOpen(&menu->helpWindow, 1);
    slSynch(1);
    mnWindowUpdateOrCreate(
        &menu->helpWindow, 13, 0, 17, 5, WINDOW_FLAG_INSTANT);
    mnWindowCloseIfOpen(&menu->window, 1);
    mnWindowCloseIfOpen(&menu->secondWindow, 1);
    mnWindowSpriteRedrawSavedRectStub(menu->listWindow);
    mnWindowSpriteRedrawSavedRectStub(menu->unopenedWindow);
    mnWindowSpriteRedrawSavedRectStub(menu->statusWindow);
    ((WIN_STATE *)RamHeapSlots->windowState)->holdTilemapUpload = 0;
    slSynch(1);
    return result;
}

// Shows the chosen party member's current stats and paged Psynergy list. Opened
// by L on the Djinn list ("Char. Status"): the party member's stats on the
// left, their Psynergy six to a page on the right, which Left and Right turn.
// Returns DJINN_RESULT_BACK for A, B, L or R, and DJINN_RESULT_START for Start,
// which closes the Djinn menu.
Sint32 mnDjinnMenuShowMemberStatus(void)
{
    Sint32                selectedPages[2];
    Sint32                pageCounts[2];
    Sint32                gained;
    Sint32                lost;
    Bool                  redraw;
    Sint32                frame;
    void                 *leftWindowSlot;
    void                 *rightWindowSlot;
    WINDOW              **helpWindowSlot;
    WIN_STATE            *render;
    Uint32                pressedKeys;
    Uint32                repeatedKeys;
    DJINN_MENU_STATE     *menu;
    UNIT                 *unit;
    DJINN_PREVIEW_WINDOW *window;
    Uint16               *listedActions;
    void                 *saved;
    Sint32                result;
    Sint32                tile;
    Sint32                pageIndex;
    Sint32                side;
    Sint32                hopStep;

    menu                 = RamHeapSlots->menuState;
    redraw               = TRUE;
    result               = 0;
    frame                = 0;
    menu->cursor->motion = ICON_HIDDEN;
    selectedPages[0]     = 0;
    selectedPages[1]     = 0;
    for (side = 3; side >= 0; side--)
        menu->memberY[side] = MENU_FIGURE_HIDDEN_Y;
    mnWindowSpriteClearListStub(menu->listWindow);
    slSynch(1);
    pageCounts[0] = 1;
    pageCounts[1] = 1;
    listedActions =
        slHeapAllocateEWRAM(DJINN_DIFFERENCE_ENTRIES * sizeof(Uint16));
    saved         = slHeapAllocateEWRAM(sizeof(UNIT));
    unit          = gmUnitGet(menu->shownMember[0]);
    pageCounts[0] = mnPsynergyListDifference(
        unit->psynergy, unit->psynergy, listedActions, &gained, &lost);
    pageCounts[1] = pageCounts[0];
    slHeapRelease(saved);
    slHeapRelease(listedActions);
    pageCounts[0] = (pageCounts[0] - 1) / DJINN_PREVIEW_PSYNERGY_ROWS + 1;
    if (pageCounts[0] == 0)
        pageCounts[0] = 1;
    pageCounts[1] = (pageCounts[1] - 1) / DJINN_PREVIEW_PSYNERGY_ROWS + 1;
    if (pageCounts[1] == 0)
        pageCounts[1] = 1;
    leftWindowSlot = &menu->window;
    mnWindowUpdateOrCreate(leftWindowSlot, 0, 5, 15, 15, WINDOW_FLAG_INSTANT);
    rightWindowSlot = &menu->secondWindow;
    mnWindowUpdateOrCreate(rightWindowSlot, 15, 5, 15, 15, WINDOW_FLAG_INSTANT);
    helpWindowSlot = &menu->helpWindow;
    mnWindowSpriteRedrawSavedRectStub(*helpWindowSlot);
    mnWindowSpriteRedrawSavedRectStub(menu->statusWindow);
    mnTextDrawMessageAsTilesStub(
        (Sint32)MsgCurrentStatus, menu->statusWindow, 0, 0);
    mnTextDrawMessageAsTilesStub(
        (Sint32)MsgCurrentStatus + 2, menu->statusWindow, 0, 16);
    side = 0;
    while (1)
    {
        render       = (WIN_STATE *)RamHeapSlots->windowState;
        pressedKeys  = PerWork.push;
        repeatedKeys = PerWork.repeat;
        if (redraw)
        {
            render->holdTilemapUpload = 1;
            mnWindowSpritePrepareForRedrawStub(menu->window);
            mnWindowSpritePrepareForRedrawStub(menu->secondWindow);
            mnDjinnMenuDrawStatPreview(menu->window,
                                       0,
                                       0,
                                       menu->pairMember[0],
                                       0,
                                       0,
                                       DJINN_PREVIEW_NO_CHANGE,
                                       0,
                                       1);
            mnDjinnMenuDrawStatPreview(menu->secondWindow,
                                       0,
                                       0,
                                       menu->pairMember[0],
                                       0,
                                       0,
                                       DJINN_PREVIEW_NO_CHANGE,
                                       selectedPages[0] + 1,
                                       1);
            render->holdTilemapUpload = 0;
        }
        // The page numbers over the Psynergy window, drawn as
        // mnDjinnMenuRunPreview draws them.
        if (pageCounts[side] > 1)
        {
            window = menu->secondWindow;
            for (pageIndex = 0; pageIndex < pageCounts[side]; pageIndex++)
            {
                tile = WINDOW_TILE('1') + pageIndex;
                if (pageIndex > 8)
                    tile = WINDOW_TILE('?');
                if (pageIndex == selectedPages[side])
                    tile -= BG_TILE_PALETTE(WINDOW_PALETTE - HIGHLIGHT_PALETTE);
                mnWindowSetTilemapEntryStub((WINDOW *)window,
                                            tile,
                                            window->width - pageCounts[side]
                                                + pageIndex - 2,
                                            -1,
                                            0);
            }
            mnWindowSetTilemapEntryStub((WINDOW *)window,
                                        PAGE_ARROW_LEFT,
                                        window->width - pageCounts[side] - 3,
                                        -1,
                                        0);
            mnWindowSetTilemapEntryStub(
                (WINDOW *)window, PAGE_ARROW_RIGHT, window->width - 2, -1, 0);
            WINDOW_MARK_TILEMAP_ROW(render, window->y);
        }
        frame++;
        // The preview's hop step, which no figure on this page uses.
        hopStep = frame % DJINN_PREVIEW_HOP_PERIOD - DJINN_PREVIEW_HOP_DELAY;
        CLAMP(hopStep, 0, DJINN_PREVIEW_HOP_TICKS - 1);
        mnDjinnFiguresSetSlotPos(0, 32, MENU_FIGURE_HIDDEN_Y);
        // DEAD: the test cannot change the result, redraw = 0 alone does the
        // same; the ROM keeps the compare (its twin also steps a phase under
        // it).
        if (redraw)
            redraw = FALSE;
        if ((frame & 3) == 0)
        {
            if (frame & 4)
                slWordsCopyEntry((void *)DJINN_BACKDROP_BORDER_VRAM,
                                 MenuBackdropBorderTile,
                                 TILE_SIZE_4BPP);
            else
                slWordsFillEntry((void *)DJINN_BACKDROP_BORDER_VRAM,
                                 TILE_SIZE_4BPP,
                                 TEXT_CANVAS_BACKGROUND_WORD);
        }
        if (pressedKeys & KEY_START)
        {
            slSoundPlayStub(SE_MENU_CANCEL);
            result = DJINN_RESULT_START;
            break;
        }
        if (pressedKeys & (KEY_A | KEY_B | KEY_R | KEY_L))
        {
            slSoundPlayStub(SE_MENU_CANCEL);
            result = DJINN_RESULT_BACK;
            break;
        }
        if (repeatedKeys & KEY_LEFT)
        {
            selectedPages[side]--;
            selectedPages[side] =
                mnWrapIndex(selectedPages[side], pageCounts[side]);
            slSoundPlayStub(SE_MENU_CURSOR_MOVE);
            slInputResetKeyRepeat();
            redraw = TRUE;
        }
        else if (repeatedKeys & KEY_RIGHT)
        {
            selectedPages[side]++;
            selectedPages[side] =
                mnWrapIndex(selectedPages[side], pageCounts[side]);
            slSoundPlayStub(SE_MENU_CURSOR_MOVE);
            slInputResetKeyRepeat();
            redraw = TRUE;
        }
        slSynch(1);
    }
    slSetEvent(mnUpdatePartyFigures, EVENT_PASS_TICK);
    ((WIN_STATE *)RamHeapSlots->windowState)->holdTilemapUpload = 1;
    mnWindowCloseIfOpen(helpWindowSlot, 1);
    slSynch(1);
    mnWindowUpdateOrCreate(helpWindowSlot, 13, 0, 17, 5, WINDOW_FLAG_INSTANT);
    mnWindowCloseIfOpen(leftWindowSlot, 1);
    mnWindowCloseIfOpen(rightWindowSlot, 1);
    mnWindowSpriteRedrawSavedRectStub(menu->listWindow);
    mnWindowSpriteRedrawSavedRectStub(menu->unopenedWindow);
    mnWindowSpriteRedrawSavedRectStub(menu->statusWindow);
    ((WIN_STATE *)RamHeapSlots->windowState)->holdTilemapUpload = 0;
    slSynch(1);
    return result;
}

Sint32 mnDjinnCheckGiveBalance(Sint32 self, Sint32 other);

// Marks the party members the second Djinn chooser offers only Trade:
// requiresTrade[i] becomes 1 for each other party member i who, given one of
// `srcMemberColumn`'s Djinn, would hold two Djinn or more beyond the giver's
// (mnDjinnCheckGiveBalance), else 0. Returns how many there are.
Sint32 mnDjinnMarkTradeOnlyRecipients(Sint8 *requiresTrade,
                                      Sint32 srcMemberColumn)
{
    Sint32            tradeCount;
    Sint32            memberColumn;
    Sint8            *entry;
    DJINN_MENU_STATE *menu;

    menu         = RamHeapSlots->menuState;
    tradeCount   = 0;
    memberColumn = 0;
    if (tradeCount < menu->memberCount)
    {
        entry = requiresTrade;
        do
        {
            *entry = 0;
            if (memberColumn != srcMemberColumn)
            {
                if (mnDjinnCheckGiveBalance(srcMemberColumn, memberColumn) == 0)
                {
                    *entry      = 1;
                    tradeCount += 1;
                }
            }
            memberColumn += 1;
            entry        += 1;
        } while (memberColumn < menu->memberCount);
    }
    return tradeCount;
}

void   mnDjinnCountOwned(Uint8 *counts);

// Returns whether column `from` could give column `to` a Djinni: not when the
// receiver would then hold two Djinn or more beyond the giver's.
Sint32 mnDjinnCheckGiveBalance(Sint32 from, Sint32 to)
{
    Sint8 counts[16];
    Bool  balanced;

    mnDjinnCountOwned((Uint8 *)counts);
    counts[from] -= 1;
    counts[to]   += 1;
    balanced      = TRUE;
    if (counts[from] + 2 <= counts[to])
        balanced = FALSE;
    return balanced;
}

// Writes how many Djinn each party member holds, set or not, into `ownedCounts`
// by list column.
void mnDjinnCountOwned(Uint8 *ownedCounts)
{
    DJINN_MENU_STATE *menu;
    UNIT             *unit;
    Sint32            memberIndex;
    Sint32            element;
    Sint32            djinnIndex;
    Sint32            ownedCount;

    menu = RamHeapSlots->menuState;
    for (memberIndex = 0; memberIndex < menu->memberCount; memberIndex++)
    {
        unit       = gmUnitGet(menu->members[memberIndex]);
        ownedCount = 0;
        for (element = 0; element < ELEMENT_COUNT; element++)
        {
            for (djinnIndex = 0; djinnIndex < DJINN_PER_ELEMENT; djinnIndex++)
            {
                if (unit->djinnSet[element] & (1 << djinnIndex))
                    ownedCount++;
                else if (unit->djinnHeld[element] & (1 << djinnIndex))
                    ownedCount++;
            }
        }
        ownedCounts[memberIndex] = ownedCount;
    }
}
