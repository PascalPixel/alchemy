// The Status screen of a battle: a party member's stats and conditions,
// Psynergy, Djinn and items, on four pages that A turns.

#include "../screens_internal.h"
#include "battle_menu.h"
#include "sounds.h"
#include "battle/battle.h"
#include "battle/battle_actor.h"
#include "battle/battle_state.h"
#include "battle/stubs.h"
#include "game/character.h"
#include "game/stubs.h"
#include "menu/menu.h"
#include "sound/stubs.h"
#include "text/msg_ids.h"
#include "window/battle_status.h"

// A sprite as the summary screen queues it (slOAMAddSpriteAtDepth): the depth
// queue's link, then its OAM attributes as words or as fields.
typedef struct SUMMARY_OAM
{
    union
    {
        struct
        {
            Uint8  link[4];
            Uint32 attr01;
            Uint32 attr23;
        } words;

        struct
        {
            Uint8 link[4];

            union
            {
                struct
                {
                    Uint32 attr01;
                    Uint32 attr23;
                } word;

                struct
                {
                    Uint8  y;
                    Uint8  attr0high;
                    Uint16 x           : 9;
                    Uint16 affineIndex : 5;
                    Uint16 size        : 2;
                    Uint16 tile        : 10;
                    Uint16 priority    : 2;
                    Uint16 palette     : 4;
                    Uint16 high;
                } f;
            } oam;
        };
    };
} SUMMARY_OAM;

// Where the Status screen's cursor points, in pixels.
typedef struct SUMMARY_POINT
{
    Sint32 x;
    Sint32 y;
} SUMMARY_POINT;

// The Status screen's cursor: its place in each group, the help entry it shows
// and where it points.
typedef struct STAT_CURSOR
{
    Sint8  groupPositions[8];
    Sint32 helpEntry;
    Sint32 drawnHelpEntry;
    Sint32 group;
    Sint32 groupSize;
    Sint32 column;
    Sint32 row;
} STAT_CURSOR;

// Room for the help line of an item and of a Djinni, as measured: the item line
// grows from German on, the Djinni line from French on.
#define SUMMARY_ITEM_HELP_CAPACITY  WHEN(LONG_STATUS_ITEM_HELP, 52, 32)
#define SUMMARY_DJINN_HELP_CAPACITY WHEN(LONG_STATUS_DJINN_HELP, 52, 32)
// Room for a help line no edition lengthens: no items, an item that cannot be
// used, no Djinn, a Djinni ready to summon.
#define SUMMARY_HELP_CAPACITY       32

// Japanese text is shorter: its help lines and Psynergy descriptions take
// smaller buffers, and its stat numbers sit one tile further left. It decodes
// the item, Psynergy and Djinn lines raw where the other languages copy them
// expanded (BATTLE_MENU_MESSAGE_COPY); the lines that take a number are copied
// expanded in every language.
#define SUMMARY_HELP_TEXT_LENGTH    JAPANESE_OR(64, 128)
#define SUMMARY_STAT_VALUE_X        JAPANESE_OR(176, 184)

// The condition icons the Status screen shows at most: Normal, or each
// condition the unit has, in a row.
#define STATUS_ICON_COUNT           11

// The Status screen's labels, in their message order up to MsgExp
// (OWNER_STATUS_LABEL).
typedef enum BATTLE_SUMMARY_LABEL
{
    OWNER_STATUS_LABEL_ATTACK        = 0,
    OWNER_STATUS_LABEL_DEFENSE       = 1,
    OWNER_STATUS_LABEL_AGILITY       = 2,
    OWNER_STATUS_LABEL_LUCK          = 3,
    OWNER_STATUS_LABEL_ATTRIBUTES    = 4, // "Attrib.", which nothing draws
    OWNER_STATUS_LABEL_ELEMENT_LEVEL = 5, // "Lv"
    OWNER_STATUS_LABEL_POWER         = 6,
    OWNER_STATUS_LABEL_RESIST        = 7,
    OWNER_STATUS_LABEL_CLASS         = 8, // "Class", which nothing draws
    OWNER_STATUS_LABEL_DJINN         = 9,
    OWNER_STATUS_LABEL_EXP           = 10 // MsgExp
} BATTLE_SUMMARY_LABEL;

// The message of label row (enum above), counted back from MsgExp.
#define OWNER_STATUS_LABEL(row)                                                \
    ((Sint32)MsgExp - OWNER_STATUS_LABEL_EXP + (row))

// The Status screen's pages, which A turns.
typedef enum BATTLE_SUMMARY_PAGE
{
    STATUS_PAGE_STATS    = 0,
    STATUS_PAGE_PSYNERGY = 1,
    STATUS_PAGE_DJINN    = 2,
    STATUS_PAGE_ITEMS    = 3,
    STATUS_PAGE_COUNT    = 4
} BATTLE_SUMMARY_PAGE;

// The Status screen's cursor groups, each with its table of cursor stops. The
// name, experience, HP, PP, class, Djinn and element rows
// (OwnerStatusStatCursors).
#define STATUS_CURSOR_GENERAL           0
// Attack, Defense, Agility and Luck (OwnerStatusEquipmentCursors).
#define STATUS_CURSOR_COMBAT_STATS      1
// The status icons.
#define STATUS_CURSOR_CONDITIONS        2
// The Psynergy page's rows.
#define STATUS_CURSOR_PSYNERGY          3
// The Djinn page's grid.
#define STATUS_CURSOR_DJINN             4
// The items page's rows.
#define STATUS_CURSOR_ITEMS             5

// The general group's stops (OwnerStatusStatCursors): nine for a member with
// Djinn, then the seven of one without.
#define STATUS_STAT_STOPS               9
#define STATUS_STAT_STOPS_WITHOUT_DJINN 7

// What a pass of mnBattleStatusScreenRun redraws: the whole page, for a new
// page or party member, or the lists and help line, when the cursor moves to
// another entry. Both redraw the same.
#define STATUS_REDRAW_PAGE              1
#define STATUS_REDRAW_LIST              2

// The party members who fight: the first four of the battle's party list. The
// Status screen marks the others "In the back".
#define PARTY_FRONT_ROW_SIZE            4

// The conditions the Status screen looks for stop once it shows eight.
#define STATUS_CONDITIONS_LISTED        8

// The cursor's affine index field, of a sprite with no affine transform: its
// bit 3 flips the hand horizontally, as on the stats page.
#define STATUS_CURSOR_FLIP              8
void   btObjectSpawnObjectsForListStub(Uint16 *unitIds,
                                       Sint32  refreshPoses,
                                       Sint32  releaseOthers);
Sint32 gmUnitGetExperienceForLevelStub(Sint32 member, Sint32 level);

// The four list-page scroll marks, one tile per page of four rows (Psynergy and
// items).
#define SUMMARY_DRAW_PAGE_MARKS(window, count, rowBase)                        \
    {                                                                          \
        for (j = 0; j < ((count) + 3) / 4; j++)                                \
        {                                                                      \
            Sint32 tile = PAGE_NUMBER_TILE + j;                                \
            if (j == (rowBase) / 4)                                            \
                tile = PAGE_NUMBER_LIT_TILE + j;                               \
            mnWindowSetTilemapEntry(window,                                    \
                                    tile,                                      \
                                    (window)->width - ((count) + 3) / 4 + j    \
                                        - 10,                                  \
                                    7,                                         \
                                    TILEMAP_ENTRY_PLAIN);                      \
        }                                                                      \
        mnWindowSetTilemapEntry(window,                                        \
                                STATUS_TILE_PAGES_LEFT,                        \
                                (window)->width - ((count) + 3) / 4 - 11,      \
                                7,                                             \
                                TILEMAP_ENTRY_PLAIN);                          \
        mnWindowSetTilemapEntry(window,                                        \
                                STATUS_TILE_PAGES_RIGHT,                       \
                                (window)->width - 10,                          \
                                7,                                             \
                                TILEMAP_ENTRY_PLAIN);                          \
    }

