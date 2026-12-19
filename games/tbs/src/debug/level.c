// The debug room Increase item and level, whose actors raise the party's
// levels, give any item and show the game's icons and portraits.

#include "ability_ids.h"
#include "battle/battle.h"
#include "debug/debug.h"
#include "field/script_inline.h"
#include "field/field_psynergy_state.h"
#include "text/msg_ids.h"

const SCENE_ENTRANCE *scGetEntrances(void);
const Uint32         *scGetExits(void);
const ACTOR_PLACE    *scGetActorPlacements(void);
const CUE            *scGetCues(void);
Sint32                scInit(void);
static char           IncreaseItemAndLevelLvLabel[4];
static char           IncreaseItemAndLevelItemPrompt[12];
static char           IncreaseItemAndLevelItemHelp[24];
static char           IncreaseItemAndLevelItemFull[20];
#if DEBUG_ABILITY_BROWSER_AND_EMOTE_BUBBLES
static char IncreaseItemAndLevelPsyPrompt[8];
static char IncreaseItemAndLevelPsyHelp[12];
#endif
#if DEBUG_FORCE_SHOWS_GLYPH_CAPTIONS
static char IncreaseItemAndLevelGlyphsUpper[28];
static char IncreaseItemAndLevelGlyphsLower[28];
static char IncreaseItemAndLevelGlyphsMarks[12];
#endif
static SCENE_ENTRANCE IncreaseItemAndLevelEntrances[];
static Uint32         IncreaseItemAndLevelExits[];
static ACTOR_PLACE    IncreaseItemAndLevelActorPlacements[];
static CUE            IncreaseItemAndLevelCues[];

// The item browser's details window, 28 tiles wide outside Japanese and 13 in
// it, and how it draws the item's plain name: as tiles outside Japanese, into
// the window's canvas in it.
#define ITEM_DEBUG_DETAILS_WIDTH JAPANESE_OR(13, 28)
#define ITEM_DEBUG_DRAW_ITEM_NAME                                              \
    JAPANESE_OR(mnTextDrawMessage, mnTextDrawMessageAsTiles)

#define DEBUG_ABILITY_COUNT 270 // The ability browser's numbers, 0 to 269.

// ACTOR_LEVEL_EDITOR's scale in 16.16, which the international editions changed
// (scInit).
#define LEVEL_EDITOR_SCALE                                                     \
    WHEN(DEBUG_LEVEL_EDITOR_SMALLER, (toFIXED(8) / 5), (toFIXED(17) / 10))

// The scene's actors, numbering the rows of
// IncreaseItemAndLevelActorPlacements; the game names none of them, so each is
// named for what talking to it opens (IncreaseItemAndLevelCues).
typedef enum INCREASE_ITEM_AND_LEVEL_ACTOR_ID
{
    ACTOR_ITEM_BROWSER =
        ACTOR_FIRST_PLACED, // dbIncreaseItemAndLevelSelectItem: `Item No:` over
                            // an item's name and what equipping it does, with
                            // `A:Get Item B:Return`.
    ACTOR_ICON_BROWSER,     // dbIncreaseItemAndLevelOpenIconBrowser: pages of
                            // 32 item icons headed `ITEM PAGE:0`.
    ACTOR_PORTRAIT_BROWSER, // dbIncreaseItemAndLevelOpenPortraitBrowser: the
                            // portraits, Isaac's first, stepped through with
                            // Left and Right; Force cast at it runs the Force
                            // tests.
    ACTOR_LEVEL_EDITOR,     // dbIncreaseItemAndLevelRunLevelEditor: `Raise
                            // everyone's level.` over the leader's name and
                            // level, A raising it one and Start five.
    ACTOR_ABILITY_BROWSER,  // dbIncreaseItemAndLevelSelectAbility: `Psy No:`
                            // over an ability's name, with `B:Return`.
    ACTOR_ELLIPSIS_BUBBLE,  // An emote bubble standing on its own, showing
                            // "...": dbIncreaseItemAndLevelWinceAndSpeak.
    ACTOR_WINCE_BUBBLE      // An emote bubble standing on its own, showing the
                            // wince: dbIncreaseItemAndLevelEllipsisAndSpeak.
} INCREASE_ITEM_AND_LEVEL_ACTOR_ID;

const SCENE_ENTRANCE *scGetEntrances(void)
{
    return IncreaseItemAndLevelEntrances;
}

