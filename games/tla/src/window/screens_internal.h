#ifndef ALCHEMY_SCREENS_INTERNAL_H
#define ALCHEMY_SCREENS_INTERNAL_H

// What every part of the screens object shares: its includes, macros, local
// types and tables. screens.c includes it before the parts, and each part can
// resolve against it.

#include "window_internal.h"
#include "field/scene_tables.h"
#include "window/djinn_preview.h"

#ifdef MODERN
// The screens object calls these window functions with no declaration in scope,
// as its bytes need; a current GCC gets them here.
WINDOW_SPR *mnWindowSpriteAcquireFree(void);
void        mnWindowSpriteReleaseFree(WINDOW_SPR *sprite);
void mnWindowSpriteAppendToList(WINDOW_SPR_LIST *list, WINDOW_SPR *sprite);
void mnWindowMapTextCanvasTiles(
    Sint32 x, Sint32 y, Uint32 width, Uint32 height, Sint32 whole);
#endif
// One icon of the command row (BATTLE_COMMAND_ROW_STATE): its sprite, where it
// stands and the command it stands for. screens_menu_titles.c loads it,
// screens/battle_command_row.c runs the row.
typedef struct BATTLE_COMMAND_ROW_ICON
{
    MENU_SPR sprite;           // The icon as a 32x32 sprite, drawn only while
                               // it is selected (pulsing); the others show as
                               // tiles of BG1.
    Uint16   resource, unused; // resource: the VRAM cache entry its sprite's
                               // tiles go into, one 1 KB entry that every icon
                               // of the row shares, reloaded with the selected
                               // icon. unused is never read.
    Sint32   posX, posY;       // Screen pixels: the sprite's top left before
                               // the pulse moves it.
    Sint32   kind;             // Its command: MsgCommandName + kind names it.
} BATTLE_COMMAND_ROW_ICON;

// The command row's state: the icons' shared palette, up to six icons, the
// label window, the pulsing icon's transform and the selection.
typedef struct BATTLE_COMMAND_ROW_STATE
{
    // BG palette slots for the icons' 256-colour pixels, filled as each icon is
    // loaded (mnBattleCommandRowLoadIconTiles).
    ICON_PALETTE            palette;
    BATTLE_COMMAND_ROW_ICON entries[6];
    void                   *window;
    Sint32                  iconCount;
    AFFINE_TRANSFORM        affine;
    Sint32                  affineIndex;
    Sint32                  selectedIndex;
    Sint32                  drawnIndex;
    Sint32                  commandKinds[6];
} BATTLE_COMMAND_ROW_STATE;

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

// The menus' state (heap slot HEAP_SLOT_MENU) as the file list reads it: the
// party row of the shop's SHOP_STATE (shop/shop_internal.h), holding the party
// sprites of the file under the cursor, where each stands and its scale.
typedef struct FILE_LIST_STATE
{
    Uint8  menuScreens[248];    // the windows and lists before the party row
    void  *partyMemberIcons[8]; // up to four party sprites, null for none; row
                                // has room for eight
    Sint16 partyMemberX[8];     // pixels
    Sint16 partyMemberY[8];     // pixels
    FIXED  partyMemberScale[4]; // 16.16 fixed point, toFIXED(1) full size
} FILE_LIST_STATE;

// A unit's place projected onto the screen, as the target cursor reads it.
typedef struct TARGET_POINT
{
    Sint32 x;
    Sint32 y;
    Sint32 z;
} TARGET_POINT;

// One line's horizontal window edges, each a WIN_RANGE value.
typedef struct WINDOW_LINE
{
    Uint16 win0; // for WIN0H
    Uint16 win1; // for WIN1H
} WINDOW_LINE;

// A page of the icon menu's window shape: one WINDOW_LINE for each of the
// screen's 160 lines.
typedef struct WINDOW_BUFFER
{
    Uint8       windowInOut[4]; // WININ and WINOUT, not touched here
    WINDOW_LINE lines[160];
} WINDOW_BUFFER;

// Supply a number for the next message to expand.
#define MESSAGE_PUSH_NUMBER(number)                                            \
    do                                                                         \
    {                                                                          \
        mnMessageArgumentPush((number), MESSAGE_ARGUMENT_NUMBER);              \
    } while (0)

// Clear the page's tiles for a redraw, keeping the window sprites.
#define BATTLE_CLEAR_PAGE(window)                                              \
    do                                                                         \
    {                                                                          \
        mnWindowSpriteRedrawSavedRect(window);                                 \
    } while (0)

