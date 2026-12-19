// The debug destination menu, the flag browser, the Pause menu's choices, and
// the debug browsers of icons and portraits.

#include "../screens_internal.h"
#include "djinn_ids.h"
#include "debug/debug.h"
#include "field/engine_stubs.h"
#include "field/sprite.h"
#include "game/game.h"
#include "menu/menu.h"
#include "text/msg_ids.h"
#include "window/menu_list.h"
#include "window/scales.h"

// The debug icon browser's headings and page label.
extern const Uint8 IconBrowserItemTitle[];
extern const Uint8 IconBrowserEnergyTitle[];
extern const Uint8 IconBrowserStatusTitle[];
extern const Uint8 IconBrowserPageLabel[];
extern const Uint8 IconBrowserRangeDash[];

Sint32             mnDebugSceneSelectHandleRowInput(WINDOW *arg,
                                                    Sint16  value,
                                                    Sint16 *sub,
                                                    Sint16 *mode);

// Where the debug destination row's colons and its second column (the entrance
// number and the area name) start, in pixels; further right in Japanese.
#define DEBUG_ROW_COLON_X  JAPANESE_OR(100, 74)
#define DEBUG_ROW_SECOND_X JAPANESE_OR(110, 82)

// Draws the debug scene and entrance numbers with their scene code and area
// name. The first line has the scene's code (MsgDebugSceneCode + scene) and,
// beside it, the area its entrance leads to (MsgDebugAreaName + area); the
// numbers, three digits each, go under them.
void mnDebugSceneSelectDrawRow(void         *window,
                               Sint16        scene,
                               const Sint16 *entrance)
{
    Sint16 selected = scene;
    Sint32 label =
        fdAreaGetNameIndexStub(selected, *entrance) + (Sint32)MsgDebugAreaName;

    mnWindowSpritePrepareForRedraw(window);
    mnTextDrawNumber(selected, 3, window, 0, 14);
    mnTextDrawNumber(*entrance, 3, window, DEBUG_ROW_SECOND_X, 14);
    mnTextDrawString(MenuColonString, window, DEBUG_ROW_COLON_X, 0);
    mnTextDrawMessage(selected + (Sint32)MsgDebugSceneCode, window, 0, 0);
    mnTextDrawString(MenuColonString, window, DEBUG_ROW_COLON_X, 14);
    mnTextDrawMessage(label, window, DEBUG_ROW_SECOND_X, 0);
}

// The debug destination menu: picks a scene and an entrance, starting from the
// scene the party came from, and sends the party there with A; returns -1 after
// setting the destination and -2 when B cancels.
UNREAD_RESULT mnDebugSceneSelectRun(void)
{
    Sint32   arrowSlot;
    Sint16   field;
    Sint16   entrance;
    MENU_SPR arrow;
    Sint16   scene;
    WINDOW  *window;
    Sint16   result;

    window   = 0;
    field    = 0;
    scene    = MainRoutineStateWork.returnScene;
    entrance = MainRoutineStateWork.returnEntrance;
    window   = mnWindowCreate(0, 7, 30, 5, WINDOW_FLAG_INSTANT);
    mnDebugSceneSelectDrawRow(window, scene, &entrance);
    mnArrowCreate(&arrow, &arrowSlot);

    while (PerWork.data != 0)
        slSynch(1);

    for (;;)
    {
        result = (Sint16)mnDebugSceneSelectHandleRowInput(
            window, scene, &entrance, &field);
        if (result == -1)
        {
            mnArrowRelease(arrowSlot);
            mnWindowClose(window, 2);
            fdScriptSetDestinationStub(scene, entrance);
            RETURN_UNREAD(result);
        }
        if (result == -2)
        {
            mnArrowRelease(arrowSlot);
            mnWindowClose(window, 2);
            RETURN_UNREAD(result);
        }

        mnArrowSetPos(&arrow,
                      DEBUG_SCENE_SELECTOR_COLON_X,
                      field * 14 + DEBUG_SCENE_SELECTOR_FIRST_ROW_Y);
        scene = result;
        slSynch(1);
    }
}

