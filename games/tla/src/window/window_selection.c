// The selection screen, the row of icons a command, item or Psynergy is picked
// from in battle and on the field, and the field menu.

#include "window_internal.h"
#include "flags.h"
#include "sounds.h"
#include "battle/battle.h"
#include "battle/battle_side.h"
#include "field/field.h"
#include "field/field_state.h"
#include "field/map_grid.h"
#include "graphics/glyph.h"
#include "menu/stubs.h"
#include "sound/stubs.h"
#include "text/msg_ids.h"
#include "window/battle_status.h"
#include "window/menu_list.h"
#include "window/scales.h"
#include "window/screens.h"
#include "window/select.h"

// Entries a selection row can list.
#define SELECTION_MENU_ENTRY_LIMIT 16

// The cell behavior 16 pixels ahead of the leader when there is something to
// search there, else 0.
Sint32 fdActorGetCueMetatileAheadOfCurrentStub(void);

// Which selection icon records mnSelectionMenuFindFreeIcon looks in.
typedef enum SELECTION_ICON_GROUP
{
    SELECTION_ICON_ROW    = 0, // the seven icons of the row
    SELECTION_ICON_CHOSEN = 1  // the five icons already chosen; any nonzero
} SELECTION_ICON_GROUP;

// Called before their definitions.
Sint32 mnSelectionMenuFindFreeIcon(Sint32 kind);
void   mnSelectionMenuLoadLargeIcon(void);
void   mnSelectionMenuDraw(void);
void   mnSelectionMenuDrawArrow(SELECTION_MENU_STATE *state, Sint32 side);
void   mnSelectionMenuSetupArrow(SELECTION_MENU_STATE *state, Sint32 index);
void   mnSelectionMenuStepRight(SELECTION_MENU_STATE *state);
void   mnSelectionMenuStepLeft(SELECTION_MENU_STATE *state);
void   mnSelectionMenuRedrawIcon(SELECTION_MENU_STATE *state, Uint32 rowIndex);
void mnSelectionMenuHighlightIcon(SELECTION_MENU_STATE *state, Uint32 rowIndex);
void mnSelectionMenuScroll(SELECTION_MENU_STATE *screen, Sint32 forward);
void mnSelectionMenuSetupIcon(Uint32          kind,
                              Sint32          base,
                              SELECTION_NODE *node,
                              Sint32          reuse);
Uint32 mnConfirmSelection(SELECTION_MENU_STATE *screen);
void   mnPartyStatusOpenAndWait(void);

// The selection row's icons stand 16 pixels apart.
#define SELECTION_ICON_SPACING 16

// The row's places on screen, its icons (two more, for those sliding in and
// out) and the icons chosen so far.
#define SELECTION_ROW_PLACES   5
#define SELECTION_ROW_ICONS    7
#define SELECTION_CHOSEN_ICONS 5

// The arrows at the row's ends: their records in SELECTION_MENU_STATE.records,
// and the side mnSelectionMenuSetupArrow and mnSelectionMenuDrawArrow take.
typedef enum SELECTION_ARROW
{
    SELECTION_ARROW_LEFT  = 0,
    SELECTION_ARROW_RIGHT = 1
} SELECTION_ARROW;

// SELECTION_MENU_STATE.verticalScroll as the screen is made: the row's icons
// drawn 32 pixels lower, below the bottom of the screen, and the cursor held
// still, until mnSelectionMenuClear readies the list.
#define SELECTION_ROW_HIDDEN       32

// SELECTION_MENU_STATE.locked as the screen is made and once a yes or no window
// has opened: nonzero keeps a yes or no row and its window at the bottom of the
// screen, as mnRunSelectionForValue's 1 does.
#define SELECTION_YES_NO_AT_BOTTOM 999

// The pictures of the selection row's right and left arrows
// (sprite_cursors.list.tsv).
extern Uint8 MenuCursorActorTiles[], MenuCursorLeftActorTiles[];

// One picture of an end arrow's animation: an 8x16 sprite of 256 colours.
#define ARROW_PICTURE_BYTES    (2 * TILE_SIZE_8BPP)
// One picture of the pointing hand's animation: a 16x16 sprite of 256 colours.
#define HAND_PICTURE_BYTES     (4 * TILE_SIZE_8BPP)

// SELECTION_SPR.size, which with its shape gives a sprite's dimensions: the end
// arrows are 8x16 (OBJ_SHAPE_VERTICAL), the icons and the hand 16x16 and the
// large icon 32x32.
#define SELECTION_SIZE_8X16    0
#define SELECTION_SIZE_16X16   1
#define SELECTION_SIZE_32X32   2

// An end arrow's record keeps in its kind whether the arrow shows.
#define SELECTION_ARROW_HIDDEN ICON_KIND_NONE
#define SELECTION_ARROW_SHOWN  1

// Allocates and resets the selection screen: the row of icons the player picks
// from, with arrows at each end and a pointing hand over the chosen target,
// whose picture takes a VRAM cache entry.
void mnSelectionMenuCreate(void)
{
    SELECTION_MENU_STATE *screen;
    SELECTION_SPR        *visual;
    const Uint8          *table;
    Sint32                i;
    Uint16                emptyKind = ICON_KIND_NONE;

    screen                 = slHeapSlotAllocateEWRAM(HEAP_SLOT_SELECTION_MENU,
                                     sizeof(SELECTION_MENU_STATE));
    screen->head           = NULL;
    screen->path           = NULL;
    screen->window         = NULL;
    screen->unread         = 0;
    screen->top            = 0;
    // The first list starts from its first entry.
    screen->cursorIndex    = SELECTION_CURSOR_RESET;
    screen->verticalScroll = SELECTION_ROW_HIDDEN;
    screen->count          = 0;
    screen->locked         = SELECTION_YES_NO_AT_BOTTOM;
    i                      = 0;
    do
    {
        screen->records[i + SELECTION_RECORD_ROW].kind    = emptyKind;
        screen->records[i + SELECTION_RECORD_CHOSEN].kind = emptyKind;
        i++;
    } while (i != SELECTION_CHOSEN_ICONS);
    // The row has two icons more than the chosen ones.
    screen->records[i + SELECTION_RECORD_ROW].kind     = emptyKind;
    screen->records[i + SELECTION_RECORD_ROW + 1].kind = emptyKind;
    screen->records[SELECTION_ARROW_LEFT].kind         = SELECTION_ARROW_HIDDEN;
    screen->records[SELECTION_ARROW_RIGHT].kind        = SELECTION_ARROW_HIDDEN;
    screen->records[SELECTION_ARROW_LEFT].y            = 0;
    screen->records[SELECTION_ARROW_RIGHT].y           = 0;
    table                                       = MenuAnimatedCursorTiles;
    screen->records[SELECTION_RECORD_HAND].slot = slVRAMCacheFindFreeEntry();
    screen->records[SELECTION_RECORD_HAND].tile = slVRAMCacheLoad(
        screen->records[SELECTION_RECORD_HAND].slot, HAND_PICTURE_BYTES, table);
    screen->records[SELECTION_RECORD_HAND].kind       = emptyKind;
    screen->records[SELECTION_RECORD_HAND].scale      = 0;
    screen->records[SELECTION_RECORD_LARGE_ICON].kind = emptyKind;
    visual           = &screen->records[SELECTION_RECORD_HAND].sprite;
    visual->mode     = OBJ_MODE_NORMAL;
    visual->mosaic   = 0;
    visual->colors   = OBJ_COLORS_256;
    visual->affine   = OAM_AFFINE_OFF;
    visual->matrix   = 0;
    visual->size     = SELECTION_SIZE_16X16;
    visual->shape    = OBJ_SHAPE_SQUARE;
    visual->priority = 0;
}

// Empties the selection screen's list of entries; after an entry was chosen
// (SELECTION_CURSOR_RESET) the next list starts again from its first entry.
void mnSelectionMenuClear(void)
{
    SELECTION_MENU_STATE *screen;

    screen         = RamHeapSlots->selectionMenu;
    screen->head   = NULL;
    screen->unread = 0;
    if (screen->cursorIndex & SELECTION_CURSOR_RESET)
    {
        screen->top         = 0;
        screen->cursorIndex = 0;
    }
    screen->verticalScroll = 0;
    screen->count          = 0;
}

