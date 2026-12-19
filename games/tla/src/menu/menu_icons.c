// The menus' small pictures and the party row: the Djinn preview's stat arrows
// and Psynergy icons, the arrows that hop beside a page of four party members,
// the cursor that moves among them, and the party members' figures standing
// over the menus.

#include "menu_internal.h"
#include "item_state.h"
#include "field/field_engine.h"
#include "field/stubs.h"
#include "game/inventory.h"
#include "graphics/glyph.h"
#include "menu/menu.h"
#include "menu/status.h"
#include "shop/stubs.h"
#include "sound/sound.h"
#include "sounds.h"
#include "window/stubs.h"

// Loads the Djinn preview's up and down stat arrows, the pictures
// djinn_arrow_up and djinn_arrow_down, into free VRAM cache slots, the state's
// resourceSlots 0 and 1, for mnIconCreateDjinnArrow.
void mnLoadDjinnArrows(void)
{
    Sint32           firstSlot;
    Sint32           secondSlot;
    ITEM_MENU_STATE *activeState;

    // The tests below never fail: a full cache answers VRAM_CACHE_ENTRY_COUNT,
    // not -1.
    activeState                   = RamHeapSlots->menuState;
    firstSlot                     = slVRAMCacheFindFreeEntry();
    activeState->resourceSlots[0] = (Sint16)firstSlot;
    if (firstSlot != -1)
    {
        mnVRAMBlockLoadResourceStub(
            firstSlot, ICON_TILE_BYTES, RESOURCE_DJINN_ARROW_UP_TILES);
    }
    secondSlot                    = slVRAMCacheFindFreeEntry();
    activeState->resourceSlots[1] = (Sint16)secondSlot;
    if (secondSlot != -1)
    {
        mnVRAMBlockLoadResourceStub(
            secondSlot, ICON_TILE_BYTES, RESOURCE_DJINN_ARROW_DOWN_TILES);
    }
}

// Frees the VRAM cache slots of the two arrows the menu loaded
// (mnLoadStatArrows or mnLoadDjinnArrows).
void mnFreeArrows(void)
{
    ITEM_MENU_STATE *state = RamHeapSlots->menuState;

    slVRAMCacheFreeEntry((Uint16)state->resourceSlots[0]);
    slVRAMCacheFreeEntry((Uint16)state->resourceSlots[1]);
}

// Loads the Psynergy icon of ability `abilityId` into VRAM cache slot `slot`:
// the icon is built (mnAbilityBuildIconTilesStub) in an ICON_TRANSFER in
// HEAP_SLOT_ICON_TRANSFER, which is released again.
Sint32 mnIconLoadResourceIntoSlot(Sint32 abilityId, Sint32 slot)
{
    Sint32         resourceInfo;
    Sint32         selectedSlot;
    Sint32         result;
    ICON_TRANSFER *allocation;

    allocation =
        slHeapSlotAllocateEWRAM(HEAP_SLOT_ICON_TRANSFER, sizeof(ICON_TRANSFER));
    selectedSlot = slot;
    mnAbilityBuildIconTilesStub(abilityId, 0, &selectedSlot, &resourceInfo, 1);
    result = slVRAMCacheReload(slot, allocation->tiles);
    slHeapSlotRelease(HEAP_SLOT_ICON_TRANSFER);
    return result;
}

// Shows ability `abilityId`'s Psynergy icon at (x, y) of `window`, for the
// Djinn preview's Psynergy lists, when a VRAM cache slot is free.
void mnIconCreatePsynergyIcon(WINDOW *window,
                              Sint32  x,
                              Sint32  y,
                              Sint32  abilityId)
{
    Sint32 slot;

    slot = slVRAMCacheFindFreeEntry();
    if (slot != VRAM_CACHE_ENTRY_COUNT)
    {
        mnIconLoadResourceIntoSlot(abilityId, slot);
        mnWindowSpriteCreateStub(slot, WINDOW_SPRITE_SIZE_16X16, window, x, y);
    }
}

