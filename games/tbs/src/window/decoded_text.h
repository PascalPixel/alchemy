#ifndef ALCHEMY_WINDOW_DECODED_TEXT_H
#define ALCHEMY_WINDOW_DECODED_TEXT_H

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

#endif
