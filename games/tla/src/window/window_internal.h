#ifndef ALCHEMY_WINDOW_INTERNAL_H
#define ALCHEMY_WINDOW_INTERNAL_H

// Window state, layout constants and calls shared by the window routines.

#include "fixes.h"
#if !FIX_FUNCTION_SIGNATURES
// Keep the original calls without a parameter list in windows and screens.
#    define OWN_slOAMAddSpriteAtDepth
#endif

#include "window/window.h"

#if !FIX_FUNCTION_SIGNATURES
// Queue a sprite in this tick's OAM list. The original callers have no
// prototype in scope, so their arguments undergo default promotions.
Sint32 slOAMAddSpriteAtDepth();
#endif

// mnStringFormatNumber writes 14 bytes of the number buffer.
#define TEXT_NUMBER_BUFFER_SIZE   16

// WIN_STATE owns three messages, each with four line gaps.
#define MESSAGE_COUNT             3
// Lines a page; spacing has one gap each.
#define MESSAGE_LINE_COUNT        4
// A message's line spacing at start.
#define TEXT_DEFAULT_LINE_SPACING 10

// The pixels a line of text takes in a window fitted to it.
#define TEXT_LINE_HEIGHT          15

// The live window state in the heap slot table.
#define WINDOW_STATE              ((WIN_STATE *)RamHeapSlots->windowState)

// mnWindowFitOnScreen's flags.
typedef enum WINDOW_FIT_FLAG
{
    WINDOW_FIT_ALL_PAGES  = 1, // size the window for every page, not the first
    // take the size given, in tiles, rather than measuring the text
    WINDOW_FIT_SIZE_GIVEN = 2
} WINDOW_FIT_FLAG;

// The command window's top tile row: it runs along the bottom three rows.
#define COMMAND_ROW_TOP                17
// A command icon's pixels: 32x32 at a byte a pixel.
#define COMMAND_ICON_BYTES             (32 * 32)

// A space's width in pixels.
#define WINDOW_SPRITE_SPACE_WIDTH      JAPANESE_OR(7, 5)

// A sprite speaker's portrait is numbered PORTRAIT_FIRST_SPRITE_PORTRAIT more
// than its entry in PortraitSpriteMap: mnIconLoadWithPalette takes portrait
// PORTRAIT_FIRST_SPRITE_PORTRAIT + n from icon PORTRAIT_FIRST_SPRITE_ICON + n.
#define PORTRAIT_FIRST_SPRITE_PORTRAIT 128

void mnTextResetStyle(void);
#ifndef ALCHEMY_SCREENS_INTERNAL_H
// Screen code calls these without prototypes in the original build.
void mnWindowMapTextCanvasTiles(
    Sint32 x, Sint32 y, Uint32 width, Uint32 height, Sint32 whole);
MESSAGE *mnMessageStart(WINDOW *window,
                        Sint32  entry,
                        Sint32  x,
                        Sint32  y,
                        Uint16 *spacing,
                        Sint32  flags);
#endif
void mnWindowFitOnScreen(Sint32  msg,
                         Sint32 *windowX,
                         Sint32 *windowY,
                         Uint32 *windowWidth,
                         Uint32 *windowHeight,
                         Uint16 *spacing,
                         Uint32  flags);
Sint32
mnGlyphDraw(WINDOW *window, Sint32 character, Sint32 x, Sint32 y, Sint32 mode);

MESSAGE *mnBattleMessageContinue(WINDOW *window, Sint32 entry, Sint32 keepPos);
Sint32
mnIconBuildMiscellaneousIconTiles(Sint32 icon, Sint32 unused, Sint32 cacheSlot);
Sint32 mnMessageDecode(Sint32 msg, Sint32 clear);
Sint32 mnTextDrawGlyphPair(Sint32 code, Uint32 *out);
void   mnTextMeasureDecoded(Sint32  entryIndex,
                            Uint32 *outWidth,
                            Uint32 *outHeight,
                            Uint16 *spacing);
void   mnWindowDrawFlashBorder(Sint32 x, Sint32 y, Uint32 width, Uint32 height);
#if !defined(ALCHEMY_SCREENS_INTERNAL_H) || defined(MODERN)
void        mnTextDrawWideStringInWindow(Sint16 *text,
                                         WINDOW *window,
                                         Sint32  x,
                                         Sint32  y);
WINDOW_SPR *mnWindowSpriteAcquireFree(void);
void        mnWindowSpriteAppendToList(WINDOW_SPR_LIST *list, WINDOW_SPR *node);
void        mnWindowSpriteReleaseFree(WINDOW_SPR *sprite);
#endif
#if FIX_FUNCTION_SIGNATURES
void mnPartyStatusCloseWithMenu(void);
void mnTextDrawPrefixedNumberAtOffset(
    Sint32 value, WINDOW *window, Sint32 offsetX, Sint32 offsetY, Sint32 label);
void mnWindowPutGlyph(
    WINDOW *window, Uint32 tile, Uint32 x, Uint32 y, Sint32 kind);
