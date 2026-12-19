// The selection screen: a row of icons along the bottom of the screen with the
// name of the one under the cursor in a window above it, arrows at its ends
// when the list runs past them, the icons already chosen gathered at the top
// left, and in battle the spinning cursor over the target. Also the field
// menu's loop, which runs the Psynergy, Djinn, Item and Status screens.

#include "window_internal.h"
#include "flags.h"
#include "resource_ids.h"
#include "sounds.h"
#include "battle/battle.h"
#include "battle/battle_side.h"
#include "battle/stubs.h"
#include "field/engine_stubs.h"
#include "field/map_grid.h"
#include "field/particle.h"
#include "game/stubs.h"
#include "graphics/graphics.h"
#include "menu/menu.h"
#include "menu/stubs.h"
#include "sound/stubs.h"
#include "text/msg_ids.h"
#include "window/menu_list.h"
#include "window/scales.h"
#include "window/select.h"

// Entries a selection row can list.
#define SELECTION_MENU_ENTRY_LIMIT 16

// Which selection icon records mnSelectionMenuFindFreeIcon looks in.
typedef enum SELECTION_ICON_GROUP
{
    SELECTION_ICON_ROW    = 0, // the seven icons of the row
    SELECTION_ICON_CHOSEN = 1  // the five icons already chosen; any nonzero
} SELECTION_ICON_GROUP;

// The selection row's icons stand 16 pixels apart.
#define SELECTION_ICON_SPACING   16
// The row shows five entries at a time, from its seven icon records; the icons
// chosen so far take five more.
#define SELECTION_ROW_SHOWN      5
#define SELECTION_ROW_RECORDS    7
#define SELECTION_CHOSEN_RECORDS 5

// The records of the arrows at the row's ends, before the row's
// (SELECTION_MENU_STATE.records): an arrow's kind is TRUE while it shows, and
// its base counts the ticks it stays nudged out after a scroll.
enum
{
    SELECTION_ARROW_LEFT  = 0,
    SELECTION_ARROW_RIGHT = 1,
};

// The flags the name window opens with, which mnWindowCreate keeps only
// WINDOW_FLAG_INSTANT of. A yes or no window opens with its kind,
// ICON_KIND_YES_NO, as its flags, which come to the same.
#define NAME_WINDOW_FLAGS          (WINDOW_FLAG_INSTANT | WINDOW_FLAG_UNREAD)

// SELECTION_MENU_STATE.verticalScroll as the screen is made: the row's icons
// drawn 32 pixels lower, below the bottom of the screen, and the cursor held
// still, until mnSelectionMenuClear readies the list.
#define SELECTION_ROW_HIDDEN       32

// SELECTION_MENU_STATE.locked as the screen is made and once a yes or no window
// has opened: nonzero keeps a yes or no row and its window at the bottom of the
// screen, as mnRunSelectionForValue's 1 does.
#define SELECTION_YES_NO_AT_BOTTOM 999

// The large icon's zoom: it opens at this scale (in 8.8) and grows by as much a
// tick up to six times it.
#define LARGE_ICON_ZOOM_STEP       40

// One frame of an end arrow's animation: an 8x16 sprite of 256 colours.
#define ARROW_FRAME_BYTES          (2 * TILE_SIZE_8BPP)
// One frame of the spinning cursor's animation: a 16x16 sprite of 256 colours.
#define CURSOR_FRAME_BYTES         (4 * TILE_SIZE_8BPP)

// Allocates and resets the selection screen: the row of icons the player picks
// from, with arrows at each end and the spinning cursor over the chosen target.
void mnSelectionMenuCreate(void)
{
    SELECTION_MENU_STATE *state;
    SELECTION_SPR        *visual;
    const Uint8          *table;
    Sint32                i;
    Uint16                clear = 0;

    state                 = slHeapSlotAllocateEWRAM(HEAP_SLOT_SELECTION_MENU,
                                    sizeof(SELECTION_MENU_STATE));
    state->head           = NULL;
    state->path           = NULL;
    state->window         = NULL;
    state->unread         = clear;
    state->top            = clear;
    // The first list starts from its first entry.
    state->cursorIndex    = SELECTION_CURSOR_RESET;
    state->verticalScroll = SELECTION_ROW_HIDDEN;
    state->count          = clear;
    state->locked         = SELECTION_YES_NO_AT_BOTTOM;
    for (i = 0; i != SELECTION_CHOSEN_RECORDS; i++)
    {
        state->records[i + SELECTION_RECORD_ROW].kind    = ICON_KIND_NONE;
        state->records[i + SELECTION_RECORD_CHOSEN].kind = ICON_KIND_NONE;
    }
    // The row has two icons more than the chosen ones; i is 5.
    state->records[i + SELECTION_RECORD_ROW].kind     = ICON_KIND_NONE;
    state->records[i + SELECTION_RECORD_ROW + 1].kind = ICON_KIND_NONE;
    state->records[SELECTION_ARROW_LEFT].kind         = FALSE;
    state->records[SELECTION_ARROW_RIGHT].kind        = FALSE;
    state->records[SELECTION_ARROW_LEFT].y            = 0;
    state->records[SELECTION_ARROW_RIGHT].y           = 0;
    table                                             = MenuAnimatedCursorTiles;
    state->records[SELECTION_RECORD_HAND].slot = slVRAMCacheFindFreeEntry();
    state->records[SELECTION_RECORD_HAND].tile = slVRAMCacheLoad(
        state->records[SELECTION_RECORD_HAND].slot, CURSOR_FRAME_BYTES, table);
    state->records[SELECTION_RECORD_HAND].kind       = 0;
    state->records[SELECTION_RECORD_HAND].scale      = 0;
    state->records[SELECTION_RECORD_LARGE_ICON].kind = ICON_KIND_NONE;
    visual           = &state->records[SELECTION_RECORD_HAND].sprite;
    visual->mode     = OBJ_MODE_NORMAL;
    visual->mosaic   = 0;
    visual->colors   = 1;
    visual->affine   = SPRITE_AFFINE_OFF;
    visual->matrix   = 0;
    visual->size     = 1;
    visual->shape    = SPRITE_SHAPE_SQUARE;
    visual->priority = 0;
}

