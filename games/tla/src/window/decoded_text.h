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
    TEXT_COLORS_RESET              = 7,  // The colour, style and line spacing
                                         // set at start.
    TEXT_COLOR                     = 8,  // The next entry is the text colour.
    TEXT_OUTLINE                   = 9,  // The next entry is the text style.
    TEXT_LINE_SPACING              = 10, // The next entry is the line spacing;
                                         // a glyph sprite sits half of it below
                                         // its line's top.
    // XXX (no evidence): what codes 11 and 12 (one operand) and 14 (two) are
    // for, which drawing and measuring skip with their operands; only
    // MsgLemuriaRoomsWhatInWhatsWithAll carries one (12, before "What's with
    // all these bathrobes?!?"), so nothing the game shows tells them apart.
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
    TEXT_ACTOR_NAME_START          = 28, // MESSAGE_ACTOR_NAME_START as
                                         // mnMessageDecodeRaw keeps it,
                                         // unexpanded: the next two entries
                                         // name the unit and its letters, and
                                         // drawing and measuring skip all
                                         // three.
    TEXT_ARTICLE_CLASS             = 29, // MESSAGE_ARTICLE_CLASS as
                                         // mnMessageDecodeRaw keeps it outside
                                         // Japanese, at the head of an item or
                                         // class name: drawing skips it and its
                                         // class.
    TEXT_END_ALT                   = 30, // Ends the text as TEXT_END does.
    TEXT_COMMANDS                  = 31, // The message runs the codes below it
                                         // as control codes and draws the rest.
    TEXT_SPACE                     = 32,
    // Characters the decoder tests by code, as the fonts draw them: the
    // Japanese one by charmap_ja.tsv, the others by Latin-1 and its CP1252
    // extension.

    TEXT_OPENING_QUOTE             = 142, // “, outside Japanese.
    TEXT_INVERTED_EXCLAMATION_MARK = 161, // ¡, outside Japanese.
    TEXT_JAPANESE_FULL_STOP        = 161, // 。
    TEXT_JAPANESE_COMMA            = 164, // 、
    TEXT_JAPANESE_MIDDLE_DOT       = 165, // ・
    TEXT_EM_DASH                   = 176, // °, outside Japanese the em dash's
                                          // message code (MESSAGE_EM_DASH)
                                          // where it is left in the text:
                                          // drawing and measuring skip it.
    // ¿, outside Japanese.
    TEXT_INVERTED_QUESTION_MARK    = 191
};

// The style of sprite text (WIN_STATE.outline, set by TEXT_OUTLINE): its glyphs
// outlined, or a motion of the glyph sprites (mnGlyphDraw).
typedef enum TXT_STYLE
{
    TEXT_STYLE_PLAIN    = 0,
    // Drawn a pixel wider (mnTextDrawGlyphPair).
    TEXT_STYLE_OUTLINED = 1,
    TEXT_STYLE_WOBBLE   = 2,
    TEXT_STYLE_SHAKE    = 3,
    TEXT_STYLE_POP      = 4,
    // A pixel wider too.
    TEXT_STYLE_SPIN     = 5
} TXT_STYLE;

#endif