#endif

struct SELECTION_MENU_STATE;
struct TEXT_READER;

// Internal window helpers across window_*.c and screens/*.c.
Uint16 *mnMemoryFillHalfwordsDMA(Uint16 *dest, Sint32 value, Sint32 count);
void    mnDebugSoundTestStepCursor(void);
void    mnDebugSoundTestInit(void);
void    mnDebugSoundTestRelease(void);
WINDOW *mnDebugSoundTestOpen(void);
Sint32  mnDebugSoundTestRun(void);
void    mnDebugMenuStepCursor(void);
void    mnDebugMenuInit(void);
void    mnDebugMenuRelease(void);
WINDOW *mnDebugMenuOpen(void);
Sint32  mnDebugMenuRun(Sint32 index);
void    mnDebugWarpStepCursor(void);
void    mnDebugWarpInit(void);
void    mnDebugWarpRelease(void);
WINDOW *mnDebugWarpOpen(void);
Sint32  mnDebugWarpRun(Sint32 index);
void    mnDebugShortcutStepCursor(void);
void    mnDebugShortcutInit(void);
void    mnDebugShortcutRelease(void);
void    mnDebugShortcutDrawAbility(Sint32  ability,
                                   WINDOW *window,
                                   Sint32  x,
                                   Sint32  y);
WINDOW *mnDebugShortcutOpen(void);
Sint32  mnDebugShortcutRun(void);
#if LANGUAGE != LANGUAGE_JAPANESE
Uint32 mnMessageAppendArticleName(Sint32  mode,
                                  Uint16 *name,
                                  Uint32  writePos,
                                  Uint16 *entries,
                                  Sint32  articleForm,
                                  Sint32  plural,
                                  Sint32 *suffix);
#endif
void   mnTextDrawWideStringAsTiles(Uint16       *buf,
                                   const WINDOW *window,
                                   Sint32        offsetX,
                                   Sint32        offsetY);
Sint32 mnIconCountItemIcons(void);
Sint32 mnIconCountPsynergyIcons(void);
void   mnAbilityBuildItemIconTiles(
      Sint32 action, Sint32 withBase, Sint32 *slot, Sint32 *tile, Sint32 reuse);
void    mnIconReservedNoOperation(void);
Sint32 *mnMemoryClearWordIfSet(Sint32 *p);
void    mnWindowShowFlashFrame(WINDOW **window, Sint32 offset);
void    mnWindowStepSwellEffect(MESSAGE *msg);
Uint32  mnMessageArgumentLookup(Uint32 kind, Uint32 clear);
Bool    mnTextCheckPauseSkipped(MESSAGE *msg);
Bool    mnTextCheckTextDismissed(MESSAGE *msg);
void    mnTextPlotGlyphRows(Uint16 *rows, Uint8 *dest, Sint32 color);
Sint32  mnTextDrawGlyphToCanvas(Uint8 *canvas, Uint32 ch, Sint32 x, Sint32 row);
Sint32  mnTextDecodeSymbolInC(struct TEXT_READER *reader);
void    mnMoveSelectionForward(struct SELECTION_MENU_STATE *screen);
void    mnMoveSelectionBackward(struct SELECTION_MENU_STATE *screen);
void    mnClearBattleHighlight(struct SELECTION_MENU_STATE *screen);
void    mnArrowNoOperation1(void);
void    mnArrowNoOperation4(void);
void    mnArrowNoOperation5(void);
void    mnSelectionMenuCreateEmpty(void);
Uint32  mnRunSelectionForValue(Uint32 initIndex);
Uint16  mnColorScaleComponents(Sint16 *rgb,
                               FIXED   redScale,
                               FIXED   greenScale,
                               FIXED   blueScale);
void    mnSettingsMenuAnimateCursors(void);
void    mnSettingsMenuInitState(void);
void    mnSettingsMenuRelease(void);
WINDOW *mnSettingsMenuOpen(void);
void    mnPauseMenuAnimateCursor(void);
void    mnPauseMenuInit(void);
void    mnPauseMenuRelease(void);
WINDOW *mnPauseMenuOpen(void);
void    mnWindowSpriteUpdateScaleAnimation(WINDOW_SPR *windowSprite);
void    mnWindowOverlayTilePattern(Uint16 *entry,
                                   Uint16 *mirror,
                                   Sint32  pattern,
                                   Uint8  *remap);
void    mnWindowReservedNoOperation(void);
void    mnTextScrollCanvasUp(Sint32 step);
void    mnWindowSpriteUpdateListTail(WINDOW_SPR_LIST *list);
void    mnMessageApplyStyle(MESSAGE *msg);
void    mnCommandIconLoad(Sint32 icon, Sint32 slot, Sint32 remap);
WINDOW_SPR *mnCommandIconCreate(
    Sint32 icon, Sint32 remap, WINDOW *window, Sint32 x, Sint32 y);
Sint32 mnFieldMenuSelectCommand(Sint32 selection);

#endif