// Empties the selection screen's list of entries. After an entry has been
// chosen (SELECTION_CURSOR_RESET), the next list starts again from its first
// entry.
void mnSelectionMenuClear(void)
{
    SELECTION_MENU_STATE *state;

    state         = SelectionMenuStateWork;
    state->head   = NULL;
    state->unread = 0;
    if (state->cursorIndex & SELECTION_CURSOR_RESET)
    {
        state->top         = 0;
        state->cursorIndex = 0;
    }
    state->verticalScroll = 0;
    state->count          = 0;
}

// Adds an entry (kind and id) to the selection screen's list, up to 16. The
// count starts at 0 when the screen is created or cleared.
void mnSelectionMenuAddEntry(Uint32 kind, Uint32 base)
{
    SELECTION_MENU_STATE *state      = SelectionMenuStateWork;
    Uint16                entryCount = state->count;

    if (entryCount != SELECTION_MENU_ENTRY_LIMIT)
    {
        state->kinds[entryCount] = kind;
        state->bases[entryCount] = base;
        state->count++;
    }
}

// Creates the row's icons for the five listed entries from the first shown
// (top) on, along the bottom of the screen.
void mnSelectionMenuBuildEntries(Uint32 unused)
{
    SELECTION_MENU_STATE *state = SelectionMenuStateWork;
    Uint32                count = state->count;
    Uint32                entryIndex;
    SELECTION_NODE       *prev = 0;
    SELECTION_NODE       *node;
    Sint32                rowPos = 0;

    for (entryIndex = state->top; entryIndex < count; entryIndex++)
    {
        Sint32 base = state->bases[entryIndex];
        Uint32 kind = state->kinds[entryIndex];

        node        = mnSelectionMenuFindFreeIcon(SELECTION_ICON_ROW);
        if (node == 0)
            break;
        mnSelectionMenuSetupIcon(kind, base, node, 0);
        if (state->head == 0)
        {
            state->head = node;
            node->prev  = 0;
        }
        else
        {
            prev->next = node;
            node->prev = prev;
        }
        node->next = 0;
        rowPos++;
        prev = node;
        if (rowPos == SELECTION_ROW_SHOWN)
            break;
    }

    // The row is centred on x 100, at y 140.
    state->baseX = 100 - rowPos * SELECTION_ICON_SPACING / 2;
    state->baseY = 140;
    // rowPos, the row's icon count, now steps an icon's spacing.
    for (prev = state->head, rowPos = 0; prev != 0; prev = prev->next)
    {
        Sint32 x = state->baseX + rowPos;
        Sint32 y;

        prev->x       = x;
        y             = state->baseY;
        prev->y       = y;
        prev->targetX = x;
        prev->targetY = y;
        // While locked is 0 a yes or no row sits at the top of the screen.
        if (prev->kind == ICON_KIND_YES_NO && state->locked == 0)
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

// An empty function, reached only through a bare entry of the window stub table
// (window/stubs.s).
void mnSelectionMenuReservedNoOperation(void)
{
}

// Returns a free selection icon record of `kind` (SELECTION_ICON_GROUP), or
// NULL.
SELECTION_NODE *mnSelectionMenuFindFreeIcon(Sint32 kind)
{
    SELECTION_MENU_STATE *state = SelectionMenuStateWork;
    Sint32                i;

    if (kind != SELECTION_ICON_ROW)
    {
        for (i = 0; i != SELECTION_CHOSEN_RECORDS; i++)
        {
            if (state->records[i + SELECTION_RECORD_CHOSEN].kind
                == ICON_KIND_NONE)
                return &state->records[i + SELECTION_RECORD_CHOSEN];
        }
    }
    else
    {
        for (i = 0; i != SELECTION_ROW_RECORDS; i++)
        {
            if (state->records[i + SELECTION_RECORD_ROW].kind == ICON_KIND_NONE)
                return &state->records[i + SELECTION_RECORD_ROW];
        }
    }
    return NULL;
}

// Starts drawing the selection screen each tick, in the tick pass
// (EVENT_PASS_TICK).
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
// the spinning cursor.
void mnSelectionMenuDraw(void)
{
    SELECTION_MENU_STATE *state = SelectionMenuStateWork;
    SELECTION_SPR *cursorSprite = &state->records[SELECTION_RECORD_HAND].sprite;
    SELECTION_NODE *cursor      = &state->records[SELECTION_RECORD_HAND];
    SELECTION_NODE *largeIcon   = &state->records[SELECTION_RECORD_LARGE_ICON];
    SELECTION_NODE *node;
    SELECTION_SPR  *sprite;
    SELECTION_SPR  *largeSprite;
    Sint32          entryIndex = 0;
    Sint32          depth;
    Sint32          axisStep;
    SCREEN_POINT    pos;

    node = state->head;
    // Move and queue the visible row before drawing its overlays.
    while (node != 0)
    {
        sprite         = &node->sprite;
        sprite->affine = SPRITE_AFFINE_OFF;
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
                    node->x += node->dx;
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
                    node->x += node->dx;
                }
            }
            sprite->x = node->x;
        }
        else if (entryIndex == state->cursorIndex)
        {
            depth = OAM_DEPTH_WINDOW + 1;
            if (cursor->kind != ICON_KIND_NONE)
            {
                if (btMotionProjectScaledPosStub(node->base,
                                                 fdScreenPointCoordinates(&pos))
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
            if (gmFlagGetStub(FLAG_IN_BATTLE) != 0)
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
            slOAMAddSpriteAtDepth(sprite, depth);
        }
        node = node->next;
        entryIndex++;
    }
    // The large icon over the entry under the cursor.
    if (largeIcon->kind != ICON_KIND_NONE)
    {
        node                  = mnSelectionMenuGetCursorNode(state);
        largeSprite           = &largeIcon->sprite;
        largeSprite->mode     = OBJ_MODE_NORMAL;
        largeSprite->affine   = SPRITE_AFFINE_OFF;
        largeSprite->matrix   = 0;
        largeSprite->mosaic   = 0;
        largeSprite->colors   = 1;
        largeSprite->size     = 2;
        largeSprite->shape    = SPRITE_SHAPE_SQUARE;
        largeSprite->priority = 0;
        largeSprite->tile     = largeIcon->tile;
        // A 32x32 sprite (size 2) over the icon, bobbing by half the cursor's
        // bob; while it zooms in, the double-size area moves it 16 up and left,
        // wrapped as the 9-bit x and the 8-bit y wrap.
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
            largeSprite->affine  = SPRITE_AFFINE_DOUBLE_SIZE;
            largeSprite->x      += (Uint16)-16;
            largeSprite->y      += (Uint8)-16;
            largeIcon->scale    += largeIcon->scaleStep;
        }
        if (gmFlagGetStub(FLAG_IN_BATTLE) != 0)
        {
            largeSprite->mode = OBJ_MODE_SEMI_TRANSPARENT;
        }
        slOAMAddSpriteAtDepth(largeSprite, OAM_DEPTH_WINDOW + 8);
    }
    mnSelectionMenuDrawArrow(state, 0);
    mnSelectionMenuDrawArrow(state, 1);
    // Chosen entries gather at the top-left independently of the scrolling row.
    node = state->path;
    while (node != 0)
    {
        sprite = &node->sprite;
        if (node->x != node->targetX)
        {
            node->x += node->dx;
        }
        if (node->y != node->targetY)
        {
            node->y += node->dy;
        }
        sprite->x = node->x;
        sprite->y = node->y;
        if (node->scale != node->scaleEnd)
        {
            node->scale             += node->scaleStep;
            state->transform.scaleX  = node->scale;
            state->transform.scaleY  = node->scale;
            state->transform.angle   = 0;
            sprite->matrix =
                slOAMMatrixAllocateFromTransform(&state->transform);
            sprite->affine  = SPRITE_AFFINE_DOUBLE_SIZE;
            sprite->x      += (Uint16)-8;
            sprite->y      += (Uint8)-8;
        }
        else
        {
            sprite->affine = SPRITE_AFFINE_OFF;
            sprite->matrix = 0;
        }
        if (gmFlagGetStub(FLAG_IN_BATTLE) != 0)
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
        slOAMAddSpriteAtDepth(sprite, OAM_DEPTH_WINDOW);
        node = node->next;
    }
    // Point at the selected battle target, smoothing each axis separately: the
    // cursor covers half the distance left each tick.
    if (cursor->kind != ICON_KIND_NONE)
    {
        // The cursor's picture: the first 16 of its turn, each shown for 4
        // frames.
        entryIndex = (Sint32)MenuAnimatedCursorTiles;
        {
            void *src = (void *)(entryIndex + (((FrameCount >> 2) & 15) << 8));

            cursorSprite->tile =
                slVRAMCacheLoad(cursor->slot, CURSOR_FRAME_BYTES, src);
        }
        if (cursor->targetX != cursor->x)
        {
            axisStep = (cursor->targetX - cursor->x) >> 1;
            if (axisStep != 0)
            {
                cursor->x += axisStep;
            }
            else
            {
                cursor->x = cursor->targetX;
            }
        }
        if (cursor->targetY != cursor->y)
        {
            if ((axisStep = (cursor->targetY - cursor->y) >> 1) != 0)
            {
                cursor->y += axisStep;
            }
            else
            {
                cursor->y = cursor->targetY;
            }
        }
        cursorSprite->y =
            cursor->y + MenuCursorBobOffsets[(FrameCount >> 2) & 15] - 32;
        cursorSprite->x = cursor->x - 4;
        if (gmFlagGetStub(FLAG_IN_BATTLE) != 0)
        {
            if (state->records[SELECTION_RECORD_HAND].kind == ICON_KIND_COMMAND)
            {
                cursorSprite->mode = OBJ_MODE_SEMI_TRANSPARENT;
            }
            else
            {
                cursorSprite->mode = OBJ_MODE_NORMAL;
            }
        }
        slOAMAddSpriteAtDepth(cursorSprite, OAM_DEPTH_WINDOW + 8);
    }
    state->status += 1;
}