// The scene has no exit regions: its regions entry returns none.
const SCENE_EXIT_REGION *scGetExitRegions(void)
{
    return 0;
}

const Uint32 *scGetExits(void)
{
    return IncreaseItemAndLevelExits;
}

const ACTOR_PLACE *scGetActorPlacements(void)
{
    return IncreaseItemAndLevelActorPlacements;
}

#if DEBUG_ABILITY_BROWSER_AND_EMOTE_BUBBLES
// Talking to ACTOR_ELLIPSIS_BUBBLE: a wince pops up over it and it says "I
// won't stop you, but I wouldn't go unless I had business there." The line is
// chosen before the bubble, where dbIncreaseItemAndLevelEllipsisAndSpeak
// chooses it after: the one way the two differ.
static void dbIncreaseItemAndLevelWinceAndSpeak(void)
{
    fdScriptSetMessageId(MsgDebugWontStopYou);
    fdActorShowEmote(ACTOR_ELLIPSIS_BUBBLE, EMOTE_IN_FRONT | EMOTE_WINCE, 0);
    fdScriptShowMessageAndWait(ACTOR_ELLIPSIS_BUBBLE, 0);
}

// Talking to ACTOR_WINCE_BUBBLE: a "..." pops up over the other bubble, which
// says the same line.
static void dbIncreaseItemAndLevelEllipsisAndSpeak(void)
{
    fdActorShowEmote(ACTOR_ELLIPSIS_BUBBLE, EMOTE_IN_FRONT | EMOTE_ELLIPSIS, 0);
    fdScriptSetMessageId(MsgDebugWontStopYou);
    fdScriptShowMessageAndWait(ACTOR_ELLIPSIS_BUBBLE, 0);
}
#endif

const CUE *scGetCues(void)
{
    return IncreaseItemAndLevelCues;
}

// Raises one party member the given number of levels and works out their new
// stats.
static void dbIncreaseItemAndLevelRaiseMemberLevel(Sint32 memberId,
                                                   Sint32 levels)
{
    UNIT *unit = gmUnitGet(memberId);

    gmUnitLevelUpTo(memberId, unit->level + levels);
    gmUnitCalculate(memberId);
}

// Raises everyone in the party the given number of levels.
static void dbIncreaseItemAndLevelRaisePartyLevels(Sint32 levels)
{
    Uint16  memberIds[16];
    Uint16 *member;
    Sint32  memberCount;

    memberCount = scFieldPartyListMembers(memberIds);
    if (memberCount > 0)
    {
        Sint32 remaining;
        member    = memberIds;
        remaining = memberCount;
        do
        {
            dbIncreaseItemAndLevelRaiseMemberLevel(*member++, levels);
        } while (--remaining != 0);
    }
}

