// The debug room Increase item and level, as The Broken Seal's: its actors
// raise the party's levels, give any item and show the game's icons and
// portraits. Through entrances 96 to 99 the same scene is instead one of four
// rooms of people in rows, each of whom says their name when talked to.

#include "debug/debug.h"
#include "field/field.h"
#include "menu/menu.h"
#include "field/script_inline.h"
#include "text/msg_ids.h"
#include "battle/battle_unit.h"
#include "game/character_ids.h"
#include "field/field_engine_script.h"
#include "window/screens.h"
#include "window/window.h"
#include "field/field_psynergy_state.h"

static ACTOR_PLACE IncreaseItemAndLevelActorPlacements[];
static ACTOR_PLACE IncreaseItemAndLevelFirstNamePlacements[];
static ACTOR_PLACE IncreaseItemAndLevelSecondNamePlacements[];
static ACTOR_PLACE IncreaseItemAndLevelThirdNamePlacements[];
static ACTOR_PLACE IncreaseItemAndLevelFourthNamePlacements[];
static CUE         IncreaseItemAndLevelNameCues[];
static CUE         IncreaseItemAndLevelCues[];
static char        IncreaseItemAndLevelLvLabel[4];
static char        IncreaseItemAndLevelItemPrompt[12];
static char        IncreaseItemAndLevelItemHelp[24];
static char        IncreaseItemAndLevelItemFull[20];
static void        dbIncreaseItemAndLevelRunMotionTest(void);
static void        dbIncreaseItemAndLevelKeepPortraitBrowserInPlace(void);
static void        dbIncreaseItemAndLevelOpenIconBrowser(void);
static void        dbIncreaseItemAndLevelOpenPortraitBrowser(void);

// The entrances that open a room of names in place of the debug room: each has
// its own actor placements and the cues of IncreaseItemAndLevelNameCues.
enum
{
    ENTRANCE_NAMES_FOURTH = 96,
    ENTRANCE_NAMES_THIRD  = 97,
    ENTRANCE_NAMES_SECOND = 98,
    ENTRANCE_NAMES_FIRST  = 99
};

// Entrances up to ENTRANCE_DEBUG_ROOM_LAST open the debug room; those above
// ENTRANCE_NAMES_ABOVE take the rooms of names' cues.
enum
{
    ENTRANCE_DEBUG_ROOM_LAST = 89,
    ENTRANCE_NAMES_ABOVE     = 94
};

// The debug room's actors, numbering the rows of
// IncreaseItemAndLevelActorPlacements.
typedef enum INCREASE_ITEM_AND_LEVEL_ACTOR_ID
{
    ACTOR_ITEM_BROWSER =
        ACTOR_FIRST_PLACED, // The lady statue:
                            // dbIncreaseItemAndLevelSelectItem.
    ACTOR_ICON_BROWSER,     // The winged statue:
                            // dbIncreaseItemAndLevelOpenIconBrowser.
    ACTOR_PORTRAIT_BROWSER, // The sun disc statue:
                            // dbIncreaseItemAndLevelOpenPortraitBrowser; Force
                            // cast at it runs
                            // dbIncreaseItemAndLevelRunMotionTest.
    ACTOR_LEVEL_EDITOR      // The cat: dbIncreaseItemAndLevelRunLevelEditor,
                            // drawn larger than the others.
} INCREASE_ITEM_AND_LEVEL_ACTOR_ID;

const SCENE_ENTRANCE *scGetEntrances(void)
{
    return SceneEntrances;
}

const SCENE_REGION *scGetExitRegions(void)
{
    return 0;
}

const Uint32 *scGetExits(void)
{
    return SceneExits;
}

