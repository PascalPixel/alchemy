// The Djinn figures the Status and Djinn menus show, the five status icons, and
// the statuses the Status screens list.

#include "menu_internal.h"
#include "item_state.h"
#include "field/field_script.h"
#include "field/stubs.h"
#include "menu/menu.h"
#include "menu/status.h"
#include "text/msg_ids.h"
#include "window/select.h"
#include "window/stubs.h"

// Shows the Djinn figures of the top row (nonzero) or hides them (0).
void mnDjinnFiguresSetShown(Sint32 shown)
{
    ITEM_MENU_STATE *menu = RamHeapSlots->menuState;

    menu->figuresShown    = shown;
}

// An event while the Djinn figures show: places each at its position, depth and
// scale; a positive scale eases a quarter of the way to full size each tick, a
// negative one holds at its size.
void mnDjinnFiguresUpdateTopRow(void)
{
    ITEM_MENU_STATE *menu = (ITEM_MENU_STATE *)RamHeapSlots->menuState;
    SPR_SCALE        scale;
    SPR_PLACEMENT    pos;
    Sint32           i;

    if (menu->figuresShown == 0)
        return;
    for (i = 0; i <= 3; i++)
    {
        SPR *figure = menu->figures[i];

        if (figure != NULL)
        {
            // 114.5 less half the figure's screen y, in 16.16.
            FIXED  top = toFIXED(229) / 2 - menu->memberY[i] * (toFIXED(1) / 2);
            Sint32 current = menu->figureScales[i];
            Sint32 next;

            if (current < 0)
            {
                next    = -current;
                scale.x = next;
                scale.y = next;
            }
            else
            {
                next                  = current + (toFIXED(1) - current) / 4;
                scale.x               = next;
                scale.y               = next;
                menu->figureScales[i] = next;
            }
            pos.x            = toFIXED(menu->figureX[i]);
            pos.height       = top;
            pos.y            = toFIXED(menu->figureY[i]) + top;
            pos.groundHeight = 0;
            fdRenderApplyProjectedPlacementAtDepthStub(figure,
                                                       &pos,
                                                       &scale,
                                                       menu->figureFacings[i],
                                                       MENU_FIGURE_DEPTH);
        }
    }
}

// The four Djinn figures' sprites, one an element (menu_tables.c).
extern Sint32 DjinnFiguresSpriteIds[];

// The x a new row's figures stand at, parked below the screen
// (MENU_FIGURE_HIDDEN_Y), until their screen places them.
#define FIGURE_START_X 16

// Replaces the four Djinn figures with one Djinni of each element
// (DjinnFiguresSpriteIds) walking (ANIM_WALK), at FIGURE_START_X and
// MENU_FIGURE_HIDDEN_Y until the screen moves them, and starts placing them
// each tick (mnDjinnFiguresUpdateTopRow).
void mnDjinnFiguresInitTopRow(void)
{
    ITEM_MENU_STATE *menu = RamHeapSlots->menuState;
    SPR             *object;
    Sint32           i;

    for (i = 0; i < 4; i++)
    {
        if (menu->figures[i] != NULL)
        {
            fdSpriteDestroyStub(menu->figures[i]);
            menu->figures[i] = NULL;
        }
    }
    for (i = 0; i < 4; i++)
    {
        object = (SPR *)fdSpriteCreateStub(DjinnFiguresSpriteIds[i]);
        if (object != NULL)
        {
            fdSpriteStartAnimationStub(object, ANIM_WALK);
            object->image.priority = 0;
        }
        menu->figures[i]       = object;
        menu->figureX[i]       = FIGURE_START_X;
        menu->figureY[i]       = MENU_FIGURE_HIDDEN_Y;
        menu->figureScales[i]  = toFIXED(1);
        menu->figureFacings[i] = FACING_SOUTH;
    }
    menu->figuresShown = 1;
    slSetEvent(mnDjinnFiguresUpdateTopRow, EVENT_PASS_TICK);
}