// Shows a stat change arrow, up or down (STAT_ARROW), at (x, y) of `window`.
// Returns 1, or -1 when no window sprite is free.
Sint32
mnIconCreateStatChangeArrow(WINDOW *window, Sint32 x, Sint32 y, Sint32 variant)
{
    WINDOW_SPR      *arrow;
    Uint32           resource;
    ITEM_MENU_STATE *menu = RamHeapSlots->menuState;

    if (variant == STAT_ARROW_UP)
        resource = menu->resourceSlots[0];
    else
        resource = menu->resourceSlots[1];
    arrow = mnWindowSpriteCreateStub(
        resource, WINDOW_SPRITE_SIZE_16X16, window, x, y);
    if (arrow == 0)
    {
        // FAKEMATCH(dead): a test whose two arms are alike.
        // * Without it, variant is local to BB 0 so 17.lreg assigns variant->r3
        // * and RamHeapSlots->r2, pushing y to r4 and window to r5; keeping
        // * variant live past BB 0 into 18.greg reserves r5 for it, leaves r2
        // * for y, and only collapses in 19.jump2.
        if (variant || x)
            return -1;
        else
            return -1;
    }
    arrow->kind          = 0;
    arrow->animationStep = 0;
    arrow->motion        = ICON_SHOWN;
    return 1;
}

// As mnIconCreateStatChangeArrow, with the up arrow raised 3 pixels and the
// down arrow 4. Returns 1, or -1 when no window sprite is free.
Sint32
mnIconCreateDjinnArrow(WINDOW *window, Sint32 x, Sint32 y, Sint32 variant)
{
    WINDOW_SPR      *arrow;
    Uint32           resource;
    ITEM_MENU_STATE *menu = RamHeapSlots->menuState;

    if (variant == STAT_ARROW_UP)
    {
        resource  = menu->resourceSlots[0];
        y        -= 3;
    }
    else
    {
        resource  = menu->resourceSlots[1];
        y        -= 4;
    }
    arrow = mnWindowSpriteCreateStub(
        resource, WINDOW_SPRITE_SIZE_16X16, window, x, y);
    if (arrow == 0)
    {
        // FAKEMATCH(dead): a test whose two arms are alike.
        // * Without it, variant is local to BB 0 so 17.lreg assigns variant->r3
        // * and RamHeapSlots->r2, pushing y to r4 and window to r5; keeping
        // * variant live past BB 0 into 18.greg reserves r5 for it, leaves r2
        // * for y, and only collapses in 19.jump2.
        if (variant || x)
            return -1;
        else
            return -1;
    }
    arrow->kind          = 0;
    arrow->animationStep = 0;
    arrow->motion        = ICON_SHOWN;
    return 1;
}

// Moves the selection `*cursor` among `count` entries in rows of `columns`:
// left and right step and wrap, up and down move a row, the last row ending at
// the last entry. Returns 0 when it stays, 1 when it moves within its row and 2
// when it reaches another row (another page of the party members).
Sint32 mnMoveGridCursor(Sint32 *cursor, Sint32 count, Sint32 columns)
{
    INPUT_STATE *input  = &PerWork;
    Sint32       result = 0;
    Sint32       old    = *cursor;
    Sint32       pos    = old;

    if (input->repeat & KEY_LEFT)
    {
        pos--;
        pos = (pos + count) % count;
    }
    if (input->repeat & KEY_RIGHT)
    {
        pos++;
        pos = (pos + count) % count;
    }
    if (input->repeat & KEY_UP)
    {
        if (pos - columns >= 0)
            pos -= columns;
    }
    if (input->repeat & KEY_DOWN)
    {
        if (pos + columns < (columns + count - 1) / columns * columns)
            pos += columns;
        if (pos > count - 1)
            pos = count - 1;
    }
    if (old != pos)
    {
        slSoundPlayStub(SE_MENU_CURSOR_MOVE);
        result = 1;
    }
    if (old / columns * columns != pos / columns * columns)
        result = 2;
    *cursor = pos;
    return result;
}