// Adds an entry to the selection screen's list, up to
// SELECTION_MENU_ENTRY_LIMIT. The kinds mnSelectionMenuSetupIcon draws (enum
// ICON_KIND) are ICON_KIND_COMMAND, ICON_KIND_YES_NO, ICON_KIND_ITEM and
// ICON_KIND_ABILITY; base is the command's, item's or ability's number.
void mnSelectionMenuAddEntry(Uint32 kind, Uint32 base)
{
    SELECTION_MENU_STATE *state = RamHeapSlots->selectionMenu;
    Uint16                count = state->count;

    if (count != SELECTION_MENU_ENTRY_LIMIT)
    {
        state->kinds[count] = kind;
        state->bases[count] = base;
        state->count++;
    }
}

// Makes the icons of the listed entries from top, as many as the row's places,
// in a row along the bottom of the screen, and loads the large icon of the one
// under the cursor.
void mnSelectionMenuBuildEntries(Uint32 unused)
{
    SELECTION_MENU_STATE *screen = RamHeapSlots->selectionMenu;
    Uint32                count  = screen->count;
    Uint32                index;
    SELECTION_NODE       *prev = 0;
    SELECTION_NODE       *node;
    Sint32                rowPos = 0;

    for (index = screen->top; index < count; index++)
    {
        Sint32 base = screen->bases[index];
        Uint32 kind = screen->kinds[index];

        node =
            (SELECTION_NODE *)mnSelectionMenuFindFreeIcon(SELECTION_ICON_ROW);
        if (node == 0)
            break;
        mnSelectionMenuSetupIcon(kind, base, node, 0);
        if (screen->head == 0)
        {
            screen->head = node;
            node->prev   = 0;
        }
        else
        {
            prev->next = node;
            node->prev = prev;
        }
        node->next = 0;
        rowPos++;
        prev = node;
        if (rowPos == SELECTION_ROW_PLACES)
            break;
    }

    // Icons are 16 pixels apart: the row is centred on x 100, at y 140.
    screen->baseX = 100 - rowPos * SELECTION_ICON_SPACING / 2;
    screen->baseY = 140;
    // The count is reused as a pixel offset while the row is placed.
    for (prev = screen->head, rowPos = 0; prev != 0; prev = prev->next)
    {
        Sint32 x = screen->baseX + rowPos;
        Sint32 y;

        prev->x       = x;
        y             = screen->baseY;
        prev->y       = y;
        prev->targetX = x;
        prev->targetY = y;
        // While locked is 0 a yes or no row sits at the top of the screen.
        if (prev->kind == ICON_KIND_YES_NO && screen->locked == 0)
        {
            prev->y       = 6;
            prev->targetY = 6;
        }
        prev->dx  = 0;
        prev->dy  = 0;
        rowPos   += SELECTION_ICON_SPACING;
    }
    mnSelectionMenuLoadLargeIcon();
}

// Does nothing; reached only through the window stub table.
void mnSelectionMenuReservedNoOperation(void)
{
}

// Returns a free selection icon record of `kind` (SELECTION_ICON_GROUP), or
// NULL.
Sint32 mnSelectionMenuFindFreeIcon(Sint32 kind)
{
    SELECTION_MENU_STATE *state =
        (SELECTION_MENU_STATE *)RamHeapSlots->selectionMenu;
    Sint32 i;

    if (kind != SELECTION_ICON_ROW)
    {
        for (i = 0; i != SELECTION_CHOSEN_ICONS; i++)
        {
            if (state->records[i + SELECTION_RECORD_CHOSEN].kind
                == ICON_KIND_NONE)
                return (Sint32)&state->records[i + SELECTION_RECORD_CHOSEN];
        }
    }
    else
    {
        for (i = 0; i != SELECTION_ROW_ICONS; i++)
        {
            if (state->records[i + SELECTION_RECORD_ROW].kind == ICON_KIND_NONE)
                return (Sint32)&state->records[i + SELECTION_RECORD_ROW];
        }
    }
    return 0;
}

// Draws the selection screen once a tick from now on, as an event of the tick
// pass (EVENT_PASS_TICK).
void mnSelectionMenuStartDrawing(void)
{
    slSetEvent(mnSelectionMenuDraw, EVENT_PASS_TICK);
}

// Stops drawing the selection screen.
void mnSelectionMenuStopDrawing(void)
{
    slCloseEvent(mnSelectionMenuDraw);
}

