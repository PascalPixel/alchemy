#ifndef ALCHEMY_WINDOW_INTERNAL_H
#define ALCHEMY_WINDOW_INTERNAL_H

// What every part of the window object shares: its includes, edition values,
// macros and the codes of decoded text. window.c includes it before the parts,
// and each part includes it too, so that a part read on its own still resolves.

#include "ability_ids.h"
#include "enemy_ids.h"
#include "flags.h"
#include "macros.h"
#include "resource_ids.h"
#include "battle/battle_side.h"
#include "battle/battle_state.h"
#include "battle/stubs.h"
#include "field/engine_stubs.h"
#include "field/script.h"
#include "field/particle.h"
#include "game/stubs.h"
#include "graphics/graphics.h"
#include "menu/stubs.h"
#include "shop/stubs.h"
#include "window/articles.h"
#include "window/glyph_arm.h"
#include "window/message_reader.h"
#include "window/message_speed.h"
#include "window/scales.h"
#include "window/select.h"
#include "window/settings_menu.h"
#include "window/text_font.h"
#include "text/msg_ids.h"

// Writes code at position in the ring of decoded text and steps position on,
// wrapping at the ring's end.
#define TEXT_APPEND(entries, position, code)                                   \
    ((entries)[position] = (code),                                             \
     (position)          = ((position) + 1) & TEXT_BUFFER_MASK)

// The possessives an item's name can take: two in Spanish, four in the other
// languages.
#define ITEM_POSSESSIVE_TEXT_COUNT SPANISH_OR(2, 4)

// What a message's em dash (MESSAGE_EM_DASH) draws before its hyphen. In
// English it is the font's code 143, a 9-pixel line at the hyphen's height that
// runs into it as one long dash; German, Spanish, French and Italian write a
// space, and a space after the hyphen.
#if LANGUAGE == LANGUAGE_GERMAN || LANGUAGE == LANGUAGE_SPANISH                \
    || LANGUAGE == LANGUAGE_FRENCH || LANGUAGE == LANGUAGE_ITALIAN
#    define TEXT_EM_DASH_LEAD ' '
#else
#    define TEXT_EM_DASH_LEAD 143
#endif

// A space's width in sprite text, in pixels.
#define WINDOW_SPRITE_SPACE_WIDTH JAPANESE_OR(7, 5)

#ifdef MODERN
// The window code calls these before any declaration of them.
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
#endif

// WIN_STATE owns three messages, each with four line gaps.
#define MESSAGE_COUNT                3
#define MESSAGE_LINE_COUNT           4 // lines a page; spacing has one gap each
#define TEXT_DEFAULT_COLOR           TEXT_COLOR_WHITE // a message's text colour at start
#define TEXT_DEFAULT_LINE_SPACING    10 // a message's line spacing at start
#define TEXT_LINE_HEIGHT             15 // pixels per text line in a fitted window

// Window animation lengths.
#define WINDOW_OPEN_TICKS            8
#define WINDOW_CLOSE_TICKS           4

// Scratch capacities are in bytes unless the name says halfwords.
// mnStringFormatNumber writes 14 of them.
#define TEXT_NUMBER_BUFFER_SIZE      16
// A byte string widened to codes: 255 bytes and the terminator.
#define TEXT_WIDE_STRING_BUFFER_SIZE 512
// A name the decoder writes out into a message, decoded first into a buffer of
// this many halfwords.
#define MESSAGE_NAME_HALFWORDS       24
// The message argument table's places.
#define MESSAGE_ARGUMENT_COUNT       8
// Entries a selection row can list.
#define SELECTION_MENU_ENTRY_LIMIT   16
// How long the area's name shows.
#define AREA_NAME_WINDOW_TICKS       90