// The scene's actor placements: a room of names for its entrance, else the
// debug room's.
const ACTOR_PLACE *scGetActorPlacements(void)
{
    if (MainRoutineStateWork.entrance == ENTRANCE_NAMES_FIRST)
        return IncreaseItemAndLevelFirstNamePlacements;
    if (MainRoutineStateWork.entrance == ENTRANCE_NAMES_SECOND)
        return IncreaseItemAndLevelSecondNamePlacements;
    if (MainRoutineStateWork.entrance == ENTRANCE_NAMES_THIRD)
        return IncreaseItemAndLevelThirdNamePlacements;
    if (MainRoutineStateWork.entrance == ENTRANCE_NAMES_FOURTH)
        return IncreaseItemAndLevelFourthNamePlacements;
    return IncreaseItemAndLevelActorPlacements;
}

// How much larger ACTOR_LEVEL_EDITOR is drawn in the debug room.
#define LEVEL_EDITOR_SCALE (toFIXED(17) / 10)

// Shows the name of the person talked to in a room of names: actor `actorId`
// says the message its room's list of names gives it, counted from the room's
// first name: "Master Poi" in the first room, "Susa" in the second, "Alex" in
// the third and "Weapons Shop" in the fourth.
static void dbIncreaseItemAndLevelShowName(Sint32 actorId)
{
    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    if (MainRoutineStateWork.entrance == ENTRANCE_NAMES_FIRST)
        fdScriptSetMessageId(actorId - ACTOR_FIRST_PLACED
                             + (Sint32)MsgNamesMasterPoi);
    else if (MainRoutineStateWork.entrance == ENTRANCE_NAMES_SECOND)
        fdScriptSetMessageId(actorId - ACTOR_FIRST_PLACED
                             + (Sint32)MsgNamesSusa);
    else if (MainRoutineStateWork.entrance == ENTRANCE_NAMES_THIRD)
        fdScriptSetMessageId(actorId - ACTOR_FIRST_PLACED
                             + (Sint32)MsgNamesAlex);
    else
        fdScriptSetMessageId(actorId - ACTOR_FIRST_PLACED
                             + (Sint32)MsgNamesWeaponsShop);
    fdScriptShowMessageAndWait(actorId, 0);
    fdScriptEnd();
}

// Shows a party member's name when they are talked to in a room of names, the
// line of the list from MsgNamesIsaac at their character number, with the
// character as the message's actor argument. The list runs Isaac, Garet, Ivan,
// Mia, Jenna, Sheba, Piers with no Felix, so from JENNA on each says the next
// name: Jenna "Sheba", Sheba "Piers" and Piers "Alex".
static void dbIncreaseItemAndLevelShowCharacterName(Sint32 character)
{
    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    fdScriptSetMessageId(character + (Sint32)MsgNamesIsaac);
    mnMessageArgumentPush(character, MESSAGE_ARGUMENT_ACTOR);
    fdScriptShowMessageAndWait(character, 0);
    // Garet's name is followed by Isaac saying the list's next line, "Ivan".
    // XXX (no evidence): why; the debug room's scripts cannot be recorded, and
    // no text or code of either game says.
    if (character == GARET)
        fdScriptShowMessageAndWait(ISAAC, 0);
    fdScriptEnd();
}

// The scene's cues: the rooms of names' for any entrance above
// ENTRANCE_NAMES_ABOVE, else the debug room's.
const CUE *scGetCues(void)
{
    if (MainRoutineStateWork.entrance > ENTRANCE_NAMES_ABOVE)
        return IncreaseItemAndLevelNameCues;
    return IncreaseItemAndLevelCues;
}

// Raises one party member `amount` levels and works out their new stats.
static void dbIncreaseItemAndLevelRaiseMemberLevel(Sint32 ownerId,
                                                   Sint32 amount)
{
    gmUnitLevelUpTo(ownerId, gmUnitGet(ownerId)->level + amount);
    gmUnitCalculate(ownerId);
}