// Shows the up arrow when the page of four starting at `index`'s page has one
// above it and the down arrow when one follows, among `count` entries.
void mnSetPageArrowsUpDown(Sint32 index, Sint32 count)
{
    ITEM_MENU_STATE *menu = RamHeapSlots->menuState;
    WINDOW_SPR      *arrow;
    Sint32           top = index / 4 * 4;

    arrow                = menu->pageArrows[0];
    arrow->motion        = WINDOW_SPRITE_MOTION_HIDDEN;
    if (top != 0)
    {
        arrow->motion        = WINDOW_SPRITE_MOTION_HOP_UP;
        arrow->animationStep = 0;
    }
    arrow         = menu->pageArrows[1];
    arrow->motion = WINDOW_SPRITE_MOTION_HIDDEN;
    if (top + 4 < count)
    {
        arrow->motion        = WINDOW_SPRITE_MOTION_HOP_DOWN_NEXT_PAGE;
        arrow->animationStep = 0;
    }
}

// As mnSetPageArrowsUpDown, with the arrows hopping left and right: the Djinn
// menu's columns of party members.
void mnSetPageArrowsLeftRight(Sint32 index, Sint32 count)
{
    ITEM_MENU_STATE *menu = RamHeapSlots->menuState;
    WINDOW_SPR      *arrow;
    Sint32           top = index / 4 * 4;

    arrow                = menu->pageArrows[0];
    arrow->motion        = WINDOW_SPRITE_MOTION_HIDDEN;
    if (top != 0)
    {
        arrow->motion        = WINDOW_SPRITE_MOTION_HOP_LEFT;
        arrow->animationStep = 0;
    }
    arrow         = menu->pageArrows[1];
    arrow->motion = WINDOW_SPRITE_MOTION_HIDDEN;
    if (top + 4 < count)
    {
        arrow->motion        = WINDOW_SPRITE_MOTION_HOP_RIGHT;
        arrow->animationStep = 0;
    }
}

// Sets the page arrows for `index` and sets the chosen party member's figure
// apart from the others on its page of four: its y MENU_MEMBER_CHOSEN_Y, theirs
// MENU_MEMBER_Y.
void mnMarkChosenMember(void *unused, Sint32 index, Sint32 count)
{
    ITEM_MENU_STATE *menu = RamHeapSlots->menuState;
    Sint32           top  = index / 4 * 4;
    Sint32           i;

    mnSetPageArrowsUpDown(index, count);
    for (i = 0; i <= 3; i++)
    {
        if (top + i == index)
            menu->memberY[i] = MENU_MEMBER_CHOSEN_Y;
        else
            menu->memberY[i] = MENU_MEMBER_Y;
    }
}

// An event while the party figures show: places each party member's figure at
// its menu position and scale through the projected placement.
void mnUpdatePartyFigures(void)
{
    ITEM_MENU_STATE *menu = RamHeapSlots->menuState;
    SPR_SCALE        scale;
    SPR_PLACEMENT    transform;
    Sint32           i;

    if (menu->memberSpritesShown != 0)
    {
        for (i = 0; i <= 7; i++)
        {
            // 114.5 less half the figure's screen y, in 16.16.
            FIXED top = toFIXED(229) / 2 - menu->memberY[i] * (toFIXED(1) / 2);

            if (menu->memberSprites[i] != NULL)
            {
                scale.x                = menu->memberScale[i];
                scale.y                = menu->memberScale[i];
                transform.x            = toFIXED(menu->memberX[i]);
                transform.height       = top;
                transform.y            = toFIXED(menu->memberY[i]) + top;
                transform.groundHeight = 0;
                fdRenderApplyProjectedPlacementAtDepthStub(
                    menu->memberSprites[i],
                    &transform,
                    &scale,
                    FACING_SOUTH,
                    MENU_FIGURE_DEPTH);
            }
        }
    }
}

