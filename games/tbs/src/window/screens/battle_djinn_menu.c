// The battle Djinn menu.

#include "../screens_internal.h"
#include "battle_menu.h"
#include "djinn_ids.h"
#include "sounds.h"
#include "battle/battle_action.h"
#include "battle/battle_side.h"
#include "battle/battle_unit.h"
#include "game/stubs.h"
#include "graphics/graphics.h"
#include "sound/stubs.h"
#include "text/msg_ids.h"
#include "window/battle_status.h"
#include "window/menu_list.h"

// The Djinn menu's blinking arrow (djinn_blink.list.tsv), and where each
// element's standby count sits in the party status window (icon_menu_tables.c).
// The arrow tile mnBattleDjinnMenuRun copies to the two BG tiles from
// DJINN_MENU_ARROW_TILE each tick: the first blinks (four ticks shown, four
// blank), the second stays.
extern const Uint8 DjinnMenuBlinkTile[32];

#define DJINN_MENU_ARROW_VRAM                                                  \
    (BG_CHAR_BLOCK(0) + DJINN_MENU_ARROW_TILE * TILE_SIZE_4BPP)
// Where each element's standby Djinn count sits in the party status window's
// Djinn column, a two-by-two grid of tiles: it blinks while the Djinni under
// the Djinn menu's cursor is of that element, on standby and ready to summon.
extern Uint8 DjinnMenuElementXOffsets[4];
extern Uint8 DjinnMenuElementYOffsets[4];

// A recovering Djinni's turns left: its digits and their x in the list, in
// pixels.
#define DJINN_RECOVERY_DIGITS             JAPANESE_OR(2, 1)
#define DJINN_RECOVERY_X                  JAPANESE_OR(40, 48)

// The party status window's layout, whose Djinn column the menu blinks.
#define PARTY_STATUS_LAYOUT               (*(PARTY_STAT_WINDOW **)PartyStatusState)

// A battle Djinn entry packs a Djinni's DJINN_COMMAND (bits 11..8 its element,
// 7..0 its number in the element, DJINN_COMMAND_INDEX), its standby bit and its
// recovery turns.
#define BATTLE_DJINN_ENTRY_ELEMENT(entry) (((entry) & 0xf00) >> 8)
// The Djinni is on standby or recovering, not Set.
#define BATTLE_DJINN_ENTRY_STANDBY        0x10000
// bits 21..17: turns until a recovering Djinni is back; 0 when ready.
#define BATTLE_DJINN_ENTRY_RECOVERY_MASK  0x3e0000
#define BATTLE_DJINN_ENTRY_RECOVERY_SHIFT 17
#define BATTLE_DJINN_ENTRY_END            0x80000000 // ends the list

