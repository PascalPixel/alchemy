#ifndef ALCHEMY_MENU_INTERNAL_H
#define ALCHEMY_MENU_INTERNAL_H

// Cursor, icon and status panel conventions shared by the field menus.

#include "types.h"
#include "edition.h"
#include "battle/battle_unit.h"
#include "field/sprite.h"
#include "graphics/render_placement.h"
#include "window/window.h"
#include "window/window_sprite.h"

#define TEXT_COLOR_NORMAL     TEXT_COLOR_WHITE // the window text's default colour

// WINDOW_SPR.motion as the menu sets it: shown, or hidden but kept.
#define ICON_SHOWN            WINDOW_SPRITE_MOTION_STILL
#define ICON_HIDDEN           WINDOW_SPRITE_MOTION_HIDDEN

// Where an entry icon waits, just past the screen's bottom right corner, until
// a screen places it.
#define MENU_ICON_HIDDEN_X    (DISPLAY_WIDTH + 8)
#define MENU_ICON_HIDDEN_Y    (DISPLAY_HEIGHT + 8)
// The y a party or Djinn figure is parked at below the screen, where the
// projected placement does not draw it.
#define MENU_FIGURE_HIDDEN_Y  200
// The bytes of BG character block 1 the Item menu (in every edition but the
// Japanese) and the script's item picker (in the German, Spanish, French and
// Italian editions) keep aside and fill with a pattern while they are open.
#define MENU_SAVED_TILE_BYTES 8192

// Placing the lists' entry icons in their grids, and a window's bounds, which
// several screens share.
void mnPlaceEntryIconInGrid(WINDOW_SPR *icon,
                            Sint32      index,
                            Sint32      originX,
                            Sint32      originY,
                            Sint32      columns);
void mnPsynergyMenuPlaceEntryIcon(
    WINDOW_SPR **icons, Sint32 index, Sint32 x, Sint32 y, Sint32 columns);
void mnItemMenuPlaceIcon(
    WINDOW_SPR **icons, Sint32 index, Sint32 x, Sint32 y, Sint32 columns);
void mnWindowSetBounds(
    WINDOW *window, Sint32 x, Sint32 y, Sint32 width, Sint32 height);

// Status panel and comparison text shared by several menus.
void   mnStatusPanelDrawHpPp(UNIT *unit, WINDOW *window);
void   mnTextDrawStatComparison(const UNIT *after,
                                const UNIT *before,
                                WINDOW     *window);

// What several parts call, declared once here for all of them.
Sint32 gmInventoryEquipStub(Sint32 unitId, Sint32 slot);
void   mnMarkChosenMember(void *unused, Sint32 index, Sint32 count);
Sint32 mnMoveGridCursor(Sint32 *selection, Sint32 count, Sint32 columns);
Sint32 fdSpriteStartAnimationStub(void *object, Sint32 argument);
Sint32
mnStatusScreenListStatuses(Uint8 *ailments, Sint32 requested, Sint32 memberId);
void   mnItemMenuDrawEquipment(WINDOW *window, Sint32 memberId, Sint32 mode);
Sint32 mnAbilityApplyToTargets(Sint32 abilityId,
                               Sint32 userId,
                               Sint32 targetId,
                               Sint32 plainPower);
void   mnAbilityPlayUseSound(Sint32 abilityId);
void   mnFreeArrows(void);
// The draw slot of the party and Djinn figures the menus place, among the
// windows' sprites.
#define MENU_FIGURE_DEPTH (OAM_DEPTH_WINDOW + 10)
// Places a sprite through the field's projected placement, facing as an actor
// faces, into draw slot `depth`.
void fdRenderApplyProjectedPlacementAtDepthStub(SPR           *object,
                                                SPR_PLACEMENT *pos,
                                                SPR_SCALE     *scale,
                                                Sint32         facing,
                                                Sint32         depth);

// The x of the item and Psynergy lists' help line, "L R: Change Char"
// (MsgChangeCharacterHelp), on the list window's bottom row: the Japanese line
// starts further in.
#define CHANGE_HELP_X JAPANESE_OR(16, 0)

