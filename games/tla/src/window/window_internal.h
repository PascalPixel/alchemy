#ifndef ALCHEMY_WINDOW_INTERNAL_H
#define ALCHEMY_WINDOW_INTERNAL_H

// Window state, layout constants and calls shared by the window routines.

// Keep the original calls without a parameter list in windows and screens.
#define OWN_slOAMAddSpriteAtDepth

#include "window/window.h"

// Queue a sprite in this tick's OAM list. The original callers have no
// prototype in scope, so their arguments undergo default promotions.
Sint32 slOAMAddSpriteAtDepth();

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

void mnTextResetStyle();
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
#endif
#if FIX_FUNCTION_SIGNATURES
void mnPartyStatusCloseWithMenu(void);
void mnTextDrawPrefixedNumberAtOffset(
    Sint32 value, WINDOW *window, Sint32 offsetX, Sint32 offsetY, Sint32 label);
void mnWindowPutGlyph(
    WINDOW *window, Uint32 tile, Uint32 x, Uint32 y, Sint32 kind);
#endif

#endif