#undef DEBUG_ROW_COLON_X
#undef DEBUG_ROW_SECOND_X
// The debug destination menu's range: its scene runs 0 to DEBUG_SCENE_MAX, its
// entrance 0 to DEBUG_ENTRANCE_MAX.
#define DEBUG_SCENE_MAX     324
#define DEBUG_ENTRANCE_MAX  99

// The flag browser's pages of DEBUG_FLAG_ROWS rows of DEBUG_FLAGS_PER_ROW
// flags, 256 a page: every game flag.
#define DEBUG_FLAG_PAGES    16
#define DEBUG_FLAG_ROWS     16
#define DEBUG_FLAGS_PER_ROW 16

// Edits the debug scene or entrance, returning -1 to exit and -2 to cancel,
// else the scene after this tick's keys. Up and Down switch the field (`field`:
// 0 scene, 1 entrance), Left and Right step by one and wrap at either end. R
// and L step a scene by DEBUG_LARGE_STEP, setting the entrance to 0, and past
// either end go to the other; they step an entrance as far, wrapping by
// DEBUG_ENTRANCE_MAX (95 + 10 gives 6).
Sint32 mnDebugSceneSelectHandleRowInput(WINDOW *window,
                                        Sint16  scene,
                                        Sint16 *entrance,
                                        Sint16 *field)
{
    if (PerWork.repeat & KEY_A)
        return -1;
    if (PerWork.repeat & KEY_B)
        return -2;
    if (PerWork.repeat & KEY_DOWN)
    {
        *field ^= 1;
    }
    else if (PerWork.repeat & KEY_UP)
    {
        *field ^= 1;
    }
    else if (PerWork.repeat & KEY_RIGHT)
    {
        if (*field == 0)
        {
            scene++;
        }
        else
        {
            (*entrance)++;
            if (*entrance > DEBUG_ENTRANCE_MAX)
                *entrance = 0;
        }
        if (scene > DEBUG_SCENE_MAX)
            scene = 0;
        mnDebugSceneSelectDrawRow(window, scene, entrance);
    }
    else if (PerWork.repeat & KEY_LEFT)
    {
        if (*field == 0)
        {
            scene--;
        }
        else
        {
            (*entrance)--;
            if (*entrance < 0)
                *entrance = DEBUG_ENTRANCE_MAX;
        }
        if (scene < 0)
            scene = DEBUG_SCENE_MAX;
        mnDebugSceneSelectDrawRow(window, scene, entrance);
    }
    else if (PerWork.repeat & KEY_R)
    {
        if (*field == 0)
        {
            *entrance  = 0;
            scene     += DEBUG_LARGE_STEP;
        }
        else
        {
            *entrance += DEBUG_LARGE_STEP;
            if (*entrance > DEBUG_ENTRANCE_MAX)
                *entrance -= DEBUG_ENTRANCE_MAX;
        }
        if (scene > DEBUG_SCENE_MAX)
            scene = 0;
        mnDebugSceneSelectDrawRow(window, scene, entrance);
    }
    else if (PerWork.repeat & KEY_L)
    {
        if (*field == 0)
        {
            *entrance  = 0;
            scene     -= DEBUG_LARGE_STEP;
        }
        else
        {
            *entrance -= DEBUG_LARGE_STEP;
            if (*entrance < 0)
                *entrance += DEBUG_ENTRANCE_MAX;
        }
        if (scene < 0)
            scene = DEBUG_SCENE_MAX;
        mnDebugSceneSelectDrawRow(window, scene, entrance);
    }
    return scene;
}

// The flag browser: shows a page of flags and takes input until closed,
// starting on page 8. Returns 0.
Sint32 mnDebugFlagEditorRun(void)
{
    MENU_SPR cursorSprite;
    Sint32   cursor[2]; // column and row
    Sint32   cursorSlot;
    Sint32   page;
    WINDOW  *window;
    Sint32   change;

    page      = 8;
    window    = 0;
    cursor[0] = 0;
    cursor[1] = 0;
    window    = mnWindowCreate(1, 0, 28, 20, WINDOW_FLAG_INSTANT);
    mnDebugFlagEditorDrawTable(window, page);
    mnArrowCreate(&cursorSprite, &cursorSlot);
    for (;;)
    {
        slSynch(1);
        change = mnDebugFlagEditorHandleInput(window, &page, cursor);
        // B closes the table; a change of flag or page redraws it.
        if (change == -1)
            break;
        if (change == 1)
            mnDebugFlagEditorDrawTable(window, page);
        mnArrowSetPos(&cursorSprite, cursor[0] * 8 + 58, cursor[1] * 8 + 20);
    }
    mnArrowRelease(cursorSlot);
    mnWindowClose(window, 2);
    return 0;
}