// Talking to ACTOR_LEVEL_EDITOR: `Raise everyone's level.` over the leader's
// name and level. A raises the whole party one level, Start or Select five, and
// B closes the window and works out the four's stats again.
static void dbIncreaseItemAndLevelRunLevelEditor(void)
{
    UNIT   *unit;
    WINDOW *window;
    Sint32  redraw;
    Sint32  msgId;

    unit   = gmUnitGet(MainRoutineStateWork.leaderActorId);
    window = mnWindowCreate(0, 0, 30, 9, WINDOW_FLAG_INSTANT);

    // "Raise everyone's level.", the A and Start help, and "B Button: End".
    msgId  = MsgDebugRaiseEveryonesLevel;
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

        // Start or Select adds five levels, A one.
        if ((PerPush & KEY_START) != 0 || (PerPush & KEY_SELECT) != 0)
        {
            dbIncreaseItemAndLevelRaisePartyLevels(5);
            slSoundPlay(MUS_SUPER_LUCKY);
            redraw = 1;
        }

        if ((PerPush & KEY_A) != 0)
        {
            dbIncreaseItemAndLevelRaisePartyLevels(1);
            slSoundPlay(MUS_LUCKY);
            redraw = 1;
        }

        if ((PerPush & KEY_B) != 0)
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

// Talking to ACTOR_ITEM_BROWSER: `Item No:` over an item's name, its icon and
// what equipping it does, stepping over the numbers with no item. A gives it to
// the party, and B, or A once the bags are full, leaves.
static void dbIncreaseItemAndLevelSelectItem(void)
{
    WINDOW *window;
    WINDOW *details;
    Sint32  selectedItemId;
    Sint32  redraw;
    Sint32  itemId;
    Sint32  entryCount;
    Sint8   seekDirection;

    entryCount     = DEBUG_ITEM_COUNT;
    seekDirection  = 0;
    selectedItemId = 1;
    slSoundPlay(SE_MENU_CONFIRM);
    redraw = 1;
    window = mnWindowCreate(0, 0, 30, 7, WINDOW_FLAG_INSTANT);
    details =
        mnWindowCreate(0, 8, ITEM_DEBUG_DETAILS_WIDTH, 10, WINDOW_FLAG_INSTANT);
    // Lend HIGHLIGHT_PALETTE to the item icons, as
    // mnPaletteLoadIconsIntoHighlight does: sprite palette 0 into it, then the
    // window's background colour over its TEXT_BACKGROUND_COLOR.
    slDMAXCopy((const void *)OBJ_PLTT,
               (void *)&BG_PLTT_COLOR(HIGHLIGHT_PALETTE, 0),
               DMA_COPY_HALFWORDS(PALETTE_COLORS),
               REG_DMA3);
    slDMAXCopy(
        (const void *)&BG_PLTT_COLOR(WINDOW_PALETTE, WINDOW_BACKGROUND_COLOR),
        (void *)&BG_PLTT_COLOR(HIGHLIGHT_PALETTE, TEXT_BACKGROUND_COLOR),
        DMA_COPY_HALFWORDS(1),
        REG_DMA3);
    slSynch(1);
    while (1)
    {
        if (redraw)
        {
            redraw         = 0;
            // Wrap the number into 0 to 269 (a step back from 0 is 269).
            selectedItemId = (selectedItemId + DEBUG_ITEM_COUNT) % entryCount;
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
                // DEAD: the item's definition is looked up and not used; the
                // ROM keeps the call.
                gmItemGetDefinition(itemId);
                mnTextDrawMessageAsTiles(itemId + MsgItemName, window, 120, 0);
                ITEM_DEBUG_DRAW_ITEM_NAME(
                    itemId + MsgItemPlainName, window, 0, 16);
                mnWindowSpriteRedrawSavedRect(details);
                mnItemMenuDrawItemDetails(details, selectedItemId);
            }
            else
            {
                mnTextDrawStringInWindow(
                    IncreaseItemAndLevelItemFull, window, 0, 32);
            }
        }
        if (PerPush & KEY_A)
        {
            if (gmPartyInventoryAdd(selectedItemId) == -1)
            {
                slSoundPlay(SE_MENU_CANCEL);
                break;
            }
            slSoundPlay(SE_NOTE_HIGH);
        }
        if (PerPush & KEY_B)
        {
            slSoundPlay(SE_MENU_CANCEL);
            break;
        }
        if (PerRepeat & KEY_UP)
        {
            seekDirection = -1;
            selectedItemId--;
            redraw = 1;
            slSoundPlay(SE_MENU_CURSOR_MOVE);
        }
        if (PerRepeat & KEY_DOWN)
        {
            seekDirection = 1;
            selectedItemId++;
            redraw = 1;
            slSoundPlay(SE_MENU_CURSOR_MOVE);
        }
        if (PerRepeat & KEY_RIGHT)
        {
            seekDirection   = 1;
            selectedItemId += DEBUG_BROWSER_ROW_STEP;
            redraw          = 1;
            slSoundPlay(SE_MENU_CURSOR_MOVE);
        }
        if (PerRepeat & KEY_LEFT)
        {
            seekDirection   = -1;
            selectedItemId -= DEBUG_BROWSER_ROW_STEP;
            redraw          = 1;
            slSoundPlay(SE_MENU_CURSOR_MOVE);
        }
        if (PerRepeat & KEY_R)
        {
            seekDirection   = 1;
            selectedItemId += DEBUG_BROWSER_PAGE_STEP;
            redraw          = 1;
            slSoundPlay(SE_MENU_CURSOR_MOVE);
        }
        if (PerRepeat & KEY_L)
        {
            seekDirection   = -1;
            selectedItemId -= DEBUG_BROWSER_PAGE_STEP;
            redraw          = 1;
            slSoundPlay(SE_MENU_CURSOR_MOVE);
        }
        // Step on past numbers with no item, in the direction moved.
        if (seekDirection == -1)
        {
            selectedItemId = (selectedItemId + DEBUG_ITEM_COUNT) % entryCount;
            goto check_back;
        back:
            selectedItemId =
                (selectedItemId + DEBUG_ITEM_COUNT - 1) % entryCount;
        check_back:
            if (gmItemGetDefinition(selectedItemId & INVENTORY_ITEM_ID_MASK)
                    ->icon
                == 0)
                goto back;
        }
        if (seekDirection == 1)
        {
            selectedItemId = (selectedItemId + DEBUG_ITEM_COUNT) % entryCount;
            goto check_ahead;
        ahead:
            selectedItemId =
                (selectedItemId + DEBUG_ITEM_COUNT + 1) % entryCount;
        check_ahead:
            if (gmItemGetDefinition(selectedItemId & INVENTORY_ITEM_ID_MASK)
                    ->icon
                == 0)
                goto ahead;
        }
        seekDirection = 0;
        slSynch(1);
    }
    mnWindowSpriteRedrawSavedRect(window);
    slSynch(1);
    mnWindowClose(window, 1);
    mnWindowClose(details, 1);
}