// The control codes of decoded message text (WIN_STATE.textBuf). Codes from
// TEXT_SPACE up are characters.
enum
{
    TEXT_END                       = 0,  // The text ends; the window stays
                                         // open.
    TEXT_PAGE                      = 1,  // Wait for a button, then clear the
                                         // window for a new page.
    TEXT_WAIT_KEY                  = 2,  // Wait for a button, then close the
                                         // window.
    TEXT_NEWLINE                   = 3,
    TEXT_PAUSE_LONG                = 4,  // A 60-tick pause.
    TEXT_PAUSE_SHORT               = 5,  // A 20-tick pause a button can cut
                                         // short.
    TEXT_PAUSE_LONGEST             = 6,  // A 120-tick pause a button can cut
                                         // short.
    TEXT_RESET_STYLE               = 7,  // TEXT_DEFAULT_COLOR, TEXT_STYLE_PLAIN
                                         // and TEXT_DEFAULT_LINE_SPACING again
                                         // (the catalogs' reset_text_style).
    TEXT_COLOR                     = 8,  // The next entry is the text colour.
    TEXT_STYLE                     = 9,  // The next entry is the text style
                                         // (TXT_STYLE).
    TEXT_LINE_SPACING              = 10, // The next entry is the line spacing;
                                         // a glyph sprite sits half of it below
                                         // its line's top.
    // XXX (no evidence): what codes 11 and 12 (one operand) and 14 (two) are
    // for, which drawing and measuring skip with their operands; no message of
    // The Broken Seal uses them and neither game's decoder names them, so
    // nothing the game shows settles it.
    TEXT_UNUSED_11                 = 11,
    TEXT_UNUSED_12                 = 12,
    TEXT_UNUSED_14                 = 14,
    TEXT_WINDOW_ANIMATION          = 15, // The next entry is the window
                                         // animation to run.
    TEXT_ACTOR_NAME                = 17, // MESSAGE_ACTOR_NAME as
                                         // mnMessageDecodeRaw keeps it,
                                         // unexpanded: the next entry names the
                                         // unit, and drawing and measuring skip
                                         // both.
    TEXT_ACTOR_NAME_START          = 28, // The first letters of a unit's name,
                                         // a stammer, as The Lost Age's decoder
                                         // writes its MESSAGE_ACTOR_NAME_START:
                                         // the next two entries are the unit
                                         // and how many letters, and drawing
                                         // and measuring skip all three, as The
                                         // Lost Age's do. No message of The
                                         // Broken Seal uses it.
    TEXT_ARTICLE_CLASS             = 29, // MESSAGE_ARTICLE_CLASS as
                                         // mnMessageDecodeRaw keeps it outside
                                         // Japanese, at the head of an item or
                                         // class name: drawing skips it and its
                                         // class.
    TEXT_END_ALT                   = 30, // Ends the text as TEXT_END does.
    TEXT_COMMANDS                  = 31, // The message runs the codes below it
                                         // as control codes and draws the rest.
    TEXT_SPACE                     = 32,

    // Characters the decoder and the measure test by code, as the fonts draw
    // them: the Japanese one by charmap_ja.tsv, the others by Latin-1 and its
    // CP1252 extension (tools/ags-text).

    TEXT_OPENING_QUOTE             = 142, // “, outside Japanese.
    TEXT_INVERTED_EXCLAMATION_MARK = 161, // ¡, outside Japanese.
    TEXT_JAPANESE_FULL_STOP        = 161, // 。
    TEXT_JAPANESE_COMMA            = 164, // 、
    TEXT_JAPANESE_MIDDLE_DOT       = 165, // ・
    // ¿, outside Japanese.
    TEXT_INVERTED_QUESTION_MARK    = 191
};

// The kana mark drawn with a character, in the top two bits of its code (the
// index into FontMarkGlyphCodes).
#define TEXT_CODE_MARK_SHIFT 14
#define TEXT_CODE_VOICED     (1 << TEXT_CODE_MARK_SHIFT)
#define TEXT_CODE_SEMIVOICED (2 << TEXT_CODE_MARK_SHIFT)

// Which selection icon records mnSelectionMenuFindFreeIcon looks in.
typedef enum SELECTION_ICON_GROUP
{
    SELECTION_ICON_ROW    = 0, // the seven icons of the row
    SELECTION_ICON_CHOSEN = 1  // the five icons already chosen; any nonzero
} SELECTION_ICON_GROUP;

// The style of sprite text (WIN_STATE.outline, set by TEXT_STYLE): its glyphs
// outlined, or a motion of the glyph sprites (mnGlyphDraw).
typedef enum TXT_STYLE
{
    TEXT_STYLE_PLAIN    = 0,
    TEXT_STYLE_OUTLINED = 1, // drawn a pixel wider (mnTextDrawGlyphPair)
    TEXT_STYLE_WOBBLE   = 2, // WINDOW_SPRITE_MOTION_WOBBLE
    TEXT_STYLE_SHAKE    = 3, // WINDOW_SPRITE_MOTION_SHAKE
    TEXT_STYLE_POP      = 4, // WINDOW_SPRITE_MOTION_POP
    TEXT_STYLE_SPIN     = 5  // WINDOW_SPRITE_MOTION_SPIN, a pixel wider too
} TXT_STYLE;

// Outside Japanese, two narrow characters whose glyphs come to this many pixels
// at most are drawn together in one 16-pixel cell (mnMessageType,
// mnTextDrawWideStringAtOffset).
#define GLYPH_PAIR_WIDTH_MAX          15
// As GLYPH_PAIR_WIDTH_MAX, in Spanish, in the outlined style, which widens each
// glyph by one.
#define GLYPH_PAIR_OUTLINED_WIDTH_MAX 14

// The window animation a message can start (TEXT_WINDOW_ANIMATION): the
// window's frame grows by a tile and its text sprites pulse, for the message's
// countdown.
#define WINDOW_ANIMATION_SWELL        4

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