// Writes the lowest count digits of value (up to five), most significant first,
// to out as uppercase hexadecimal, without a terminating zero.
void mnStringFormatHexDigits(Uint32 value, Uint32 count, Uint8 *out)
{
    Uint8  digits[8];
    Uint32 i;

    if (count > 5)
        count = 5;

    for (i = 0; i != count; i++)
    {
        Uint32 digit = value & 0xf;
        if (digit <= 9)
            digits[i] = digit + '0';
        else
            digits[i] = digit + 'A' - 10;
        value >>= 4;
    }

    for (i = count - 1; (Sint32)i >= 0; i--)
        *out++ = digits[i];
}

// Draws one page of 256 flags as sixteen rows of hexadecimal labels and bits.
// Each row: its first flag's number in three hex digits, then its 16 flags as 0
// or 1, lowest first, under a heading of hex digits.
void mnDebugFlagEditorDrawTable(WINDOW *window, Sint32 page)
{
    Sint32 row;
    Sint32 y;
    Sint32 flag;
    Uint8  label[5];
    char   bits[17];

    mnWindowSpritePrepareForRedraw(window);
    mnTextDrawStringInWindow(MenuHexDigitsString, window, 48, 0);

    flag = page << 8;
    for (row = 0; row != DEBUG_FLAG_ROWS; row++)
    {
        Sint32 i;

        y = row * 8 + 16;

        for (i = 0; i != 5; i++)
        {
            label[i] = 0;
        }
        mnStringFormatHexDigits(flag, 3, label);
        mnTextDrawStringInWindow(label, window, 0, y);
        mnTextDrawStringInWindow(MenuColonString, window, 32, y);

        for (i = 0; i < DEBUG_FLAGS_PER_ROW; i++)
        {
            Sint32 set = slGameFlagGet(flag);
            bits[i]    = (set != 0) + '0';
            flag++;
        }
        bits[i] = 0;
        mnTextDrawStringInWindow(bits, window, 48, y);
    }
}

// Moves within the flag grid, changes pages, or toggles the selected flag.
// Returns 1 when flags/page need redrawing, -1 to close, and 0 otherwise. A
// toggles flag page * 256 + row * 16 + column; B or Select closes. L and R turn
// a page, wrapping at either end; with Start held they jump DEBUG_LARGE_STEP,
// to the other end when that passes it (5 - 10 gives 15).
Sint32
mnDebugFlagEditorHandleInput(WINDOW *window, Sint32 *page, Sint32 *cursor)
{
    Sint32 *row = &cursor[1];

    if (PerWork.repeat & KEY_A)
    {
        Sint32 flag = (((*page << 4) + *row) << 4) + cursor[0];

        if (slGameFlagGet(flag))
            slGameFlagClear(flag);
        else
            slGameFlagSet(flag);
        return 1;
    }
    if ((PerWork.push & KEY_B) || (PerWork.repeat & KEY_SELECT))
        return -1;
    if (PerWork.repeat & KEY_UP)
    {
        if (--*row < 0)
            *row = DEBUG_FLAG_ROWS - 1;
    }
    else if (PerWork.repeat & KEY_DOWN)
    {
        if (++*row > DEBUG_FLAG_ROWS - 1)
            *row = 0;
    }
    else if (PerWork.repeat & KEY_LEFT)
    {
        if (--cursor[0] < 0)
            cursor[0] = DEBUG_FLAGS_PER_ROW - 1;
    }
    else if (PerWork.repeat & KEY_RIGHT)
    {
        if (++cursor[0] > DEBUG_FLAGS_PER_ROW - 1)
            cursor[0] = 0;
    }
    else if ((PerWork.repeat & KEY_L) && (PerWork.repeat & KEY_START))
    {
        *page -= DEBUG_LARGE_STEP;
        if (*page < 0)
            *page = DEBUG_FLAG_PAGES - 1;
        return 1;
    }
    else if ((PerWork.repeat & KEY_R) && (PerWork.repeat & KEY_START))
    {
        *page += DEBUG_LARGE_STEP;
        if (*page > DEBUG_FLAG_PAGES - 1)
            *page = 0;
        return 1;
    }
    else if (PerWork.repeat & KEY_L)
    {
        if (--*page < 0)
            *page = DEBUG_FLAG_PAGES - 1;
        return 1;
    }
    else if (PerWork.repeat & KEY_R)
    {
        if (++*page > DEBUG_FLAG_PAGES - 1)
            *page = 0;
        return 1;
    }
    return 0;
}

