#ifndef ALCHEMY_WINDOW_INTERNAL_H
#define ALCHEMY_WINDOW_INTERNAL_H

// Window state, layout constants and calls shared by the window routines.

#include "system.h"
#include "window/window.h"

// A space's width in sprite text, in pixels.
#define WINDOW_SPRITE_SPACE_WIDTH JAPANESE_OR(7, 5)

// WIN_STATE owns three messages, each with four line gaps.
#define MESSAGE_COUNT             3
#define MESSAGE_LINE_COUNT        4 // lines a page; spacing has one gap each
#define TEXT_DEFAULT_COLOR        TEXT_COLOR_WHITE // a message's text colour at start
#define TEXT_DEFAULT_LINE_SPACING 10 // a message's line spacing at start
#define TEXT_LINE_HEIGHT          15 // pixels per text line in a fitted window

// mnStringFormatNumber writes 14 bytes of the number buffer.
#define TEXT_NUMBER_BUFFER_SIZE   16

// The window animation a message can start (TEXT_WINDOW_ANIMATION): the
// window's frame grows by a tile and its text sprites pulse, for the message's
// countdown.
#define WINDOW_ANIMATION_SWELL    4

// A window's WINDOW.state while a message types into it, and once its text has
// ended.
enum
{
    WINDOW_TYPING = 0,
    WINDOW_TYPED  = 1,
};

// The pixels between a battle message's lines: the first line is 10 pixels down
// its canvas, the second this far below it, and the text then scrolls up a line
// at a time.
#define BATTLE_MESSAGE_LINE_HEIGHT 13

// How mnWindowFitOnScreen sizes a window (its flags).
enum
{
    WINDOW_FIT_ALL_PAGES  = 1, // Measure every page and take the widest and
                               // tallest (mnTextMeasureAllPages) rather than
                               // the first page alone.
    WINDOW_FIT_GIVEN_SIZE = 2, // Take the width and height given, in tiles,
                               // instead of measuring.
};

// The icon frames of IconBasePointerTable (graphics/ui/marks.s) an icon is
// drawn over.
typedef enum ICON_FRAME
{
    ICON_FRAME_COMMAND     = 0,
    ICON_FRAME_COMMAND_RED = 1,
    ICON_FRAME_ITEM        = 2, // under items and Psynergy alike
} ICON_FRAME;

// A sprite cell's affine field (OAM attribute 0's bits 8 and 9) and its shape
// field, as the window and selection sprites set them.
enum
{
    SPRITE_AFFINE_OFF         = 0,
    SPRITE_AFFINE_ON          = 1,
    SPRITE_AFFINE_DOUBLE_SIZE = 3, // Affine in a box twice its size: the sprite
                                   // stands 8 pixels up and left of its plain
                                   // place for a 16x16 sprite, 16 for a 32x32
                                   // one.
};

enum
{
    SPRITE_SHAPE_SQUARE = 0, // size 0 is 8x8, 1 16x16, 2 32x32
    SPRITE_SHAPE_WIDE   = 1,
    SPRITE_SHAPE_TALL   = 2, // size 0 is 8x16
};

#ifdef MODERN
// The original callers rely on default argument promotions for these calls.
void     mnWindowSpriteAppendToList(WINDOW_SPR_LIST *list, WINDOW_SPR *node);
MESSAGE *mnMessageStart(WINDOW *window,
                        Sint32  entry,
                        Sint32  x,
                        Sint32  y,
                        Uint16 *spacing,
                        Sint32  flags);
void     mnTextDrawWideStringInWindow(Sint16 *text,
                                      WINDOW *window,
                                      Sint32  x,
                                      Sint32  y);
void     mnWindowPutGlyph(
        WINDOW *window, Uint32 tile, Uint32 x, Uint32 y, Sint32 mode);
void mnWindowClearTextTilesInRect(Sint32 x,
                                  Sint32 y,
                                  Uint32 width,
                                  Uint32 height);
void mnTextDrawPrefixedNumberAtOffset(Sint32        value,
                                      const WINDOW *window,
                                      Sint32        offsetX,
                                      Sint32        offsetY,
                                      Sint32        variant);
#endif

// Each message context bank's Huffman models and their offsets, which the
// message catalog built from games/tbs/text defines.
extern const void *const TextMessageContexts[][2];

// Aliases for MenuTitlePictures (graphics/ui/menu_titles.s) kept for
// mnTitleLoadFirstTile's four-case switch.
extern const Uint8      *MenuTitlePicturesCaseA[];
extern const Uint8      *MenuTitlePicturesCaseB[];
extern const Uint8      *MenuTitlePicturesCaseC[];

#endif