// Destroys the four Djinn figures and stops placing them.
void mnDjinnFiguresReleaseTopRow(void)
{
    ITEM_MENU_STATE *menu = RamHeapSlots->menuState;
    Sint32           i;

    for (i = 0; i < 4; i++)
    {
        if (menu->figures[i] != NULL)
        {
            fdSpriteDestroyStub(menu->figures[i]);
            menu->figures[i] = NULL;
        }
    }
    slCloseEvent(mnDjinnFiguresUpdateTopRow);
}

// Replaces Djinn figure `index` with a Djinni of element `kind`
// (DjinnFiguresSpriteIds) playing `animation`.
void mnDjinnFiguresReplaceSlot(Sint32 index, Sint32 kind, Sint32 animation)
{
    ITEM_MENU_STATE *menu = RamHeapSlots->menuState;
    SPR             *object;

    if (menu->figures[index] != NULL)
    {
        fdSpriteDestroyStub(menu->figures[index]);
        menu->figures[index] = NULL;
    }
    object = (SPR *)fdSpriteCreateStub(DjinnFiguresSpriteIds[kind]);
    if (object != NULL)
    {
        fdSpriteStartAnimationStub(object, animation);
        object->image.priority = 0;
    }
    menu->figures[index] = object;
}

// Moves Djinn figure `index` to screen pixel (x, y), if it exists.
void mnDjinnFiguresSetSlotPos(Sint32 index, Sint32 x, Sint32 y)
{
    ITEM_MENU_STATE *menu = RamHeapSlots->menuState;

    if (menu->figures[index] != NULL)
    {
        menu->figureX[index] = x;
        menu->figureY[index] = y;
    }
}

// Turns Djinn figure `index` to face `facing` (FACING), if it exists.
void mnDjinnFiguresSetSlotFacing(Sint32 index, Sint32 facing)
{
    ITEM_MENU_STATE *menu = RamHeapSlots->menuState;

    if (menu->figures[index] != NULL)
        menu->figureFacings[index] = facing;
}

// Sets Djinn figure `index`'s scale, if it exists: a positive scale grows
// towards full size, a negative one holds at its size.
void mnDjinnFiguresSetSlotPhase(Sint32 index, Sint32 scale)
{
    ITEM_MENU_STATE *menu = RamHeapSlots->menuState;

    if (menu->figures[index] != NULL)
        menu->figureScales[index] = scale;
}

// An event: queues the five status icons for drawing while they show.
void mnIconPushSlots(void)
{
    ITEM_MENU_STATE *menu = RamHeapSlots->menuState;
    ICON_SPR        *slot;
    Sint32           i;

    if (menu->menuIconsShown != 0)
    {
        slot = menu->menuIcons;
        for (i = 0; i < CHARACTER_AILMENT_COUNT; i++)
        {
            slOAMAddSpriteAtDepth(slot, OAM_DEPTH_WINDOW);
            slot++;
        }
    }
}

extern Uint16 StatusScreenStatusIcons[CHARACTER_AILMENT_COUNT];

// Loads the five status icons (StatusScreenStatusIcons), one for each status
// mnPanelDrawEntryList lists (UNIT_STAT), into free VRAM cache slots, and
// starts drawing them (mnIconPushSlots). They are the battle Status screen's
// pictures for Down, Poison, Venom, Curse and Haunt.
void          mnIconLoadSlots(void)
{
    ITEM_MENU_STATE *menu = RamHeapSlots->menuState;
    ICON_SPR        *slot = menu->menuIcons;
    Sint32           entry;
    Sint32           i;

    for (i = 0; i < CHARACTER_AILMENT_COUNT; i++)
    {
        entry = slVRAMCacheFindFreeEntry();
        if (entry < VRAM_CACHE_ENTRY_COUNT)
        {
            Uint32 *attributes;

            mnSelectionIconLoadIntoSlotStub(
                ICON_KIND_PATTERN, StatusScreenStatusIcons[i], entry, 0);
            attributes           = (Uint32 *)&slot->attribute;
            *attributes++        = WINDOW_SPRITE_SIZE_16X16;
            *attributes          = 0;
            slot->attribute.tile = VramCacheEntries[entry].offset >> 5;
        }
        menu->menuIconSlots[i] = entry;
        slot++;
    }
    menu->menuIconsShown = ICON_SHOWN;
    slSetEvent(mnIconPushSlots, EVENT_PASS_TICK + 10);
}