// Raises every party member `amount` levels.
static void dbIncreaseItemAndLevelRaisePartyLevels(Sint32 amount)
{
    Uint16 ownerIds[16];
    Sint32 ownerCount;
    Sint32 i;

    ownerCount = scFieldPartyListMembers(ownerIds);
    for (i = 0; i < ownerCount; i++)
        dbIncreaseItemAndLevelRaiseMemberLevel(ownerIds[i], amount);
}

// Displays the leader's level and changes the whole party's: talking to
// ACTOR_LEVEL_EDITOR shows `Raise everyone's level.` over the leader's name and
// level; Start or Select raises the whole party five levels to the Super Lucky
// jingle, A one level to the Lucky one. B closes the window and works out the
// stats of Isaac, Garet, Mia and Ivan again.
static void dbIncreaseItemAndLevelRunLevelEditor(void)
{
    UNIT   *unit;
    WINDOW *window;
    Sint32  redraw;
    Sint32  msgId;

    unit   = gmUnitGet(MainRoutineStateWork.leaderActorId);
    window = mnWindowCreate(0, 0, 30, 9, WINDOW_FLAG_INSTANT);

    msgId  = (Sint32)MsgRaiseEveryoneS;
    mnTextDrawMessage(msgId, window, 0, 0);
    mnTextDrawMessage(msgId + 1, window, 0, 16);
    msgId  += 2;
    redraw  = 1;
    mnTextDrawMessage(msgId, window, 0, 32);

    for (;;)
    {
        if (redraw != 0)
        {
            mnWindowSpriteRedrawSavedRect(window);
            mnTextDrawStringAtOffset(unit->name, window, 0, 48);
            mnTextDrawStringInWindow(
                IncreaseItemAndLevelLvLabel, window, 48, 48);
            redraw = 0;
            mnTextDrawNumberInWindow(unit->level, 0, window, 72, 48);
        }

        if ((PerWork.push & KEY_START) != 0 || (PerWork.push & KEY_SELECT) != 0)
        {
            dbIncreaseItemAndLevelRaisePartyLevels(5);
            slSoundPlay(MUS_SUPER_LUCKY);
            redraw = 1;
        }

        if ((PerWork.push & KEY_A) != 0)
        {
            dbIncreaseItemAndLevelRaisePartyLevels(1);
            slSoundPlay(MUS_LUCKY);
            redraw = 1;
        }

        if ((PerWork.push & KEY_B) != 0)
        {
            slSoundPlay(SE_MENU_CANCEL);
            mnWindowSpriteRedrawSavedRect(window);
            slSynch(1);
            mnWindowClose(window, 1);

            gmUnitCalculate(ISAAC);
            gmUnitCalculate(GARET);
            gmUnitCalculate(MIA);
            gmUnitCalculate(IVAN);
            return;
        }

        slSynch(1);
    }
}

// The browser's item numbers, 0 to 511, wrapping.
#define ITEM_BROWSER_ITEM_COUNT 512