#if DEBUG_ABILITY_BROWSER_AND_EMOTE_BUBBLES
// Talking to ACTOR_ABILITY_BROWSER in English and German: `Psy No:` over an
// ability's name and its description, stepping over the numbers with no
// ability; B leaves.
UNUSED static void dbIncreaseItemAndLevelSelectAbility(void)
{
    WINDOW *window;
#    if !FIX_UNINITIALIZED_READ
    WINDOW *details;
#    endif
    Sint32 selectedAbilityId;
    Sint32 redraw;
    Sint32 abilityId;
    Sint32 entryCount;
    Sint8  seekDirection;

    entryCount        = DEBUG_ABILITY_COUNT;
    seekDirection     = 0;
    selectedAbilityId = 1;
    slSoundPlay(SE_MENU_CONFIRM);
    redraw = 1;
    window = mnWindowCreate(0, 0, 30, 12, WINDOW_FLAG_INSTANT);
    // Lend HIGHLIGHT_PALETTE to the icons, as the item browser does.
    slDMAXCopy((const void *)OBJ_PLTT,
               (void *)&BG_PLTT_COLOR(HIGHLIGHT_PALETTE, 0),
               DMA_COPY_HALFWORDS(PALETTE_COLORS),
               REG_DMA3);
    slDMAXCopy(
        (const void *)&BG_PLTT_COLOR(WINDOW_PALETTE, WINDOW_BACKGROUND_COLOR),
        (void *)&BG_PLTT_COLOR(HIGHLIGHT_PALETTE, TEXT_BACKGROUND_COLOR),
        DMA_COPY_HALFWORDS(1),
        REG_DMA3);
    slSynch(1);
    while (1)
    {
        if (redraw)
        {
            redraw = 0;
            selectedAbilityId =
                (selectedAbilityId + DEBUG_ABILITY_COUNT) % entryCount;
            mnWindowSpriteRedrawSavedRect(window);
            mnWindowSpriteClearList(window);
            mnTextDrawStringInWindow(
                IncreaseItemAndLevelPsyPrompt, window, 0, 0);
            mnTextDrawNumberAtOffset(selectedAbilityId, 0, window, 80, 0);
            mnTextDrawStringInWindow(
                IncreaseItemAndLevelPsyHelp, window, 0, 72);
            abilityId = selectedAbilityId & ACTION_ID_MASK;
            mnTextDrawMessageAsTiles(
                abilityId + MsgAbilityName, window, 120, 0);
            // The description twice: as tiles, and below it into the canvas.
            mnTextDrawMessageAsTiles(
                abilityId + MsgAbilityDescription, window, 0, 24);
            mnTextDrawMessage(abilityId + MsgAbilityDescription, window, 0, 48);
        }
        if (PerPush & KEY_B)
        {
            slSoundPlay(SE_MENU_CANCEL);
            break;
        }
        if (PerRepeat & KEY_UP)
        {
            seekDirection = -1;
            selectedAbilityId--;
            redraw = 1;
            slSoundPlay(SE_MENU_CURSOR_MOVE);
        }
        if (PerRepeat & KEY_DOWN)
        {
            seekDirection = 1;
            selectedAbilityId++;
            redraw = 1;
            slSoundPlay(SE_MENU_CURSOR_MOVE);
        }
        if (PerRepeat & KEY_RIGHT)
        {
            seekDirection      = 1;
            selectedAbilityId += DEBUG_BROWSER_ROW_STEP;
            redraw             = 1;
            slSoundPlay(SE_MENU_CURSOR_MOVE);
        }
        if (PerRepeat & KEY_LEFT)
        {
            seekDirection      = -1;
            selectedAbilityId -= DEBUG_BROWSER_ROW_STEP;
            redraw             = 1;
            slSoundPlay(SE_MENU_CURSOR_MOVE);
        }
        if (PerRepeat & KEY_R)
        {
            seekDirection      = 1;
            selectedAbilityId += DEBUG_BROWSER_PAGE_STEP;
            redraw             = 1;
            slSoundPlay(SE_MENU_CURSOR_MOVE);
        }
        if (PerRepeat & KEY_L)
        {
            seekDirection      = -1;
            selectedAbilityId -= DEBUG_BROWSER_PAGE_STEP;
            redraw             = 1;
            slSoundPlay(SE_MENU_CURSOR_MOVE);
        }
        // Step on past numbers with no ability, in the direction moved.
        if (seekDirection == -1)
        {
            selectedAbilityId =
                (selectedAbilityId + DEBUG_ABILITY_COUNT) % entryCount;
            goto check_back;
        back:
            selectedAbilityId =
                (selectedAbilityId + DEBUG_ABILITY_COUNT - 1) % entryCount;
        check_back:
            if (gmAbilityGetDefinition(selectedAbilityId & ACTION_ID_MASK)->icon
                == 0)
                goto back;
        }
        if (seekDirection == 1)
        {
            selectedAbilityId =
                (selectedAbilityId + DEBUG_ABILITY_COUNT) % entryCount;
            goto check_ahead;
        ahead:
            selectedAbilityId =
                (selectedAbilityId + DEBUG_ABILITY_COUNT + 1) % entryCount;
        check_ahead:
            if (gmAbilityGetDefinition(selectedAbilityId & ACTION_ID_MASK)->icon
                == 0)
                goto ahead;
        }
        seekDirection = 0;
        slSynch(1);
    }
    mnWindowSpriteRedrawSavedRect(window);
    slSynch(1);
    mnWindowClose(window, 1);
#    if !FIX_UNINITIALIZED_READ
    // UB: details is never created, but the browser closes it.
    mnWindowClose(details, 1);
#    endif
}
#endif