// Stops drawing the five status icons and frees their VRAM cache slots.
void mnIconReleaseSlots(void)
{
    ITEM_MENU_STATE *menu = RamHeapSlots->menuState;
    Uint16          *resource;
    Sint32           i;

    slCloseEvent(mnIconPushSlots);
    resource = menu->menuIconSlots;
    for (i = 0; i < CHARACTER_AILMENT_COUNT; i++)
        slVRAMCacheFreeEntry(*resource++);
}

// Moves status icon `index` to screen position (x, y).
void mnIconSetSlot(Sint32 index, Uint32 x, Sint32 y)
{
    ITEM_MENU_STATE *menu              = RamHeapSlots->menuState;

    menu->menuIcons[index].attribute.x = x;
    menu->menuIcons[index].attribute.y = y;
}

// Shows the five status icons (1) or hides them (0).
void mnIconSetActive(Sint32 active)
{
    ITEM_MENU_STATE *menu = RamHeapSlots->menuState;

    menu->menuIconsShown  = active;
}

// Lists the statuses `enabled` marks into `panel` from (x, y), one a 16-pixel
// row with its icon, or "Your status is normal." when there are none; the icons
// of the others go off screen.
void mnPanelDrawEntryList(WINDOW      *panel,
                          Sint32       x,
                          Sint32       y,
                          const Uint8 *enabled)
{
    Sint32 count = 0;
    Sint32 iconX = panel->x * 8 + x + 8;
    Sint32 iconY = panel->y * 8 + y + 8;
    Sint32 i;

    for (i = 0; i < CHARACTER_AILMENT_COUNT; i++)
    {
        if (enabled[i] != 0)
        {
            mnIconSetSlot(i, iconX, iconY);
            mnTextDrawMessageAsTilesStub(
                (Sint32)MsgStatusNameDown + i, panel, x + 16, y);
            y     += 16;
            iconY += 16;
            count++;
        }
        else
        {
            mnIconSetSlot(i, -16, -16);
        }
    }
    if (count == 0)
        mnTextDrawMessageAsTilesStub((Sint32)MsgStatusNameNormal, panel, x, y);
}

// Fills `ailments` (UNIT_STAT) with party member `memberId`'s statuses, Down
// only when `requested` is 1, and returns how many they have.
Sint32
mnStatusScreenListStatuses(Uint8 *ailments, Sint32 requested, Sint32 memberId)
{
    UNIT  *unit;
    Sint32 ailmentIndex;
    Sint32 count;
    Sint32 poison;

    unit = gmUnitGet(memberId);
    for (ailmentIndex = 0; ailmentIndex < CHARACTER_AILMENT_COUNT;
         ailmentIndex++)
        ailments[ailmentIndex] = 0;

    count = 0;
    if (unit->hp == 0 && requested == 1)
    {
        ailments[CHARACTER_DOWN] = requested;
        count                    = 1;
    }

    poison = unit->poison;
    if (poison != 0)
    {
        if (poison == 1) // Poison; any other value is Venom
            ailments[CHARACTER_POISON] = poison;
        else
            ailments[CHARACTER_VENOM] = 1;
        count++;
    }
    if (unit->curse != 0)
    {
        ailments[CHARACTER_CURSE] = 1;
        count++;
    }
    if (unit->haunt != 0)
    {
        ailments[CHARACTER_HAUNT] = 1;
        count++;
    }
    return count;
}