// Browses nonempty item definitions and gives the selected item to the party:
// talking to ACTOR_ITEM_BROWSER. Up and Down step one number, Right and Left
// ten, R and L thirty, passing over numbers whose item has no icon; A gives the
// item to the first party member with room, and B, or A with every bag full,
// closes the browser.
static void dbIncreaseItemAndLevelSelectItem(void)
{
    WINDOW *window;
    WINDOW *details;
    Sint32  selectedItemId;
    Sint32  redraw;
    Sint32  itemId;
    Sint32  entryCount;
    Sint8   seekDirection;

    entryCount    = ITEM_BROWSER_ITEM_COUNT;
    seekDirection = 0;
    slSoundPlay(SE_MENU_CONFIRM);
    selectedItemId = 1;
    redraw         = 1;
    window         = mnWindowCreate(0, 0, 30, 7, WINDOW_FLAG_INSTANT);
#if LANGUAGE < LANGUAGE_GERMAN
    details = mnWindowCreate(0, 8, 13, 10, WINDOW_FLAG_INSTANT);
#else
    details = mnWindowCreate(0, 9, 18, 10, WINDOW_FLAG_INSTANT);
#endif
    // Lend the highlight palette to the item icons: sprite palette 0 into it,
    // then the window background colour over its text background.
    slDMAXCopy(OBJ_PLTT,
               &BG_PLTT_COLOR(HIGHLIGHT_PALETTE, 0),
               DMA_COPY_HALFWORDS(16),
               REG_DMA3);
    slDMAXCopy(&BG_PLTT_COLOR(WINDOW_PALETTE, WINDOW_BACKGROUND_COLOR),
               &BG_PLTT_COLOR(HIGHLIGHT_PALETTE, TEXT_BACKGROUND_COLOR),
               DMA_COPY_HALFWORDS(1),
               REG_DMA3);
    slSynch(1);
    while (1)
    {
        if (redraw)
        {
            redraw = 0;
            // Wrap the number into 0 to 511 (a step back from 0 is 511).
            selectedItemId =
                (selectedItemId + ITEM_BROWSER_ITEM_COUNT) % entryCount;
            mnWindowSpriteRedrawSavedRect(window);
            mnWindowSpriteClearList(window);
            mnTextDrawStringInWindow(
                IncreaseItemAndLevelItemPrompt, window, 0, 0);
            mnTextDrawNumberAtOffset(selectedItemId, 0, window, 80, 0);
            if (gmPartyInventoryHasSpace())
            {
                mnTextDrawStringInWindow(
                    IncreaseItemAndLevelItemHelp, window, 0, 32);
                itemId = selectedItemId & INVENTORY_ITEM_ID_MASK;
                gmItemGetDefinition(itemId);
                mnTextDrawMessageAsTiles(
                    itemId + (Sint32)MsgItemName, window, 120, 0);
                mnTextDrawMessage(
                    itemId + (Sint32)MsgItemDescription, window, 0, 16);
                mnWindowSpriteRedrawSavedRect(details);
                mnItemMenuDrawItemDetails(details, selectedItemId);
            }
            else
            {
                mnTextDrawStringInWindow(
                    IncreaseItemAndLevelItemFull, window, 0, 32);
            }
        }
        if (PerWork.push & KEY_A)
        {
            if (gmPartyInventoryAdd(selectedItemId) == -1)
            {
                slSoundPlay(SE_MENU_CANCEL);
                break;
            }
            slSoundPlay(SE_NOTE_HIGH);
        }
        if (PerWork.push & KEY_B)
        {
            slSoundPlay(SE_MENU_CANCEL);
            break;
        }
        if (PerWork.repeat & KEY_UP)
        {
            seekDirection = -1;
            selectedItemId--;
            redraw = 1;
            slSoundPlay(SE_MENU_CURSOR_MOVE);
        }
        if (PerWork.repeat & KEY_DOWN)
        {
            seekDirection = 1;
            selectedItemId++;
            redraw = 1;
            slSoundPlay(SE_MENU_CURSOR_MOVE);
        }
        if (PerWork.repeat & KEY_RIGHT)
        {
            seekDirection   = 1;
            selectedItemId += DEBUG_BROWSER_ROW_STEP;
            redraw          = 1;
            slSoundPlay(SE_MENU_CURSOR_MOVE);
        }
        if (PerWork.repeat & KEY_LEFT)
        {
            seekDirection   = -1;
            selectedItemId -= DEBUG_BROWSER_ROW_STEP;
            redraw          = 1;
            slSoundPlay(SE_MENU_CURSOR_MOVE);
        }
        if (PerWork.repeat & KEY_R)
        {
            seekDirection   = 1;
            selectedItemId += DEBUG_BROWSER_PAGE_STEP;
            redraw          = 1;
            slSoundPlay(SE_MENU_CURSOR_MOVE);
        }
        if (PerWork.repeat & KEY_L)
        {
            seekDirection   = -1;
            selectedItemId -= DEBUG_BROWSER_PAGE_STEP;
            redraw          = 1;
            slSoundPlay(SE_MENU_CURSOR_MOVE);
        }
        // Skip items with no icon in the chosen direction.
        if (seekDirection == -1)
        {
            selectedItemId =
                (selectedItemId + ITEM_BROWSER_ITEM_COUNT) % entryCount;
            while (gmItemGetDefinition(selectedItemId & INVENTORY_ITEM_ID_MASK)
                       ->icon
                   == 0)
                selectedItemId =
                    (selectedItemId + ITEM_BROWSER_ITEM_COUNT - 1) % entryCount;
        }
        if (seekDirection == 1)
        {
            selectedItemId =
                (selectedItemId + ITEM_BROWSER_ITEM_COUNT) % entryCount;
            while (gmItemGetDefinition(selectedItemId & INVENTORY_ITEM_ID_MASK)
                       ->icon
                   == 0)
                selectedItemId =
                    (selectedItemId + ITEM_BROWSER_ITEM_COUNT + 1) % entryCount;
        }
        seekDirection = 0;
        slSynch(1);
    }
    mnWindowSpriteRedrawSavedRect(window);
    slSynch(1);
    mnWindowClose(window, 1);
    mnWindowClose(details, 1);
}