// Unused: an empty function, the twin of window_selection.c's
// mnSelectionMenuReservedNoOperation. Nothing calls it.
UNUSED void mnReservedNoOperation(void)
{
}

// Sets the Djinni's collected flag, then adds it to the specified party member.
// The flag is FLAG_DJINN_FIRST + DJINN_PER_ELEMENT * element + index.
void mnDjinnSetFoundFlagAndAdd(Sint32 member, Sint32 element, Sint32 index)
{
    slGameFlagSet((element * DJINN_PER_ELEMENT) + index + FLAG_DJINN_FIRST);
    gmDjinnGiveStub(member, element, index);
}

// Handles Save your quest, Sleep and Change settings from the Pause menu.
// Saving is refused, with its message, while FLAG_CANNOT_SAVE_HERE or
// FLAG_NO_PLACE_TO_SAVE is set. A refused or cancelled save or a cancelled
// settings menu reopens the Pause menu on the same entry; cancelling the Pause
// menu returns -1. Sleep shows its message and sets SleepRequested. Otherwise
// returns 0.
Sint32 mnPauseMenuRun(void)
{
    Sint32 selection = 0;

again:
    selection = mnPauseMenuChoose(selection);
    if (selection == -1)
        return -1;
    if (selection == PAUSE_MENU_SAVE_QUEST)
    {
        if (slGameFlagGet(FLAG_CANNOT_SAVE_HERE))
        {
            // "Cannot save here"
            mnFieldMessageShow((Sint32)MsgCannotSaveHere, FIELD_MESSAGE_ZOOM);
            goto again;
        }
        if (slGameFlagGet(FLAG_NO_PLACE_TO_SAVE))
        {
            // "This is no place for that!"
            mnFieldMessageShow((Sint32)MsgNoPlaceForThat, FIELD_MESSAGE_ZOOM);
            goto again;
        }
        if (mnSaveToChosenFile() == -1)
            goto again;
    }
    else if (selection == PAUSE_MENU_SLEEP)
    {
        // "Activating Sleep Mode. Press Select and the L & R Buttons to exit."
        mnFieldMessageShow((Sint32)MsgSleepMode, FIELD_MESSAGE_ZOOM);
        SleepRequested = selection;
    }
    else if (selection == PAUSE_MENU_CHANGE_SETTINGS)
    {
        if (mnSettingsMenuRun() == -1)
            goto again;
    }
    return 0;
}