// The selection screen's per-tick event: slides and draws the row of icons, the
// large icon over the chosen one, the end arrows, the icons already chosen and
// the pointing hand.
void mnSelectionMenuDraw(void)
{
    SELECTION_MENU_STATE *state = RamHeapSlots->selectionMenu;
    SELECTION_SPR  *cursorEntry = &state->records[SELECTION_RECORD_HAND].sprite;
    SELECTION_NODE *cursor      = &state->records[SELECTION_RECORD_HAND];
    SELECTION_NODE *largeIcon   = &state->records[SELECTION_RECORD_LARGE_ICON];
    SELECTION_NODE *node;
    SELECTION_SPR  *sprite;
    SELECTION_SPR  *largeSprite;
    Sint32          place = 0;
    Sint32          depth;
    Sint32          step;
    SCREEN_POINT    pos;

    node = state->head;
    while (node != 0)
    {
        sprite         = &node->sprite;
        sprite->affine = OAM_AFFINE_OFF;
        sprite->matrix = 0;
        sprite->x      = node->x;
        sprite->y      = node->y;
        depth          = OAM_DEPTH_WINDOW;
        if (state->verticalScroll != 0)
        {
            sprite->y += state->verticalScroll;
        }
        else if (node->x != node->targetX)
        {
            if (node->dx > 0)
            {
                if (node->x + node->dx > node->targetX)
                {
                    node->x = node->targetX;
                }
                else
                {
                    node->x = node->x + node->dx;
                }
            }
            else
            {
                if (node->x + node->dx < node->targetX)
                {
                    node->x = node->targetX;
                }
                else
                {
                    node->x = node->x + node->dx;
                }
            }
            sprite->x = node->x;
        }
        else if (place == state->cursorIndex)
        {
            depth = OAM_DEPTH_WINDOW + 1;
            if (cursor->kind != ICON_KIND_NONE)
            {
                if (btMotionProjectScaledPosStub(node->base, (Sint32 *)&pos)
                    != -1)
                {
                    cursor->targetX = pos.x;
                    cursor->targetY = pos.y;
                    if (cursor->scale == 0)
                    {
                        cursor->x     = pos.x;
                        cursor->y     = pos.y;
                        cursor->scale = 1;
                    }
                }
            }
        }
        if (node->scale != 0)
        {
            if (slGameFlagGet(FLAG_IN_BATTLE) != 0)
            {
                if (state->records[SELECTION_RECORD_HAND].kind
                    == ICON_KIND_COMMAND)
                {
                    sprite->mode = OBJ_MODE_SEMI_TRANSPARENT;
                }
                else
                {
                    sprite->mode = OBJ_MODE_NORMAL;
                }
                if (node->kind == ICON_KIND_COMMAND)
                {
                    sprite->mode = OBJ_MODE_SEMI_TRANSPARENT;
                }
            }
            slOAMAddSpriteAtDepth((Sint32 *)sprite, depth);
        }
        node = node->next;
        place++;
    }
    if (largeIcon->kind != ICON_KIND_NONE)
    {
        node                  = mnSelectionMenuGetCursorNode(state);
        largeSprite           = &largeIcon->sprite;
        largeSprite->mode     = OBJ_MODE_NORMAL;
        largeSprite->affine   = OAM_AFFINE_OFF;
        largeSprite->matrix   = 0;
        largeSprite->mosaic   = 0;
        largeSprite->colors   = OBJ_COLORS_256;
        largeSprite->size     = SELECTION_SIZE_32X32;
        largeSprite->shape    = OBJ_SHAPE_SQUARE;
        largeSprite->priority = 0;
        largeSprite->tile     = largeIcon->tile;
        // A 32x32 sprite over the icon, bobbing by half the hand's bob; while
        // it zooms in, its double-size area moves it 16 pixels up and left.
        largeSprite->x        = node->x - 4;
        largeSprite->y =
            node->y + (MenuCursorBobOffsets[(FrameCount >> 1) & 15] >> 1) - 4;
        if (largeIcon->scale != largeIcon->scaleEnd)
        {
            state->transform.scaleX = largeIcon->scale;
            state->transform.scaleY = largeIcon->scale;
            state->transform.angle  = 0;
            largeSprite->matrix =
                slOAMMatrixAllocateFromTransform(&state->transform);
            largeSprite->affine  = OAM_AFFINE_DOUBLE_SIZE;
            largeSprite->x      += (Uint16)-16;
            largeSprite->y      += (Uint8)-16;
            largeIcon->scale     = largeIcon->scale + largeIcon->scaleStep;
        }
        if (slGameFlagGet(FLAG_IN_BATTLE) != 0)
        {
            largeSprite->mode = OBJ_MODE_SEMI_TRANSPARENT;
        }
        slOAMAddSpriteAtDepth((Sint32 *)largeSprite, OAM_DEPTH_WINDOW + 8);
    }
    mnSelectionMenuDrawArrow(state, SELECTION_ARROW_LEFT);
    mnSelectionMenuDrawArrow(state, SELECTION_ARROW_RIGHT);
    node = state->path;
    while (node != 0)
    {
        sprite = &node->sprite;
        if (node->x != node->targetX)
        {
            node->x = node->x + node->dx;
        }
        if (node->y != node->targetY)
        {
            node->y = node->y + node->dy;
        }
        sprite->x = node->x;
        sprite->y = node->y;
        if (node->scale != node->scaleEnd)
        {
            node->scale             = node->scale + node->scaleStep;
            state->transform.scaleX = node->scale;
            state->transform.scaleY = node->scale;
            state->transform.angle  = 0;
            sprite->matrix =
                slOAMMatrixAllocateFromTransform(&state->transform);
            sprite->affine  = OAM_AFFINE_DOUBLE_SIZE;
            sprite->x      += (Uint16)-8;
            sprite->y      += (Uint8)-8;
        }
        else
        {
            sprite->affine = OAM_AFFINE_OFF;
            sprite->matrix = 0;
        }
        if (slGameFlagGet(FLAG_IN_BATTLE) != 0)
        {
            if (state->records[SELECTION_RECORD_HAND].kind == ICON_KIND_COMMAND)
            {
                sprite->mode = OBJ_MODE_SEMI_TRANSPARENT;
            }
            else
            {
                sprite->mode = OBJ_MODE_NORMAL;
            }
            if (node->kind == ICON_KIND_COMMAND)
            {
                sprite->mode = OBJ_MODE_SEMI_TRANSPARENT;
            }
        }
        slOAMAddSpriteAtDepth((Sint32 *)sprite, OAM_DEPTH_WINDOW);
        node = node->next;
    }
    if (cursor->kind != ICON_KIND_NONE)
    {
        place = (Sint32)MenuAnimatedCursorTiles;
        {
            void *src =
                (void *)(place + ((FrameCount >> 2) & 15) * HAND_PICTURE_BYTES);

            cursorEntry->tile =
                slVRAMCacheLoad(cursor->slot, HAND_PICTURE_BYTES, src);
        }
        if (cursor->targetX != cursor->x)
        {
            step = (cursor->targetX - cursor->x) >> 1;
            if (step != 0)
            {
                cursor->x = cursor->x + step;
            }
            else
            {
                cursor->x = cursor->targetX;
            }
        }
        if (cursor->targetY != cursor->y)
        {
            if ((step = (cursor->targetY - cursor->y) >> 1) != 0)
            {
                cursor->y = cursor->y + step;
            }
            else
            {
                cursor->y = cursor->targetY;
            }
        }
        cursorEntry->y =
            cursor->y + MenuCursorBobOffsets[(FrameCount >> 2) & 15] - 32;
        cursorEntry->x = cursor->x - 4;
        if (slGameFlagGet(FLAG_IN_BATTLE) != 0)
        {
            if (state->records[SELECTION_RECORD_HAND].kind == ICON_KIND_COMMAND)
            {
                cursorEntry->mode = OBJ_MODE_SEMI_TRANSPARENT;
            }
            else
            {
                cursorEntry->mode = OBJ_MODE_NORMAL;
            }
        }
        slOAMAddSpriteAtDepth((Sint32 *)cursorEntry, OAM_DEPTH_WINDOW + 8);
    }
    state->status += 1;
}

// Draws the selection screen's left or right arrow (SELECTION_ARROW), nudged
// outwards while it flashes after a scroll: the record's base holds the ticks
// left of the nudge (8 after each scroll) and is the nudge in pixels.
void mnSelectionMenuDrawArrow(SELECTION_MENU_STATE *state, Sint32 side)
{
    Uint32         animationStep = (FrameCount >> 2) & 7;
    SELECTION_SPR *arrow;
    const Uint8   *arrowTiles;
    const Uint8   *tmp;

    if (state->records[side].kind == SELECTION_ARROW_HIDDEN)
        return;
    arrow    = &state->records[side].sprite;
    arrow->x = state->records[side].x;
    arrow->y = state->records[side].y;
    if (side != SELECTION_ARROW_LEFT)
    {
        arrowTiles = MenuCursorActorTiles;
        if (state->records[SELECTION_ARROW_RIGHT].base != 0)
            arrow->x = arrow->x + state->records[SELECTION_ARROW_RIGHT].base;
    }
    else
    {
        arrowTiles = MenuCursorLeftActorTiles;
        if (state->records[SELECTION_ARROW_LEFT].base != 0)
            arrow->x = arrow->x - state->records[SELECTION_ARROW_LEFT].base;
    }
    tmp = arrowTiles + animationStep * ARROW_PICTURE_BYTES;
    arrow->tile =
        slVRAMCacheLoad(state->records[side].slot, ARROW_PICTURE_BYTES, tmp);
    if (slGameFlagGet(FLAG_IN_BATTLE))
    {
        if (state->records[SELECTION_RECORD_HAND].kind == ICON_KIND_COMMAND)
            arrow->mode = OBJ_MODE_SEMI_TRANSPARENT;
        else
            arrow->mode = OBJ_MODE_NORMAL;
    }
    slOAMAddSpriteAtDepth(arrow, OAM_DEPTH_WINDOW - 2);
    if (state->records[side].base != 0)
        state->records[side].base--;
}

// Opens or refits the name window above the selection row and writes the name
// of the icon under the cursor, or, for an empty list of kind (ICON_KIND), that
// no Psynergy is known or no item held. A yes or no row (ICON_KIND_YES_NO) has
// its window at the bottom or top of the screen. count is the name's width in
// tiles inside the border; 0 keeps the open window as it is. The window stays
// open until mnSelectionMenuClose closes it.
void mnSelectionMenuOpenNameWindow(Sint32 kind, Uint32 count)
{
    SELECTION_MENU_STATE *screen;
    SELECTION_NODE       *node;
    WINDOW              **slot;
    WINDOW               *window;

    screen = RamHeapSlots->selectionMenu;
    node   = mnSelectionMenuGetCursorNode(screen);
    slot   = &screen->window;
    window = *slot;
    if (window == 0)
    {
        if (kind == ICON_KIND_YES_NO)
        {
            if (screen->locked != 0)
            {
                *slot = mnWindowCreate(
                    17, 17, 5, 3, WINDOW_FLAG_INSTANT | WINDOW_FLAG_UNREAD);
            }
            else
            {
                *slot = mnWindowCreate(
                    17, 0, 5, 3, WINDOW_FLAG_INSTANT | WINDOW_FLAG_UNREAD);
            }
            screen->verticalScroll = 0;
            screen->locked         = SELECTION_YES_NO_AT_BOTTOM;
        }
        else
        {
            *slot = mnWindowCreate(19 + ((9 - count) >> 1),
                                   17,
                                   count + 2,
                                   3,
                                   WINDOW_FLAG_INSTANT | WINDOW_FLAG_UNREAD);
        }
        mnWindowSpritePrepareForRedraw(screen->window);
    }
    else
    {
        if (count != 0 && window->width != count + 2)
        {
            mnWindowClose(window, WINDOW_FLAG_INSTANT);
            *slot = mnWindowCreate(19 + ((9 - count) >> 1),
                                   17,
                                   count + 2,
                                   3,
                                   WINDOW_FLAG_INSTANT | WINDOW_FLAG_UNREAD);
        }
        mnWindowSpritePrepareForRedraw(screen->window);
    }
    if (screen->count != 0)
    {
        mnTextDrawMessageAsTiles(node->msg, screen->window, 0, 0);
    }
    else
    {
        switch (kind)
        {
            case ICON_KIND_ABILITY:
                mnTextDrawMessageAsTiles(
                    (Sint32)MsgAbilityNotKnown, screen->window, 0, 0);
                break;
            case ICON_KIND_ITEM:
                mnTextDrawMessageAsTiles(
                    (Sint32)MsgItemNotHeld, screen->window, 0, 0);
                break;
        }
    }
}