// Status labels use the Latin font's pixel positions or the Japanese tile grid.
#define MENU_DRAW_STATUS_LABEL                                                 \
    JAPANESE_OR(mnTextDrawStringInWindowStub, mnTextDrawStringAtOffsetStub)

// Draws a number right-aligned in a field ending at pixel x of a window: the HP
// and PP figures outside Japan.
void mnTextDrawNumberRightAligned(Sint32  number,
                                  WINDOW *window,
                                  Sint32  x,
                                  Sint32  y);

// A status panel request: the panel's kind in the low byte, and a bit to draw
// only its lower part.
#define STATUS_PANEL_LOWER_ONLY 0x100
#define STATUS_PANEL_KIND_MASK  0xff

// What the status panel shows in its lower part (STATUS_PANEL_KIND_MASK's
// bits): the experience, the equipment, the Psynergy learned, the class, the
// stats, or the equipment with the class it would give.
typedef enum STATUS_PANEL_KIND
{
    STATUS_PANEL_EXPERIENCE  = 0,
    STATUS_PANEL_EQUIP       = 2,
    STATUS_PANEL_LEARN       = 4,
    STATUS_PANEL_CLASS       = 6,
    STATUS_PANEL_STATS       = 8,
    STATUS_PANEL_EQUIP_CLASS = 9
} STATUS_PANEL_KIND;

// What mnPagedListHandleInput did with the keys this tick.
typedef enum PAGED_LIST_MOVE
{
    PAGED_LIST_UNMOVED     = -1, // nothing moved, or the list is empty
    PAGED_LIST_ROW_MOVED   = 0,  // the cursor moved on the page
    PAGED_LIST_PAGE_TURNED = 1
} PAGED_LIST_MOVE;

// Functions called from other menus.
WINDOW *mnCursorCreate(void *state);
void    mnCursorPos(Sint32 xOffset, Sint32 yOffset);
void    mnCursorSlide(Sint32 x, Sint32 y);
void    mnDrawCoins(WINDOW *window);
void    mnHideEmptyEntryIcons(const Uint16 *items);
void    mnInitState(Sint32 unused);
void    mnItemMenuClose(void);
Sint32  mnItemMenuCollectItems(UNIT *owner, Uint16 *items, Sint32 mode);
void    mnItemMenuDrawIcons(Uint16 *inventoryEntries, Sint32 iconStyle);
void    mnItemMenuDrawMessage(Sint32 unused, Sint32 msg);
void    mnItemMenuHideAllIcons(void);
void    mnItemMenuInit(Sint32 x, Sint32 y, Sint32 mode, Sint32 columns);
void    mnItemMenuPlaceIcons(Sint32 layout);
void    mnItemMenuShowMessage(Sint32 msg, Sint32 x, Sint32 y);
Sint32  mnItemMenuSort(Uint16 *inventory, Sint32 mode);
void    mnPagedListDrawPageNumbers(WINDOW *window,
                                   Sint32  itemCount,
                                   Sint32  pageSize,
                                   Sint32  selectedPage,
                                   Sint32  rightEdge);
Sint32  mnPagedListHandleInput(Sint32  horizontal,
                               Sint32  count,
                               Sint32  pageSize,
                               Sint32 *cursor,
                               Sint32 *page);
void    mnPaletteLightenHighlight(Sint32 paletteNumber);
Sint32  mnPsynergyListDifference(PSYNERGY_ENTRY *before,
                                 PSYNERGY_ENTRY *after,
                                 Uint16         *actionsOut,
                                 Sint32         *gainedCountOut,
                                 Sint32         *lostCountOut);
Sint32  mnPsynergyMenuCollectActions(UNIT *unit, Uint16 *actions, Sint32 mode);
void    mnPsynergyMenuDrawPsynergyIcons(Uint16 *psynergies);
void    mnPsynergyMenuPlaceEntryIcons(Sint32 originX,
                                      Sint32 originY,
                                      Sint32 columns);