// The battle menus' message buffers, in halfwords, and the copier that fills
// them: the Japanese edition decodes the message (mnMessageDecodeRaw), the
// others copy its text (mnMessageCopyExpanded).
#define BATTLE_MENU_MESSAGE_CAPACITY JAPANESE_OR(32, 52)
#define BATTLE_MENU_MESSAGE_COPY                                               \
    JAPANESE_OR(mnMessageDecodeRaw, mnMessageCopyExpanded)

// The two BG tiles of the Djinn menu's arrow: DJINN_MENU_ARROW_TILE blinks, the
// one after it stays (DjinnMenuBlinkTile).
#define DJINN_MENU_ARROW_TILE 808

// The arrow tile mnBattleDjinnMenuRun copies to the two BG tiles from
// DJINN_MENU_ARROW_TILE each tick: the first blinks (four ticks shown, four
// blank), the second stays.
extern const Uint8           DjinnMenuBlinkTile[32];

// Where each element's icon and standby count sit in the party status window's
// Djinn column, in tiles, for the Djinn menu to blink them.
extern Uint8                 DjinnMenuElementXOffsets[4];
extern Uint8                 DjinnMenuElementYOffsets[4];

// The ability of each summon, by its number.
extern const Uint16          SummonAbilities[];

// The heading pair's bob (mnTitleBob), in pixels, a step every four frames.
extern const Uint8           MenuTitleBobOffsets[];

// The rows the range icons are marked with (mnRangeIconBuildTiles).
extern const BAR_PATTERN_ROW MenuBarPatternRows[];

// The standby Djinn counts 10 to 18, one tile each, from BG tile
// DJINN_COUNT_TENS_TILE: the party status window loads them
// (PartyStatusDigitTiles) when a count passes 9.
extern const Uint8           PartyStatusDigitTiles[];

// That tile, and its place in VRAM.
#define DJINN_COUNT_TENS_TILE 416
#define DJINN_COUNT_TENS_VRAM                                                  \
    ((void *)(BG_CHAR_BLOCK(0) + DJINN_COUNT_TENS_TILE * TILE_SIZE_4BPP))

// The window tilemap entry of standby count `n`: a digit, or a tile from
// DJINN_COUNT_TENS_TILE for 10 on.
#define DJINN_COUNT_TILE(n)                                                    \
    ((n) > 9 ? (n) + WINDOW_TILE(DJINN_COUNT_TENS_TILE - 10)                   \
             : WINDOW_TILE((n) + '0'))

// The saving screen's progress bar: its seven stages, a row of tile numbers
// each.
extern const Uint8 WindowProgressBarRows[];

// The progress bar's tiles, compressed.
extern const Uint8 WindowProgressBarTiles[];

// The ARM function that reads the windows' edges off the UI tilemap for each
// scan line (window_spans.c), copied to RAM before it runs.
extern Uint8       mnScanlineWindowBuildSpansCode[];

// The debug icon browser's headings and page label.
extern const Uint8 IconBrowserItemTitle[];
extern const Uint8 IconBrowserEnergyTitle[];
extern const Uint8 IconBrowserStatusTitle[];
extern const Uint8 IconBrowserPageLabel[];
extern const Uint8 IconBrowserRangeDash[];

// The File Screen's icon menu: the action at each icon position.
extern Sint8       MenuSaveSlotActionByPosition[];

// Command-row VBlank priority callbacks (screens/menu_titles.c, used by
// screens/battle_command_row.c).
void               mnCommandRowPutBg1Behind(void);
void               mnCommandRowPutBg1InFront(void);

// Cross-unit internal prototypes shared by the split translation units.
void               mnBattleCommandRowLoadIcon(BATTLE_COMMAND_ROW_STATE *state,
                                              Sint32                    index,
                                              Uint32                    icon);
Sint32             mnBattleDjinnMenuRun(Sint32 member, Sint32 unused);
WINDOW            *mnBattleDjinnMenuShowChangePreview(WINDOW *window,
                                                      Sint32  member,
                                                      Sint32  encodedDjinn,
                                                      Sint32  page,
                                                      Sint32 *pageCount);
Sint32             mnBattlePartySplitChoosers(Uint16         *ready,
                                              BATTLE_ACTION **cursor,
                                              Sint32         *forcedCount);
void               mnBattleStatusDrawPageArrows(Sint32 offset);
WINDOW            *mnMessageShowAndWait(Sint32 msg, Sint32 x, Sint32 y);
Sint32        mnMiscellaneousIconLoadIntoSlot(Sint32 resource, Sint32 index);
Sint32        mnPortraitLoad(Uint32 member, Sint32 cacheSlot);
UNREAD_RESULT mnRangeIconBuildTiles(void);
UNREAD_RESULT mnRangeIconDraw(
    WINDOW *window, Sint32 x, Sint32 y, Sint32 pattern, Sint32 unused);
void mnVRAMCopyTile(Uint32 srcTile, Uint32 destTile);

#endif