// Closes the selection screen and frees its icons, tiles and state. The chosen
// icons go too, so the choices are only in the indexes the loops returned.
void mnSelectionMenuClose(void)
{
    SELECTION_MENU_STATE *state = RamHeapSlots->selectionMenu;
    SELECTION_NODE       *node;

    mnSelectionMenuStopDrawing();
    mnWindowClose(state->window, WINDOW_FLAG_INSTANT);
    slSynch(1);
    node = state->head;
    while (node != 0)
    {
        if (node->kind != ICON_KIND_NONE)
        {
            slVRAMCacheFreeEntry(node->slot);
            node->kind = ICON_KIND_NONE;
        }
        node = node->next;
    }
    node = state->path;
    while (node != 0)
    {
        if (node->kind != ICON_KIND_NONE)
        {
            slVRAMCacheFreeEntry(node->slot);
            node->kind = ICON_KIND_NONE;
        }
        node = node->next;
    }
    mnSelectionMenuFreeLargeIcon();
    // The arrows' entries, taken together by mnSetupSelectionBothSides.
    if (state->records[SELECTION_ARROW_LEFT].y != 0)
    {
        slVRAMCacheFreeEntry(state->records[SELECTION_ARROW_LEFT].slot);
        // DEAD: the left arrow tested again, whose y is always the right one's;
        // the ROM keeps its load and branch.
        if (state->records[SELECTION_ARROW_LEFT].y != 0)
        {
            slVRAMCacheFreeEntry(state->records[SELECTION_ARROW_RIGHT].slot);
        }
    }
    slVRAMCacheFreeEntry(state->records[SELECTION_RECORD_HAND].slot);
    slHeapSlotRelease(HEAP_SLOT_SELECTION_MENU);
}

// Moves the row of icons to start at pixel (x, y), 16 pixels apart.
void mnSelectionMenuSetPos(Uint32 x, Uint32 y)
{
    SELECTION_MENU_STATE *state;
    SELECTION_NODE       *node;

    state        = RamHeapSlots->selectionMenu;
    state->baseX = x;
    state->baseY = y;
    node         = state->head;
    while (node != 0)
    {
        node->x        = x;
        node->targetX  = x;
        node->y        = y;
        node->targetY  = y;
        node           = node->next;
        x             += SELECTION_ICON_SPACING;
    }
}

// Sets up both end arrows of the selection row.
void mnSetupSelectionBothSides(void)
{
    void *menu = RamHeapSlots->selectionMenu;

    mnSelectionMenuSetupArrow(menu, SELECTION_ARROW_LEFT);
    mnSelectionMenuSetupArrow(menu, SELECTION_ARROW_RIGHT);
}

// Sets up the left or right arrow of the selection row (SELECTION_ARROW), shown
// when there are entries beyond that end. The first call takes the arrow's VRAM
// cache entry; later calls only move it and decide whether it shows.
void mnSelectionMenuSetupArrow(SELECTION_MENU_STATE *state, Sint32 side)
{
    SELECTION_SPR *arrow      = &state->records[side].sprite;
    const Uint8   *arrowTiles = 0;
    Uint32         count;

    state->records[side].kind = SELECTION_ARROW_HIDDEN;
    if (side != SELECTION_ARROW_LEFT)
    {
        const Uint8 *right = MenuCursorActorTiles;

        count              = state->count;
        if (state->top != 0)
            count -= state->top;
        if (count > SELECTION_ROW_PLACES)
        {
            state->records[side].kind = SELECTION_ARROW_SHOWN;
            count                     = SELECTION_ROW_PLACES;
        }
        arrowTiles = right;
        // Just past the last of the icons shown.
        state->records[SELECTION_ARROW_RIGHT].x =
            state->baseX + SELECTION_ICON_SPACING * (count - 1) + 17;
    }
    else
    {
        arrowTiles                             = MenuCursorLeftActorTiles;
        state->records[SELECTION_ARROW_LEFT].x = state->baseX - 9;
        if (state->top != 0)
            state->records[SELECTION_ARROW_LEFT].kind = SELECTION_ARROW_SHOWN;
    }
    if (state->records[side].y == 0)
    {
        state->records[side].slot = slVRAMCacheFindFreeEntry();
        state->records[side].tile = slVRAMCacheLoad(
            state->records[side].slot, ARROW_PICTURE_BYTES, arrowTiles);
        state->records[side].y    = state->baseY;
        state->records[side].base = 0;
        arrow->mode               = OBJ_MODE_NORMAL;
        arrow->mosaic             = 0;
        arrow->colors             = OBJ_COLORS_256;
        arrow->affine             = OAM_AFFINE_OFF;
        arrow->matrix             = 0;
        arrow->size               = SELECTION_SIZE_8X16;
        arrow->shape              = OBJ_SHAPE_VERTICAL;
        arrow->priority           = 0;
    }
}

// Returns the icon under the cursor: the row's icon at place cursorIndex.
SELECTION_NODE *mnSelectionMenuGetCursorNode(SELECTION_MENU_STATE *screen)
{
    SELECTION_NODE *node = screen->head;
    Sint32          i;

    for (i = 0; i != screen->cursorIndex; ++i)
    {
        node = node->next;
    }
    return node;
}

// What the player may do on the row: choose without cancelling, choose or
// cancel with B, or only cancel.
#define SELECTION_NO_CANCEL   0
#define SELECTION_CANCELLABLE 1
#define SELECTION_FIXED       999

// The row's last place, the fifth: the cursor stepping onto it with more
// entries to come scrolls the row instead.
#define SELECTION_LAST_PLACE  4
#define ARROW_SCROLL_TICKS    8

// Runs the selection row until the player chooses (the chosen entry's index)
// or, when controls allows it, cancels with B (-1). SELECTION_FIXED allows no
// moving or choosing; anything but SELECTION_NO_CANCEL allows cancelling.
// Reached only through a bare entry of the window stub table.
Sint32 mnSelectionMenuRun(Sint32 controls)
{
    SELECTION_MENU_STATE *screen = RamHeapSlots->selectionMenu;

    mnSelectionMenuHighlightIcon(screen, 0);
    for (;;)
    {
        slSynch(1);
        if (screen->verticalScroll != 0)
        {
            continue;
        }
        if (controls != SELECTION_FIXED)
        {
            if (PerWork.repeat & KEY_RIGHT)
            {
                mnSelectionMenuStepRight(screen);
            }
            else if (PerWork.repeat & KEY_LEFT)
            {
                mnSelectionMenuStepLeft(screen);
            }
            else if (PerWork.push & KEY_A)
            {
                return mnConfirmSelection(screen);
            }
        }
        if (controls != SELECTION_NO_CANCEL && (PerWork.push & KEY_B))
        {
            return -1;
        }
    }
}