void    mnReloadMemberPortrait(void *menu, Sint32 unit);
void    mnSetPageIcons(
       Sint32 pageSize, Sint32 first, WINDOW *window, Sint32 x, Sint32 y);
void mnSpawnIconEntries(void *rawMenu, WINDOW *window);
void mnStartWatchingStart(void);
void mnStatusPanelDraw(WINDOW *unused, Sint32 owner, Sint32 slot, Sint32 mode);
void mnStopWatchingStart(void);
Sint32 mnUseSoundPlay(Sint32 sound);
void   mnWindowCloseIfOpen(void *handle, Sint32 release);
void   mnWindowSetHighlightRect(const WINDOW *window,
                                Sint32        x,
                                Sint32        y,
                                Sint32        width,
                                Sint32        height,
                                Uint32        palette);
Sint32 mnWindowUpdateOrCreate(
    void *handle, Sint32 x, Sint32 y, Sint32 w, Sint32 h, Sint32 flags);

struct PAGED_LIST;
struct TITLE_SCROLL;
struct TITLE_SCROLL_STEP;

// Shared menu tables, strings, tiles and credits/title data (menu_tables.c,
// menu_strings.c, status_panel_strings.c, menu_pattern_masks.c,
// credits_background_decode.s, glyph_widths.h, font/prompt/sprite lists).
extern Uint8        MenuCursorBobX[9];
extern Uint8        MenuCursorBobY[9];
extern Sint32       ItemMenuCommandColumnXTable[6];
extern Sint32       DjinnFiguresSpriteIds[4];
extern Uint16       StatusScreenStatusIcons[5];
extern const Uint8  StatusPanelLvString[];
extern const Uint8  StatusPanelHpString[];
extern const Uint8  StatusPanelPpString[];
extern const Uint8  StatusPanelSlashString[];
extern const Uint8  StatusPanelHpRowString[];
extern const Uint8  StatusPanelPpRowString[];
extern const Uint8  ItemMenuArrangeKeysString[];
extern const Uint8  ItemMenuEquipmentKeyString[];
extern const Uint8  MenuPointString[];
extern const Uint8  MenuShortcutLString[];
extern const Uint8  MenuShortcutLColonString[];
extern const Uint8  MenuShortcutRString[];
extern const Uint8  MenuShortcutRColonString[];
extern const Uint8  MenuLvString[];
extern const Uint8  MenuSlashString[];
extern const Uint8  MenuHpString[];
extern const Uint8  MenuPpString[];
extern const Uint32 MenuPatternRowMasks[6][2];
extern const Uint8  MenuQuantityTiles[];
extern const Uint8  mnCreditsDecodeBackgroundCode[];
extern Uint8        CreditsDecodeBackgroundCodeSize[];
extern const Uint8  CreditsGlyphWidths[96];
extern const Uint8  DisplayScrollFont[];
extern const Uint8  EndingImageDecodeCode[];
extern Uint8        EndingImageDecodeCodeSize[];
extern const Uint8  TitlePromptTiles[];

// Internal menu, credits and title helpers.
void                mnDjinnFiguresUpdateTopRow(void);
void                mnIconPushSlots(void);
void                mnIconLoadSlots(void);
void                mnIconReleaseSlots(void);
void                mnIconSetSlot(Sint32 index, Uint32 x, Sint32 y);
void                mnIconSetActive(Sint32 active);
void                mnPanelDrawEntryList(WINDOW      *panel,
                                         Sint32       x,
                                         Sint32       y,
                                         const Uint8 *enabled);
void                mnLoadDjinnArrows(void);
Sint32              mnIconLoadResourceIntoSlot(Sint32 abilityId, Sint32 slot);
void                mnIconCreatePsynergyIcon(WINDOW *window,
                                             Sint32  x,
                                             Sint32  y,
                                             Sint32  abilityId);
Sint32
mnIconCreateStatChangeArrow(WINDOW *window, Sint32 x, Sint32 y, Sint32 variant);
Sint32
     mnIconCreateDjinnArrow(WINDOW *window, Sint32 x, Sint32 y, Sint32 variant);