// The battle Djinn menu for unit `member`: its Djinn in element and number
// order, five to a page, set ones plain, standby ones in TEXT_COLOR_RED and
// recovering ones in TEXT_COLOR_YELLOW with their turns, the one under the
// cursor described above the list with its change preview beside it
// (mnBattleDjinnMenuShowChangePreview; holding R shows the Psynergy pages, Left
// and Right turn them).
Sint32 mnBattleDjinnMenuRun(Sint32 member, Sint32 unused)
{
    MENU_SPR             cursorStorage;
    MENU_SPR            *sprite;
    Uint16               msgText[64];
    WIN_STATE           *state;
    WINDOW              *previewWindow;
    Sint32               drawnRow;
    Sint32               cursorSlot;
    Uint32              *djinnEntries;
    Sint32               djinnCount;
    Sint32               drawnFirstEntry;
    WINDOW              *msgWindow;
    Sint32               standbyElements;
    Sint32               preferredRow;
    Sint32               previewPage;
    Bool                 redraw;
    Bool                 alreadySelected;
    Sint32               previewPages;
    BATTLE_MENU_STATE   *navigation;
    UNIT                *unit;
    DJINN_RECOVERY_LIST *list;
    WINDOW              *listWindow;
    WINDOW              *iconWindow;
    PARTY_STAT_WINDOW   *partyStatus;
    Uint32               selectedDjinn;
    Uint32               blinkPhase;
    Sint32               firstEntry;
    Sint32               selectedRow;
    Uint32               encodedDjinn;
    Sint32               listPages;
    Sint32               palette;
    MENU_POINT           cursorPos;
    Sint32               pressed;
    Sint32               repeated;
    Sint32               held;
    Sint32               element;
    Sint32               djinnIndex;
    Sint32               i;
    Sint32               j;

    state           = WINDOW_STATE;
    previewWindow   = 0;
    drawnRow        = -1;
    cursorSlot      = slVRAMCacheAllocateEntry(128);
    // 84 words: room for 4 elements of 20 Djinn and the end.
    djinnEntries    = slHeapAllocateEWRAM(84 * 4);
    djinnCount      = 0;
    drawnFirstEntry = -1;
    // Default: the chosen entry, or -1, is set as the loop ends.
    encodedDjinn    = 0;
    standbyElements = 0;
    previewPage     = 0;
    previewPages    = 0;
    redraw          = FALSE;
    alreadySelected = FALSE;
    msgWindow       = mnWindowCreate(0,
                               4,
                               30,
                               4,
                               WINDOW_FLAG_INSTANT | WINDOW_FLAG_TEXT_CANVAS
                                   | WINDOW_FLAG_BORDERED_CANVAS);
    mnTextUseExtraTiles(1);
    listWindow = mnWindowCreate(21, 9, 9, 11, MENU_WINDOW_FLAGS);
    BATTLE_MENU_GET_CURSOR(firstEntry, selectedRow, preferredRow);
    unit = gmUnitGetStub(member);

    // Pack Djinn state and recovery turns before paging the selection list.
    for (element = 0; element < ELEMENT_COUNT; element++)
    {
        for (djinnIndex = 0; djinnIndex < DJINN_PER_ELEMENT; djinnIndex++)
        {
            if (unit->djinnSet[element] & (Uint32)(1 << djinnIndex))
            {
                djinnEntries[djinnCount] =
                    (Uint32)DJINN_COMMAND(element, djinnIndex);
                djinnCount++;
            }
            else if (unit->djinnHeld[element] & (Uint32)(1 << djinnIndex))
            {
                Uint32 v;
                Sint32 k;
                // Owned but not set: look for its recovery in its side's list.
                list = &((DJINN_RECOVERY_TABLE *)gmDjinnGetRecoveryTableStub(
                             (Uint32)member > ALLY_MAX ? DJINN_RECOVERY_OPPONENT
                                                       : DJINN_RECOVERY_PARTY))
                            ->list;
                for (k = 0; k < list->count; k++)
                {
                    if (list->entries[k].unitId == member
                        && list->entries[k].element == element
                        && list->entries[k].index == djinnIndex)
                    {
                        break;
                    }
                }
                v = (Uint32)(DJINN_COMMAND(element, djinnIndex)
                             | BATTLE_DJINN_ENTRY_STANDBY);
                djinnEntries[djinnCount] = v;
                if (list->entries[k].turns > 0)
                {
                    v                        |= (Uint32)(list->entries[k].turns
                                  << BATTLE_DJINN_ENTRY_RECOVERY_SHIFT);
                    djinnEntries[djinnCount]  = v;
                }
                djinnCount++;
            }
        }
    }
    djinnEntries[djinnCount] = BATTLE_DJINN_ENTRY_END;
    state->dirty             = 1;

    for (;;)
    {
        // LEFTOVER(template): sprite holds &cursorStorage from the top of the
        // * loop, as both games' mnBattleItemMenuRun (battle_item_menu.c) turn
        // * the pointer that set up their icons to their cursor; as
        // * &cursorStorage at each use.
        sprite = &cursorStorage;

        // Rebuild descriptions only when the selection or preview page changes:
        // the message ("Cannot use the same Djinni twice.", "Ready to summon."
        // for a ready standby Djinni, the Djinni's effect otherwise, or "You
        // have no Djinn."), the preview, the list page, the page numbers and
        // the row's highlight.
        if (firstEntry != drawnFirstEntry || selectedRow != drawnRow
            || redraw != 0)
        {
            selectedDjinn            = djinnEntries[firstEntry + selectedRow];
            standbyElements          = 0;
            state->holdTilemapUpload = 1;
            mnWindowHighlightRect(listWindow->x + 1,
                                  listWindow->y + drawnRow * 2 + 1,
                                  listWindow->width - 2,
                                  1,
                                  WINDOW_PALETTE);
            if (previewPage != 0)
            {
                mnWindowClose(msgWindow, 1);
                msgWindow =
                    mnWindowCreate(0,
                                   4,
                                   30,
                                   4,
                                   WINDOW_FLAG_INSTANT | WINDOW_FLAG_TEXT_CANVAS
                                       | WINDOW_FLAG_BORDERED_CANVAS);
                mnTextFillCanvasBackground();
            }
            redraw = FALSE;
            if (djinnCount != 0)
            {
                // Default: 0, though the loop below sets it again.
                Sint32 k = 0;
                mnMessageArgumentClearAll();
                alreadySelected = FALSE;
                for (k = 0; k <= 7; k++)
                {
                    if ((Uint32)BattleMenuStateWork->chosenDjinn[k]
                        == selectedDjinn)
                    {
                        alreadySelected = TRUE;
                        break;
                    }
                }
                if (alreadySelected != 0)
                {
                    BATTLE_MENU_MESSAGE_COPY(MsgBattleDjinnTwice,
                                             msgText,
                                             BATTLE_MENU_MESSAGE_CAPACITY);
                    if (previewWindow != 0)
                    {
                        mnWindowClose(previewWindow, 1);
                        previewWindow = 0;
                        previewPage   = 0;
                    }
                }
                else if (selectedDjinn & BATTLE_DJINN_ENTRY_STANDBY)
                {
                    // A recovering Djinni: its effect, with the turns as the
                    // argument (MESSAGE_ARGUMENT_NUMBER), and no preview.
                    if (selectedDjinn & BATTLE_DJINN_ENTRY_RECOVERY_MASK)
                    {
                        mnMessageArgumentPush(
                            (Sint32)((selectedDjinn
                                      & BATTLE_DJINN_ENTRY_RECOVERY_MASK)
                                     >> BATTLE_DJINN_ENTRY_RECOVERY_SHIFT),
                            MESSAGE_ARGUMENT_NUMBER);
                        BATTLE_MENU_MESSAGE_COPY(
                            (Sint32)(BATTLE_DJINN_ENTRY_ELEMENT(selectedDjinn)
                                         * DJINN_PER_ELEMENT
                                     + DJINN_COMMAND_INDEX(selectedDjinn))
                                + MsgDjinnEffect,
                            msgText,
                            BATTLE_MENU_MESSAGE_CAPACITY);
                        if (previewWindow != 0)
                        {
                            mnWindowClose(previewWindow, 1);
                            previewWindow = 0;
                            previewPage   = 0;
                        }
                    }
                    else
                    {
                        previewWindow =
                            (WINDOW *)mnBattleDjinnMenuShowChangePreview(
                                previewWindow,
                                member,
                                (Sint32)selectedDjinn,
                                previewPage,
                                &previewPages);
                        mnMessageCopyExpanded(MsgBattleSummonStandby,
                                              msgText,
                                              BATTLE_MENU_MESSAGE_CAPACITY);
                        standbyElements =
                            1 << BATTLE_DJINN_ENTRY_ELEMENT(selectedDjinn);
                    }
                }
                else
                {
                    previewWindow =
                        (WINDOW *)mnBattleDjinnMenuShowChangePreview(
                            previewWindow,
                            member,
                            (Sint32)selectedDjinn,
                            previewPage,
                            &previewPages);
                    BATTLE_MENU_MESSAGE_COPY(
                        (Sint32)(BATTLE_DJINN_ENTRY_ELEMENT(selectedDjinn)
                                     * DJINN_PER_ELEMENT
                                 + DJINN_COMMAND_INDEX(selectedDjinn))
                            + MsgDjinnEffect,
                        msgText,
                        BATTLE_MENU_MESSAGE_CAPACITY);
                }
            }
            else
            {
                BATTLE_MENU_MESSAGE_COPY(
                    MsgBattleNoDjinn, msgText, BATTLE_MENU_MESSAGE_CAPACITY);
            }
            state->holdTilemapUpload = 0;
            if (previewPage == 0)
            {
                state->holdTilemapUpload = 1;
                mnWindowClose(msgWindow, 1);
                msgWindow =
                    mnWindowCreate(0,
                                   4,
                                   30,
                                   4,
                                   WINDOW_FLAG_INSTANT | WINDOW_FLAG_TEXT_CANVAS
                                       | WINDOW_FLAG_BORDERED_CANVAS);
                state->holdTilemapUpload = (Uint8)previewPage;
            }
            mnTextDrawWideStringAtOffset(msgText, msgWindow, 0, 4);
            drawnRow = selectedRow;
            if (firstEntry != drawnFirstEntry)
            {
                mnWindowSpriteRedrawSavedRect(listWindow);
                j = 0;
                while ((encodedDjinn = djinnEntries[firstEntry + j])
                       != BATTLE_DJINN_ENTRY_END)
                {
                    mnWindowSetTilemapEntry(
                        listWindow,
                        (Sint32)BATTLE_DJINN_ENTRY_ELEMENT(encodedDjinn)
                            + LIST_TILE_SUMMON_ELEMENT,
                        0,
                        j * 2,
                        0);
                    if (encodedDjinn & BATTLE_DJINN_ENTRY_RECOVERY_MASK)
                    {
                        mnTextSetColor(TEXT_COLOR_YELLOW);
                    }
                    else if (encodedDjinn & BATTLE_DJINN_ENTRY_STANDBY)
                    {
                        mnTextSetColor(TEXT_COLOR_RED);
                    }
                    mnTextDrawMessageAsTiles(
                        (Sint32)(BATTLE_DJINN_ENTRY_ELEMENT(encodedDjinn)
                                     * DJINN_PER_ELEMENT
                                 + DJINN_COMMAND_INDEX(encodedDjinn))
                            + MsgDjinnName,
                        listWindow,
                        8,
                        j * 16);
                    if (encodedDjinn & BATTLE_DJINN_ENTRY_RECOVERY_MASK)
                    {
                        mnTextDrawNumberAtOffset(
                            (Sint32)((encodedDjinn
                                      & BATTLE_DJINN_ENTRY_RECOVERY_MASK)
                                     >> BATTLE_DJINN_ENTRY_RECOVERY_SHIFT),
                            DJINN_RECOVERY_DIGITS,
                            listWindow,
                            DJINN_RECOVERY_X,
                            j * 16);
                    }
                    mnTextSetColor(TEXT_COLOR_WHITE);
                    j++;
                    if (j >= BATTLE_LIST_ROWS)
                    {
                        break;
                    }
                }
                drawnFirstEntry = firstEntry;
            }
            if (djinnCount > BATTLE_LIST_ROWS)
            {
                for (j = 0;
                     j < (listPages = ((djinnCount + BATTLE_LIST_ROWS - 1)
                                       / BATTLE_LIST_ROWS));
                     j++)
                {
                    Sint32 tile = j + PAGE_NUMBER_TILE;
                    if (j == (firstEntry / BATTLE_LIST_ROWS))
                    {
                        tile = j + PAGE_NUMBER_LIT_TILE;
                    }
                    mnWindowSetTilemapEntry(listWindow,
                                            tile,
                                            listWindow->width - listPages + j
                                                - 2,
                                            -1,
                                            0);
                }
            }
            mnWindowHighlightRect(listWindow->x + 1,
                                  listWindow->y + selectedRow * 2 + 1,
                                  listWindow->width - 2,
                                  1,
                                  HIGHLIGHT_PALETTE);
            state->dirty             = 1;
            state->holdTilemapUpload = 0;
        }

        // Each tick: the current page's number lit 12 ticks in 16 (steady while
        // R is held), and the page arrows, which give way to the plain tick
        // while R turns the preview's pages instead.
        if (djinnCount > BATTLE_LIST_ROWS)
        {
            for (j = 0;
                 j < (djinnCount + BATTLE_LIST_ROWS - 1) / BATTLE_LIST_ROWS;
                 j++)
            {
                Sint32 tile = j + PAGE_NUMBER_TILE;
                if ((PerData & KEY_R) || (TickCount & 15) <= 11)
                {
                    if (j == (firstEntry / BATTLE_LIST_ROWS))
                    {
                        tile = j + PAGE_NUMBER_LIT_TILE;
                    }
                }
                mnWindowSetTilemapEntry(
                    listWindow,
                    tile,
                    listWindow->width
                        - ((djinnCount + BATTLE_LIST_ROWS - 1)
                           / BATTLE_LIST_ROWS)
                        + j - 2,
                    -1,
                    0);
            }
            if ((PerData & KEY_R) == 0)
            {
                mnWindowSetTilemapEntry(
                    listWindow,
                    LIST_TILE_PAGES_LEFT,
                    listWindow->width
                        - (djinnCount + BATTLE_LIST_ROWS - 1) / BATTLE_LIST_ROWS
                        - 3,
                    -1,
                    0);
                mnWindowSetTilemapEntry(listWindow,
                                        LIST_TILE_PAGES_RIGHT,
                                        listWindow->width - 2,
                                        -1,
                                        0);
            }
            else
            {
                mnWindowSetTilemapEntry(
                    listWindow,
                    WINDOW_TILE_BORDER_TOP,
                    listWindow->width
                        - (djinnCount + BATTLE_LIST_ROWS - 1) / BATTLE_LIST_ROWS
                        - 3,
                    -1,
                    0);
                mnWindowSetTilemapEntry(listWindow,
                                        WINDOW_TILE_BORDER_TOP_RIGHT,
                                        listWindow->width - 2,
                                        -1,
                                        0);
            }
            mnWindowMarkTilemapRow(state, listWindow->y - 1);
        }

        // Tutorial input replaces live keys but uses the same navigation below.
        pressed    = PerPush;
        repeated   = PerRepeat;
        held       = PerData;
        navigation = BattleMenuStateWork;
        if (navigation->tutorialStep != 0)
        {
            repeated = 0;
            pressed  = 0;
            held     = 0;
            if (navigation->tutorialDelay == 0)
            {
                navigation->tutorialDelay = 60;
                repeated                  = KEY_A;
                pressed                   = KEY_A;
            }
            else
            {
                navigation->tutorialDelay--;
            }
        }
        navigation = BattleMenuStateWork;
        if (navigation->timer == 0 || (pressed & KEY_B))
        {
            slSoundPlayStub(SE_MENU_CANCEL);
            encodedDjinn = -1;
            break;
        }
        // A takes a Djinni that is ready and not chosen already; a recovering
        // one is refused with "Your Djinni is still recovering.".
        if (pressed & KEY_A)
        {
            Uint32 selection;
            Uint32 turns;
            if (djinnCount != 0)
            {
                selection = djinnEntries[firstEntry + selectedRow];
                turns     = selection & BATTLE_DJINN_ENTRY_RECOVERY_MASK;
                if (turns == 0)
                {
                    if (alreadySelected == 0)
                    {
                        navigation->page         = firstEntry;
                        navigation->row          = selectedRow;
                        navigation->preferredRow = preferredRow;
                        encodedDjinn             = selection;
                        break;
                    }
                }
                else if (alreadySelected == 0)
                {
                    mnTextFillCanvasBackground();
                    mnMessageArgumentClearAll();
                    mnMessageArgumentPush(
                        (Sint32)((turns & BATTLE_DJINN_ENTRY_RECOVERY_MASK)
                                 >> BATTLE_DJINN_ENTRY_RECOVERY_SHIFT),
                        MESSAGE_ARGUMENT_NUMBER);
                    mnMessageCopyExpanded(MsgBattleDjinnRecovering,
                                          msgText,
                                          BATTLE_MENU_MESSAGE_CAPACITY);
                    mnTextDrawWideStringAtOffset(msgText, msgWindow, 0, 4);
                }
                slSoundPlayStub(SE_MENU_ERROR);
            }
            else
            {
                encodedDjinn = -1;
                break;
            }
        }

        if (djinnCount != 0)
        {
            if (repeated & KEY_DOWN)
            {
                slSoundPlayStub(SE_MENU_CURSOR_MOVE);
                selectedRow++;
                if (selectedRow == BATTLE_LIST_ROWS
                    || firstEntry + selectedRow == djinnCount)
                {
                    selectedRow = 0;
                }
                preferredRow = selectedRow;
            }
            else if (repeated & KEY_UP)
            {
                slSoundPlayStub(SE_MENU_CURSOR_MOVE);
                selectedRow--;
                if (selectedRow < 0)
                {
                    if (firstEntry
                        == ((djinnCount - 1) / BATTLE_LIST_ROWS)
                               * BATTLE_LIST_ROWS)
                    {
                        selectedRow = djinnCount - firstEntry - 1;
                    }
                    else
                    {
                        selectedRow = BATTLE_LIST_ROWS - 1;
                    }
                }
                preferredRow = selectedRow;
            }
            else if (held & KEY_R)
            {
                // R held: the preview's page numbers and arrows on its top
                // edge; the first tick turns to page 1, then Left and Right
                // turn the pages.
                if (previewWindow != 0)
                {
                    for (i = 0; i < previewPages; i++)
                    {
                        Sint32 tile = i + PAGE_NUMBER_TILE;
                        if ((TickCount & 15) <= 11 && i == previewPage - 1)
                        {
                            tile = previewPage - 1 + PAGE_NUMBER_LIT_TILE;
                        }
                        mnWindowSetTilemapEntry(previewWindow,
                                                tile,
                                                previewWindow->width
                                                    - previewPages + i - 2,
                                                -1,
                                                0);
                    }
                    mnWindowSetTilemapEntry(previewWindow,
                                            LIST_TILE_PAGES_LEFT,
                                            previewWindow->width - previewPages
                                                - 3,
                                            -1,
                                            0);
                    mnWindowSetTilemapEntry(previewWindow,
                                            LIST_TILE_PAGES_RIGHT,
                                            previewWindow->width - 2,
                                            -1,
                                            0);
                    mnWindowMarkTilemapRow(state, previewWindow->y);
                }
                if (previewPage == 0 && previewPages != 0)
                {
                    if (previewWindow != 0)
                    {
                        mnWindowSpriteClearList(previewWindow);
                    }
                    previewPage = 1;
                    redraw      = TRUE;
                }
                else
                {
                    if (previewPage > previewPages)
                    {
                        previewPage = previewPages;
                    }
                    if (previewPage != 0)
                    {
                        if (repeated & KEY_RIGHT)
                        {
                            slSoundPlayStub(SE_MENU_CURSOR_MOVE);
                            previewPage++;
                            if (previewPage > previewPages)
                            {
                                previewPage = 1;
                            }
                            redraw = TRUE;
                        }
                        else if (repeated & KEY_LEFT)
                        {
                            slSoundPlayStub(SE_MENU_CURSOR_MOVE);
                            previewPage--;
                            if (previewPage <= 0)
                            {
                                previewPage = previewPages;
                            }
                            redraw = TRUE;
                        }
                    }
                }
            }
            else if (previewPage != 0)
            {
                // R let go: back to the stats page.
                if (previewWindow != 0)
                {
                    mnWindowSpriteClearList(previewWindow);
                }
                previewPage = 0;
                redraw      = TRUE;
            }
            else if (repeated & KEY_RIGHT)
            {
                slSoundPlayStub(SE_MENU_CURSOR_MOVE);
                slInputResetKeyRepeat();
                if (firstEntry + BATTLE_LIST_ROWS >= djinnCount)
                {
                    if (firstEntry != 0)
                    {
                        firstEntry  = 0;
                        selectedRow = preferredRow;
                    }
                }
                else
                {
                    firstEntry  += BATTLE_LIST_ROWS;
                    selectedRow  = preferredRow;
                    if (firstEntry
                        == ((djinnCount - 1) / BATTLE_LIST_ROWS)
                               * BATTLE_LIST_ROWS)
                    {
                        selectedRow = djinnCount - firstEntry - 1;
                        if (selectedRow > preferredRow)
                        {
                            selectedRow = preferredRow;
                        }
                    }
                }
            }
            else if (repeated & KEY_LEFT)
            {
                slSoundPlayStub(SE_MENU_CURSOR_MOVE);
                slInputResetKeyRepeat();
                if (firstEntry != 0)
                {
                    firstEntry  -= BATTLE_LIST_ROWS;
                    selectedRow  = preferredRow;
                }
                else
                {
                    firstEntry = ((djinnCount - 1) / BATTLE_LIST_ROWS)
                               * BATTLE_LIST_ROWS;
                    selectedRow = preferredRow;
                    if (firstEntry != 0)
                    {
                        selectedRow = djinnCount - firstEntry - 1;
                        if (selectedRow > preferredRow)
                        {
                            selectedRow = preferredRow;
                        }
                    }
                }
            }
        }

        MENU_PLACE_CURSOR(cursorPos, listWindow, selectedRow, 2, sprite);
        sprite->oam.f.tile =
            slVRAMCacheReload(cursorSlot, (Sint32)PointingHandTiles);
        sprite->oam.f.x = cursorPos.x + ((TickCount & 4) >> 1) - 6;
        sprite->oam.f.y = cursorPos.y - ((TickCount & 4) >> 2) - 8;
        if (djinnCount != 0)
        {
            slOAMAddSpriteAtDepth(sprite, OAM_DEPTH_WINDOW + 2);
        }
        // In the party status window's Djinn column (PARTY_STATUS_SHOW_DJINN),
        // the element of a ready standby Djinni under the cursor blinks between
        // HIGHLIGHT_PALETTE and WINDOW_PALETTE every four ticks; then the arrow
        // tiles' blink.
        partyStatus = PARTY_STATUS_LAYOUT;
        blinkPhase  = TickCount & 4;
        iconWindow  = partyStatus->window;
        if (partyStatus->flags & PARTY_STATUS_SHOW_DJINN)
        {
            for (i = 0; i < ELEMENT_COUNT; i++)
            {
                palette = blinkPhase != 0 ? HIGHLIGHT_PALETTE : WINDOW_PALETTE;
                if (((1 << i) & standbyElements) == 0)
                {
                    palette = WINDOW_PALETTE;
                }
                mnWindowHighlightRect(
                    iconWindow->x + DjinnMenuElementXOffsets[i] + 1,
                    iconWindow->y + DjinnMenuElementYOffsets[i] + 1,
                    2,
                    2,
                    palette);
            }
        }
        if (TickCount & 4)
        {
            slWordsCopy((void *)DJINN_MENU_ARROW_VRAM,
                        DjinnMenuBlinkTile,
                        TILE_SIZE_4BPP);
            slWordsCopy((void *)(DJINN_MENU_ARROW_VRAM + TILE_SIZE_4BPP),
                        DjinnMenuBlinkTile,
                        TILE_SIZE_4BPP);
        }
        else
        {
            slWordsFill((void *)DJINN_MENU_ARROW_VRAM,
                        TILE_SIZE_4BPP,
                        TEXT_CANVAS_BACKGROUND_WORD);
            slWordsCopy((void *)(DJINN_MENU_ARROW_VRAM + TILE_SIZE_4BPP),
                        DjinnMenuBlinkTile,
                        TILE_SIZE_4BPP);
        }
        slSynch(1);
    }

    // Leave the Djinn column in WINDOW_PALETTE.
    if (PARTY_STATUS_LAYOUT->flags & PARTY_STATUS_SHOW_DJINN)
    {
        mnWindowHighlightRect(PARTY_STATUS_LAYOUT->window->x + 1,
                              PARTY_STATUS_LAYOUT->window->y + 1,
                              4,
                              4,
                              WINDOW_PALETTE);
    }
    // Restore the party strip before releasing the Djinn menu's resources.
    slVRAMCacheFreeEntry(cursorSlot);
    mnWindowClose(msgWindow, 1);
    mnWindowClose(previewWindow, 1);
    mnWindowClose(listWindow, 1);
    mnWindowMarkVisibleTextTiles();
    mnTextUseExtraTiles(0);
    slHeapRelease(djinnEntries);
    slSynch(1);
    return (Sint32)encodedDjinn;
}