// As mnSelectionMenuRun, with the menu sounds.
Uint32 mnSelectionMenuRunWithSounds(Uint32 controls)
{
    SELECTION_MENU_STATE *screen = RamHeapSlots->selectionMenu;
    Uint32                result;

    for (;;)
    {
        slSynch(1);
        if (screen->verticalScroll != 0)
        {
            continue;
        }

        if (controls != SELECTION_FIXED)
        {
            if (PerWork.repeat & KEY_RIGHT)
            {
                slSoundPlayStub(SE_MENU_CURSOR_MOVE);
                mnSelectionMenuStepRight(screen);
            }
            else if (PerWork.repeat & KEY_LEFT)
            {
                slSoundPlayStub(SE_MENU_CURSOR_MOVE);
                mnSelectionMenuStepLeft(screen);
            }

            if (PerWork.push & KEY_A)
            {
                result = screen->top + screen->cursorIndex;
                if (screen->head->kind == ICON_KIND_YES_NO)
                {
                    if (result == 0)
                        slSoundPlayStub(SE_MENU_CONFIRM);
                    else
                        slSoundPlayStub(SE_MENU_CANCEL);
                }
                else
                {
                    slSoundPlayStub(SE_MENU_CONFIRM);
                }
                return result;
            }
        }

        if (controls != SELECTION_NO_CANCEL && (PerWork.push & KEY_B))
        {
            slSoundPlayStub(SE_MENU_CANCEL);
            return -1;
        }
    }
}

// Scrolls the row one entry on under a cursor held at its last place: the right
// arrow is nudged outwards (mnSelectionMenuDrawArrow), and hides once the last
// entry is in the row; the left arrow shows. mnMoveSelectionForward and
// mnSelectionMenuStepRight both scroll by it.
#define SELECTION_SCROLL_ON(state)                                             \
    (state)->cursorIndex--;                                                    \
    (state)->records[SELECTION_ARROW_RIGHT].base = ARROW_SCROLL_TICKS;         \
    (state)->top++;                                                            \
    mnSelectionMenuScroll(state, TRUE);                                        \
    if ((state)->top + (state)->cursorIndex + 2 == (state)->count)             \
        (state)->records[SELECTION_ARROW_RIGHT].kind = SELECTION_ARROW_HIDDEN; \
    (state)->records[SELECTION_ARROW_LEFT].kind = SELECTION_ARROW_SHOWN

// Scrolls the row one entry back under a cursor held at its second place: the
// left arrow is nudged outwards, and hides once the first entry is in the row;
// the right arrow shows. mnMoveSelectionBackward and mnSelectionMenuStepLeft
// both scroll by it.
#define SELECTION_SCROLL_BACK(state)                                           \
    (state)->records[SELECTION_ARROW_LEFT].base = ARROW_SCROLL_TICKS;          \
    (state)->top--;                                                            \
    mnSelectionMenuScroll(state, FALSE);                                       \
    if ((state)->top == 0)                                                     \
        (state)->records[SELECTION_ARROW_LEFT].kind = SELECTION_ARROW_HIDDEN;  \
    (state)->records[SELECTION_ARROW_RIGHT].kind = SELECTION_ARROW_SHOWN

// Unused: moves the cursor one entry right, scrolling the row at its last
// place; it stops at the end, where mnSelectionMenuStepRight wraps around.
UNUSED void mnMoveSelectionForward(SELECTION_MENU_STATE *screen)
{
    Uint32 nextEntry = screen->top + screen->cursorIndex + 1;

    if (nextEntry == screen->count)
    {
        return;
    }
    mnSelectionMenuRedrawIcon(screen, screen->cursorIndex);
    screen->status = SELECTION_STATUS_SCROLLING;
    slSynch(1);
    screen->cursorIndex++;
    if (screen->cursorIndex == SELECTION_LAST_PLACE
        && nextEntry + 1 < screen->count)
    {
        SELECTION_SCROLL_ON(screen);
    }
    screen->status = SELECTION_STATUS_SHOWN;
    mnSelectionMenuHighlightIcon(screen, screen->cursorIndex);
    slSynch(1);
    mnSelectionMenuOpenNameWindow(screen->head->kind, 0);
    slSynch(1);
}

// Moves the cursor one entry left, scrolling the row at its second place; it
// stops at the beginning, where mnSelectionMenuStepLeft wraps around.
void mnMoveSelectionBackward(SELECTION_MENU_STATE *screen)
{
    if (screen->top == 0 && screen->cursorIndex == 0)
    {
        return;
    }
    mnSelectionMenuRedrawIcon(screen, screen->cursorIndex);
    screen->status = SELECTION_STATUS_SCROLLING;
    slSynch(1);
    if (screen->cursorIndex == 1 && screen->top != 0)
    {
        SELECTION_SCROLL_BACK(screen);
    }
    else
    {
        screen->cursorIndex--;
    }
    screen->status = SELECTION_STATUS_SHOWN;
    mnSelectionMenuHighlightIcon(screen, screen->cursorIndex);
    slSynch(1);
    mnSelectionMenuOpenNameWindow(screen->head->kind, 0);
    slSynch(1);
}

// Moves the cursor one entry right, scrolling the row at its edge and wrapping
// from the last entry to the first.
void mnSelectionMenuStepRight(SELECTION_MENU_STATE *state)
{
    SELECTION_NODE *node;
    Uint32          entryIndex;
    Sint32          x;
    Uint32          end;

    mnSelectionMenuRedrawIcon(state, state->cursorIndex);
    state->status = SELECTION_STATUS_SCROLLING;
    slSynch(1);
    state->cursorIndex++;
    if (state->count > SELECTION_ROW_PLACES)
    {
        end = state->top + state->cursorIndex;
        if (end == state->count)
        {
            node                                      = state->head;
            state->records[SELECTION_ARROW_LEFT].kind = SELECTION_ARROW_HIDDEN;
            while (node->next != NULL)
            {
                node->targetX = state->baseX;
                node->targetY = state->baseY;
                node->dx      = -12;
                node          = node->next;
            }
            node->targetX = state->baseX;
            node->targetY = state->baseY;
            node->dx      = -12;
            while (node->targetX != node->x)
                slSynch(1);
            node = state->head;
            if (node != NULL)
            {
                entryIndex = 0;
                do
                {
                    mnSelectionMenuSetupIcon(state->kinds[entryIndex],
                                             state->bases[entryIndex],
                                             node,
                                             1);
                    node = node->next;
                    entryIndex++;
                } while (node != NULL);
            }
            state->cursorIndex = 0;
            state->top         = 0;
            node               = state->head;
            x                  = node->x + SELECTION_ICON_SPACING;
            node               = node->next;
            while (node != NULL)
            {
                node->targetX  = x;
                node->dx       = 12;
                node           = node->next;
                x             += SELECTION_ICON_SPACING;
            }
            state->records[SELECTION_ARROW_RIGHT].kind = SELECTION_ARROW_SHOWN;
        }
        else if (state->cursorIndex == SELECTION_LAST_PLACE
                 && end + 1 < state->count)
        {
            SELECTION_SCROLL_ON(state);
        }
    }
    else if (state->cursorIndex == state->count)
    {
        state->cursorIndex = 0;
    }
    state->status = SELECTION_STATUS_SHOWN;
    mnSelectionMenuHighlightIcon(state, state->cursorIndex);
    slSynch(1);
    mnSelectionMenuOpenNameWindow(state->head->kind, 0);
    slSynch(1);
}