// Sets (`set` 1) or clears (0) bit 12 of the tilemap entries of the `width` x
// `height` tile rectangle at (x, y) inside `window`, clipped to the screen: bit
// 12 is the lowest bit of the entry's palette number, so this switches the
// rectangle between two palettes, such as 15 and 14. Nothing calls it.
UNUSED void mnWindowSetTextTileBitRect(const WINDOW *window,
                                       Sint32        x,
                                       Sint32        y,
                                       Sint32        width,
                                       Sint32        height,
                                       Uint32        set)
{
    WIN_STATE *state  = (WIN_STATE *)RamHeapSlots->windowState;

    x                += window->x + 1;
    y                += window->y + 1;
    set              &= 1;
    set               = BG_TILE_PALETTE(set);
    if (x < 0)
    {
        width += x;
        x      = 0;
    }
    if (x + width > DISPLAY_TILE_WIDTH - 1)
    {
        width = DISPLAY_TILE_WIDTH - x;
    }
    if (y < 0)
    {
        height += y;
        y       = 0;
    }
    // BUG: tests the bottom against the screen's width, so a window reaching
    // below the screen draws into the map's unseen rows.
#if FIX_RECT_BOTTOM_CLIP
    if (y + height > DISPLAY_TILE_HEIGHT - 1)
    {
#else
    if (y + height > DISPLAY_TILE_WIDTH - 1)
    {
#endif
        height = DISPLAY_TILE_HEIGHT - y;
    }
    if (width > 0 && height > 0)
    {
        do
        {
            Uint16 *cell      = &state->tilemap[y][x];
            Sint32  remaining = width;
            while (remaining != 0)
            {
                Uint32 entry  = *cell;
                entry        &= ~BG_TILE_PALETTE(1);
                entry        |= set;
                remaining--;
                *cell = entry;
                cell++;
            }
            height--;
            y++;
        } while (height != 0);
        state->dirty = 1;
    }
}

// The icon browser's kinds (items, Psynergy and status patterns), and its pages
// of ICON_BROWSER_PAGE_ICONS icons, ICON_BROWSER_ROW_ICONS to a row.
#define ICON_BROWSER_KINDS      3
#define ICON_BROWSER_PAGES      12
#define ICON_BROWSER_PAGE_ICONS 32
#define ICON_BROWSER_ROW_ICONS  8

// Browses pages of item, Psynergy and status-pattern icons, suspending the
// field's actor system while the browser owns its window and cache entries. L
// and R switch the kind, Left and Right turn its pages (item and Psynergy icons
// from page * ICON_BROWSER_PAGE_ICONS on; the status patterns are the first
// page's on every page, whatever the heading says), A or B closes it. Returns
// 0. The debug rooms open it (debug/level.c, debug/psynergy_test.c,
// debug/shop_test.c).
Sint32 mnDebugBrowserIcons(void)
{
    Bool    redraw;
    Sint32  tile;
    Sint32  page;
    Sint32  kind;
    WINDOW *window;
    Sint32  slot;
    Sint32  base;
    Sint32  i;
    Sint32  row;
    Sint32  x;
    Sint32  y;

    window                               = NULL;
    page                                 = 0;
    kind                                 = 0;
    redraw                               = TRUE;
    RamHeapSlots->actorSystem->suspended = redraw;
    slSynch(1);

    while (1)
    {
        if (PerWork.repeat & KEY_LEFT)
        {
            page--;
            redraw = TRUE;
        }
        if (PerWork.repeat & KEY_RIGHT)
        {
            redraw = TRUE;
            page++;
        }
        if (PerWork.repeat & KEY_L)
        {
            kind--;
            redraw = TRUE;
        }
        if (PerWork.repeat & KEY_R)
        {
            redraw = TRUE;
            kind++;
        }
        if (PerWork.repeat & KEY_A)
            break;
        if (PerWork.repeat & KEY_B)
            break;
        if (redraw != 0)
        {
            redraw = FALSE;
            page   = (page + ICON_BROWSER_PAGES) % ICON_BROWSER_PAGES;
            kind   = (kind + ICON_BROWSER_KINDS) % ICON_BROWSER_KINDS;
            mnWindowClose(window, 2);
            window = mnWindowCreate(10, 0, 18, 12, WINDOW_FLAG_INSTANT);
            if (kind == 0)
                mnTextDrawStringInWindow(IconBrowserItemTitle, window, 0, 0);
            else if (kind == 1)
                mnTextDrawStringInWindow(IconBrowserEnergyTitle, window, 0, 0);
            else
                mnTextDrawStringInWindow(IconBrowserStatusTitle, window, 0, 0);
            mnTextDrawStringInWindow(IconBrowserPageLabel, window, 0, 8);
            mnTextDrawNumberInWindow(page, 0, window, 40, 8);
            base = page * ICON_BROWSER_PAGE_ICONS;
            mnTextDrawNumberInWindow(base, 3, window, 64, 8);
            mnTextDrawStringInWindow(IconBrowserRangeDash, window, 88, 8);
            mnTextDrawNumberInWindow(
                base + ICON_BROWSER_PAGE_ICONS - 1, 3, window, 96, 8);
            for (i = 0; i < ICON_BROWSER_PAGE_ICONS; i++)
            {
                slot = -1;
                row  = i / ICON_BROWSER_ROW_ICONS;
                x    = (i - row * ICON_BROWSER_ROW_ICONS) * 16;
                y    = row * 16 + 16;
                if (kind == 0)
                {
                    mnIconBuildItemIconTiles(base + i, 1, &slot, &tile, kind);
                    mnWindowSpriteCreate(
                        slot, WINDOW_SPRITE_SIZE_16X16, window, x, y);
                }
                else if (kind == 1)
                {
                    mnIconBuildAbilityIconTiles(base + i, 1, &slot, &tile, 0);
                    mnWindowSpriteCreate(
                        slot, WINDOW_SPRITE_SIZE_16X16, window, x, y);
                }
                else
                {
                    slot = slVRAMCacheFindFreeEntry();
                    mnIconBuildMiscellaneousIconTiles(i, 0, slot);
                    mnWindowSpriteCreate(
                        slot, WINDOW_SPRITE_SIZE_16X16, window, x, y);
                }
            }
        }
        slSynch(1);
    }
    mnWindowClose(window, 2);
    RamHeapSlots->actorSystem->suspended = 0;
    return 0;
}

// A debug browser of the portraits: left and right step through
// PortraitCharacterMap and then PortraitSpriteMap, L and R by DEBUG_LARGE_STEP,
// each drawn with its number and its name from MsgNamesMasterPoi; A or B
// leaves.
Sint32 mnDebugBrowserPortraits(void)
{
    WIN_STATE *state;
    WINDOW    *portrait;
    Bool       redraw;
    WINDOW    *window;
    Sint32     characterCount;
    Sint32     entryCount;
    Sint32     index;
    Sint32     i;
    Sint32     glyph;
    Sint32     tile;
    Sint32     slot;
    Sint32     portraitSlot = 1;
    Sint32     palette      = PORTRAIT_PALETTE + portraitSlot;

    state                   = (WIN_STATE *)RamHeapSlots->windowState;
    redraw                  = TRUE;
    portrait                = mnPortraitOpenWindow(0, 0, 10, 5);
    window = mnWindowCreate(10, 10, 14, 3, WINDOW_FLAG_INSTANT);
    index  = 0;
    for (i = 0; PortraitCharacterMap[i * 2] != -1; i++)
    {
    }
    characterCount = i;
    for (i = 0; PortraitSpriteMap[i * 2] != -1; i++)
    {
    }
    entryCount = characterCount + i;
    while (1)
    {
        if (PerWork.repeat & KEY_LEFT)
        {
            redraw = TRUE;
            index--;
        }
        if (PerWork.repeat & KEY_RIGHT)
        {
            redraw = TRUE;
            index++;
        }
        if (PerWork.repeat & KEY_L)
        {
            redraw  = TRUE;
            index  -= DEBUG_LARGE_STEP;
        }
        if (PerWork.repeat & KEY_R)
        {
            redraw  = TRUE;
            index  += DEBUG_LARGE_STEP;
        }
        if (PerWork.repeat & KEY_A)
            break;
        if (PerWork.repeat & KEY_B)
            break;
        if (redraw)
        {
            redraw = FALSE;
            index  = (index + entryCount) % entryCount;
            mnWindowSpritePrepareForRedraw(window);
            if (index < characterCount)
                glyph = PortraitCharacterMap[index * 2 + 1];
            else
                glyph = PortraitSpriteMap[(index - characterCount) * 2 + 1]
                      + PORTRAIT_FIRST_SPRITE_PORTRAIT;
            slot = state->portraitSprites[portraitSlot];
            mnIconLoadWithPalette(glyph, 0, &slot, &tile, palette, 1);
            mnTextDrawNumberInWindow(index, 2, window, 0, 0);
            mnTextDrawMessageAsTiles(
                index + (Sint32)MsgNamesMasterPoi, window, 24, 0);
        }
        slSynch(1);
    }
    mnWindowClose((WINDOW *)window, 2);
    mnWindowClose((WINDOW *)portrait, 2);
    slSynch(1);
    return 0;
}