// The level editor's label before a member's level.
static char    IncreaseItemAndLevelLvLabel[4]     = "Lv";

// The item selector's prompt, before the item number.
static char    IncreaseItemAndLevelItemPrompt[12] = "Item No:";

// The item selector's help line, while the bags have room.
static char    IncreaseItemAndLevelItemHelp[24]   = "A:Get Item  B:Return";

// The item selector's line when the party's bags are full.
static char    IncreaseItemAndLevelItemFull[20]   = "ITEM FULL........";

SCENE_ENTRANCE SceneEntrances[]                   = {
    {0, CONDITION_ALWAYS, 80, 0, 72, FACING_SOUTH, 0, -1, -1, -1, -1, 0},
    {10, CONDITION_ALWAYS, 80, 0, 272, FACING_NORTH, 0, -1, -1, -1, -1, 0},
    {ENTRANCE_NAMES_FOURTH,
     CONDITION_ALWAYS, 192,
     0, 240,
     FACING_NORTH, 0,
     -1,
     -1,
     -1,
     -1,
     0},
    {ENTRANCE_NAMES_THIRD,
     CONDITION_ALWAYS, 192,
     0, 240,
     FACING_NORTH, 0,
     -1,
     -1,
     -1,
     -1,
     0},
    {ENTRANCE_NAMES_SECOND,
     CONDITION_ALWAYS, 176,
     0, 240,
     FACING_NORTH, 0,
     -1,
     -1,
     -1,
     -1,
     0},
    {ENTRANCE_NAMES_FIRST,
     CONDITION_ALWAYS, 176,
     0, 240,
     FACING_NORTH, 0,
     -1,
     -1,
     -1,
     -1,
     0},
    {SCENE_TABLE_END},
};

// The room has no exits of its own.
Uint32 SceneExits[] = {
    SCENE_EXITS_END,
};

// The debug room's actors, in the order of INCREASE_ITEM_AND_LEVEL_ACTOR_ID.
static ACTOR_PLACE IncreaseItemAndLevelActorPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_LADY_STATUE,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    48,
                    0,
                    272,
                    FACING_SOUTHEAST,
                    TALK_FACING_PARTY,
                    0),
    ACTOR_PLACEMENT(SPRITE_WINGED_STATUE,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    48,
                    0,
                    72,
                    FACING_SOUTHEAST,
                    TALK_FACING_PARTY,
                    0),
    ACTOR_PLACEMENT(SPRITE_SUN_DISC_STATUE,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    48,
                    0,
                    136,
                    FACING_SOUTHEAST,
                    TALK_FACING_PARTY,
                    0),
    ACTOR_PLACEMENT(SPRITE_CAT,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    104,
                    0,
                    272,
                    FACING_SOUTHEAST,
                    TALK_FACING_PARTY,
                    0),
    {SCENE_TABLE_END},
};