// Moves the cursor one entry left, scrolling the row at its edge and wrapping
// from the first entry to the last.
void mnSelectionMenuStepLeft(SELECTION_MENU_STATE *state)
{
    SELECTION_NODE *node;
    Sint32          i;

    mnSelectionMenuRedrawIcon(state, state->cursorIndex);
    state->status = SELECTION_STATUS_SCROLLING;
    slSynch(1);
    if (state->count > SELECTION_ROW_PLACES)
    {
        if ((state->cursorIndex | state->top) != 0)
        {
            if (state->cursorIndex == 1 && state->top != 0)
            {
                SELECTION_SCROLL_BACK(state);
            }
            else
            {
                state->cursorIndex--;
            }
        }
        else
        {
            Uint32 kind                                = ICON_KIND_NONE;

            node                                       = state->head;
            state->records[SELECTION_ARROW_RIGHT].kind = kind;
            i = SELECTION_LAST_PLACE * SELECTION_ICON_SPACING;
            while (node->next != NULL)
            {
                node->targetX  = node->x + i;
                node->dx       = 12;
                node           = node->next;
                i             -= SELECTION_ICON_SPACING;
            }
            node = state->head;
            while (node->x != node->targetX)
                slSynch(1);
            // DEAD: i counted up one at a time to the first of the last five
            // entries, which comes to setting it there; the ROM keeps the loop.
            i = 0;
            while (i != state->count - SELECTION_ROW_PLACES)
                i++;
            node               = state->head;
            state->top         = i;
            state->cursorIndex = SELECTION_LAST_PLACE;
            while (node != NULL)
            {
                kind = state->kinds[i];
                mnSelectionMenuSetupIcon(kind, state->bases[i], node, 1);
                node = node->next;
                i++;
            }
            node = state->head;
            i    = state->baseX;
            while (node->next != NULL)
            {
                node->targetX  = i;
                node->dx       = -12;
                node           = node->next;
                i             += SELECTION_ICON_SPACING;
            }
            state->records[SELECTION_ARROW_LEFT].kind = SELECTION_ARROW_SHOWN;
        }
    }
    else if (state->cursorIndex != 0)
    {
        state->cursorIndex--;
    }
    else
    {
        state->cursorIndex = state->count - 1;
    }
    state->status = SELECTION_STATUS_SHOWN;
    mnSelectionMenuHighlightIcon(state, state->cursorIndex);
    slSynch(1);
    mnSelectionMenuOpenNameWindow(state->head->kind, 0);
    slSynch(1);
}

// Redraws the command icon at row place rowIndex in its plain state, in its own
// VRAM cache entry. Other kinds of icon are left alone.
void mnSelectionMenuRedrawIcon(SELECTION_MENU_STATE *state, Uint32 rowIndex)
{
    SELECTION_NODE *node = state->head;
    Uint32          tile;
    Uint32          slot;

    while (rowIndex != 0)
    {
        rowIndex--;
        node = node->next;
    }
    if (node->kind == ICON_KIND_COMMAND || node->kind == ICON_KIND_YES_NO)
    {
        Uint32 command = node->msg - (Uint32)MsgCommandName;

        slot           = node->slot;
        mnIconBuildCommandIconTiles(command, 0, &slot, &tile, 1);
    }
}

// Redraws the command icon at row place rowIndex and loads its large icon. The
// small icon is drawn the same as mnSelectionMenuRedrawIcon draws it; the
// highlight is the large icon.
void mnSelectionMenuHighlightIcon(SELECTION_MENU_STATE *state, Uint32 rowIndex)
{
    SELECTION_NODE *node = state->head;
    Uint32          tile;
    Uint32          slot;

    while (rowIndex != 0)
    {
        rowIndex--;
        node = node->next;
    }
    if (node->kind == ICON_KIND_COMMAND || node->kind == ICON_KIND_YES_NO)
    {
        Uint32 command = node->msg - (Uint32)MsgCommandName;

        slot           = node->slot;
        mnIconBuildCommandIconTiles(command, 0, &slot, &tile, 1);
        mnSelectionMenuLoadLargeIcon();
    }
}

// Stops the battle's highlight of units (HIGHLIGHT_OFF) as an entry is chosen.
// The unit list it passes has a place for each icon of the row, but only its
// end marker (BATTLE_UNIT_LIST_END) is written: HIGHLIGHT_OFF never reads the
// list.
void mnClearBattleHighlight(SELECTION_MENU_STATE *screen)
{
    Uint16          units[6];
    SELECTION_NODE *node  = screen->head;
    Sint32          count = 0;

    while (node != 0)
    {
        node = node->next;
        count++;
    }
    units[count] = BATTLE_UNIT_LIST_END;
    btHighlightSetModesStub(units, HIGHLIGHT_OFF);
}

// Scrolls the row one entry: forward brings an icon in from the right as the
// leftmost shrinks away, and back the reverse; waits until it has moved. The
// icons move 2 pixels a tick, and the arriving and leaving icons zoom by an
// eighth a tick, so a scroll takes 8 ticks.
void mnSelectionMenuScroll(SELECTION_MENU_STATE *screen, Sint32 forward)
{
    SELECTION_NODE *p;
    SELECTION_NODE *last;
    SELECTION_NODE *first;
    Sint32          base;
    Sint32          kind;
    Uint32          index;
    Sint32          rowX;
    Sint32          rowY;

    if (forward != 0)
    {
        index = screen->top + SELECTION_LAST_PLACE;
        base  = screen->bases[index];
        kind  = screen->kinds[index];
        p = (SELECTION_NODE *)mnSelectionMenuFindFreeIcon(SELECTION_ICON_ROW);
        if (p == NULL)
            return;
        mnSelectionMenuSetupIcon(kind, base, p, 0);
        rowX       = screen->baseX;
        p->x       = rowX + (SELECTION_LAST_PLACE + 1) * SELECTION_ICON_SPACING;
        rowY       = screen->baseY;
        p->targetX = rowX + SELECTION_LAST_PLACE * SELECTION_ICON_SPACING;
        p->y       = rowY;
        p->dx      = -2;
        p->targetY = rowY;
        p->scaleStep = Q_8_8(1) / 8;
        p->scale     = Q_8_8(1) / 8;
        p->scaleEnd  = Q_8_8(1);
        last         = p;
        p            = screen->head;
        p->scaleStep = -Q_8_8(1) / 8;
        p->scaleEnd  = 0;
        for (;;)
        {
            p->targetX = p->x - SELECTION_ICON_SPACING;
            p->dx      = -2;
            if (p->next == NULL)
                break;
            p = p->next;
        }
        p->next    = last;
        last->next = NULL;
        last->prev = p;
        p          = screen->head;
        do
        {
            slSynch(1);
        } while (p->scale != 0);
        screen->head = p->next;
        slVRAMCacheFreeEntry(p->slot);
        p->kind = ICON_KIND_NONE;
        p       = p->next;
        p->prev = NULL;
    }
    else
    {
        index = screen->top;
        base  = screen->bases[index];
        kind  = screen->kinds[index];
        p = (SELECTION_NODE *)mnSelectionMenuFindFreeIcon(SELECTION_ICON_ROW);
        if (p == NULL)
            return;
        mnSelectionMenuSetupIcon(kind, base, p, 0);
        p->x         = screen->baseX - SELECTION_ICON_SPACING;
        p->y         = screen->baseY;
        p->targetY   = p->y;
        p->dx        = 2;
        p->scale     = Q_8_8(1) / 8;
        p->scaleStep = Q_8_8(1) / 8;
        p->targetX   = p->x + SELECTION_ICON_SPACING;
        p->scaleEnd  = Q_8_8(1);
        first        = p;
        p            = screen->head;
        p->prev      = first;
        first->next  = p;
        first->prev  = NULL;
        screen->head = first;
        p            = first;
        for (;;)
        {
            p->targetX = p->x + SELECTION_ICON_SPACING;
            p->dx      = 2;
            if (p->next == NULL)
                break;
            p = p->next;
        }
        p->scaleEnd  = 0;
        p->scaleStep = -Q_8_8(1) / 8;
        p            = screen->head;
        do
        {
            slSynch(1);
        } while (p->scale != Q_8_8(1));
        while (p->next != NULL)
            p = p->next;
        slVRAMCacheFreeEntry(p->slot);
        p->kind       = ICON_KIND_NONE;
        p->prev->next = NULL;
    }
}

// Loads the icon of an entry of kind (ICON_KIND: a command, a yes or no, an
// item or a Psynergy) into a free sprite tile slot and returns the slot, or -1
// when none was free or kind is another.
Sint32 mnSelectionIconLoad(Uint32 kind, Sint32 value)
{
    Sint32 tile;
    Sint32 slot = -1;

    switch (kind)
    {
        case ICON_KIND_COMMAND:
        case ICON_KIND_YES_NO:
            mnIconBuildCommandIconTiles(value, 0, &slot, &tile, 0);
            break;
        case ICON_KIND_ITEM:
            slot = slVRAMCacheFindFreeEntry();
            if (slot == VRAM_CACHE_ENTRY_COUNT)
                return -1;
            mnItemIconLoadLayersIntoSlot(value,
                                         ICON_COUNT_ABOVE_ONE | ICON_EQUIPPED
                                             | ICON_BROKEN,
                                         slot);
            break;
        case ICON_KIND_ABILITY:
            mnAbilityBuildIconTiles(value, 1, &slot, &tile, 0);
            break;
    }
    return slot;
}