// Unused: requests an exit through TRANSITION_WINDOW over 24 ticks; no script
// row names it.
UNUSED static void dbIncreaseItemAndLevelRequestExit(void)
{
    FieldStateWork->transition      = SCENE_TRANSITION(TRANSITION_WINDOW, 1);
    FieldStateWork->transitionFrame = 24;
    slImportScriptSetExitRequest();
}

// Sets up the room: the window transition in, the level editor's size, and what
// each emote bubble shows.
Sint32 scInit(void)
{
    FieldStateWork->transition      = SCENE_TRANSITION(TRANSITION_WINDOW, 4);
    FieldStateWork->transitionFrame = 24;
    fdActorGetById(ACTOR_LEVEL_EDITOR)->scaleY = LEVEL_EDITOR_SCALE;
    fdActorGetById(ACTOR_LEVEL_EDITOR)->scaleX = LEVEL_EDITOR_SCALE;
#if DEBUG_ABILITY_BROWSER_AND_EMOTE_BUBBLES
    slImportActorSetAnimation(ACTOR_ELLIPSIS_BUBBLE, EMOTE_ELLIPSIS);
    slImportActorSetAnimation(ACTOR_WINCE_BUBBLE, EMOTE_WINCE);
#endif
    return 0;
}

#if !DEBUG_FORCE_SHOWS_GLYPH_CAPTIONS
// Force cast at ACTOR_PORTRAIT_BROWSER in Japanese: Menardi starts walking on
// the spot and the cat shaking its head, and once Menardi's animation moves on
// the cat is put at 312x416 on the map.
static void dbIncreaseItemAndLevelRunMotionTest(void)
{
    fdScriptStart();
    slImportActorSetAnimation(ACTOR_PORTRAIT_BROWSER, ANIM_WALK);
    slImportActorSetAnimation(ACTOR_LEVEL_EDITOR, ANIM_SHAKE_HEAD);
    fdActorWaitForAnimationChange(ACTOR_PORTRAIT_BROWSER);
    fdActorSetPos(ACTOR_LEVEL_EDITOR, 312, 416);
    fdScriptEnd();
}
#endif