void mnSetPageArrowsUpDown(Sint32 index, Sint32 count);
void mnSetPageArrowsLeftRight(Sint32 index, Sint32 count);
void mnCreatePairFigures(Sint32 first, Sint32 second);
Sint32 mnItemMenuOpenDetail(Sint32 itemIndex);
Sint32 mnItemMenuBuildPagedList(struct PAGED_LIST *list, Sint32 side);
Sint32 mnItemMenuShowSelectedRow(WINDOW            *listWindow,
                                 void              *unused,
                                 struct PAGED_LIST *list);
Sint32 mnItemMenuDrawListPage(WINDOW                  *window,
                              Sint32                   unused,
                              const struct PAGED_LIST *list);
Sint32 mnPsynergyMenuBuildPagedList(struct PAGED_LIST *result, Sint32 index);
Sint32 mnPsynergyMenuShowSelectedRow(WINDOW            *window,
                                     Sint32            *scratch,
                                     struct PAGED_LIST *state);
Sint32 mnPsynergyMenuDrawPage(WINDOW                  *window,
                              Sint32                   unused,
                              const struct PAGED_LIST *state);
void   mnPlacePartyFigures(void);
void   mnPsynergyMenuPlaceEntryIconsDefault(void);
void   mnWatchStart(void);
void   mnTextSetNormalColor(void);
void   mnTextSetRedColor(void);
void   mnTextSetYellowColor(void);
void   mnStatusScreenShowDjinnList(void);
Sint32 mnPagedListBuild(struct PAGED_LIST *list, Sint32 side);
void   mnBuildPatternTiles(void);
void   mnPsynergyMenuDrawRange(
      WINDOW *window, Sint32 x, Sint32 y, Sint32 range, Sint32 unused);
Sint32 mnStatusScreenShowPsynergyRow(WINDOW            *window,
                                     Sint32             unused,
                                     struct PAGED_LIST *list);
Sint32 mnStatusScreenDrawPsynergyPage(WINDOW                  *window,
                                      Sint32                   unused,
                                      const struct PAGED_LIST *list);
Sint32 mnStatusScreenShowEquipmentRow(WINDOW            *window,
                                      Sint32             unused,
                                      struct PAGED_LIST *list);
Sint32 mnStatusScreenDrawEquipmentPage(WINDOW            *window,
                                       Sint32             unused,
                                       struct PAGED_LIST *list);
Sint32 mnItemUse(Sint32 slot, Sint32 memberId, Sint32 targetId);
void   mnItemPlayUseSound(Sint32 item);
void   mnCreditsClearBuffer(Sint32 alternate);
void   mnCreditsLoadBackground(Uint32 resourceId, Sint32 alternate);
void   mnCreditsBuildBackgroundTilemap(Uint32 *dest);
void   mnCreditsScrollBackgrounds(void);
void   mnCreditsUpdateCrawlSprites(void);
void   mnCreditsDrawEnteringCrawlLine(void);
void   mnCreditsUpdateTextSprites(void);
void   mnCreditsDrawEnteringLine(void);
void   mnCreditsReservedNoOperation(void);
void   mnEndingImageCopyMap(const Uint8 *src, Uint8 *dest, Sint32 pos);
void   mnEndingImageScroll(void);
void   mnEndingImageDrawStrips(void);
void   mnTitleIntroLoadPictureTiles(void);
Bool   mnTitleWaitOrPress(Uint32 ticks);
Bool   mnTitleRunScrollStep(struct TITLE_SCROLL_STEP *step);
Bool   mnTitleIntroScrollClouds(Sint32 pass);
Bool   mnTitleIntroShowPresentsCard(void);
Bool   mnTitleIntroShowBookTwoCard(void);
Bool   mnTitleIntroScrollLighthouse(struct TITLE_SCROLL *s);
void   mnTitlePlaceLogoPiece(Sint32 tile, Sint32 x, Uint32 y);
void   mnTitleIntroUpdateLogo(void);
Sint32 mnTitleIntroShowLighthouse(void);

#endif