// Loads the icon of an entry of kind (ICON_KIND) into sprite tile slot `slot`
// (a free one when -1) and returns the slot, or -1 when none was free.
Sint32 mnSelectionIconLoadIntoSlot(Sint32 kind,
                                   Sint32 value,
                                   Sint32 slot,
                                   Sint32 option)
{
    Sint32 tile;
    Sint32 requested = slot;

    if (slot == -1)
    {
        slot = slVRAMCacheFindFreeEntry();
        if (slot == VRAM_CACHE_ENTRY_COUNT)
            return requested;
    }

    switch (kind)
    {
        case ICON_KIND_COMMAND:
        case ICON_KIND_YES_NO:
            mnIconBuildCommandIconTiles(value, option, &slot, &tile, 1);
            break;
        case ICON_KIND_ITEM:
            mnItemIconLoadLayersIntoSlot(value,
                                         ICON_COUNT_ABOVE_ONE | ICON_EQUIPPED
                                             | ICON_BROKEN | ICON_CURSED,
                                         slot);
            break;
        case ICON_KIND_EQUIPMENT_ITEM:
            mnItemIconLoadLayersIntoSlot(
                value, ICON_COUNT_ABOVE_ONE | ICON_BROKEN | ICON_CURSED, slot);
            break;
        case ICON_KIND_ABILITY:
            mnAbilityBuildIconTiles(value, option, &slot, &tile, 1);
            break;
        case ICON_KIND_PATTERN:
            mnIconBuildMiscellaneousIconTiles(value, 0, slot);
            break;
    }

    return slot;
}

// Sets up a selection icon for an entry: its icon tiles (in its old slot when
// reuse is set), its name message and its sprite. kind must select a command,
// item or Psynergy with the matching base ID. Items and Psynergy are drawn over
// the icon base; the sprite is 16x16 at full size (Q_8_8(1)).
void mnSelectionMenuSetupIcon(Uint32          kind,
                              Sint32          base,
                              SELECTION_NODE *node,
                              Sint32          reuse)
{
    Sint32         cacheSlot;
    Sint32         tile;
    SELECTION_SPR *sprite;

    switch (kind)
    {
        case ICON_KIND_COMMAND:
        case ICON_KIND_YES_NO:
            if (reuse != 0)
                cacheSlot = node->slot;
            mnIconBuildCommandIconTiles(base, 0, &cacheSlot, &tile, reuse);
            node->msg = base + MsgCommandName;
            break;
        case ICON_KIND_ITEM:
            if (reuse != 0)
                cacheSlot = node->slot;
            mnIconBuildItemIconTiles(base, 1, &cacheSlot, &tile, reuse);
            node->msg = base + MsgItemName;
            break;
        case ICON_KIND_ABILITY:
            if (reuse != 0)
                cacheSlot = node->slot;
            mnAbilityBuildIconTiles(base, 1, &cacheSlot, &tile, reuse);
            node->msg = base + MsgAbilityName;
            break;
    }

    node->base       = base;
    node->slot       = cacheSlot;
    node->tile       = tile;
    node->kind       = kind;
    node->scale      = Q_8_8(1);
    node->scaleEnd   = Q_8_8(1);

    sprite           = &node->sprite;
    sprite->mode     = OBJ_MODE_NORMAL;
    sprite->colors   = OBJ_COLORS_16;
    sprite->mosaic   = 0;

    sprite->size     = SELECTION_SIZE_16X16;
    sprite->shape    = OBJ_SHAPE_SQUARE;
    sprite->palette  = 0;
    sprite->tile     = tile;
    sprite->priority = 0;
}

// Chooses the entry under the cursor: the other icons gather into it and
// vanish, and it joins the chosen icons at the top left.
Uint32 mnConfirmSelection(SELECTION_MENU_STATE *screen)
{
    SELECTION_NODE *node;
    SELECTION_NODE *other = NULL;
    Uint32          place = 0;
    Uint32          index;
    SELECTION_SPR  *sprite;

    index = screen->top + screen->cursorIndex;
    mnClearBattleHighlight(screen);
    mnSelectionMenuRedrawIcon(screen, screen->cursorIndex);
    screen->status = SELECTION_STATUS_SCROLLING;
    slSynch(1);
    screen->records[SELECTION_ARROW_LEFT].kind   = SELECTION_ARROW_HIDDEN;
    screen->records[SELECTION_ARROW_RIGHT].kind  = SELECTION_ARROW_HIDDEN;
    screen->records[SELECTION_RECORD_HAND].kind  = ICON_KIND_NONE;
    screen->records[SELECTION_RECORD_HAND].scale = 0;
    mnSelectionMenuFreeLargeIcon();
    node = screen->head;
    for (; node != NULL && screen->cursorIndex != place; place++)
    {
        node = node->next;
    }
    node->homeX = node->x;
    node->homeY = node->y;
    for (other = screen->head; other != NULL; other = other->next)
    {
        if (other != node)
        {
            other->targetX = node->x;
            other->dx      = (node->x - other->x) >> 1;
        }
    }
    slSynch(2);
    for (other = screen->head; other != NULL; other = other->next)
    {
        if (other != node)
        {
            slVRAMCacheFreeEntry(other->slot);
            other->kind = ICON_KIND_NONE;
        }
    }
    screen->head  = node;
    node->prev    = NULL;
    node->next    = NULL;
    node->targetX = 4;
    for (other = screen->path, place = 0; other != NULL; other = other->next)
    {
        node->targetX += SELECTION_ICON_SPACING;
        place++;
    }
    screen->pathTop[place]     = screen->top;
    screen->pathCursor[place]  = screen->cursorIndex;
    node->dx                   = (node->targetX - node->x) >> 1;
    screen->unread             = 0;
    screen->cursorIndex       |= SELECTION_CURSOR_RESET;
    slSynch(2);
    other =
        (SELECTION_NODE *)mnSelectionMenuFindFreeIcon(SELECTION_ICON_CHOSEN);
    other->kind     = node->kind;
    other->msg      = node->msg;
    other->base     = node->base;
    other->slot     = node->slot;
    other->tile     = node->tile;
    other->x        = node->x;
    other->y        = node->y;
    other->targetX  = other->x;
    other->targetY  = other->y;
    other->homeX    = node->homeX;
    other->homeY    = node->homeY;
    other->dx       = 0;
    other->dy       = 0;
    other->scale    = Q_8_8(1);
    other->scaleEnd = Q_8_8(1);
    sprite          = &other->sprite;
    sprite->mode    = OBJ_MODE_NORMAL;
    sprite->colors  = OBJ_COLORS_16;
    sprite->mosaic  = 0;
    sprite->size    = SELECTION_SIZE_16X16;
    sprite->shape   = OBJ_SHAPE_SQUARE;
    sprite->palette = 0;
    sprite->tile    = other->tile;
    node->kind      = ICON_KIND_NONE;
    screen->head    = NULL;
    if (screen->path != NULL)
    {
        node = screen->path;
        while (node->next != NULL)
            node = node->next;
        node->next  = other;
        other->prev = node;
        other->next = NULL;
    }
    else
    {
        screen->path = other;
        other->prev  = NULL;
        other->next  = NULL;
    }
    return index;
}

// Six empty functions, written ahead of the menu arrow's routines and told
// apart only by their place. The second, third and sixth fill entries of the
// window stub table (stubs.s) that nothing calls; nothing refers to the other
// three.
UNUSED void mnArrowNoOperation1(void)
{
}

void mnArrowNoOperation2(void)
{
}

void mnArrowNoOperation3(void)
{
}