#if DEBUG_FORCE_SHOWS_GLYPH_CAPTIONS
// Force cast at ACTOR_PORTRAIT_BROWSER outside Japanese: a window at the foot
// of the screen with three rows of the font's letters and marks, left open.
static void dbIncreaseItemAndLevelShowGlyphCaptions(void)
{
    WINDOW      *window;
    // LEFTOVER(frame): an unused local the ROM's frame reserves and never
    // * touches.
    UNUSED Uint8 text[32];

    window = mnWindowCreate(0, 13, 30, 6, WINDOW_FLAG_INSTANT);
    mnTextDrawStringInWindow(IncreaseItemAndLevelGlyphsUpper, window, 0, 0);
    mnTextDrawStringInWindow(IncreaseItemAndLevelGlyphsLower, window, 0, 8);
    mnTextDrawStringInWindow(IncreaseItemAndLevelGlyphsMarks, window, 0, 16);
}
#endif

// Keeps Force from pushing ACTOR_PORTRAIT_BROWSER: run as Force is cast at it,
// before the shot, this sets the effect's leaveTarget, and the shot then leaves
// its target where it is (field/script_commands_force.c).
static void dbIncreaseItemAndLevelKeepPortraitBrowserInPlace(void)
{
    FIELD_EFFECT_STATE *effectState =
        (FIELD_EFFECT_STATE *)FieldEffectStateWork;

    effectState->leaveTarget = 1;
}

// Talking to ACTOR_ICON_BROWSER: the icon browser.
static int dbIncreaseItemAndLevelOpenIconBrowser(void)
{
    return mnDebugBrowserIcons();
}

// Talking to ACTOR_PORTRAIT_BROWSER: the portrait browser.
static int dbIncreaseItemAndLevelOpenPortraitBrowser(void)
{
    return mnDebugBrowserPortraits();
}

static char IncreaseItemAndLevelLvLabel[4]     = "Lv";

static char IncreaseItemAndLevelItemPrompt[12] = "Item No:";

static char IncreaseItemAndLevelItemHelp[24]   = "A:Get Item  B:Return";

static char IncreaseItemAndLevelItemFull[20]   = "ITEM FULL........";

#if DEBUG_ABILITY_BROWSER_AND_EMOTE_BUBBLES
static char IncreaseItemAndLevelPsyPrompt[8] = "Psy No:";
#endif

#if DEBUG_ABILITY_BROWSER_AND_EMOTE_BUBBLES
static char IncreaseItemAndLevelPsyHelp[12] = "B:Return";
#endif

#if DEBUG_FORCE_SHOWS_GLYPH_CAPTIONS
// The glyph captions' first row; it has no I.
static char IncreaseItemAndLevelGlyphsUpper[28] = "A B C D E F G H J K L M N O";
#endif

#if DEBUG_FORCE_SHOWS_GLYPH_CAPTIONS
static char IncreaseItemAndLevelGlyphsLower[28] = "P Q R S T U V W X Y Z a b c";
#endif

#if DEBUG_FORCE_SHOWS_GLYPH_CAPTIONS
static char IncreaseItemAndLevelGlyphsMarks[12] = "! ? # $ %";
#endif

static SCENE_ENTRANCE IncreaseItemAndLevelEntrances[] = {
    {0, CONDITION_ALWAYS, 824, 0, 864, FACING_NORTH, 0, 280, 504, 912, 896, 0},
    {SCENE_TABLE_END},
};

// No exits.
static Uint32 IncreaseItemAndLevelExits[] = {
    SCENE_EXITS_END,
};