// Returns the sprite party member id's figure shows.
Sint32 fdPartyGetCharacterSpriteStub(Sint32 id);

// mnCreatePartyFigures for two characters (-1 for none): their figures in
// entries 0 and 1, as the Djinn preview shows the pair a Djinni passes between.
void   mnCreatePairFigures(Sint32 first, Sint32 second)
{
    ITEM_MENU_STATE *menu = (ITEM_MENU_STATE *)RamHeapSlots->menuState;
    SPR             *figure;
    Sint32           id;
    Sint32           i;

    for (i = 0; i < 8; i++)
    {
        figure = menu->memberSprites[i];
        if (figure != NULL)
        {
            fdSpriteDestroyStub(figure);
            menu->memberSprites[i]   = NULL;
            menu->memberSpriteIds[i] = -1;
        }
    }
    for (i = 0; i < 2; i++)
    {
        id = first;
        if (i != 0)
            id = second;
        if (id != -1)
        {
            menu->memberSpriteIds[i] = id;
            figure =
                (SPR *)fdSpriteCreateStub(fdPartyGetCharacterSpriteStub(id));
            if (figure != NULL)
            {
                fdSpriteStartAnimationStub(figure, ANIM_STAND);
                figure->image.priority = 0;
                figure->flags          = 0;
            }
            menu->memberSprites[i] = figure;
        }
    }
}

// Replaces the menu's party figures with up to four party members' figures,
// from party place first on, standing (ANIM_STAND), and counts the party.
void mnCreatePartyFigures(Sint32 first)
{
    ITEM_MENU_STATE *menu = RamHeapSlots->menuState;
    Uint16           members[14];
    SPR             *object;
    Sint32           i;

    for (i = 0; i < 8; i++)
    {
        object = menu->memberSprites[i];
        if (object != NULL)
        {
            fdSpriteDestroyStub(object);
            menu->memberSprites[i]   = NULL;
            menu->memberSpriteIds[i] = -1;
        }
    }
    menu->sideCount[0] = gmPartyListMembersStub(members);
    for (i = 0; i < 4 && members[first + i] != BATTLE_UNIT_LIST_END; i++)
    {
        menu->memberSpriteIds[i] = members[first + i];
        object                   = (SPR *)fdSpriteCreateStub(
            fdPartyGetCharacterSpriteStub(members[first + i]));
        if (object != NULL)
        {
            fdSpriteStartAnimationStub(object, ANIM_STAND);
            object->image.priority = 0;
            object->flags          = 0;
        }
        menu->memberSprites[i] = object;
    }
}

// Creates the first four party members' figures in a row from tile (originX,
// originY) inside window, three tiles apart, and starts placing them each tick
// (mnUpdatePartyFigures).
void mnShowPartyFigures(WINDOW *window, Sint32 originX, Sint32 originY)
{
    ITEM_MENU_STATE *menu = RamHeapSlots->menuState;
    Sint32           i;

    for (i = 0; i < 8; i++)
        menu->memberSprites[i] = NULL;
    mnCreatePartyFigures(0);
    for (i = 0; i <= 3; i++)
    {
        if (menu->memberSprites[i] != NULL)
        {
            menu->memberX[i]     = (i * 3 + (window->x + originX)) * 8;
            menu->memberY[i]     = (window->y + originY) * 8 + 16;
            menu->memberScale[i] = toFIXED(1);
        }
    }
    menu->memberSpritesShown = TRUE;
    slSetEvent(mnUpdatePartyFigures, EVENT_PASS_TICK);
}

// Destroys the menu's party figures and stops placing them.
void mnReleasePartyFigures(void)
{
    ITEM_MENU_STATE *menu    = RamHeapSlots->menuState;
    void           **objects = menu->memberSprites;
    Sint32           i;

    for (i = 0; i < 8; i++)
    {
        void *object = *objects++;

        if (object != NULL)
            fdSpriteDestroyStub(object);
    }
    slCloseEvent(mnUpdatePartyFigures);
}