UNUSED void mnArrowNoOperation4(void)
{
}

UNUSED void mnArrowNoOperation5(void)
{
}

void mnArrowNoOperation6(void)
{
}

// Sets up a sprite as the right-pointing arrow, in a free VRAM cache entry
// returned in *slot, which mnArrowRelease frees.
void mnArrowCreate(MENU_SPR *sprite, Sint32 *slot)
{
    const void *tiles     = MenuCursorActorTiles;
    Sint32      cacheSlot = slVRAMCacheFindFreeEntry();

    *slot                 = cacheSlot;
    sprite->oam.f.tile = slVRAMCacheLoad(cacheSlot, ARROW_PICTURE_BYTES, tiles);
    sprite->oam.f.mode = OBJ_MODE_NORMAL;
    sprite->oam.f.mosaic      = 0;
    sprite->oam.f.colors      = OBJ_COLORS_256;
    sprite->oam.f.affine      = OAM_AFFINE_OFF;
    sprite->oam.f.affineIndex = 0;
    sprite->oam.f.size        = 0;
    sprite->oam.f.shape       = OBJ_SHAPE_VERTICAL;
    sprite->oam.f.priority    = 0;
}

// Places an arrow sprite at screen pixel (x, y) and queues it for drawing this
// tick, at depth OAM_DEPTH_FRONT - 3; the caller calls it every tick it shows.
void mnArrowSetPos(MENU_SPR *sprite, Sint32 x, Sint32 y)
{
    sprite->oam.f.x = x;
    sprite->oam.f.y = y;
    slOAMAddSpriteAtDepth(sprite, OAM_DEPTH_FRONT - 3);
}

// Frees an arrow sprite's tile slot.
void mnArrowRelease(Sint32 slot)
{
    slVRAMCacheFreeEntry(slot);
}

// The large icon's zoom: it opens at this scale (in 8.8) and grows by as much
// each tick until six steps, when mnSelectionMenuDraw shows it at its own size.
#define LARGE_ICON_ZOOM_STEP 40

// Loads the large icon of the command under the cursor, zooming in: 32x32 in
// 256 colours (SELECTION_RECORD_LARGE_ICON), its scale growing by
// LARGE_ICON_ZOOM_STEP a tick. Other kinds of entry show none. The icon keeps
// its VRAM cache entry until mnSelectionMenuFreeLargeIcon.
void mnSelectionMenuLoadLargeIcon(void)
{
    SELECTION_MENU_STATE *state = RamHeapSlots->selectionMenu;
    SELECTION_NODE       *node  = mnSelectionMenuGetCursorNode(state);
    SELECTION_NODE       *largeIcon;
    ICON_TRANSFER        *buf;
    Uint8                *table;
    void                 *resource;
    Sint32                command;

    if (node->kind != ICON_KIND_COMMAND && node->kind != ICON_KIND_YES_NO)
        return;

    buf       = (ICON_TRANSFER *)slHeapSlotAllocate(HEAP_SLOT_ICON_TRANSFER,
                                              sizeof(ICON_TRANSFER));
    largeIcon = &state->records[SELECTION_RECORD_LARGE_ICON];
    command   = node->base;
    table     = slResourceGetTableEntry(RESOURCE_COMMAND_ICONS);
    {
        Uint8 **dest = &buf->encoded;
        resource     = table + ((Uint16 *)table)[node->base];
        *dest        = resource;
    }
    slDecompressByteLZ(resource, buf);

    if (largeIcon->kind == ICON_KIND_NONE)
        largeIcon->slot = slVRAMCacheFindFreeEntry();
    largeIcon->tile = slVRAMCacheLoad(largeIcon->slot, COMMAND_ICON_BYTES, buf);
    largeIcon->kind = ICON_KIND_COMMAND;
    largeIcon->base = command;
    largeIcon->scale     = LARGE_ICON_ZOOM_STEP;
    largeIcon->scaleStep = LARGE_ICON_ZOOM_STEP;
    largeIcon->scaleEnd  = 6 * LARGE_ICON_ZOOM_STEP;
    slHeapSlotRelease(HEAP_SLOT_ICON_TRANSFER);
}

// Frees the large icon's VRAM cache entry, if it holds one, and marks it empty.
void mnSelectionMenuFreeLargeIcon(void)
{
    SELECTION_NODE *largeIcon =
        &((SELECTION_MENU_STATE *)RamHeapSlots->selectionMenu)
             ->records[SELECTION_RECORD_LARGE_ICON];

    if (largeIcon->kind != ICON_KIND_NONE)
    {
        slVRAMCacheFreeEntry(largeIcon->slot);
        largeIcon->kind = ICON_KIND_NONE;
    }
}

// The field menu's row of commands (screens/icon_menu.c), which returns the one
// chosen.
Sint32 mnFieldMenuSelectCommand(Sint32);

// Runs the field menu until the player picks something that leaves it, and
// returns the chosen screen's result. Cancelling the menu returns an undefined
// value, the missing result of mnPartyStatusCloseWithMenu (0 under UBFIX); its
// one caller, fdEngineRun, ignores the result. Its case for command 0, which
// stores the cue tile ahead in the field state's examineMetatile, is
// unreachable.
Sint32 mnFieldMenuRun(void)
{
    Sint32       ret;
    Sint32       selection;
    FIELD_STATE *state;

    state     = RamHeapSlots->fieldState;
    selection = 0;

    for (;;)
    {
        mnPartyStatusOpenAndWait();
        selection = mnFieldMenuSelectCommand(selection);
#if FIX_FUNCTION_SIGNATURES
        // UB: the original reads the void return of mnPartyStatusCloseWithMenu,
        // called with no prototype in scope, as The Broken Seal's
        // mnFieldMenuRun does.
        mnPartyStatusCloseWithMenu();
        ret = 0;
#else
        ret = mnPartyStatusCloseWithMenu();
#endif

        // A screen left without a choice (-1, or nonzero from the Djinn screen)
        // opens the field menu again.
        switch (selection)
        {
            case 0:
                ret = fdActorGetCueMetatileAheadOfCurrentStub();
                if (ret == 0)
                    ret = METATILE_BEHAVIOR_WALL;
                state->examineMetatile = ret;
                break;
            case FIELD_MENU_PSYNERGY:
                ret = mnPsynergyMenuRunStub();
                if (ret == -1)
                    continue;
                break;
            case FIELD_MENU_DJINN:
                ret = mnDjinnMenuRunStub();
                if (ret != 0)
                    continue;
                break;
            case FIELD_MENU_ITEM:
                ret = mnItemMenuRunStub();
                if (ret == -1)
                    continue;
                break;
            case FIELD_MENU_STATUS:
                ret = mnStatusScreenRunStub();
                if (ret == -1)
                    continue;
                break;
            default: break;
        }
        break;
    }

    return ret;
}

// Opens the party status window, with its PP row, that shows with the field
// menu and waits a tick.
void mnPartyStatusOpenAndWait(void)
{
    mnPartyStatusCreateWindow(PARTY_STATUS_SHOW_PP);
    slSynch(1);
}

// Closes the party status window that shows with the field menu.
void mnPartyStatusCloseWithMenu(void)
{
    mnPartyStatusClose();
}

// Sets up an empty selection screen and waits a tick.
void mnSelectionMenuCreateEmpty(void)
{
    mnSelectionMenuCreate();
    mnSelectionMenuClear();
    slSynch(1);
}

// Runs a selection row with the cursor on entry initIndex, cancellable, and
// returns the entry chosen or -1.
Uint32 mnRunSelectionForValue(Uint32 initIndex)
{
    SELECTION_MENU_STATE *state = RamHeapSlots->selectionMenu;
    Uint32                result;

    state->cursorIndex = initIndex;
    state->locked      = 1;
    mnSelectionMenuBuildEntries(initIndex);
    mnSetupSelectionBothSides();
    mnSelectionMenuOpenNameWindow(ICON_KIND_NONE, 5);
    mnSelectionMenuStartDrawing();
    result = mnSelectionMenuRunWithSounds(SELECTION_CANCELLABLE);
    mnSelectionMenuClose();
    return result;
}