// The scene's actors, in the order of INCREASE_ITEM_AND_LEVEL_ACTOR_ID: the
// item, icon and portrait browsers and the level editor; outside Japanese also
// the ability browser (reachable in English and German only) and the two emote
// bubbles.
// clang-format off
static ACTOR_PLACE IncreaseItemAndLevelActorPlacements[] = {
    ACTOR_PLACEMENT(SPRITE_LADY_STATUE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        792, 0, 864, FACING_SOUTHEAST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_SATUROS, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        792, 0, 480, FACING_SOUTHEAST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_MENARDI, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        792, 0, 504, FACING_SOUTHEAST, TALK_FACING_PARTY, 0),
#if !DEBUG_ABILITY_BROWSER_AND_EMOTE_BUBBLES
    ACTOR_PLACEMENT(SPRITE_CAT, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        792, 0, 800, FACING_SOUTHEAST, TALK_FACING_PARTY, 0),
#elif !DEBUG_ABILITY_BROWSER_HIDDEN
    ACTOR_PLACEMENT(SPRITE_CAT, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        792, 0, 800, FACING_EAST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_MAN_IN_WHITE_TURBAN, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        848, 0, 864, FACING_SOUTH_SOUTHWEST, TALK_FACING_PARTY_AND_BACK, 0),
    ACTOR_PLACEMENT(SPRITE_EMOTE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        848, 0, 688, FACING_SOUTH_SOUTHWEST, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_EMOTE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        816, 0, 688, FACING_SOUTH_SOUTHWEST, TALK_FACING_KEEP, 0),
#else
    ACTOR_PLACEMENT(SPRITE_CAT, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        792, 0, 800, FACING_EAST, TALK_FACING_PARTY, 0),
    ACTOR_PLACEMENT(SPRITE_MAN_IN_WHITE_TURBAN, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        80, 0, 864, FACING_SOUTH_SOUTHWEST, TALK_FACING_PARTY_AND_BACK, 0),
    ACTOR_PLACEMENT(SPRITE_EMOTE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        848, 0, 688, FACING_SOUTH_SOUTHWEST, TALK_FACING_KEEP, 0),
    ACTOR_PLACEMENT(SPRITE_EMOTE, CONDITION_ALWAYS, MOVEMENT_TYPE_STAND,
        816, 0, 688, FACING_SOUTH_SOUTHWEST, TALK_FACING_KEEP, 0),
#endif
    {SCENE_TABLE_END},
};
// clang-format on

// Talking to each actor opens its tool; Force cast at Menardi runs a test of
// its own.
static CUE IncreaseItemAndLevelCues[] = {
    {CUE_TALK,
     ACTOR_ITEM_BROWSER, CONDITION_ALWAYS,
     SCRIPT_REF(dbIncreaseItemAndLevelSelectItem)},
    {CUE_TALK,
     ACTOR_ICON_BROWSER, CONDITION_ALWAYS,
     SCRIPT_REF(dbIncreaseItemAndLevelOpenIconBrowser)},
    {CUE_TALK,
     ACTOR_PORTRAIT_BROWSER, CONDITION_ALWAYS,
     SCRIPT_REF(dbIncreaseItemAndLevelOpenPortraitBrowser)},
    {CUE_TALK,
     ACTOR_LEVEL_EDITOR, CONDITION_ALWAYS,
     SCRIPT_REF(dbIncreaseItemAndLevelRunLevelEditor)},
#if !DEBUG_ABILITY_BROWSER_AND_EMOTE_BUBBLES
    {PSYNERGY_ON_ACTOR(ABILITY_FORCE),
     ACTOR_PORTRAIT_BROWSER, CONDITION_ALWAYS,
     SCRIPT_REF(dbIncreaseItemAndLevelRunMotionTest)},
#else
#    if !DEBUG_ABILITY_BROWSER_HIDDEN
    {CUE_TALK,
     ACTOR_ABILITY_BROWSER,
     CONDITION_ALWAYS,
     SCRIPT_REF(dbIncreaseItemAndLevelSelectAbility)},
#    endif
    {CUE_TALK,
     ACTOR_ELLIPSIS_BUBBLE,
     CONDITION_ALWAYS,
     SCRIPT_REF(dbIncreaseItemAndLevelWinceAndSpeak)},
    {CUE_TALK,
     ACTOR_WINCE_BUBBLE,
     CONDITION_ALWAYS,
     SCRIPT_REF(dbIncreaseItemAndLevelEllipsisAndSpeak)},
    {PSYNERGY_ON_ACTOR(ABILITY_FORCE),
     ACTOR_PORTRAIT_BROWSER,
     CONDITION_ALWAYS,
     SCRIPT_REF(dbIncreaseItemAndLevelShowGlyphCaptions)},
#endif
    {PSYNERGY_PHASE_ON_ACTOR(ABILITY_FORCE, PSYNERGY_PHASE_BEFORE_CAST),
     ACTOR_PORTRAIT_BROWSER, CONDITION_ALWAYS,
     SCRIPT_REF(dbIncreaseItemAndLevelKeepPortraitBrowserInPlace)},
    {CUE_TABLE_END},
};