// Draws the selection screen's left (index 0) or right (1) arrow, nudged
// outwards while it flashes after a scroll: the record's base holds the ticks
// left of the nudge (8 after each scroll) and is the nudge in pixels.
void mnSelectionMenuDrawArrow(SELECTION_MENU_STATE *state, Sint32 side)
{
    Uint32         animationStep = (FrameCount >> 2) & 7;
    SELECTION_SPR *arrow;
    const Uint8   *arrowTiles;
    const Uint8   *tmp;

    if (state->records[side].kind == ICON_KIND_NONE)
        return;
    arrow    = &state->records[side].sprite;
    arrow->x = state->records[side].x;
    arrow->y = state->records[side].y;
    if (side != 0)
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
    tmp = arrowTiles + animationStep * ARROW_FRAME_BYTES;
    arrow->tile =
        slVRAMCacheLoad(state->records[side].slot, ARROW_FRAME_BYTES, tmp);
    if (gmFlagGetStub(FLAG_IN_BATTLE))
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

// Opens or refits the name window above the selection row, `nameWidth` tiles
// inside (0 keeps an open window's width), and writes the name of the icon
// under the cursor, or for an empty list of `kind` "You don't know it."
// (ICON_KIND_ABILITY) or "You don't have it." (ICON_KIND_ITEM).
void mnSelectionMenuOpenNameWindow(Sint32 kind, Uint32 nameWidth)
{
    SELECTION_MENU_STATE *state;
    SELECTION_NODE       *node;
    WINDOW              **slot;
    WINDOW               *window;

    state  = SelectionMenuStateWork;
    node   = mnSelectionMenuGetCursorNode(state);
    slot   = &state->window;
    window = *slot;
    if (window == 0)
    {
        // A yes or no window, 5 by 3 tiles, from column 17 at the bottom, or
        // the top while locked is 0.
        if (kind == ICON_KIND_YES_NO)
        {
            if (state->locked != 0)
            {
                *slot = mnWindowCreate(17, 17, 5, 3, kind);
            }
            else
            {
                *slot = mnWindowCreate(17, 0, 5, 3, kind);
            }
            state->verticalScroll = 0;
            state->locked         = SELECTION_YES_NO_AT_BOTTOM;
        }
        else
        {
            *slot = mnWindowCreate(19 + ((9 - nameWidth) >> 1),
                                   17,
                                   nameWidth + 2,
                                   3,
                                   NAME_WINDOW_FLAGS);
        }
        mnWindowSpritePrepareForRedraw(state->window);
    }
    else
    {
        if (nameWidth != 0 && window->width != nameWidth + 2)
        {
            mnWindowClose(window, WINDOW_FLAG_INSTANT);
            *slot = mnWindowCreate(19 + ((9 - nameWidth) >> 1),
                                   17,
                                   nameWidth + 2,
                                   3,
                                   NAME_WINDOW_FLAGS);
        }
        mnWindowSpritePrepareForRedraw(state->window);
    }
    if (state->count != 0)
    {
        mnTextDrawMessageAsTiles(node->msg, state->window, 0, 0);
    }
    else
    {
        switch (kind)
        {
            case ICON_KIND_ABILITY:
                mnTextDrawMessageAsTiles(
                    MsgAbilityNotKnown, state->window, 0, 0);
                break;
            case ICON_KIND_ITEM:
                mnTextDrawMessageAsTiles(MsgItemNotHeld, state->window, 0, 0);
                break;
        }
    }
}

// Closes the selection screen and frees its icons, tiles and state block.
void mnSelectionMenuClose(void)
{
    SELECTION_MENU_STATE *state = SelectionMenuStateWork;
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
    // An arrow's y is nonzero once mnSelectionMenuSetupArrow has given it a
    // slot; the two are set up together, so the left arrow's stands for both.
    if (state->records[SELECTION_ARROW_LEFT].y != 0)
    {
        slVRAMCacheFreeEntry(state->records[SELECTION_ARROW_LEFT].slot);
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
    SELECTION_MENU_STATE *state = SelectionMenuStateWork;
    SELECTION_NODE       *node;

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
    SELECTION_MENU_STATE *state;

    state = SelectionMenuStateWork;
    mnSelectionMenuSetupArrow(state, 0);
    mnSelectionMenuSetupArrow(state, 1);
}

// Sets up the left (index 0) or right (1) arrow of the selection row, shown
// when there are entries beyond that end.
void mnSelectionMenuSetupArrow(SELECTION_MENU_STATE *state, Sint32 side)
{
    SELECTION_SPR *arrow      = &state->records[side].sprite;
    const Uint8   *arrowTiles = 0;
    Uint32         count;

    state->records[side].kind = FALSE;
    if (side != 0)
    {
        const Uint8 *right = MenuCursorActorTiles;

        count              = state->count;
        if (state->top != 0)
            count -= state->top;
        if (count > SELECTION_ROW_SHOWN)
        {
            state->records[side].kind = TRUE;
            count                     = SELECTION_ROW_SHOWN;
        }
        arrowTiles = right;
        // Just past the last of the at most five icons shown.
        state->records[SELECTION_ARROW_RIGHT].x =
            state->baseX + SELECTION_ICON_SPACING * (count - 1) + 17;
    }
    else
    {
        arrowTiles                             = MenuCursorLeftActorTiles;
        state->records[SELECTION_ARROW_LEFT].x = state->baseX - 9;
        if (state->top != 0)
            state->records[SELECTION_ARROW_LEFT].kind = TRUE;
    }
    if (state->records[side].y == 0)
    {
        state->records[side].slot = slVRAMCacheFindFreeEntry();
        state->records[side].tile = slVRAMCacheLoad(
            state->records[side].slot, ARROW_FRAME_BYTES, arrowTiles);
        state->records[side].y    = state->baseY;
        state->records[side].base = 0;
        arrow->mode               = OBJ_MODE_NORMAL;
        arrow->mosaic             = 0;
        arrow->colors             = 1;
        arrow->affine             = SPRITE_AFFINE_OFF;
        arrow->matrix             = 0;
        arrow->size               = 0;
        arrow->shape              = SPRITE_SHAPE_TALL;
        arrow->priority           = 0;
    }
}

// Returns the row icon under the cursor, cursorIndex counting from the first
// icon shown (head), not from the list's first entry.
SELECTION_NODE *mnSelectionMenuGetCursorNode(SELECTION_MENU_STATE *state)
{
    SELECTION_NODE *node = state->head;
    Sint32          i;

    for (i = 0; i != state->cursorIndex; ++i)
    {
        node = node->next;
    }
    return node;
}

// The selection row's mode that only B leaves: the cursor stays and A chooses
// nothing.
#define SELECTION_FIXED            999

// The selection row's status while it scrolls, and once it shows. Each tick
// drawn adds 1 to it, and nothing reads it.
#define SELECTION_STATUS_SCROLLING 33
#define SELECTION_STATUS_SHOWN     1

// The row's last place, the fifth: the cursor stepping onto it with more
// entries to come scrolls the row instead.
#define SELECTION_LAST_PLACE       4
#define ARROW_SCROLL_TICKS         8

// Runs the selection row until the player chooses (the chosen entry's index)
// or, when mode allows it, cancels with B (-1).
Sint32 mnSelectionMenuRun(Sint32 mode)
{
    SELECTION_MENU_STATE *state = SelectionMenuStateWork;

    mnSelectionMenuHighlightIcon(state, 0);
    for (;;)
    {
        slSynch(1);
        // No input while the row is pushed down.
        if (state->verticalScroll != 0)
        {
            continue;
        }
        if (mode != SELECTION_FIXED)
        {
            if (PerRepeat & KEY_RIGHT)
            {
                mnSelectionMenuStepRight(state);
            }
            else if (PerRepeat & KEY_LEFT)
            {
                mnSelectionMenuStepLeft(state);
            }
            else if (PerPush & KEY_A)
            {
                return mnConfirmSelection(state);
            }
        }
        if (mode != 0 && (PerPush & KEY_B))
        {
            return -1;
        }
    }
}

// mnSelectionMenuRun with the menu's sounds: the cursor's move, a confirm, and
// on a yes or no row a cancel for no; B, when mode allows it, cancels with its
// sound.
Uint32 mnSelectionMenuRunWithSounds(Uint32 mode)
{
    SELECTION_MENU_STATE *state = SelectionMenuStateWork;
    Uint32                result;

    for (;;)
    {
        slSynch(1);
        if (state->verticalScroll != 0)
        {
            continue;
        }

        if (mode != SELECTION_FIXED)
        {
            if (PerRepeat & KEY_RIGHT)
            {
                slSoundPlayStub(SE_MENU_CURSOR_MOVE);
                mnSelectionMenuStepRight(state);
            }
            else if (PerRepeat & KEY_LEFT)
            {
                slSoundPlayStub(SE_MENU_CURSOR_MOVE);
                mnSelectionMenuStepLeft(state);
            }

            if (PerPush & KEY_A)
            {
                // On a yes or no row, entry 0 (yes) sounds as a confirm and the
                // other as a cancel.
                result = state->top + state->cursorIndex;
                if (state->head->kind == ICON_KIND_YES_NO)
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

        if (mode != 0 && (PerPush & KEY_B))
        {
            slSoundPlayStub(SE_MENU_CANCEL);
            return -1;
        }
    }
}

// Moves the cursor one entry right, scrolling the row at its fourth place. This
// variant stops at the end; mnSelectionMenuStepRight also wraps around.
UNUSED void mnMoveSelectionForward(SELECTION_MENU_STATE *state)
{
    Uint32 nextEntry = state->top + state->cursorIndex + 1;

    if (nextEntry == state->count)
    {
        return;
    }
    mnSelectionMenuRedrawIcon(state, state->cursorIndex);
    state->status = SELECTION_STATUS_SCROLLING;
    slSynch(1);
    state->cursorIndex++;
    if (state->cursorIndex == SELECTION_LAST_PLACE
        && nextEntry + 1 < state->count)
    {
        state->cursorIndex--;
        state->records[SELECTION_ARROW_RIGHT].base = ARROW_SCROLL_TICKS;
        state->top++;
        mnSelectionMenuScroll(state, TRUE);
        if (state->top + state->cursorIndex + 2 == state->count)
        {
            state->records[SELECTION_ARROW_RIGHT].kind = FALSE;
        }
        state->records[SELECTION_ARROW_LEFT].kind = TRUE;
    }
    state->status = SELECTION_STATUS_SHOWN;
    mnSelectionMenuHighlightIcon(state, state->cursorIndex);
    slSynch(1);
    mnSelectionMenuOpenNameWindow(state->head->kind, 0);
    slSynch(1);
}

// Moves the cursor one entry left, scrolling the row at its second place. This
// variant stops at the beginning; mnSelectionMenuStepLeft also wraps around.
UNUSED void mnMoveSelectionBackward(SELECTION_MENU_STATE *state)
{
    Uint32 cursorIndex;

    if (state->top == 0 && state->cursorIndex == 0)
    {
        return;
    }
    mnSelectionMenuRedrawIcon(state, state->cursorIndex);
    state->status = SELECTION_STATUS_SCROLLING;
    slSynch(1);
    cursorIndex = state->cursorIndex;
    if (cursorIndex == 1 && state->top != 0)
    {
        state->records[SELECTION_ARROW_LEFT].base = ARROW_SCROLL_TICKS;
        state->top--;
        mnSelectionMenuScroll(state, FALSE);
        if (state->top == 0)
        {
            state->records[SELECTION_ARROW_LEFT].kind = FALSE;
        }
        state->records[SELECTION_ARROW_RIGHT].kind = cursorIndex;
    }
    else
    {
        state->cursorIndex--;
    }
    state->status = SELECTION_STATUS_SHOWN;
    mnSelectionMenuHighlightIcon(state, state->cursorIndex);
    slSynch(1);
    mnSelectionMenuOpenNameWindow(state->head->kind, 0);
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
    // With more entries than the five shown, stepping past the last gathers the
    // icons at the row's start (12 pixels a tick), refills them from the first
    // entry and fans them out again; stepping onto the fifth place with more to
    // come scrolls the row instead, the cursor staying on the fourth.
    if (state->count > SELECTION_ROW_SHOWN)
    {
        end = state->top + state->cursorIndex;
        if (end == state->count)
        {
            node                                      = state->head;
            state->records[SELECTION_ARROW_LEFT].kind = FALSE;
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
            state->records[SELECTION_ARROW_RIGHT].kind = TRUE;
        }
        else if (state->cursorIndex == SELECTION_LAST_PLACE
                 && end + 1 < state->count)
        {
            state->cursorIndex--;
            state->records[SELECTION_ARROW_RIGHT].base = ARROW_SCROLL_TICKS;
            state->top++;
            mnSelectionMenuScroll(state, TRUE);
            if (state->top + state->cursorIndex + 2 == state->count)
                state->records[SELECTION_ARROW_RIGHT].kind = FALSE;
            state->records[SELECTION_ARROW_LEFT].kind = TRUE;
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
    // As mnSelectionMenuStepRight, mirrored: from the second place with entries
    // before it the row scrolls back; from the first entry the icons gather at
    // the row's last place (12 pixels a tick), refill from the last five
    // entries and fan out again, with the cursor on the last.
    if (state->count > SELECTION_ROW_SHOWN)
    {
        if ((state->cursorIndex | state->top) != 0)
        {
            if (state->cursorIndex == 1 && state->top != 0)
            {
                state->records[SELECTION_ARROW_LEFT].base = ARROW_SCROLL_TICKS;
                state->top--;
                mnSelectionMenuScroll(state, FALSE);
                if (state->top == 0)
                    state->records[SELECTION_ARROW_LEFT].kind = FALSE;
                state->records[SELECTION_ARROW_RIGHT].kind = TRUE;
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
            while (i != state->count - SELECTION_ROW_SHOWN)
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
            state->records[SELECTION_ARROW_LEFT].kind = TRUE;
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
        Uint32 command = node->msg - MsgCommandName;

        slot           = node->slot;
        mnIconBuildCommandIconTiles(
            command, ICON_FRAME_COMMAND, &slot, &tile, 1);
    }
}

// Redraws the command icon at row place rowIndex and loads its large icon.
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
        Uint32 command = node->msg - MsgCommandName;

        slot           = node->slot;
        mnIconBuildCommandIconTiles(
            command, ICON_FRAME_COMMAND, &slot, &tile, 1);
        mnSelectionMenuLoadLargeIcon();
    }
}

// Stops the battle engine's highlight of units as an entry is chosen
// (mnConfirmSelection). The unit list is set only at its end, which
// HIGHLIGHT_OFF never reads.
void mnClearBattleHighlight(SELECTION_MENU_STATE *state)
{
    Uint16          data[6];
    SELECTION_NODE *node  = state->head;
    Sint32          count = 0;

    while (node != 0)
    {
        node = node->next;
        count++;
    }
    data[count] = BATTLE_UNIT_LIST_END;
    btHighlightSetModesStub(data, HIGHLIGHT_OFF);
}

// Scrolls the row one entry: forward brings an icon in from the right as the
// leftmost shrinks away, and back the reverse; waits until it has moved.
void mnSelectionMenuScroll(SELECTION_MENU_STATE *state, Sint32 forward)
{
    SELECTION_NODE *node;
    SELECTION_NODE *last;
    SELECTION_NODE *first;
    Sint32          base;
    Sint32          kind;
    Uint32          entryIndex;
    Sint32          rowX;
    Sint32          rowY;

    if (forward != 0)
    {
        entryIndex = state->top + SELECTION_LAST_PLACE;
        base       = state->bases[entryIndex];
        kind       = state->kinds[entryIndex];
        node       = mnSelectionMenuFindFreeIcon(SELECTION_ICON_ROW);
        if (node == NULL)
            return;
        mnSelectionMenuSetupIcon(kind, base, node, 0);
        rowX    = state->baseX;
        node->x = rowX + (SELECTION_LAST_PLACE + 1) * SELECTION_ICON_SPACING;
        rowY    = state->baseY;
        node->targetX   = rowX + SELECTION_LAST_PLACE * SELECTION_ICON_SPACING;
        node->y         = rowY;
        node->targetY   = rowY;
        node->scaleStep = Q_8_8(1) / 8;
        node->scale     = Q_8_8(1) / 8;
        node->scaleEnd  = Q_8_8(1);
        node->dx        = -2;
        last            = node;
        node            = state->head;
        node->scaleStep = -Q_8_8(1) / 8;
        node->scaleEnd  = 0;
        for (;;)
        {
            node->targetX = node->x - SELECTION_ICON_SPACING;
            node->dx      = -2;
            if (node->next == NULL)
                break;
            node = node->next;
        }
        node->next = last;
        last->next = NULL;
        last->prev = node;
        node       = state->head;
        do
        {
            slSynch(1);
        } while (node->scale != 0);
        state->head = node->next;
        slVRAMCacheFreeEntry(node->slot);
        node->kind = ICON_KIND_NONE;
        node       = node->next;
        node->prev = NULL;
    }
    else
    {
        entryIndex = state->top;
        base       = state->bases[entryIndex];
        kind       = state->kinds[entryIndex];
        node       = mnSelectionMenuFindFreeIcon(SELECTION_ICON_ROW);
        if (node == NULL)
            return;
        mnSelectionMenuSetupIcon(kind, base, node, 0);
        node->x         = state->baseX - SELECTION_ICON_SPACING;
        node->y         = state->baseY;
        node->targetY   = node->y;
        node->dx        = 2;
        node->scale     = Q_8_8(1) / 8;
        node->scaleStep = Q_8_8(1) / 8;
        node->targetX   = node->x + SELECTION_ICON_SPACING;
        node->scaleEnd  = Q_8_8(1);
        first           = node;
        node            = state->head;
        node->prev      = first;
        first->next     = node;
        first->prev     = NULL;
        state->head     = first;
        node            = first;
        for (;;)
        {
            node->targetX = node->x + SELECTION_ICON_SPACING;
            node->dx      = 2;
            if (node->next == NULL)
                break;
            node = node->next;
        }
        node->scaleEnd  = 0;
        node->scaleStep = -Q_8_8(1) / 8;
        node            = state->head;
        do
        {
            slSynch(1);
        } while (node->scale != Q_8_8(1));
        while (node->next != NULL)
            node = node->next;
        slVRAMCacheFreeEntry(node->slot);
        node->kind       = ICON_KIND_NONE;
        node->prev->next = NULL;
    }
}

// Loads the icon of `entry`, of `kind` (ICON_KIND_COMMAND, ICON_KIND_YES_NO,
// ICON_KIND_ITEM, ICON_KIND_ABILITY or ICON_KIND_TABLE_ENTRY), into a free
// sprite tile slot and returns it, or -1.
Sint32 mnSelectionIconLoad(Sint32 kind, Sint32 entry)
{
    Sint32 output;
    Sint32 result = -1;

    switch (kind)
    {
        case ICON_KIND_COMMAND:
        case ICON_KIND_YES_NO:
            mnIconBuildCommandIconTiles(
                entry, ICON_FRAME_COMMAND, &result, &output, 0);
            break;
        case ICON_KIND_ITEM:
            result = slVRAMCacheFindFreeEntry();
            if (result == VRAM_CACHE_ENTRY_COUNT)
                return -1;
            mnItemIconLoadLayersIntoSlot(entry,
                                         ICON_COUNT_ABOVE_ONE | ICON_EQUIPPED
                                             | ICON_BROKEN,
                                         result);
            break;
        case ICON_KIND_TABLE_ENTRY:
            result = slVRAMCacheFindFreeEntry();
            if (result == VRAM_CACHE_ENTRY_COUNT)
                return -1;
            mnTitleLoadFirstTile(entry, 0, result);
            break;
        case ICON_KIND_ABILITY:
            mnAbilityBuildIconTiles(entry, 1, &result, &output, 0);
            break;
    }
    return result;
}

// Loads the icon of `entry`, of `kind` (ICON_KIND), into sprite tile slot
// `slot` (a free one when -1), over the frame or base `baseIcon` where the kind
// takes one, and returns the slot, or -1 when none was free.
Sint32 mnSelectionIconLoadIntoSlot(Sint32 kind,
                                   Sint32 entry,
                                   Sint32 slot,
                                   Sint32 baseIcon)
{
    Sint32 output;
    Sint32 original = slot;

    if (slot == -1)
    {
        slot = slVRAMCacheFindFreeEntry();
        if (slot == VRAM_CACHE_ENTRY_COUNT)
            return original;
    }

    switch (kind)
    {
        case ICON_KIND_COMMAND:
        case ICON_KIND_YES_NO:
            mnIconBuildCommandIconTiles(entry, baseIcon, &slot, &output, 1);
            break;
        case ICON_KIND_ITEM:
            mnItemIconLoadLayersIntoSlot(entry,
                                         ICON_COUNT_ABOVE_ONE | ICON_EQUIPPED
                                             | ICON_BROKEN | ICON_CURSED,
                                         slot);
            break;
        case ICON_KIND_EQUIPMENT_ITEM:
            mnItemIconLoadLayersIntoSlot(
                entry, ICON_COUNT_ABOVE_ONE | ICON_BROKEN | ICON_CURSED, slot);
            break;
        case ICON_KIND_ABILITY:
            mnAbilityBuildIconTiles(entry, baseIcon, &slot, &output, 1);
            break;
        case ICON_KIND_PATTERN:
            mnIconBuildMiscellaneousIconTiles(entry, 0, slot);
            break;
        case ICON_KIND_TABLE_ENTRY: mnTitleLoadFirstTile(entry, 0, slot); break;
    }

    return slot;
}

// Sets up a selection icon for an entry: its icon tiles (in its old slot when
// reuse is set), its name message and its sprite. kind must select a command,
// item or Psynergy with the matching base ID.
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
            mnIconBuildCommandIconTiles(
                base, ICON_FRAME_COMMAND, &cacheSlot, &tile, reuse);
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
    sprite->colors   = 0;
    sprite->mosaic   = 0;

    sprite->size     = 1;
    sprite->shape    = SPRITE_SHAPE_SQUARE;
    sprite->palette  = 0;
    sprite->tile     = tile;
    sprite->priority = 0;
}

// Chooses the entry under the cursor: the other icons gather into it and
// vanish, and it joins the chosen icons at the top left.
Uint32 mnConfirmSelection(SELECTION_MENU_STATE *state)
{
    SELECTION_NODE *node;
    SELECTION_NODE *other     = NULL;
    Uint32          nodeIndex = 0;
    Uint32          chosenIndex;
    SELECTION_SPR  *sprite;

    chosenIndex = state->top + state->cursorIndex;
    mnClearBattleHighlight(state);
    mnSelectionMenuRedrawIcon(state, state->cursorIndex);
    state->status = SELECTION_STATUS_SCROLLING;
    slSynch(1);
    state->records[SELECTION_ARROW_LEFT].kind   = FALSE;
    state->records[SELECTION_ARROW_RIGHT].kind  = FALSE;
    state->records[SELECTION_RECORD_HAND].kind  = 0;
    state->records[SELECTION_RECORD_HAND].scale = 0;
    mnSelectionMenuFreeLargeIcon();
    node = state->head;
    for (; node != NULL && state->cursorIndex != nodeIndex; nodeIndex++)
    {
        node = node->next;
    }
    node->homeX = node->x;
    node->homeY = node->y;
    // The others slide halfway in each of two ticks, then vanish.
    for (other = state->head; other != NULL; other = other->next)
    {
        if (other != node)
        {
            other->targetX = node->x;
            other->dx      = (node->x - other->x) >> 1;
        }
    }
    slSynch(2);
    for (other = state->head; other != NULL; other = other->next)
    {
        if (other != node)
        {
            slVRAMCacheFreeEntry(other->slot);
            other->kind = ICON_KIND_NONE;
        }
    }
    state->head   = node;
    node->prev    = NULL;
    node->next    = NULL;
    // The chosen icons line up from x 4, 16 pixels apart; the new one goes
    // after the last, reaching its place over two ticks, and its record moves
    // to the chosen list.
    node->targetX = 4;
    for (other = state->path, nodeIndex = 0; other != NULL; other = other->next)
    {
        node->targetX += SELECTION_ICON_SPACING;
        nodeIndex++;
    }
    state->pathTop[nodeIndex]     = state->top;
    state->pathCursor[nodeIndex]  = state->cursorIndex;
    node->dx                      = (node->targetX - node->x) >> 1;
    state->unread                 = 0;
    state->cursorIndex           |= SELECTION_CURSOR_RESET;
    slSynch(2);
    other           = mnSelectionMenuFindFreeIcon(SELECTION_ICON_CHOSEN);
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
    sprite->colors  = 0;
    sprite->mosaic  = 0;
    sprite->size    = 1;
    sprite->shape   = SPRITE_SHAPE_SQUARE;
    sprite->palette = 0;
    sprite->tile    = other->tile;
    node->kind      = ICON_KIND_NONE;
    state->head     = NULL;
    if (state->path != NULL)
    {
        node = state->path;
        while (node->next != NULL)
            node = node->next;
        node->next  = other;
        other->prev = node;
        other->next = NULL;
    }
    else
    {
        state->path = other;
        other->prev = NULL;
        other->next = NULL;
    }
    return chosenIndex;
}

// Six empty functions, written ahead of the arrow's own routines. The second,
// third and sixth have entries in the window stub table (window/stubs.s) and no
// caller by name; nothing reaches the other three.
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

// Sets up a sprite as the right-pointing arrow, in a free tile slot (returned
// in *slot).
void mnArrowCreate(MENU_SPR *sprite, Sint32 *slot)
{
    const void *data      = MenuCursorActorTiles;
    Sint32      cacheSlot = slVRAMCacheFindFreeEntry();

    *slot                 = cacheSlot;
    sprite->oam.f.tile    = slVRAMCacheLoad(cacheSlot, ARROW_FRAME_BYTES, data);
    sprite->oam.f.mode    = OBJ_MODE_NORMAL;
    sprite->oam.f.mosaic  = 0;
    sprite->oam.f.colors  = 1;
    sprite->oam.f.affine  = SPRITE_AFFINE_OFF;
    sprite->oam.f.affineIndex = 0;
    sprite->oam.f.size        = 0;
    sprite->oam.f.shape       = SPRITE_SHAPE_TALL;
    sprite->oam.f.priority    = 0;
}

// Places an arrow sprite at screen pixel (x, y) and queues it for drawing this
// tick, at depth slot 252; the caller calls it every tick it shows.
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

// Loads the large icon of the command under the cursor, zooming in: 32x32 in
// 256 colours, its scale stepping up by LARGE_ICON_ZOOM_STEP a tick, after
// which mnSelectionMenuDraw shows it at its own size.
void mnSelectionMenuLoadLargeIcon(void)
{
    SELECTION_MENU_STATE *state    = SelectionMenuStateWork;
    SELECTION_NODE       *selected = mnSelectionMenuGetCursorNode(state);
    SELECTION_NODE       *largeIcon;
    ICON_TRANSFER        *buf;
    Uint8                *table;
    void                 *resource;
    Sint32                resourceId;

    if (selected->kind != ICON_KIND_COMMAND
        && selected->kind != ICON_KIND_YES_NO)
        return;

    buf = slHeapSlotAllocate(HEAP_SLOT_ICON_TRANSFER, sizeof(ICON_TRANSFER));
    largeIcon  = &state->records[SELECTION_RECORD_LARGE_ICON];
    resourceId = selected->base;
    // The resource starts with a halfword offset per command icon.
    table      = slResourceGetTableEntry(RESOURCE_COMMAND_ICONS);
    {
        Uint8 **tiles = &buf->encoded;
        resource      = table + ((const Uint16 *)table)[selected->base];
        *tiles        = resource;
    }
    slDecompressByteLZ(resource, buf);

    if (largeIcon->kind == ICON_KIND_NONE)
        largeIcon->slot = slVRAMCacheFindFreeEntry();
    largeIcon->tile      = slVRAMCacheLoad(largeIcon->slot, 32 * 32, buf);
    largeIcon->kind      = ICON_KIND_COMMAND;
    largeIcon->base      = resourceId;
    largeIcon->scale     = LARGE_ICON_ZOOM_STEP;
    largeIcon->scaleStep = LARGE_ICON_ZOOM_STEP;
    largeIcon->scaleEnd  = 6 * LARGE_ICON_ZOOM_STEP;
    slHeapSlotRelease(HEAP_SLOT_ICON_TRANSFER);
}

// Frees the large command icon, if it is shown.
void mnSelectionMenuFreeLargeIcon(void)
{
    SELECTION_NODE *largeIcon =
        &SelectionMenuStateWork->records[SELECTION_RECORD_LARGE_ICON];

    if (largeIcon->kind != ICON_KIND_NONE)
    {
        slVRAMCacheFreeEntry(largeIcon->slot);
        largeIcon->kind = ICON_KIND_NONE;
    }
}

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

    state     = FieldStateWork;
    selection = 0;

    for (;;)
    {
        mnPartyStatusOpenAndWait();
        selection = mnFieldMenuSelectCommand(selection);
        // German, Spanish, French and Italian: mark the menu open, which pauses
        // Reveal's sparkles, and, while Reveal is active, clear its sparkles.
#if FIELD_MENU_STOPS_REVEAL_SPARKLES
        state->menuOpen = 1;
        if (state->revealActive != 0)
        {
            fdEffectReleaseRevealSparklesStub();
            slSynch(1);
        }
#endif
#if FIX_FUNCTION_SIGNATURES
        // UB: the original reads a void return. The default result is ignored
        // by the only caller, so give it a defined value after closing the
        // window.
        mnPartyStatusCloseWithMenu();
        ret = 0;
#else
        ret = ((Sint32 (*)(void))mnPartyStatusCloseWithMenu)();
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

#if FIELD_MENU_STOPS_REVEAL_SPARKLES
    state->menuOpen = 0;
#endif
    return ret;
}

// Opens the party status window that shows with the field menu, with its PP row
// (flags 1), and waits a tick.
void mnPartyStatusOpenAndWait(void)
{
    mnPartyStatusCreateWindow(1);
    slSynch(1);
}

// Closes the party status window that shows with the field menu and frees its
// state block (PartyStatusState).
void mnPartyStatusCloseWithMenu(void)
{
    mnPartyStatusClose();
}

// Sets up an empty selection screen and waits a tick.
UNUSED void mnSelectionMenuCreateEmpty(void)
{
    mnSelectionMenuCreate();
    mnSelectionMenuClear();
    slSynch(1);
}

// Runs a selection row with the cursor on entry initIndex, cancellable, and
// returns the entry chosen or -1. initIndex is a row index; cancellation
// returns -1 encoded as Uint32.
Uint32 mnRunSelectionForValue(Uint32 initIndex)
{
    SELECTION_MENU_STATE *state = SelectionMenuStateWork;
    Uint32                result;

    // locked 1: a yes or no row stays at the bottom.
    state->cursorIndex = initIndex;
    state->locked      = 1;
    mnSelectionMenuBuildEntries(initIndex);
    mnSetupSelectionBothSides();
    mnSelectionMenuOpenNameWindow(0, SELECTION_ROW_SHOWN);
    mnSelectionMenuStartDrawing();
    result = mnSelectionMenuRunWithSounds(1);
    mnSelectionMenuClose();
    return result;
}