// The first room of names, from Master Poi.
static ACTOR_PLACE IncreaseItemAndLevelFirstNamePlacements[] = {
    ACTOR_PLACEMENT(SPRITE_POI,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    160,
                    0,
                    160,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_RIKI,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    160,
                    0,
                    192,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_TAVI,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    160,
                    0,
                    224,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_MADRAS_MAYOR,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    160,
                    0,
                    256,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_MADRAS_ELDER,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    160,
                    0,
                    288,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_ALHAFRAS_MAYOR,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    160,
                    0,
                    320,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_FORTUNE_TELLER,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    160,
                    0,
                    352,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_AKAFUBU,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    208,
                    0,
                    160,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_MOAPA,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    208,
                    0,
                    192,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_MAHA,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    208,
                    0,
                    224,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_BRIGGS,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    208,
                    0,
                    256,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_CHAUCHA,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    208,
                    0,
                    288,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_EOLEO,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    208,
                    0,
                    320,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_OBABA,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    208,
                    0,
                    352,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    {SCENE_TABLE_END},
};

// The second room of names.
static ACTOR_PLACE IncreaseItemAndLevelSecondNamePlacements[] = {
    ACTOR_PLACEMENT(SPRITE_SUSA,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    256,
                    0,
                    160,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_LADY_UZUME,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    256,
                    0,
                    192,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_KUSHINADA,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    256,
                    0,
                    224,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_HYDROS,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    256,
                    0,
                    256,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_CONSERVATO,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    256,
                    0,
                    288,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_KARST,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    256,
                    0,
                    320,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_AGATIO,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    256,
                    0,
                    352,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_JENNAS_FATHER,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    208,
                    0,
                    160,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_JENNAS_MOTHER,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    208,
                    0,
                    192,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_KYLE,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    208,
                    0,
                    224,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_LUNPA,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    208,
                    0,
                    256,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_PUELLE,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    208,
                    0,
                    288,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_MASKED_SHAMAN,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    208,
                    0,
                    320,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_PROX_ELDER,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    208,
                    0,
                    352,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    {SCENE_TABLE_END},
};

// The third room of names, from Alex.
static ACTOR_PLACE IncreaseItemAndLevelThirdNamePlacements[] = {
    ACTOR_PLACEMENT(SPRITE_ISAAC,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    160,
                    0,
                    160,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_GARET,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    160,
                    0,
                    192,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_IVAN,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    160,
                    0,
                    224,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_MIA,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    160,
                    0,
                    256,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_JENNA,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    160,
                    0,
                    288,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_SHEBA,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    160,
                    0,
                    320,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_PIERS,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    160,
                    0,
                    352,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_ALEX,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    208,
                    0,
                    160,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_KRADEN,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    208,
                    0,
                    192,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_HAMMA,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    208,
                    0,
                    224,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_HEALER,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    208,
                    0,
                    256,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_BEARDED_MAN_IN_LONG_ROBE,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    208,
                    0,
                    288,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_MAN_IN_TEAL_SHIRT,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    208,
                    0,
                    336,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_WOMAN_IN_GREEN_HEADSCARF,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    208,
                    0,
                    368,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_FEIZHI,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    208,
                    0,
                    400,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    {SCENE_TABLE_END},
};

// The fourth room of names.
static ACTOR_PLACE IncreaseItemAndLevelFourthNamePlacements[] = {
    ACTOR_PLACEMENT(SPRITE_BALD_MAN_IN_RED,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    128,
                    0,
                    160,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_YOUNG_MAN_IN_GREEN,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    128,
                    0,
                    192,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_WOMAN_WITH_PONYTAIL,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    128,
                    0,
                    224,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_IZUMO_WOMAN_IN_CREAM,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    128,
                    0,
                    256,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_IZUMO_MAN_IN_RED,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    128,
                    0,
                    288,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_IZUMO_WOMAN_IN_ORANGE,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    128,
                    0,
                    320,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_SUNSHINE,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    176,
                    0,
                    160,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_MAN_WITH_ORANGE_BEARD,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    176,
                    0,
                    192,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_GIRL_WITH_LONG_BLONDE_HAIR,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    176,
                    0,
                    224,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_WOMAN_WITH_ORANGE_HAIR,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    176,
                    0,
                    256,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_MAN_WITH_DARK_HAIR,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    176,
                    0,
                    288,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_WOMAN_IN_PINK_APRON,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    176,
                    0,
                    320,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_WEAPON_MERCHANT,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    224,
                    0,
                    160,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_ARMOR_MERCHANT,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    224,
                    0,
                    192,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_WOMAN_WITH_TEAL_HEADBAND,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    224,
                    0,
                    224,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_ARTIFACT_MERCHANT,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    224,
                    0,
                    256,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_INNKEEPER,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    224,
                    0,
                    288,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    ACTOR_PLACEMENT(SPRITE_INN_WORKER,
                    CONDITION_ALWAYS,
                    MOVEMENT_TYPE_STAND,
                    224,
                    0,
                    320,
                    FACING_SOUTHEAST,
                    TALK_FACING_KEEP,
                    0),
    {SCENE_TABLE_END},
};

// A row that runs script when actor is talked to.
#define TALK_CUE(actor, script)                                                \
    {CUE_TALK, actor, CONDITION_ALWAYS, SCRIPT_REF(script)}

// Force cast at the sun disc statue runs the motion test; the second row, on
// the same statue and run before the cast, sets the effect's child mode, so
// Force's shot leaves the statue where it stands.
// clang-format off
#define FORCE_CUES                                                                                 \
    {PSYNERGY_ON_ACTOR(ABILITY_FORCE), ACTOR_PORTRAIT_BROWSER, CONDITION_ALWAYS,                   \
     SCRIPT_REF(dbIncreaseItemAndLevelRunMotionTest)},                                             \
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_FORCE, PSYNERGY_PHASE_BEFORE_CAST), ACTOR_PORTRAIT_BROWSER,   \
     CONDITION_ALWAYS, SCRIPT_REF(dbIncreaseItemAndLevelKeepPortraitBrowserInPlace)}
// clang-format on

// Talking to each statue, or the cat, runs its tool, and Force at the sun disc
// statue its test, as in The Broken Seal's Japanese edition.
static CUE IncreaseItemAndLevelCues[] = {
    TALK_CUE(ACTOR_ITEM_BROWSER, dbIncreaseItemAndLevelSelectItem),
    TALK_CUE(ACTOR_ICON_BROWSER, dbIncreaseItemAndLevelOpenIconBrowser),
    TALK_CUE(ACTOR_PORTRAIT_BROWSER, dbIncreaseItemAndLevelOpenPortraitBrowser),
    TALK_CUE(ACTOR_LEVEL_EDITOR, dbIncreaseItemAndLevelRunLevelEditor),
    FORCE_CUES,
    {CUE_TABLE_END},
};

// The rooms of names' cues: each party member says their name, and each of the
// first 25 people placed theirs. The debug room's two Force rows stay at the
// end.
#define NAME_CUE(person)                                                       \
    TALK_CUE(ACTOR_FIRST_PLACED + (person), dbIncreaseItemAndLevelShowName)
static CUE IncreaseItemAndLevelNameCues[] = {
    TALK_CUE(ISAAC, dbIncreaseItemAndLevelShowCharacterName),
    TALK_CUE(GARET, dbIncreaseItemAndLevelShowCharacterName),
    TALK_CUE(IVAN, dbIncreaseItemAndLevelShowCharacterName),
    TALK_CUE(MIA, dbIncreaseItemAndLevelShowCharacterName),
    TALK_CUE(JENNA, dbIncreaseItemAndLevelShowCharacterName),
    TALK_CUE(SHEBA, dbIncreaseItemAndLevelShowCharacterName),
    TALK_CUE(PIERS, dbIncreaseItemAndLevelShowCharacterName),
    NAME_CUE(0),
    NAME_CUE(1),
    NAME_CUE(2),
    NAME_CUE(3),
    NAME_CUE(4),
    NAME_CUE(5),
    NAME_CUE(6),
    NAME_CUE(7),
    NAME_CUE(8),
    NAME_CUE(9),
    NAME_CUE(10),
    NAME_CUE(11),
    NAME_CUE(12),
    NAME_CUE(13),
    NAME_CUE(14),
    NAME_CUE(15),
    NAME_CUE(16),
    NAME_CUE(17),
    NAME_CUE(18),
    NAME_CUE(19),
    NAME_CUE(20),
    NAME_CUE(21),
    NAME_CUE(22),
    NAME_CUE(23),
    NAME_CUE(24),
    FORCE_CUES,
    {CUE_TABLE_END},
};
#undef NAME_CUE
#undef FORCE_CUES
#undef TALK_CUE

// Unused: requests an exit through a window transition over 24 ticks; no cue
// row names it.
UNUSED static void dbIncreaseItemAndLevelRequestExit(Sint32 countdown)
{
    FIELD_STATE *event     = RamHeapSlots->fieldState;

    event->transition      = SCENE_TRANSITION(TRANSITION_WINDOW, 1);
    event->transitionFrame = 24;
    slImportScriptSetExitRequest(countdown);
}

// Opens the room through the window transition, and in the debug room draws the
// cat 1.7 times its size.
Sint32 scInit(void)
{
    FIELD_STATE *event     = RamHeapSlots->fieldState;

    event->transition      = SCENE_TRANSITION(TRANSITION_WINDOW, 4);
    event->transitionFrame = 24;
    if (MainRoutineStateWork.entrance <= ENTRANCE_DEBUG_ROOM_LAST)
    {
        fdActorGetById(ACTOR_LEVEL_EDITOR)->scaleY = LEVEL_EDITOR_SCALE;
        fdActorGetById(ACTOR_LEVEL_EDITOR)->scaleX = LEVEL_EDITOR_SCALE;
    }
    return 0;
}

// The motion test, Force cast at the sun disc statue: the statue takes its walk
// and the cat shakes its head, and once the statue's animation has changed the
// cat moves to (312, 416).
static void dbIncreaseItemAndLevelRunMotionTest(void)
{
    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    fdActorSetAnimationById(ACTOR_PORTRAIT_BROWSER, ANIM_WALK);
    fdActorSetAnimationById(ACTOR_LEVEL_EDITOR, ANIM_SHAKE_HEAD);
    fdActorWaitForAnimationChange(ACTOR_PORTRAIT_BROWSER);
    fdActorSetPos(ACTOR_LEVEL_EDITOR, 312, 416);
    fdScriptEnd();
}

// Keeps Force from moving ACTOR_PORTRAIT_BROWSER: run just before Force is cast
// at it, this sets the effect's childMode, and Force's shot then leaves its
// target where it is.
static void dbIncreaseItemAndLevelKeepPortraitBrowserInPlace(void)
{
    FIELD_EFFECT_STATE *state = RamHeapSlots->fieldEffectState;

    state->childMode          = 1;
}

Sint32 scPrepareMap(void)
{
    return 0;
}

// Talking to ACTOR_ICON_BROWSER: pages of item, Psynergy and status icons.
static void dbIncreaseItemAndLevelOpenIconBrowser(void)
{
    mnDebugBrowserIcons();
}

// Talking to ACTOR_PORTRAIT_BROWSER: the portraits, one at a time.
static void dbIncreaseItemAndLevelOpenPortraitBrowser(void)
{
    mnDebugBrowserPortraits();
}