// The marks of IconMarkPointers drawn over an item's icon.
typedef enum ICON_MARK
{
    ICON_MARK_EQUIPPED = 0, // the green E of an equipped item
    ICON_MARK_BROKEN   = 1, // the red cross
    ICON_MARK_CURSED   = 2, // the white skull of a cursed item worn
} ICON_MARK;

// IconDigitPointers' first tens digit, 1: the digits 0 to 9 come before it.
#define ICON_DIGIT_TENS_FIRST 10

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

// HEAP_SLOT_ICON_TRANSFER's pointer, kept in IWRAM (system/iwram.s, after
// WindowStateWork and PartyStatusState): the glyph transfer buffer icons are
// built in. Each icon builder allocates the slot for its build and frees it
// after.
#define GlyphState (*(ICON_TRANSFER **)&HeapSlots[HEAP_SLOT_ICON_TRANSFER])

// Each message context bank's Huffman models and their offsets, which the
// message catalog built from games/tbs/text defines.
extern const void *const TextMessageContexts[][2];

// Message control codes decoded by window_decode.c and window_messages.c.
enum
{
    MESSAGE_END                    = 0,  // Kept as TEXT_END: the window stays
                                         // open.
    MESSAGE_PAGE_BREAK             = 1,  // Kept as TEXT_PAGE.
    MESSAGE_END_WAIT               = 2,  // Kept as TEXT_WAIT_KEY: a button
                                         // closes the window.
    MESSAGE_LINE_BREAK             = 3,  // Kept as TEXT_NEWLINE.
    MESSAGE_TEXT_COLOR             = 8,  // Kept with its operand as TEXT_COLOR.
    MESSAGE_TEXT_EFFECT            = 9,  // Kept with its operand as TEXT_STYLE:
                                         // the style of sprite text, 1 outlined
                                         // (mnTextDrawGlyphPair), 2 to 5 a
                                         // motion (mnGlyphDraw).
    MESSAGE_LINE_SPACING           = 10, // Kept with its operand as
                                         // TEXT_LINE_SPACING.
    MESSAGE_UNUSED_11              = 11, // Kept with its operand as
                                         // TEXT_UNUSED_11.
    MESSAGE_UNUSED_12              = 12, // Kept with its operand as
                                         // TEXT_UNUSED_12.
    MESSAGE_LOCALIZED_WORD         = 13, // German: a counted noun; Italian: a
                                         // gender ending; Spanish and French:
                                         // the plural suffix
    MESSAGE_UNUSED_14              = 14, // Kept with its two operands as
                                         // TEXT_UNUSED_14.
    MESSAGE_WINDOW_EFFECT          = 15, // Kept with its operand as
                                         // TEXT_WINDOW_ANIMATION: the window
                                         // animation to run.
    MESSAGE_PROTAGONIST_NAME       = 16, // The name of the unit
                                         // MainRoutineStateWork.leaderActorId
                                         // names.
    MESSAGE_ACTOR_NAME             = 17, // The name of the unit its operand
                                         // names.
    // The argument codes write out the next message argument of their kind
    // (MESSAGE_ARGUMENT_).
    MESSAGE_ARGUMENT_ACTOR_NAME    = 18,
    MESSAGE_ARGUMENT_CLASS_NAME    = 19,
    MESSAGE_ARGUMENT_ITEM_NAME     = 20,
    MESSAGE_ARGUMENT_ABILITY_NAME  = 21,
    MESSAGE_ARGUMENT_SIGNED_NUMBER = 22, // The number argument, with a minus
                                         // sign when negative; outside Japanese
                                         // any number but -1, 0 and 1 makes
                                         // what follows plural.
    MESSAGE_ARGUMENT_LOCATION_NAME = 23,
    MESSAGE_EM_DASH                = 24, // A dash: TEXT_EM_DASH_LEAD and a
                                         // hyphen, and outside English a space
                                         // after; the Japanese decoder keeps
                                         // the code as it is.
    MESSAGE_PLURAL_SUFFIX          = 25, // English: the plural suffix; German,
                                         // Spanish, French and Italian: the
                                         // item's possessive
    MESSAGE_BUTTON_ICON            = 26, // A button drawn as two characters,
                                         // codes 128 + 2 * n and the next for
                                         // operand value n; the Japanese
                                         // decoder keeps the code as it is.
    MESSAGE_POSSESSIVE_SUFFIX      = 27, // English: an apostrophe, and an s
                                         // unless the name ended in s; German:
                                         // an apostrophe after s or z, else an
                                         // s; nothing in Spanish, French and
                                         // Italian. The Japanese decoder keeps
                                         // the code as it is.
    MESSAGE_ARTICLE_CLASS          = 29, // The article class of the name it
                                         // starts, in item and class names,
                                         // which mnMessageAppendArticleName
                                         // reads and drops.
    MESSAGE_END_NOW                = 30, // Kept as TEXT_END_ALT, which the
                                         // message ends as it ends TEXT_END.
};

#endif