// Runs the Status screen for party member `member` until B is pressed or the
// link battle's time runs out: the party member's level, experience, HP and PP,
// class, stats, Djinn, elements and statuses, with a help line for the item
// under the cursor. With `listCount` nonzero, L and R step through the party
// members of `list` (BATTLE_UNIT_LIST_END ends it, BATTLE_UNIT_REMOVED is an
// empty place). The link timer's window is closed while it is open
// (BATTLE_MENU_STATE.timerHidden), and the party status window is redrawn on
// the way out. Returns 0. mnBattleCollectPartyCommands opens it from the Status
// command and from L or R in a party member's command row.
Sint32 mnBattleStatusScreenRun(Uint16 *list, Sint32 listCount, Sint32 member)
{
    SUMMARY_OAM        figureSprite;
    SUMMARY_OAM        cursorSprite;
    Sint32             statusSlots[STATUS_ICON_COUNT];
    Sint8              statusKinds[STATUS_ICON_COUNT];
    SUMMARY_OAM        statusSprites[STATUS_ICON_COUNT];
    SUMMARY_OAM        iconSprites[4];
    SUMMARY_OAM        portraitSprite;
    STAT_CURSOR        cursor;
    Sint32             iconSlots[4];
    Uint16             figureList[2];
    Uint16             spawnList[2];
    Uint16             itemText[64];
    Uint16             psynergyText[64];
    WIN_STATE         *state;
    WINDOW            *statusWindow;
    Sint32             redraw;
    WINDOW            *helpWindow;
    Sint32             memberIndex;
    Sint32             cursorSlot;
    SUMMARY_POINT      cursorPos;
    Sint32             portraitSlot;
    Sint32             statusCount;
    Sint32             hasDjinn;
    Sint32             shownMember;
    Sint32             page;
    Bool               figureShown;
    Uint32            *djinnList;
    Sint32             djinnCount;
    Sint32             psynergyCount;
    Sint32             itemCount;
    Sint32             keys;
    UNIT              *unit;
    Sint32             i;
    Sint32             j;
    BATTLE_MENU_STATE *navigation;
    Sint32             rowBase;
    Sint32             row;
    Sint32             groupPos;
    SUMMARY_OAM       *sprite;

    state       = (WIN_STATE *)RamHeapSlots->windowState;
    redraw      = STATUS_REDRAW_PAGE;
    memberIndex = -1;
    statusCount = 0;
    hasDjinn    = gmPartySumDjinnCountsStub(-1);
    page        = 0;
    figureShown = FALSE;
    // Room for every element's DJINN_PER_ELEMENT Djinn and the end mark.
    djinnList   = slHeapAllocateEWRAM(84 * sizeof(*djinnList));
    itemCount = psynergyCount = djinnCount = 0;
    shownMember = figureList[0] = list[0];
    figureList[1]               = BATTLE_UNIT_LIST_END;
    btActorSpawnObjectsForListStub(figureList, 1);
    portraitSlot            = slVRAMCacheAllocateEntry(512);
    navigation              = BattleMenuStateWork;
    navigation->timerHidden = 1;
    if (navigation->timerWindow != NULL)
    {
        mnWindowClose(navigation->timerWindow, 1);
        navigation->timerWindow = NULL;
    }
    slSoundPlayStub(SE_MENU_CONFIRM);

    for (i = 4; i >= 0; i--)
        cursor.groupPositions[i] = 0;
    cursor.helpEntry      = 0;
    cursor.drawnHelpEntry = 0;
    cursor.group          = STATUS_CURSOR_GENERAL;
    cursorSlot            = slVRAMCacheAllocateEntry(128);
    for (i = 0; i < STATUS_ICON_COUNT; i++)
    {
        statusSlots[i] = slVRAMCacheAllocateEntry(128);
        statusKinds[i] = OWNER_CONDITION_EMPTY;
    }
    for (i = 0; i <= 3; i++)
    {
        iconSlots[i] = slVRAMCacheAllocateEntry(128);
        iconSprites[i].oam.f.tile =
            slVRAMCacheReload(iconSlots[i], VRAM_CACHE_CLEAR);
    }
    if (listCount != 0)
    {
        for (i = 0; i <= 5; i++)
        {
            Sint32 kind = list[i];

            if (kind == BATTLE_UNIT_LIST_END)
                break;
            if (kind != BATTLE_UNIT_REMOVED && kind == member)
            {
                memberIndex = i;
                break;
            }
        }
    }
    cursorPos.x = 0;
    cursorPos.y = 0;
    statusWindow =
        mnWindowCreate(0, 0, 30, 20, WINDOW_FLAG_INSTANT | WINDOW_FLAG_UNREAD);
    helpWindow = mnWindowCreate(
        0, 14, 30, 6, WINDOW_FLAG_INSTANT | WINDOW_FLAG_TEXT_CANVAS);
    mnWindowMarkVisibleTextTiles();

    for (;;)
    {
        keys   = PerWork.repeat;
        sprite = &portraitSprite;
        mnBattleStatusDrawPageArrows(STATUS_PAGE_ARROW_VRAM);
        if (redraw != 0)
            mnPortraitLoad(member, portraitSlot);
        MENU_SPR_INIT(*sprite,
                      OBJ_SIZE_32X32 | OBJ_MODE(OBJ_MODE_SEMI_TRANSPARENT));
        sprite->oam.f.tile    = VramCacheEntries[portraitSlot].offset >> 5;
        sprite->oam.f.x       = 8;
        sprite->oam.f.y       = 24;
        sprite->oam.f.palette = PORTRAIT_PALETTE;
        slOAMAddSpriteAtDepth(sprite, OAM_DEPTH_WINDOW);

        switch (cursor.helpEntry)
        {
            case OWNER_STATUS_HELP_NAME ... OWNER_STATUS_HELP_RESIST:
            default:
                cursor.group = STATUS_CURSOR_GENERAL;
                if (hasDjinn != 0)
                    cursor.groupSize = STATUS_STAT_STOPS;
                else
                    cursor.groupSize = STATUS_STAT_STOPS_WITHOUT_DJINN;
                break;
            case OWNER_STATUS_HELP_ATTACK ... OWNER_STATUS_HELP_LUCK:
                cursor.group     = STATUS_CURSOR_COMBAT_STATS;
                cursor.groupSize = 4;
                break;
            case OWNER_STATUS_HELP_CONDITION ... OWNER_STATUS_HELP_LAST_CONDITION:
                cursor.group     = STATUS_CURSOR_CONDITIONS;
                cursor.groupSize = statusCount;
                break;
            case OWNER_STATUS_HELP_PSYNERGY_LIST:
                cursor.group     = STATUS_CURSOR_PSYNERGY;
                cursor.groupSize = psynergyCount;
                break;
            case OWNER_STATUS_HELP_DJINN_LIST:
                cursor.group     = STATUS_CURSOR_DJINN;
                cursor.groupSize = djinnCount;
                break;
            case OWNER_STATUS_HELP_ITEM_LIST:
                cursor.group     = STATUS_CURSOR_ITEMS;
                cursor.groupSize = itemCount;
                break;
        }
        mnWindowHighlightRect(statusWindow->x,
                              statusWindow->y,
                              statusWindow->width,
                              statusWindow->height,
                              WINDOW_PALETTE);

        // A turns the page; each list page starts its own group at the top.
        if (PerWork.push & KEY_A)
        {
            page                            = (page + 1) % STATUS_PAGE_COUNT;
            // page + 3 is the list group of the page after the new one, so a
            // list goes back to its top on the turn to the page before it; A
            // turns only forward, so each list still opens at its top. The
            // switch above sets the group again from the help entry.
            cursor.group                    = page + 3;
            cursor.groupPositions[page + 3] = 0;
            cursor.groupSize                = 1;
            if (page != STATUS_PAGE_STATS)
                cursor.helpEntry = page + OWNER_STATUS_HELP_LAST_CONDITION;
            else
                cursor.helpEntry = page;
            redraw = STATUS_REDRAW_PAGE;
            slSoundPlayStub(SE_MENU_CONFIRM);
        }

        if (statusCount != 0)
        {
            if ((Uint32)cursor.group <= STATUS_CURSOR_COMBAT_STATS)
            {
                groupPos = cursor.groupPositions[cursor.group];
                if (keys & KEY_DOWN)
                {
                    keys = 0;
                    slSoundPlayStub(SE_MENU_CURSOR_MOVE);
                    groupPos++;
                    if (groupPos >= cursor.groupSize)
                    {
                        groupPos = 0;
                        if (cursor.group == STATUS_CURSOR_COMBAT_STATS)
                        {
                            cursor.group = STATUS_CURSOR_CONDITIONS;
                            groupPos     = cursor.groupPositions[cursor.group];
                        }
                    }
                }
                else if (keys & KEY_UP)
                {
                    keys = 0;
                    slSoundPlayStub(SE_MENU_CURSOR_MOVE);
                    groupPos--;
                    if (groupPos < 0)
                    {
                        groupPos = cursor.groupSize - 1;
                        if (cursor.group == STATUS_CURSOR_COMBAT_STATS)
                        {
                            cursor.group = STATUS_CURSOR_CONDITIONS;
                            groupPos     = cursor.groupPositions[cursor.group];
                        }
                    }
                }
                else if (keys & KEYS_HORIZONTAL)
                {
                    keys = 0;
                    slSoundPlayStub(SE_MENU_CURSOR_MOVE);
                    cursor.group ^= STATUS_CURSOR_CONDITIONS;
                    if (PerWork.repeat & KEY_LEFT)
                        groupPos = statusCount - 1;
                    else
                        groupPos = 0;
                }
                cursor.groupPositions[cursor.group] = groupPos;
            }
            else if (cursor.group == STATUS_CURSOR_CONDITIONS)
            {
                groupPos = cursor.groupPositions[cursor.group];
                if (groupPos >= cursor.groupSize)
                    groupPos = cursor.groupSize - 1;
                if (groupPos < 0)
                {
                    cursor.group = STATUS_CURSOR_GENERAL;
                    groupPos     = cursor.groupPositions[STATUS_CURSOR_GENERAL];
                }
                else if (keys & KEY_RIGHT)
                {
                    keys = 0;
                    groupPos++;
                    if (groupPos >= cursor.groupSize)
                    {
                        cursor.group = STATUS_CURSOR_GENERAL;
                        groupPos = cursor.groupPositions[STATUS_CURSOR_GENERAL];
                    }
                    slSoundPlayStub(SE_MENU_CURSOR_MOVE);
                }
                else if (keys & KEY_LEFT)
                {
                    keys = 0;
                    groupPos--;
                    if (groupPos < 0)
                    {
                        cursor.group = STATUS_CURSOR_GENERAL;
                        groupPos = cursor.groupPositions[STATUS_CURSOR_GENERAL];
                    }
                    slSoundPlayStub(SE_MENU_CURSOR_MOVE);
                }
                else if (keys & KEYS_VERTICAL)
                {
                    keys         = 0;
                    cursor.group = STATUS_CURSOR_GENERAL;
                    groupPos     = cursor.groupPositions[STATUS_CURSOR_GENERAL];
                    slSoundPlayStub(SE_MENU_CURSOR_MOVE);
                }
                cursor.groupPositions[cursor.group] = groupPos;
            }
            else if (cursor.group == STATUS_CURSOR_PSYNERGY
                     || cursor.group == STATUS_CURSOR_ITEMS)
            {
                // Four rows a page: up and down step, left and right turn the
                // page.
                groupPos = cursor.groupPositions[cursor.group];
                if (keys & KEY_DOWN)
                {
                    keys = 0;
                    slSoundPlayStub(SE_MENU_CURSOR_MOVE);
                    redraw |= STATUS_REDRAW_LIST;
                    groupPos++;
                    if (groupPos >= cursor.groupSize)
                        groupPos = 0;
                }
                else if (keys & KEY_UP)
                {
                    keys = 0;
                    slSoundPlayStub(SE_MENU_CURSOR_MOVE);
                    redraw |= STATUS_REDRAW_LIST;
                    groupPos--;
                    if (groupPos < 0)
                        groupPos = cursor.groupSize - 1;
                }
                else if (keys & KEY_RIGHT)
                {
                    keys = 0;
                    slSoundPlayStub(SE_MENU_CURSOR_MOVE);
                    redraw   |= STATUS_REDRAW_LIST;
                    groupPos += 4;
                    if (groupPos >= cursor.groupSize)
                    {
                        if (groupPos / 4 - 1 == (cursor.groupSize - 1) / 4)
                            groupPos -= groupPos / 4 * 4;
                        else
                            groupPos = cursor.groupSize - 1;
                    }
                }
                else if (keys & KEY_LEFT)
                {
                    keys = 0;
                    slSoundPlayStub(SE_MENU_CURSOR_MOVE);
                    redraw   |= STATUS_REDRAW_LIST;
                    groupPos -= 4;
                    if (groupPos < 0)
                        groupPos =
                            cursor.groupSize / 4 * 4 + (groupPos + 4) % 4;
                }
                if (groupPos >= cursor.groupSize)
                    groupPos = cursor.groupSize - 1;
                if (groupPos < 0)
                    groupPos = 0;
                cursor.groupPositions[cursor.group] = groupPos;
            }
            else if (cursor.group == STATUS_CURSOR_DJINN)
            {
                // Three Djinn a column, stepped as the list pages' rows are,
                // except that Right into a short last column goes back to the
                // first column, where the lists' Right into a short last page
                // stops on its last entry; so the two stay apart.
                Sint32 djinnPos = cursor.groupPositions[cursor.group];

                if (keys & KEY_DOWN)
                {
                    keys = 0;
                    slSoundPlayStub(SE_MENU_CURSOR_MOVE);
                    redraw |= STATUS_REDRAW_LIST;
                    djinnPos++;
                    if (djinnPos >= cursor.groupSize)
                        djinnPos = 0;
                }
                else if (keys & KEY_UP)
                {
                    keys = 0;
                    slSoundPlayStub(SE_MENU_CURSOR_MOVE);
                    redraw |= STATUS_REDRAW_LIST;
                    djinnPos--;
                    if (djinnPos < 0)
                        djinnPos = cursor.groupSize - 1;
                }
                else if (keys & KEY_RIGHT)
                {
                    keys = 0;
                    slSoundPlayStub(SE_MENU_CURSOR_MOVE);
                    redraw   |= STATUS_REDRAW_LIST;
                    djinnPos += 3;
                    if (djinnPos >= cursor.groupSize)
                        djinnPos = djinnPos % 3;
                }
                else if (keys & KEY_LEFT)
                {
                    keys = 0;
                    slSoundPlayStub(SE_MENU_CURSOR_MOVE);
                    redraw   |= STATUS_REDRAW_LIST;
                    djinnPos -= 3;
                    if (djinnPos < 0)
                        djinnPos =
                            cursor.groupSize / 3 * 3 + (djinnPos + 3) % 3;
                }
                if (djinnPos >= cursor.groupSize)
                    djinnPos = cursor.groupSize - 1;
                if (djinnPos < 0)
                    djinnPos = 0;
                cursor.groupPositions[cursor.group] = djinnPos;
            }
        }

        if (cursor.group == STATUS_CURSOR_GENERAL)
        {
            const BATTLE_SUMMARY_STAT_CURSOR *stop;
            Sint32 k = cursor.groupPositions[cursor.group];

            if (hasDjinn == 0)
                k += STATUS_STAT_STOPS;
            stop             = &OwnerStatusStatCursors[k];
            cursor.helpEntry = stop->entry;
            cursor.column    = stop->column;
            cursor.row       = stop->row;
            mnWindowHighlightRect(statusWindow->x + stop->highlightColumn + 1,
                                  statusWindow->y + stop->highlightRow + 1,
                                  stop->highlightWidth,
                                  1,
                                  HIGHLIGHT_PALETTE);
        }
        else if (cursor.group == STATUS_CURSOR_COMBAT_STATS)
        {
            cursor.helpEntry =
                OwnerStatusEquipmentCursors[cursor.groupPositions[cursor.group]]
                    .entry;
            cursor.column =
                OwnerStatusEquipmentCursors[cursor.groupPositions[cursor.group]]
                    .column;
            cursor.row =
                OwnerStatusEquipmentCursors[cursor.groupPositions[cursor.group]]
                    .row;
        }
        else if (cursor.group == STATUS_CURSOR_CONDITIONS)
        {
            cursor.helpEntry =
                OwnerStatusConditionCursors[cursor.groupPositions[cursor.group]]
                    .entry;
            cursor.column =
                OwnerStatusConditionCursors[cursor.groupPositions[cursor.group]]
                    .column;
            cursor.row =
                OwnerStatusConditionCursors[cursor.groupPositions[cursor.group]]
                    .row;
            if (statusKinds[0] == OWNER_CONDITION_NORMAL)
                mnWindowHighlightRect(statusWindow->x + 15,
                                      statusWindow->y + 1,
                                      10,
                                      1,
                                      HIGHLIGHT_PALETTE);
            else
                mnWindowHighlightRect(statusWindow->x + cursor.column + 1,
                                      statusWindow->y + cursor.row + 1,
                                      2,
                                      2,
                                      HIGHLIGHT_PALETTE);
        }
        else if (cursor.group == STATUS_CURSOR_PSYNERGY
                 || cursor.group == STATUS_CURSOR_ITEMS)
        {
            Sint8 pos  = cursor.groupPositions[cursor.group];

            cursor.row = (Sint8)(pos % 4) * 2 + 8;
            if (cursor.group == STATUS_CURSOR_PSYNERGY)
                cursor.column = -2;
            else
                cursor.column = -1;
            mnWindowHighlightRect(statusWindow->x + 1,
                                  statusWindow->y + cursor.row + 1,
                                  20,
                                  1,
                                  HIGHLIGHT_PALETTE);
        }
        else
        {
            Sint32 pos    = cursor.groupPositions[STATUS_CURSOR_DJINN];

            cursor.row    = (Sint8)(pos % 3) * 2 + 9;
            cursor.column = (Sint8)(pos / 3) * 7 - 2;
            mnWindowHighlightRect(statusWindow->x + cursor.column + 3,
                                  statusWindow->y + cursor.row + 1,
                                  7,
                                  1,
                                  HIGHLIGHT_PALETTE);
        }
        if (cursor.drawnHelpEntry != cursor.helpEntry)
        {
            cursor.drawnHelpEntry  = cursor.helpEntry;
            redraw                |= STATUS_REDRAW_LIST;
        }
        cursorPos.x = cursor.column * 8;
        cursorPos.y = cursor.row * 8;

        // The member's battle figure, respawned when L or R changes the member.
        if (shownMember != member)
        {
            spawnList[0] = member;
            spawnList[1] = BATTLE_UNIT_LIST_END;
            btObjectDestroySpritesStub(shownMember);
            shownMember = member;
            btObjectSpawnObjectsForListStub(spawnList, 1, 0);
            figureShown = FALSE;
        }
        {
            SUMMARY_OAM *figure = btObjectGetStub(member)->object->records;

            MENU_SPR_INIT(figureSprite,
                          OBJ_SIZE_64X64 | OBJ_256_COLORS
                              | OBJ_MODE(OBJ_MODE_SEMI_TRANSPARENT));
            if (figure != NULL)
            {
                figureSprite.oam.f.tile = figure->oam.f.tile;
                figureSprite.oam.f.x    = 172;
                figureSprite.oam.f.y    = 56;
                if (figureShown != 0)
                    slOAMAddSpriteAtDepth(&figureSprite, OAM_DEPTH_WINDOW);
                figureShown = TRUE;
            }
        }

        MENU_SPR_INIT(cursorSprite,
                      OBJ_SIZE_16X16 | OBJ_MODE(OBJ_MODE_SEMI_TRANSPARENT));
        cursorSprite.oam.f.tile =
            slVRAMCacheReload(cursorSlot, PointingHandTiles);
        {
            Sint32 bob = TickCount & 4;
            Sint32 x   = statusWindow->x * 8 + cursorPos.x + 16;

            cursorSprite.oam.f.x =
                page == STATUS_PAGE_STATS ? x - bob / 4 : x + bob / 4;
        }
        cursorSprite.oam.f.y = cursorPos.y + statusWindow->y * 8
                             - (Sint32)(TickCount & 4) / 4 + 16;
        if (page != STATUS_PAGE_STATS)
            cursorSprite.oam.f.affineIndex = 0;
        else
            cursorSprite.oam.f.affineIndex = STATUS_CURSOR_FLIP;
        slOAMAddSpriteAtDepth(&cursorSprite, OAM_DEPTH_WINDOW + 1);

        if (redraw != 0)
        {

            unit = gmUnitGet(member);
            if (page == STATUS_PAGE_STATS)
                mnTextFillCanvasBackground();

            if (page == STATUS_PAGE_ITEMS)
            {
                // Items: those the member can use in battle first.
                Uint16 *entries = BattleMenuStateWork->listAbilities;
                Sint32  count;
                Sint32  index;
                Sint32  item;
                Sint32  row;

                count = 0;
                j     = -1;
                for (index = 0; index != INVENTORY_SLOTS
                                && (item = unit->inventory[index]) != 0;
                     index++)
                {
                    gmItemGetDefinitionStub(item);
                    if (mnItemCheckBattleUse(member, item)
                        == ITEM_BATTLE_USE_OK)
                        entries[count++] = item;
                }
                for (index = 0; index != INVENTORY_SLOTS
                                && (item = unit->inventory[index]) != 0;
                     index++)
                {
                    gmItemGetDefinitionStub(item);
                    if (mnItemCheckBattleUse(member, item)
                        != ITEM_BATTLE_USE_OK)
                        entries[count++] = item;
                }
                entries[count] = 0;
                itemCount      = count;
                if (count <= cursor.groupPositions[STATUS_CURSOR_ITEMS])
                    cursor.groupPositions[STATUS_CURSOR_ITEMS] = count - 1;
                rowBase = cursor.groupPositions[STATUS_CURSOR_ITEMS] / 4 * 4;
                row = (Sint8)(cursor.groupPositions[STATUS_CURSOR_ITEMS] % 4);
                if (count != 0)
                {
                    Uint16 *entry = entries + rowBase + row;

                    // An item whose Psynergy works only outside battle says so.
                    if (mnItemCheckBattleUse(member, *entry)
                        == ITEM_BATTLE_USE_NOT_IN_BATTLE)
                        BATTLE_MENU_MESSAGE_COPY(
                            (Sint32)MsgBattleItemUnavailable,
                            itemText,
                            SUMMARY_HELP_CAPACITY);
                    else
                        BATTLE_MENU_MESSAGE_COPY(
                            (*entry & INVENTORY_ITEM_ID_MASK)
                                + (Sint32)MsgItemDescription,
                            itemText,
                            SUMMARY_ITEM_HELP_CAPACITY);
                }
                else
                {
                    BATTLE_MENU_MESSAGE_COPY((Sint32)MsgBattleNoItems,
                                             itemText,
                                             SUMMARY_HELP_CAPACITY);
                }
                BATTLE_CLEAR_PAGE(statusWindow);
                mnWindowMapTextCanvasTiles(helpWindow->x,
                                           helpWindow->y,
                                           helpWindow->width,
                                           helpWindow->height,
                                           0);
                mnTextFillCanvasBackground();
                mnTextDrawWideStringAtOffset(itemText, helpWindow, 0, 20);
                if (rowBase != j)
                {
                    mnWindowDrawDividerLine(statusWindow, 0, 16, 29, 16);
                    for (j = 0; j <= 3 && (item = entries[rowBase + j]) != 0;
                         j++)
                    {
                        gmItemGetDefinitionStub(item);
                        mnTextSetColor(TEXT_COLOR_WHITE);
                        if (mnItemCheckBattleUse(member, item)
                            != ITEM_BATTLE_USE_OK)
                            mnTextSetColor(TEXT_COLOR_YELLOW);
                        else if (item & INVENTORY_BROKEN)
                            mnTextSetColor(TEXT_COLOR_RED);
                        mnTextDrawMessageAsTiles((item & INVENTORY_ITEM_ID_MASK)
                                                     + (Sint32)MsgItemName,
                                                 statusWindow,
                                                 32,
                                                 64 + j * 16);
                        mnTextSetColor(TEXT_COLOR_WHITE);
                        iconSprites[j].oam.f.tile =
                            mnItemIconLoadIntoSlot(item, iconSlots[j]);
                    }
                    {
                        // Default: tile 0 until each empty row reloads its own
                        // slot.
                        Sint32 blankTile = 0;

                        for (; j <= 3; j++)
                        {
                            blankTile = slVRAMCacheReload(iconSlots[j],
                                                          VRAM_CACHE_CLEAR);
                            iconSprites[j].oam.f.tile = blankTile;
                        }
                    }
                }
                if (count > 4)
                    SUMMARY_DRAW_PAGE_MARKS(statusWindow, count, rowBase);
            }
            else if (page == STATUS_PAGE_PSYNERGY)
            {
                // Battle Psynergy: grey when it cannot be used in battle, red
                // when the PP are short, another colour while Psynergy is
                // sealed.
                Uint16 *entries = BattleMenuStateWork->listAbilities;
                Sint32  count;
                Sint32  shownRow;
                Sint32  index;
                Sint32  id;

                count = 0;
                j     = -1;
                mnWindowSpriteRedrawSavedRect(statusWindow);
                shownRow = j;
                for (index = 0; index != PSYNERGY_SLOTS
                                && (id = unit->psynergy[index].encodedAction
                                       & PSYNERGY_ABILITY_MASK)
                                       != 0;
                     index++)
                {
                    if (gmAbilityGetDefinitionStub(id)->flags
                        & ABILITY_USABLE_IN_BATTLE)
                        entries[count++] = id;
                }
                entries[count] = 0;
                psynergyCount  = count;
                if (count <= cursor.groupPositions[STATUS_CURSOR_PSYNERGY])
                    cursor.groupPositions[STATUS_CURSOR_PSYNERGY] = count - 1;
                rowBase = cursor.groupPositions[STATUS_CURSOR_PSYNERGY] / 4 * 4;
                row =
                    (Sint8)(cursor.groupPositions[STATUS_CURSOR_PSYNERGY] % 4);
                if (rowBase != j || row != shownRow)
                {
                    state->holdTilemapUpload = 1;
                    mnTextFillCanvasBackground();
                    if (count != 0)
                        BATTLE_MENU_MESSAGE_COPY(
                            (entries[rowBase + row] & PSYNERGY_ABILITY_MASK)
                                + (Sint32)MsgAbilityDescription,
                            psynergyText,
                            BATTLE_MENU_MESSAGE_CAPACITY);
                    else
                        BATTLE_MENU_MESSAGE_COPY((Sint32)MsgBattleNoPsynergy,
                                                 psynergyText,
                                                 BATTLE_MENU_MESSAGE_CAPACITY);
                    BATTLE_CLEAR_PAGE(statusWindow);
                    mnWindowMapTextCanvasTiles(helpWindow->x,
                                               helpWindow->y,
                                               helpWindow->width,
                                               helpWindow->height,
                                               0);
                    mnTextDrawWideStringAtOffset(
                        psynergyText, helpWindow, 0, 20);
                    if (rowBase != j)
                    {
                        mnWindowDrawDividerLine(statusWindow, 0, 16, 29, 16);
                        for (j = 0; j <= 3 && (id = entries[rowBase + j]) != 0;
                             j++)
                        {
                            ABILITY_DEFINITION *ability =
                                gmAbilityGetDefinitionStub(id);
                            Sint32 range;
                            Sint32 tileFlags;

                            mnWindowSetTilemapEntry(statusWindow,
                                                    WINDOW_TILE_PP_LABEL,
                                                    11,
                                                    j * 2 + 8,
                                                    TILEMAP_ENTRY_PLAIN);
                            mnWindowSetTilemapEntry(statusWindow,
                                                    WINDOW_TILE_PP_LABEL_END,
                                                    12,
                                                    j * 2 + 8,
                                                    TILEMAP_ENTRY_PLAIN);
                            iconSprites[j].oam.f.tile =
                                mnAbilityIconLoadIntoSlot(id, iconSlots[j]);
                            if (!(ability->flags & ABILITY_USABLE_IN_BATTLE))
                                mnTextSetColor(TEXT_COLOR_YELLOW);
                            else if (ability->ppCost > unit->pp)
                                mnTextSetColor(TEXT_COLOR_RED);
                            else if (unit->psySeal != 0)
                                mnTextSetColor(TEXT_COLOR_PINK);
                            tileFlags          = TILEMAP_ENTRY_PLAIN;
                            state->textPalette = BASIC_COLORS_PALETTE;
                            mnTextDrawMessageAsTiles(
                                id + (Sint32)MsgAbilityName,
                                statusWindow,
                                16,
                                64 + j * 16);
                            mnTextDrawNumberAtOffset(ability->ppCost,
                                                     2,
                                                     statusWindow,
                                                     104,
                                                     64 + j * 16);
                            mnTextSetColor(TEXT_COLOR_WHITE);
                            state->textPalette = WINDOW_PALETTE;
                            if (ability->element != ELEMENT_NONE)
                                mnWindowSetTilemapEntry(statusWindow,
                                                        ELEMENT_ICON_TILE
                                                            + ability->element,
                                                        15,
                                                        j * 2 + 8,
                                                        tileFlags);
                            range = ability->range;
                            if (range == ABILITY_RANGE_ALL)
                                range = RANGE_ICON_ALL;
                            else
                                range--;
                            mnRangeIconDraw(
                                statusWindow, 16, j * 2 + 8, range, 0);
                        }
                        {
                            // Default: tile 0 until each empty row reloads its
                            // own slot.
                            Sint32 blankTile = 0;

                            for (; j <= 3; j++)
                            {
                                blankTile = slVRAMCacheReload(iconSlots[j],
                                                              VRAM_CACHE_CLEAR);
                                iconSprites[j].oam.f.tile = blankTile;
                            }
                        }
                    }
                    if (count > 4)
                        SUMMARY_DRAW_PAGE_MARKS(statusWindow, count, rowBase);
                    state->dirty             = 1;
                    state->holdTilemapUpload = 0;
                }
            }
            else if (page == STATUS_PAGE_DJINN)
            {
                // Djinn: each element's set ones, then those on standby or
                // recovering (BATTLE_DJINN_UNSET, the turns left in
                // BATTLE_DJINN_TURNS).
                Sint32 rowBase   = 0;
                Sint32 shownBase = -1;
                Sint32 released  = 0;
                Sint32 element;
                Sint32 bit;
                Uint32 entry;

                mnWindowSpriteRedrawSavedRect(statusWindow);
                mnWindowMapTextCanvasTiles(helpWindow->x,
                                           helpWindow->y,
                                           helpWindow->width,
                                           helpWindow->height,
                                           0);
                mnWindowDrawDividerLine(statusWindow, 0, 16, 29, 16);
                djinnCount = 0;
                for (element = 0; element < ELEMENT_COUNT; element++)
                {
                    for (bit = 0; bit < DJINN_PER_ELEMENT; bit++)
                    {
                        if (unit->djinnSet[element] & (1 << bit))
                        {
                            djinnList[djinnCount] =
                                (element << BATTLE_DJINN_ELEMENT_SHIFT) | bit;
                            djinnCount++;
                        }
                        else if (unit->djinnHeld[element] & (1 << bit))
                        {
                            DJINN_RECOVERY_LIST *recovery =
                                &((DJINN_RECOVERY_TABLE *)
                                      gmDjinnGetRecoveryTableStub((Uint32)member
                                                                  > ALLY_MAX))
                                     ->list;
                            Sint32 k;
                            Sint32 value;

                            for (k = 0;
                                 k < recovery->count
                                 && !(recovery->entries[k].unitId == member
                                      && recovery->entries[k].element == element
                                      && recovery->entries[k].index == bit);
                                 k++)
                                ;
                            value = (element << BATTLE_DJINN_ELEMENT_SHIFT)
                                  | bit | BATTLE_DJINN_UNSET;
                            djinnList[djinnCount] = value;
                            if (recovery->entries[k].turns > 0)
                                djinnList[djinnCount] =
                                    value
                                    | (recovery->entries[k].turns
                                       << BATTLE_DJINN_TURNS_SHIFT);
                            djinnCount++;
                        }
                    }
                }
                djinnList[djinnCount] = BATTLE_DJINN_END;
                if (cursor.groupPositions[STATUS_CURSOR_DJINN] >= djinnCount)
                    cursor.groupPositions[STATUS_CURSOR_DJINN] = djinnCount - 1;
                entry = djinnList[cursor.groupPositions[STATUS_CURSOR_DJINN]];
                state->holdTilemapUpload = 1;
                if (djinnCount != 0)
                {
                    mnMessageArgumentClearAll();
                    if (entry & BATTLE_DJINN_UNSET)
                    {
                        if (entry & BATTLE_DJINN_TURNS)
                        {
                            MESSAGE_PUSH_NUMBER((entry & BATTLE_DJINN_TURNS)
                                                >> BATTLE_DJINN_TURNS_SHIFT);
                            BATTLE_MENU_MESSAGE_COPY(
                                BATTLE_DJINNI(entry) + (Sint32)MsgDjinnEffect,
                                psynergyText,
                                SUMMARY_DJINN_HELP_CAPACITY);
                        }
                        else
                        {
                            mnMessageCopyExpanded((Sint32)MsgReadyToSummon,
                                                  psynergyText,
                                                  SUMMARY_HELP_CAPACITY);
                        }
                    }
                    else
                    {
                        BATTLE_MENU_MESSAGE_COPY(BATTLE_DJINNI(entry)
                                                     + (Sint32)MsgDjinnEffect,
                                                 psynergyText,
                                                 SUMMARY_DJINN_HELP_CAPACITY);
                    }
                }
                else
                {
                    BATTLE_MENU_MESSAGE_COPY((Sint32)MsgNoDjinn,
                                             psynergyText,
                                             SUMMARY_HELP_CAPACITY);
                }
                state->holdTilemapUpload = released;
                mnTextFillCanvasBackground();
                mnTextDrawWideStringAtOffset(psynergyText, helpWindow, 0, 20);
                if (rowBase != shownBase)
                {
                    Uint32 shown;
                    Sint32 column;
                    Sint32 tileRow;

                    for (j = 0; j <= 8; j++)
                    {
                        // rowBase is this page's 0, as pages 1 and 3 index
                        // their lists.
                        shown   = djinnList[rowBase + j];
                        column  = j / 3 * 7;
                        tileRow = j % 3 * 2 + 9;
                        if (shown == BATTLE_DJINN_END)
                            break;
                        mnWindowSetTilemapEntry(statusWindow,
                                                BATTLE_DJINN_ELEMENT_OF(shown)
                                                    + ELEMENT_ICON_TILE,
                                                column,
                                                tileRow,
                                                TILEMAP_ENTRY_PLAIN);
                        if (shown & BATTLE_DJINN_TURNS)
                            mnTextSetColor(TEXT_COLOR_YELLOW);
                        else if (shown & BATTLE_DJINN_UNSET)
                            mnTextSetColor(TEXT_COLOR_RED);
                        mnTextDrawMessageAsTiles(BATTLE_DJINNI(shown)
                                                     + (Sint32)MsgDjinnName,
                                                 statusWindow,
                                                 column * 8 + 8,
                                                 tileRow * 8);
// Spanish and Italian leave a recovering Djinni's turns off the list.
#if !STATUS_DJINN_TURNS_HIDDEN
                        if (shown & BATTLE_DJINN_TURNS)
                            mnTextDrawNumberAtOffset(
                                (shown & BATTLE_DJINN_TURNS)
                                    >> BATTLE_DJINN_TURNS_SHIFT,
                                2,
                                statusWindow,
                                column * 8 + 40,
                                tileRow * 8);
#endif
                        mnTextSetColor(TEXT_COLOR_WHITE);
                    }
                }
                // LEFTOVER(template): the scroll marks under a count past four,
                // as mnBattleStatusScreenRun's item and Psynergy pages draw
                // theirs with SUMMARY_DRAW_PAGE_MARKS; this page's count stays
                // 0; as no arm.
                if (released > 4)
                    SUMMARY_DRAW_PAGE_MARKS(statusWindow, released, rowBase);
                state->dirty             = 1;
                state->holdTilemapUpload = 0;
            }

            if (redraw != 0)
            {
                if (page == STATUS_PAGE_STATS)
                {
                    BATTLE_CLEAR_PAGE(statusWindow);
                    mnWindowMapTextCanvasTiles(helpWindow->x,
                                               helpWindow->y,
                                               helpWindow->width,
                                               helpWindow->height,
                                               page);
                    mnWindowDrawDividerLine(statusWindow, 0, 14, 29, 14);
                }
                mnTextDrawStringAtOffset(unit->name, statusWindow, 0, 0);
                if (memberIndex >= PARTY_FRONT_ROW_SIZE)
                    mnTextDrawMessageAsTiles(
                        (Sint32)MsgInTheBack, statusWindow, 40, 16);
#if BATTLE_LABELS_BY_HEADER_LANGUAGE
                // The European editions share one image and choose the level's
                // label, drawing the name again under it, at run time.
                switch (slGetLanguage())
                {
                    case CARTRIDGE_LANGUAGE_FRENCH:
                        mnTextDrawStringAtOffset(
                            unit->name, statusWindow, 0, 0);
                        mnTextDrawStringAtOffset(
                            OwnerStatusNivString, statusWindow, 51, 0);
                        mnTextDrawNumberInWindow(
                            unit->level, 2, statusWindow, 72, 0);
                        break;
                    case CARTRIDGE_LANGUAGE_SPANISH:
                        mnTextDrawStringAtOffset(
                            unit->name, statusWindow, 0, 0);
                        mnTextDrawStringAtOffset(
                            OwnerStatusNvString, statusWindow, 56, 0);
                        mnTextDrawNumberInWindow(
                            unit->level, 2, statusWindow, 72, 0);
                        break;
                    default:
                        mnTextDrawStringAtOffset(
                            unit->name, statusWindow, 0, 0);
                        mnTextDrawStringAtOffset(
                            OwnerStatusLevelString, statusWindow, 56, 0);
                        mnTextDrawNumberInWindow(
                            unit->level, 2, statusWindow, 72, 0);
                        break;
                }
#else
                mnTextDrawStringAtOffset(
                    OwnerStatusLevelString, statusWindow, 56, 0);
                mnTextDrawNumberInWindow(unit->level, 2, statusWindow, 72, 0);
#endif
                mnTextDrawMessageAsTiles((Sint32)MsgExp, statusWindow, 0, 8);
                mnTextDrawNumberInWindow(
                    unit->experience, 8, statusWindow, 40, 8);
#if BATTLE_LABELS_BY_HEADER_LANGUAGE
                switch (slGetLanguage())
                {
                    case CARTRIDGE_LANGUAGE_GERMAN:
                        mnTextDrawStringAtOffset(
                            OwnerStatusKpString, statusWindow, 40, 24);
                        break;
                    case CARTRIDGE_LANGUAGE_FRENCH:
                    case CARTRIDGE_LANGUAGE_SPANISH:
                        mnTextDrawStringAtOffset(
                            OwnerStatusPvString, statusWindow, 40, 24);
                        break;
                    case CARTRIDGE_LANGUAGE_ITALIAN:
                        mnTextDrawStringAtOffset(
                            OwnerStatusHpString, statusWindow, 40, 24);
                        break;
                }
#else
                mnTextDrawStringAtOffset(
                    OwnerStatusHpString, statusWindow, 40, 24);
#endif
                mnTextDrawNumberInWindow(unit->hp, 4, statusWindow, 56, 24);
                mnTextDrawStringAtOffset(
                    OwnerStatusSlashString, statusWindow, 88, 24);
                mnTextDrawNumberInWindow(unit->hpMax, 4, statusWindow, 96, 24);
                mnTextDrawStringAtOffset(
                    OwnerStatusPpString, statusWindow, 40, 32);
                mnTextDrawNumberInWindow(unit->pp, 4, statusWindow, 56, 32);
                mnTextDrawStringAtOffset(
                    OwnerStatusSlashString, statusWindow, 88, 32);
                mnTextDrawNumberInWindow(unit->ppMax, 4, statusWindow, 96, 32);
                mnTextDrawMessageAsTiles(
                    OWNER_STATUS_LABEL(OWNER_STATUS_LABEL_ATTACK),
                    statusWindow,
                    136,
                    16);
                mnTextDrawNumberInWindow(
                    unit->attack, 3, statusWindow, SUMMARY_STAT_VALUE_X, 16);
                mnTextDrawMessageAsTiles(
                    OWNER_STATUS_LABEL(OWNER_STATUS_LABEL_DEFENSE),
                    statusWindow,
                    136,
                    24);
                mnTextDrawNumberInWindow(
                    unit->defense, 3, statusWindow, SUMMARY_STAT_VALUE_X, 24);
                mnTextDrawMessageAsTiles(
                    OWNER_STATUS_LABEL(OWNER_STATUS_LABEL_AGILITY),
                    statusWindow,
                    136,
                    32);
                mnTextDrawNumberInWindow(
                    unit->agility, 3, statusWindow, SUMMARY_STAT_VALUE_X, 32);
                mnTextDrawMessageAsTiles(
                    OWNER_STATUS_LABEL(OWNER_STATUS_LABEL_LUCK),
                    statusWindow,
                    136,
                    40);
                mnTextDrawNumberInWindow(
                    unit->luck, 3, statusWindow, SUMMARY_STAT_VALUE_X, 40);
                mnTextDrawMessageAsTiles(
                    (Sint32)MsgClassName + unit->classId, statusWindow, 0, 48);
                if (page == STATUS_PAGE_STATS)
                {
                    if (hasDjinn != 0)
                        mnTextDrawMessageAsTiles(
                            OWNER_STATUS_LABEL(OWNER_STATUS_LABEL_DJINN),
                            statusWindow,
                            0,
                            72);
                    mnTextDrawMessageAsTiles(
                        OWNER_STATUS_LABEL(OWNER_STATUS_LABEL_ELEMENT_LEVEL),
                        statusWindow,
                        0,
                        80);
                    mnTextDrawMessageAsTiles(
                        OWNER_STATUS_LABEL(OWNER_STATUS_LABEL_POWER),
                        statusWindow,
                        0,
                        88);
                    mnTextDrawMessageAsTiles(
                        OWNER_STATUS_LABEL(OWNER_STATUS_LABEL_RESIST),
                        statusWindow,
                        0,
                        96);
                    for (j = 0; j < ELEMENT_COUNT; j++)
                    {
                        Sint32 iconRow = 1;

                        if (hasDjinn != 0)
                            iconRow = 0;
                        mnWindowSetTilemapEntry(statusWindow,
                                                ELEMENT_ICON_TILE + j,
                                                7 + j * 4,
                                                iconRow + 8,
                                                TILEMAP_ENTRY_PLAIN);
                        if (hasDjinn != 0)
                        {
                            mnTextDrawNumberInWindow(unit->djinnSetCounts[j],
                                                     1,
                                                     statusWindow,
                                                     40 + j * 32,
                                                     72);
                            mnTextDrawStringAtOffset(OwnerStatusSlashString,
                                                     statusWindow,
                                                     48 + j * 32,
                                                     72);
                            mnTextDrawNumberInWindow(unit->djinnHeldCounts[j],
                                                     1,
                                                     statusWindow,
                                                     48 + j * 32 + 8,
                                                     72);
                        }
                        mnTextDrawNumberInWindow(
                            gmUnitGetElementLevelStub(member, j),
                            2,
                            statusWindow,
                            48 + j * 32,
                            80);
                        mnTextDrawNumberInWindow(unit->element[j].power,
                                                 3,
                                                 statusWindow,
                                                 40 + j * 32,
                                                 88);
                        mnTextDrawNumberInWindow(unit->element[j].resistance,
                                                 3,
                                                 statusWindow,
                                                 40 + j * 32,
                                                 96);
                    }
                }

                // The status icons, as The Broken Seal orders them.
                i = 0;
                if (unit->hp == 0)
                {
                    statusKinds[0] = OWNER_CONDITION_DOWNED;
                    i              = 1;
                }
                do
                {
                    if (unit->curse != 0)
                    {
                        statusKinds[i++] = OWNER_CONDITION_CURSED_ITEM;
                    }
                    if (i >= STATUS_CONDITIONS_LISTED)
                        break;
                    if (unit->grimReaper != 0)
                    {
                        statusKinds[i++] = OWNER_CONDITION_GRIM_REAPER;
                    }
                    if (i >= STATUS_CONDITIONS_LISTED)
                        break;
                    if (unit->poison == POISON_NORMAL)
                    {
                        statusKinds[i++] = OWNER_CONDITION_POISON;
                    }
                    if (i >= STATUS_CONDITIONS_LISTED)
                        break;
                    if (unit->poison == POISON_VENOM)
                    {
                        statusKinds[i++] = OWNER_CONDITION_DEADLY_POISON;
                    }
                    if (i >= STATUS_CONDITIONS_LISTED)
                        break;
                    if (unit->psySeal != 0)
                    {
                        statusKinds[i++] = OWNER_CONDITION_PSYNERGY_SEALED;
                    }
                    if (i >= STATUS_CONDITIONS_LISTED)
                        break;
                    if (unit->stun != 0)
                    {
                        statusKinds[i++] = OWNER_CONDITION_STUN;
                    }
                    if (i >= STATUS_CONDITIONS_LISTED)
                        break;
                    if (unit->sleep != 0)
                    {
                        statusKinds[i++] = OWNER_CONDITION_SLEEP;
                    }
                    if (i >= STATUS_CONDITIONS_LISTED)
                        break;
                    if (unit->haunt != 0)
                    {
                        statusKinds[i++] = OWNER_CONDITION_HAUNT;
                    }
                    if (i >= STATUS_CONDITIONS_LISTED)
                        break;
                    if (unit->delusion != 0)
                    {
                        statusKinds[i++] = OWNER_CONDITION_DELUSION;
                    }
                    if (i >= STATUS_CONDITIONS_LISTED)
                        break;
                    if (unit->attackTurns != 0)
                    {
                        if (unit->attackStage > 0)
                        {
                            statusKinds[i++] = OWNER_CONDITION_ATTACK_UP;
                        }
                        if (unit->attackStage < 0)
                        {
                            statusKinds[i++] = OWNER_CONDITION_ATTACK_DOWN;
                        }
                    }
                    if (i >= STATUS_CONDITIONS_LISTED)
                        break;
                    if (unit->defenseTurns != 0)
                    {
                        if (unit->defenseStage > 0)
                        {
                            statusKinds[i++] = OWNER_CONDITION_DEFENSE_UP;
                        }
                        if (unit->defenseStage < 0)
                        {
                            statusKinds[i++] = OWNER_CONDITION_DEFENSE_DOWN;
                        }
                    }
                    if (i >= STATUS_CONDITIONS_LISTED)
                        break;
                    if (unit->resistanceTurns != 0)
                    {
                        if (unit->resistanceStage > 0)
                        {
                            statusKinds[i++] = OWNER_CONDITION_RESISTANCE_UP;
                        }
                        if (unit->resistanceStage < 0)
                        {
                            statusKinds[i++] = OWNER_CONDITION_RESISTANCE_DOWN;
                        }
                    }
                    if (i >= STATUS_CONDITIONS_LISTED)
                        break;
                    if (unit->agilityStage > 0)
                    {
                        statusKinds[i++] = OWNER_CONDITION_AGILITY_UP;
                    }
                    if (unit->agilityStage < 0)
                    {
                        statusKinds[i++] = OWNER_CONDITION_AGILITY_DOWN;
                    }
                } while (0);
                for (j = 0; j < i; j++)
                    mnMiscellaneousIconLoadIntoSlot(statusKinds[j],
                                                    statusSlots[j]);
                if (i == 0)
                {
                    statusKinds[0] = OWNER_CONDITION_NORMAL;
                    i              = 1;
                }
                if (i < STATUS_ICON_COUNT)
                {
                    for (j = i; j < STATUS_ICON_COUNT; j++)
                        statusKinds[j] = OWNER_CONDITION_EMPTY;
                }
                statusCount = i;
                if (statusKinds[0] == OWNER_CONDITION_NORMAL)
                    mnTextDrawMessageAsTiles(unit->hp != 0
                                                 ? (Sint32)MsgNormal
                                                 : (Sint32)MsgCantFight,
                                             statusWindow,
                                             112,
                                             0);
            }

            if (page == STATUS_PAGE_STATS)
            {
                Uint16 *helpText = slHeapAllocate(SUMMARY_HELP_TEXT_LENGTH
                                                  * sizeof(*helpText));

                if ((Uint32)cursor.helpEntry >= OWNER_STATUS_HELP_CONDITION)
                {
                    Sint32 statusKind =
                        statusKinds[cursor.helpEntry
                                    - OWNER_STATUS_HELP_CONDITION];
                    UNIT  *savedUnit;
                    Sint32 attackDelta;
                    Sint32 defenseDelta;
                    Sint32 agilityDelta;
                    Sint32 helpValue;

                    if (statusKind == OWNER_CONDITION_NORMAL && unit->hp == 0)
                        statusKind = OWNER_CONDITION_DOWNED;
                    savedUnit = slHeapAllocate(sizeof(*savedUnit));
                    slWordsCopyEntry(savedUnit, unit, sizeof(*savedUnit));
                    attackDelta        = unit->attack;
                    defenseDelta       = unit->defense;
                    helpValue          = 0;
                    agilityDelta       = unit->agility;
                    unit->attackStage  = 0;
                    unit->defenseStage = 0;
                    unit->agilityStage = 0;
                    gmUnitCalculateStub(member);
                    attackDelta  -= unit->attack;
                    defenseDelta -= unit->defense;
                    agilityDelta -= unit->agility;
                    slWordsCopyEntry(unit, savedUnit, sizeof(*savedUnit));
                    slHeapRelease(savedUnit);
                    switch (statusKind)
                    {
                        case OWNER_CONDITION_GRIM_REAPER:
                            helpValue = unit->grimReaper;
                            break;
                        case OWNER_CONDITION_ATTACK_UP:
                            helpValue = attackDelta;
                            break;
                        case OWNER_CONDITION_ATTACK_DOWN:
                            helpValue = -attackDelta;
                            break;
                        case OWNER_CONDITION_DEFENSE_UP:
                            helpValue = defenseDelta;
                            break;
                        case OWNER_CONDITION_DEFENSE_DOWN:
                            helpValue = -defenseDelta;
                            break;
                        case OWNER_CONDITION_AGILITY_UP:
                            helpValue = agilityDelta;
                            break;
                        case OWNER_CONDITION_AGILITY_DOWN:
                            helpValue = -agilityDelta;
                            break;
                        case OWNER_CONDITION_RESISTANCE_UP:
                        case OWNER_CONDITION_RESISTANCE_DOWN:
                            helpValue =
                                unit->resistanceStage * RESISTANCE_PER_STAGE;
                            if (helpValue < 0)
                                helpValue = -helpValue;
                            break;
                    }
                    MESSAGE_PUSH_NUMBER(helpValue);
                    mnMessageCopyExpanded(statusKind + (Sint32)MsgNormalStatus,
                                          helpText,
                                          SUMMARY_HELP_TEXT_LENGTH);
                }
                else if (cursor.helpEntry == OWNER_STATUS_HELP_EXPERIENCE
                         && unit->level < UNIT_LEVEL_MAX)
                {
                    mnMessageArgumentPush(
                        gmUnitGetExperienceForLevelStub(member, unit->level + 1)
                            - unit->experience,
                        MESSAGE_ARGUMENT_NUMBER);
                    mnMessageCopyExpanded((Sint32)MsgOwnerStatusNextLevel,
                                          helpText,
                                          SUMMARY_HELP_TEXT_LENGTH);
                }
                else
                {
                    mnMessageCopyExpanded(cursor.helpEntry
                                              + (Sint32)MsgOwnerStatusEntryHelp,
                                          helpText,
                                          SUMMARY_HELP_TEXT_LENGTH);
                }
                mnTextDrawWideStringAtOffset(helpText, helpWindow, 0, 4);
                slHeapRelease(helpText);
            }
            redraw       = 0;
            state->dirty = 1;
        }

        {
            VRAM_CACHE_ENTRY *entry;
            Sint32           *slot;
            Sint32            iconX;

            sprite = statusSprites;
            slot   = statusSlots;
            for (i = 0, entry = VramCacheEntries, iconX = 112;
                 i < STATUS_ICON_COUNT;
                 i++)
            {
                MENU_SPR_INIT(*sprite,
                              OBJ_SIZE_16X16
                                  | OBJ_MODE(OBJ_MODE_SEMI_TRANSPARENT));
                sprite->oam.f.tile = entry[*slot++].offset >> 5;
                sprite->oam.f.x    = iconX;
                sprite->oam.f.y    = statusWindow->y * 8 + 8;
                if (statusKinds[i] > OWNER_CONDITION_NORMAL)
                    slOAMAddSpriteAtDepth(sprite, OAM_DEPTH_WINDOW);
                iconX += 15;
                sprite++;
            }
            if (page == STATUS_PAGE_PSYNERGY || page == STATUS_PAGE_ITEMS)
            {
                VRAM_CACHE_ENTRY *iconEntry;
                Sint32            iconRow;

                for (i        = 0,
                    iconEntry = VramCacheEntries,
                    sprite    = iconSprites,
                    iconRow   = 0;
                     i <= 3;
                     i++)
                {
                    MENU_SPR_INIT(*sprite,
                                  OBJ_SIZE_16X16
                                      | OBJ_MODE(OBJ_MODE_SEMI_TRANSPARENT));
                    sprite->oam.f.tile = iconEntry[iconSlots[i]].offset >> 5;
                    if (page == STATUS_PAGE_ITEMS)
                        sprite->oam.f.x = 24;
                    else
                        sprite->oam.f.x = 8;
                    sprite->oam.f.y = (iconRow + statusWindow->y) * 8 + 68;
                    slOAMAddSpriteAtDepth(sprite, OAM_DEPTH_WINDOW);
                    sprite++;
                    iconRow += 2;
                }
            }
        }
        if (BattleMenuStateWork->timer == 0 || (PerWork.push & KEY_B))
            break;
        if (listCount != 0)
        {
            if (keys & KEY_R)
            {
                memberIndex++;
                if (memberIndex >= listCount)
                    memberIndex = 0;
                member = list[memberIndex];
                redraw = STATUS_REDRAW_PAGE;
                slSoundPlayStub(SE_MENU_CURSOR_MOVE);
            }
            else if (keys & KEY_L)
            {
                memberIndex--;
                if (memberIndex < 0)
                    memberIndex = listCount - 1;
                member = list[memberIndex];
                redraw = STATUS_REDRAW_PAGE;
                slSoundPlayStub(SE_MENU_CURSOR_MOVE);
            }
        }
        slSynch(1);
    }

    {
        Sint32 *slot = iconSlots;

        for (i = 0; i < 4; i++)
            slVRAMCacheFreeEntry(*slot++);
        slot = statusSlots;
        for (i = 0; i < STATUS_ICON_COUNT; i++)
            slVRAMCacheFreeEntry(*slot++);
    }
    slVRAMCacheFreeEntry(portraitSlot);
    slVRAMCacheFreeEntry(cursorSlot);
    slSynch(1);
#if BATTLE_STATUS_FREES_UNSHOWN_TEXT_TILES_ON_CLOSE
    mnWindowMarkVisibleTextTiles();
#endif
    mnWindowClose(statusWindow, 1);
    mnWindowClose(helpWindow, 1);
    mnPartyStatusDraw(RamHeapSlots->battleState->partyStatus);
    BattleMenuStateWork->timerHidden = 0;
    btObjectDestroySpritesStub(shownMember);
    btObjectPutStub();
    slSynch(1);
    slHeapRelease(djinnList);
    return 0;
}
