// The message decoder: articles, names and numbers written out. Part of
// window.c.

// The most letters of an article mnMessageAppendArticleName writes, and of a
// possessive or pronoun before an item's name.
#define ARTICLE_MAX_LETTERS      8
#define POSSESSIVE_MAX_LETTERS   16
// The highest character code outside Japanese: those fonts hold a byte's worth.
#define CHARACTER_CODE_MAX       255
// The Japanese font's first kana (charmap_ja.tsv): its kana run to
// TEXT_LAST_FONT_CODE, and its kanji start at KANJI_FIRST_CODE (window.h).
#define KANA_FIRST_CODE          128
// Halting speech, how a person the Halt Psynergy has stopped answers
// (fdTalkToActor), breaks off with an ellipsis at its first space, or after
// this many codes.
#define HALTING_SPEECH_MAX_CODES 10
// MESSAGE_BUTTON_ICON's first character code.
#define BUTTON_ICON_FIRST_CODE   128
// The value of an operand the message stores one above it, taken one down as a
// halfword.
#define OPERAND_VALUE(stored)    ((stored) + (Uint32)(Uint16)-1)

// Copies the unit name at `unitName` into `out`, each byte widened to a
// character code, through the decoder's cursors nameBytes and nameOutput and
// its counter `i`. It is several statements, so it is used only as a whole
// statement of a case.
#define UNIT_NAME_WIDEN(out, unitName, i)                                      \
    nameBytes  = (unitName);                                                   \
    nameOutput = (out);                                                        \
    (i)        = 0;                                                            \
    do                                                                         \
    {                                                                          \
        *nameOutput = *nameBytes;                                              \
        (i)++;                                                                 \
        nameBytes++;                                                           \
        nameOutput++;                                                          \
    } while ((i) < UNIT_NAME_SIZE)

#if LANGUAGE != LANGUAGE_JAPANESE
// The article classes a name can take in each European language, and the bits
// of its class.
#    define ARTICLE_KINDS     BY_LANGUAGE(8, 8, 8, 5, 8, 11)
#    define ARTICLE_KIND_MASK BY_LANGUAGE(7, 7, 7, 15, 7, 15)

// The article written before a name of each article class.
typedef struct ARTICLE_TABLE
{
    Sint8 *text[ARTICLE_KINDS];
} ARTICLE_TABLE;

#endif

// The control codes of a message as stored (the PO catalogs' names), which
// mnMessageDecode expands into decoded text.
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

// How a name argument is written ({argument_item_name:n} and the like, the
// catalogs showing the form one above): with or without its article, and
// singular or plural.
typedef enum ARTICLE_FORM
{
    ARTICLE_FORM_BARE        = 0, // The name alone.
    ARTICLE_FORM_ARTICLE     = 1, // The name after its article ("a Herb").
    ARTICLE_FORM_PLURAL      = 2, // English: the name with its plural ending
                                  // ("Herbs"); the other European languages:
                                  // the plural name after its article.
    ARTICLE_FORM_BY_NUMBER   = 3, // ARTICLE_FORM_ARTICLE or
                                  // ARTICLE_FORM_PLURAL, by the number argument
                                  // written before it.
    ARTICLE_FORM_BARE_PLURAL = 4, // Outside English: the plural name alone.
} ARTICLE_FORM;
#if LANGUAGE == LANGUAGE_SPANISH
// In Spanish, the form's bit asking for the indefinite article rather than the
// definite one, above the form.
#    define ARTICLE_FORM_INDEFINITE 8
#    define ARTICLE_FORM_MASK       7
#endif

// The state of the text just written, which an article or ending after it
// follows: a sentence's end capitalises the next article, and a name ending in
// s (in German, s or z) takes a different possessive or plural ending.
enum
{
    LAST_LETTER_OTHER        = 0,
    LAST_LETTER_S            = 1,
    LAST_LETTER_SENTENCE_END = 2,
};

// mnMessageAppendArticleName copies a name into the decoded text at writePos,
// as articleForm asks, and returns the position after it. In a Japanese battle
// message the name is set off by a space on each side, typed at the default
// line spacing and followed by a line spacing of 8.

#if LANGUAGE == LANGUAGE_GERMAN || LANGUAGE == LANGUAGE_SPANISH                \
    || LANGUAGE == LANGUAGE_FRENCH || LANGUAGE == LANGUAGE_ITALIAN
// The German, Spanish, French and Italian form: the bare forms take no article,
// the others the article of the name's class, capitalised at the start of a
// sentence.
Uint32 mnMessageAppendArticleName(Sint32  inBattleMsg,
                                  Uint16 *name,
                                  Uint32  writePos,
                                  Uint16 *entries,
                                  Sint32  articleForm,
                                  Sint32  plural,
                                  Sint32 *lastLetter)
{
    struct ARTICLE_TABLE table;
#    if LANGUAGE == LANGUAGE_SPANISH
    struct ARTICLE_TABLE indefiniteTable;
    Uint16               form;
    Sint16               indefinite;
#    endif
    Sint32 kind;
    Uint16 head;
    Uint16 code;
    Sint8 *p;
    Sint8  letter;
    Sint32 letterIndex;

#    if LANGUAGE == LANGUAGE_SPANISH
    form       = articleForm & ARTICLE_FORM_MASK;
    indefinite = articleForm & ARTICLE_FORM_INDEFINITE;
#    endif
    if (inBattleMsg != 0)
    {
        TEXT_APPEND(entries, writePos, ' ');
        TEXT_APPEND(entries, writePos, TEXT_LINE_SPACING);
        TEXT_APPEND(entries, writePos, TEXT_DEFAULT_LINE_SPACING);
    }
    // A name's leading article class (MESSAGE_ARTICLE_CLASS and its operand) is
    // never copied.
#    if LANGUAGE == LANGUAGE_SPANISH
    if (form == ARTICLE_FORM_BARE || form == ARTICLE_FORM_BARE_PLURAL)
    {
#    else
    if (articleForm == ARTICLE_FORM_BARE
        || articleForm == ARTICLE_FORM_BARE_PLURAL)
    {
#    endif
        head = name[0];
        if (head == MESSAGE_ARTICLE_CLASS)
            name += 2;
    }

    else
    {
        kind  = 0;
        table = ArticleTable;
#    if LANGUAGE == LANGUAGE_SPANISH
        indefiniteTable = ArticleIndefinite;
#    endif
        if (name[0] == MESSAGE_ARTICLE_CLASS)
        {
            kind  = name[1];
            name += 2;
        }
#    if LANGUAGE == LANGUAGE_SPANISH
        if (indefinite == 0)
            p = table.text[kind & ARTICLE_KIND_MASK];
        else
            p = indefiniteTable.text[kind & ARTICLE_KIND_MASK];
#    else
        p = table.text[kind & ARTICLE_KIND_MASK];
#    endif
        // The first letter is capitalised at the start of a sentence.
        for (letterIndex = 0; letterIndex < ARTICLE_MAX_LETTERS; letterIndex++)
        {
            if ((letter = *p++) == 0)
                break;
            if (letterIndex == 0 && *lastLetter == LAST_LETTER_SENTENCE_END)
                letter -= 'a' - 'A';
            TEXT_APPEND(entries, writePos, letter);
        }
    }
    while (*name != 0)
    {
        code = *name++;
        TEXT_APPEND(entries, writePos, code);
#    if LANGUAGE == LANGUAGE_GERMAN
        if (code == 's' || code == 'S' || code == 'z' || code == 'Z')
            *lastLetter = LAST_LETTER_S;
        else
            *lastLetter = LAST_LETTER_OTHER;
#    elif LANGUAGE == LANGUAGE_SPANISH || LANGUAGE == LANGUAGE_FRENCH
        if (code == 's' || code == 'S')
            *lastLetter = LAST_LETTER_S;
        else
            *lastLetter = LAST_LETTER_OTHER;
#    endif
    }
    if (inBattleMsg != 0)
    {
        TEXT_APPEND(entries, writePos, TEXT_LINE_SPACING);
        TEXT_APPEND(entries, writePos, 8);
        TEXT_APPEND(entries, writePos, ' ');
    }
    return writePos;
}
#endif

#if LANGUAGE == LANGUAGE_ENGLISH
// The English article classes mnMessageAppendArticleName chooses between
// (ArticleTable) when a name's class does not name one.
enum
{
    ARTICLE_CLASS_NONE = 0,
    ARTICLE_CLASS_A    = 1,
    ARTICLE_CLASS_AN   = 2,
};

// The English form: the singular takes "a" or "an" (by the name's first letter,
// unless its class names an article), and the plural adds "s", or "es" after an
// s.
Uint32 mnMessageAppendArticleName(Sint32  inBattleMsg,
                                  Uint16 *name,
                                  Uint32  writePos,
                                  Uint16 *entries,
                                  Sint32  articleForm,
                                  Sint32  plural,
                                  Sint32 *lastLetter)
{
    struct ARTICLE_TABLE table;
    Sint32               kind;
    Uint16               head;
    Uint16               code;
    Uint8               *p;
    Sint8                letter;
    Sint32               letterIndex;

    if (inBattleMsg != 0)
    {
        TEXT_APPEND(entries, writePos, ' ');
        TEXT_APPEND(entries, writePos, TEXT_LINE_SPACING);
        TEXT_APPEND(entries, writePos, TEXT_DEFAULT_LINE_SPACING);
    }
    if (articleForm == ARTICLE_FORM_ARTICLE
        || (articleForm == ARTICLE_FORM_BY_NUMBER && plural == 0))
    {
        kind  = 0;
        table = ArticleTable;
        head  = name[0];
        // The class operand is stored one above its value.
        if (head == MESSAGE_ARTICLE_CLASS)
        {
            kind  = name[1] - 1;
            name += 2;
        }
        if (kind == ARTICLE_CLASS_NONE)
        {
            if (head == 'A' || head == 'I' || head == 'U' || head == 'E'
                || head == 'O')
                kind = ARTICLE_CLASS_AN;
            else
                kind = ARTICLE_CLASS_A;
        }
        p = table.text[kind & ARTICLE_KIND_MASK];
        for (letterIndex = 0; letterIndex < ARTICLE_MAX_LETTERS; letterIndex++)
        {
            if ((letter = *p++) == 0)
                break;
            TEXT_APPEND(entries, writePos, letter);
        }
    }
    else
    {
        head = name[0];
        if (head == MESSAGE_ARTICLE_CLASS)
            name += 2;
    }
    while (*name != 0)
    {
        code = *name++;
        TEXT_APPEND(entries, writePos, code);
        if (code == 'S' || code == 's')
            *lastLetter = LAST_LETTER_S;
        else
            *lastLetter = LAST_LETTER_OTHER;
    }
    if (articleForm == ARTICLE_FORM_PLURAL
        || (articleForm == ARTICLE_FORM_BY_NUMBER && plural != 0))
    {
        if (*lastLetter != LAST_LETTER_OTHER)
        {
            TEXT_APPEND(entries, writePos, 'e');
        }
        TEXT_APPEND(entries, writePos, 's');
    }
    if (inBattleMsg != 0)
    {
        TEXT_APPEND(entries, writePos, TEXT_LINE_SPACING);
        TEXT_APPEND(entries, writePos, 8);
        TEXT_APPEND(entries, writePos, ' ');
    }
    return writePos;
}
#endif

// What the decode flags of mnMessageSetDecodeFlags put between characters.
// Halting speech pauses before each one.
#define HALTING_SPEECH_PAUSE TEXT_PAUSE_SHORT
// With voicedSpeech (English and Japanese), a voiced mark after a kana or the
// first kanji (KANA_FIRST_CODE to KANJI_FIRST_CODE), other than the kana marks
// and the Japanese full stop, comma and middle dot, unless the code after it is
// a kana mark. No message is decoded with it.
#define VOICED_SPEECH_MARK   TEXT_MARK_VOICED

#if LANGUAGE == LANGUAGE_ENGLISH || LANGUAGE == LANGUAGE_GERMAN                \
    || LANGUAGE == LANGUAGE_SPANISH || LANGUAGE == LANGUAGE_FRENCH             \
    || LANGUAGE == LANGUAGE_ITALIAN

#    if LANGUAGE == LANGUAGE_GERMAN || LANGUAGE == LANGUAGE_SPANISH            \
        || LANGUAGE == LANGUAGE_FRENCH || LANGUAGE == LANGUAGE_ITALIAN
#        if LANGUAGE == LANGUAGE_FRENCH
extern Sint8 LocalizedWordItemPronoun[];
#        else
// The possessive written before an item's name, chosen by the item's gender or
// by number.
typedef struct ITEM_POSSESSIVE_TABLE
{
    Sint8 *text[ITEM_POSSESSIVE_TEXT_COUNT];
} ITEM_POSSESSIVE_TABLE;
extern const struct ITEM_POSSESSIVE_TABLE LocalizedWordItemPossessives;
extern const Sint8                        LocalizedWordItemGenders[];
extern Uint8                             *LocalizedWordCountedNouns[];
#        endif
#    endif

// Decodes message script into the ring of decoded text (WIN_STATE.textBuf) and
// returns where it starts; script -1 returns the last message's start again.
Sint32 mnMessageDecode(Sint32 script, Sint32 clear)
{
    WIN_STATE *state = WINDOW_STATE;
    Uint32     code  = 0;
#    if LANGUAGE == LANGUAGE_ENGLISH
    Sint32 lineStart = 1;
#    endif
    Sint32 quote        = 0;
    Uint32 start        = state->textBufEnd;
    Uint32 decodedCount = 0;
    Sint32 plural       = 0;
#    if LANGUAGE != LANGUAGE_GERMAN && LANGUAGE != LANGUAGE_ITALIAN
    Bool running = TRUE;
#    endif
#    if LANGUAGE == LANGUAGE_ENGLISH
    Uint32 writePos = start;
    Uint32 prevCode;
    Sint32 lastLetter = LAST_LETTER_OTHER;
#    else
#        if LANGUAGE == LANGUAGE_SPANISH
    struct ITEM_POSSESSIVE_TABLE possessives;
    Sint32                       form;
#        endif
    Sint32 lastLetter = LAST_LETTER_SENTENCE_END;
#        if LANGUAGE == LANGUAGE_GERMAN || LANGUAGE == LANGUAGE_ITALIAN
    Sint32 running = TRUE;
#        endif
    Sint8 *word;
    Sint8  letter;
    Uint32 writePos = start;
#    endif
    Uint16 *entry    = state->textBuf;
    Bool    overflow = FALSE;
    Sint32  (*decode)(MESSAGE_READER *);
    Uint32  nextPos;
    Sint32  articleForm;
    Uint32  j;
    Uint32  i;
    Sint32  value;
    Sint32  argument;
#    if LANGUAGE == LANGUAGE_ITALIAN
    Sint32 ending;
#    endif
#    if FIX_SIGNED_OVERFLOW
    Uint32 magnitude;
#    else
    Sint32 magnitude;
#    endif
    Uint8         *numberText;
    Uint8         *nameBytes;
    Uint16        *nameOutput;
    Uint16        *p;
    Uint16         name[MESSAGE_NAME_HALFWORDS];
    Uint8          numberBuf[TEXT_NUMBER_BUFFER_SIZE];
    MESSAGE_READER reader;
#    if LANGUAGE == LANGUAGE_GERMAN || LANGUAGE == LANGUAGE_ITALIAN
    struct ITEM_POSSESSIVE_TABLE possessives;
    Sint32                       kind;
#    endif

    if (script == -1)
    {
        start = state->lastMsgStart;
    }
    else
    {
        RAM_CODE_LOAD_SLOT(HEAP_SLOT_MESSAGE_DECODER,
                           TextDecodeSymbol,
                           TextDecodeSymbolCodeSize);
        // The decoder runs from a copy in RAM, one symbol at a time.
        decode = (Sint32 (*)(MESSAGE_READER *))HEAP_SLOT_BLOCK(
            HEAP_SLOT_MESSAGE_DECODER);
        mnMessageFind(&reader, script);

        for (; running != 0 && decodedCount <= TEXT_BUFFER_MASK; decodedCount++)
        {
#    if LANGUAGE == LANGUAGE_ENGLISH
            prevCode = code;
#    endif
            code = (Uint32)decode(&reader);
            // A symbol past the font's characters becomes '@'.
            if (code > CHARACTER_CODE_MAX)
                code = '@';

            // Once halting speech has broken off, the rest of the message is
            // skipped, though its arguments are still taken from the table.
            if (overflow != 0)
            {
                if (code < TEXT_SPACE)
                {
                    switch (code)
                    {
                        case MESSAGE_ARGUMENT_CLASS_NAME:
                            decode(&reader);
                            mnMessageArgumentLookup(MESSAGE_ARGUMENT_CLASS,
                                                    clear);
                            break;
                        case MESSAGE_END     :
                        case MESSAGE_END_WAIT:
                        case MESSAGE_END_NOW : running = FALSE; break;
                        case MESSAGE_ARGUMENT_SIGNED_NUMBER:
                            mnMessageArgumentLookup(MESSAGE_ARGUMENT_NUMBER,
                                                    clear);
                            break;
                        case MESSAGE_ARGUMENT_ITEM_NAME:
                            decode(&reader);
                            mnMessageArgumentLookup(MESSAGE_ARGUMENT_ITEM,
                                                    clear);
                            break;
                        case MESSAGE_ARGUMENT_ABILITY_NAME:
                            mnMessageArgumentLookup(MESSAGE_ARGUMENT_ABILITY,
                                                    clear);
                            break;
                        case MESSAGE_ARGUMENT_LOCATION_NAME:
                            mnMessageArgumentLookup(MESSAGE_ARGUMENT_LOCATION,
                                                    clear);
                            break;
                        case MESSAGE_TEXT_COLOR :
                        case MESSAGE_TEXT_EFFECT: decode(&reader); break;
                        case MESSAGE_ACTOR_NAME : decode(&reader); break;
                        case MESSAGE_ARGUMENT_ACTOR_NAME:
                            decode(&reader);
                            break;
                        case MESSAGE_ARTICLE_CLASS: decode(&reader); break;
                        case MESSAGE_PAGE_BREAK:
                            // The message ends at its first page, waiting for a
                            // button.
                            running = FALSE;
                            code    = TEXT_WAIT_KEY;
                            break;
                        case MESSAGE_PROTAGONIST_NAME: break;
                        case -1                      : break;
                        default                      : break;
                    }
                }
            }
            else
            {
                // Halting speech pauses before each code.
#    if LANGUAGE == LANGUAGE_ENGLISH
                if (state->haltingSpeech != 0 && lineStart == 0
                    && code != TEXT_MARK_VOICED && code != TEXT_MARK_SEMIVOICED)
#    else
                if (state->haltingSpeech != 0)
#    endif
                {
                    TEXT_APPEND(entry, writePos, HALTING_SPEECH_PAUSE);
                }

#    if LANGUAGE == LANGUAGE_ENGLISH
                if (state->voicedSpeech != 0 && lineStart == 0
                    && code != TEXT_MARK_VOICED && code != TEXT_MARK_SEMIVOICED
                    && prevCode <= KANJI_FIRST_CODE
                    && prevCode >= KANA_FIRST_CODE
                    && prevCode != TEXT_MARK_VOICED
                    && prevCode != TEXT_MARK_SEMIVOICED
                    && prevCode != TEXT_SPACE
                    && prevCode != TEXT_JAPANESE_MIDDLE_DOT
                    && prevCode != TEXT_JAPANESE_FULL_STOP
                    && prevCode != TEXT_JAPANESE_COMMA)
                {
                    TEXT_APPEND(entry, writePos, VOICED_SPEECH_MARK);
                }

#    endif
                // A character.
                if (code >= TEXT_SPACE)
                {
                    if (state->haltingSpeech != 0
                        && (code == TEXT_SPACE
                            || decodedCount > HALTING_SPEECH_MAX_CODES))
                    {
                        TEXT_APPEND(entry, writePos, '.');
                        TEXT_APPEND(entry, writePos, '.');
                        TEXT_APPEND(entry, writePos, '.');
                        overflow = TRUE;
                        if (decodedCount > HALTING_SPEECH_MAX_CODES)
                            code = TEXT_SPACE;
                    }
                    // Every other double quote, the opening one, becomes
                    // TEXT_OPENING_QUOTE.
                    if (code == '"')
                    {
                        quote ^= 1;
                        if (quote != 0)
                            code = TEXT_OPENING_QUOTE;
                    }
                    TEXT_APPEND(entry, writePos, (Uint16)code);
#    if LANGUAGE == LANGUAGE_ENGLISH
                    lineStart = 0;
#    else
#        if LANGUAGE == LANGUAGE_SPANISH
                    if (code != ' ' && code != TEXT_INVERTED_EXCLAMATION_MARK
                        && code != TEXT_INVERTED_QUESTION_MARK)
#        else
                    if (code != ' ')
#        endif
                    {
                        lastLetter = LAST_LETTER_OTHER;
                        if (code == '.' || code == '!' || code == '?')
                            lastLetter = LAST_LETTER_SENTENCE_END;
#        if LANGUAGE == LANGUAGE_GERMAN
                        if (code == 's' || code == 'S' || code == 'z'
                            || code == 'Z')
#        else
                        if (code == 's' || code == 'S')
#        endif
                            lastLetter = LAST_LETTER_S;
                    }
#    endif
                }
                else
                {
                    // A control code: write out names, numbers and articles,
                    // and keep style codes with their operands.
                    switch (code)
                    {
                        case MESSAGE_END        :
                        case MESSAGE_END_WAIT   :
                        case MESSAGE_END_NOW    : running = FALSE; break;
                        case MESSAGE_TEXT_COLOR :
                        case MESSAGE_TEXT_EFFECT:
                        case MESSAGE_ARTICLE_CLASS:
                            TEXT_APPEND(entry, writePos, (Uint16)code);
                            TEXT_APPEND(entry,
                                        writePos,
                                        OPERAND_VALUE(decode(&reader)));
                            break;
                        case MESSAGE_ARGUMENT_SIGNED_NUMBER:
                            value = (Sint32)mnMessageArgumentLookup(
                                MESSAGE_ARGUMENT_NUMBER, clear);
                            magnitude = value;
                            if (value < 0)
#    if FIX_SIGNED_OVERFLOW
                                // Signed -value overflows for INT_MIN; its
                                // unsigned magnitude still gives the correct
                                // singular/plural comparison.
                                magnitude = 0U - (Uint32)value;
#    else
                                magnitude = -value;
#    endif
                            plural = 1;
                            if (magnitude <= 1)
                                plural = 0;
                            numberText =
                                mnStringFormatNumber(numberBuf, value, 0);
                            for (i = numberText - numberBuf;
                                 i != TEXT_NUMBER_BUFFER_SIZE
                                 && numberBuf[i] != 0;
                                 i++)
                            {
                                TEXT_APPEND(entry, writePos, numberBuf[i]);
                            }
                            break;
                        case MESSAGE_ARGUMENT_CLASS_NAME:
                            articleForm = decode(&reader) - 1;
                            argument    = mnMessageArgumentLookup(
                                MESSAGE_ARGUMENT_CLASS, clear);
                            mnMessageDecodeRaw(argument + MsgClassName,
                                               name,
                                               MESSAGE_NAME_HALFWORDS);
                            writePos = mnMessageAppendArticleName(0,
                                                                  name,
                                                                  writePos,
                                                                  entry,
                                                                  articleForm,
                                                                  plural,
                                                                  &lastLetter);
                            break;
                        case MESSAGE_ARGUMENT_ITEM_NAME:
                            articleForm = decode(&reader) - 1;
#    if LANGUAGE == LANGUAGE_SPANISH
                            form = articleForm & ARTICLE_FORM_MASK;
#    endif
                            argument = mnMessageArgumentLookup(
                                MESSAGE_ARGUMENT_ITEM, clear);
                            // The argument is an inventory code, the item in
                            // its low bits.
#    if LANGUAGE == LANGUAGE_GERMAN || LANGUAGE == LANGUAGE_SPANISH            \
        || LANGUAGE == LANGUAGE_FRENCH || LANGUAGE == LANGUAGE_ITALIAN
                            argument &= INVENTORY_ITEM_ID_MASK;
#        if LANGUAGE == LANGUAGE_SPANISH
                            if (form == ARTICLE_FORM_PLURAL
                                || (form == ARTICLE_FORM_BY_NUMBER
                                    && plural != 0)
                                || form == ARTICLE_FORM_BARE_PLURAL)
#        else
                            if (articleForm == ARTICLE_FORM_PLURAL
                                || (articleForm == ARTICLE_FORM_BY_NUMBER
                                    && plural != 0)
                                || articleForm == ARTICLE_FORM_BARE_PLURAL)
#        endif
                                mnMessageDecodeRaw(argument + MsgItemPluralName,
                                                   name,
                                                   MESSAGE_NAME_HALFWORDS);
                            else
                                mnMessageDecodeRaw(argument + MsgItemName,
                                                   name,
                                                   MESSAGE_NAME_HALFWORDS);
#    else
                            mnMessageDecodeRaw(
                                (argument & INVENTORY_ITEM_ID_MASK)
                                    + MsgItemName,
                                name,
                                MESSAGE_NAME_HALFWORDS);
#    endif
                            writePos = mnMessageAppendArticleName(0,
                                                                  name,
                                                                  writePos,
                                                                  entry,
                                                                  articleForm,
                                                                  plural,
                                                                  &lastLetter);
                            break;
                        case MESSAGE_ARGUMENT_ABILITY_NAME:
                            argument = mnMessageArgumentLookup(
                                MESSAGE_ARGUMENT_ABILITY, clear);
                            mnMessageDecodeRaw(argument + MsgAbilityName,
                                               name,
                                               MESSAGE_NAME_HALFWORDS);
                            p       = name;
                            nextPos = writePos;
                            while (*p != 0)
                            {
                                entry[nextPos] = *p;
                                p++;
                                nextPos = (nextPos + 1) & TEXT_BUFFER_MASK;
                            }
                            writePos = nextPos;
                            break;
                        case MESSAGE_ARGUMENT_LOCATION_NAME:
                            mnMessageDecodeRaw(
                                fdAreaGetNameIndexStub(
                                    mnMessageArgumentLookup(
                                        MESSAGE_ARGUMENT_LOCATION, clear),
                                    1)
                                    + MsgDebugAreaName,
                                name,
                                MESSAGE_NAME_HALFWORDS);
                            p       = name;
                            nextPos = writePos;
                            while (*p != 0)
                            {
                                entry[nextPos] = *p;
                                p++;
                                nextPos = (nextPos + 1) & TEXT_BUFFER_MASK;
                            }
                            writePos = nextPos;
                            break;
                        case MESSAGE_PROTAGONIST_NAME:
                            UNIT_NAME_WIDEN(
                                name,
                                gmUnitGetStub(
                                    MainRoutineStateWork.leaderActorId)
                                    ->name,
                                i);
                            writePos = mnMessageAppendArticleName(
                                0, name, writePos, entry, 0, 0, &lastLetter);
                            break;
                        case MESSAGE_ARGUMENT_ACTOR_NAME:
                            articleForm = decode(&reader) - 1;
                            UNIT_NAME_WIDEN(
                                name,
                                gmUnitGetStub(
                                    mnMessageArgumentLookup(
                                        MESSAGE_ARGUMENT_ACTOR, clear))
                                    ->name,
                                j);
                            writePos = mnMessageAppendArticleName(0,
                                                                  name,
                                                                  writePos,
                                                                  entry,
                                                                  articleForm,
                                                                  plural,
                                                                  &lastLetter);
                            break;
                        case MESSAGE_ACTOR_NAME:
                            argument = decode(&reader) - 1;
                            UNIT_NAME_WIDEN(
                                name, gmUnitGetStub(argument)->name, j);
                            writePos = mnMessageAppendArticleName(
                                0, name, writePos, entry, 0, 0, &lastLetter);
                            break;
                        case MESSAGE_BUTTON_ICON:
                            argument = ((decode(&reader) - 1) << 1)
                                     + BUTTON_ICON_FIRST_CODE;
                            TEXT_APPEND(entry, writePos, argument);
                            TEXT_APPEND(entry, writePos, argument + 1);
                            break;
                        case MESSAGE_EM_DASH:
                            TEXT_APPEND(entry, writePos, TEXT_EM_DASH_LEAD);
                            TEXT_APPEND(entry, writePos, '-');
#    if LANGUAGE == LANGUAGE_GERMAN || LANGUAGE == LANGUAGE_SPANISH            \
        || LANGUAGE == LANGUAGE_FRENCH || LANGUAGE == LANGUAGE_ITALIAN
                            TEXT_APPEND(entry, writePos, ' ');
#    endif
                            break;
#    if LANGUAGE == LANGUAGE_GERMAN
                        case MESSAGE_LOCALIZED_WORD:
                            // A counted noun, singular or plural, by its kind
                            // (the operand, held in articleForm).
                            articleForm = decode(&reader) - 1;
                            for (nameBytes = LocalizedWordCountedNouns
                                     [(articleForm & 7) * 2 + plural];
                                 *nameBytes != 0;
                                 nameBytes++)
                            {
                                TEXT_APPEND(entry, writePos, *nameBytes);
                            }
                            break;
#    endif
#    if LANGUAGE == LANGUAGE_ITALIAN
                        case MESSAGE_LOCALIZED_WORD:
                            ending = decode(&reader) - 1;
                            if (ending == 0)
                            {
                                if (plural == 0)
                                    entry[writePos] = 'o';
                                else
                                    entry[writePos] = 'i';
                            }
                            else if (plural == 0)
                                entry[writePos] = 'a';
                            else
                                entry[writePos] = 'e';
                            writePos = (writePos + 1) & TEXT_BUFFER_MASK;
                            break;
#    elif LANGUAGE == LANGUAGE_SPANISH || LANGUAGE == LANGUAGE_FRENCH
                        case MESSAGE_LOCALIZED_WORD:
#    elif LANGUAGE == LANGUAGE_ENGLISH
                        case MESSAGE_PLURAL_SUFFIX:
#    endif
#    if LANGUAGE != LANGUAGE_GERMAN && LANGUAGE != LANGUAGE_ITALIAN
                            if (plural != 0)
                            {
                                if (lastLetter != LAST_LETTER_OTHER)
                                {
                                    TEXT_APPEND(entry, writePos, 'e');
                                }
                                TEXT_APPEND(entry, writePos, 's');
                            }
                            break;
#    endif
#    if LANGUAGE == LANGUAGE_SPANISH || LANGUAGE == LANGUAGE_ITALIAN
                        case MESSAGE_PLURAL_SUFFIX:
                            // The item argument is only looked at (clear 0), so
                            // the item's name code after the possessive still
                            // takes it.
#        if LANGUAGE == LANGUAGE_SPANISH
                            mnMessageArgumentLookup(MESSAGE_ARGUMENT_ITEM, 0);
                            possessives = LocalizedWordItemPossessives;
                            word        = possessives.text[plural];
#        else
                            argument = mnMessageArgumentLookup(
                                MESSAGE_ARGUMENT_ITEM, 0);
                            argument    &= INVENTORY_ITEM_ID_MASK;
                            possessives  = LocalizedWordItemPossessives;
                            kind         = LocalizedWordItemGenders[argument];
                            word         = possessives.text[kind & 3];
#        endif
                            for (value = 0;
                                 (Uint32)value < POSSESSIVE_MAX_LETTERS;
                                 value++)
                            {
                                if ((letter = *word++) == 0)
                                    break;
                                if (value == 0
                                    && lastLetter == LAST_LETTER_SENTENCE_END)
                                    letter -= 'a' - 'A';
                                TEXT_APPEND(entry, writePos, letter);
                            }
                            break;
#    endif
#    if LANGUAGE == LANGUAGE_GERMAN || LANGUAGE == LANGUAGE_FRENCH
                        case MESSAGE_PLURAL_SUFFIX:
#        if LANGUAGE == LANGUAGE_GERMAN
                            argument = mnMessageArgumentLookup(
                                MESSAGE_ARGUMENT_ITEM, 0);
                            argument    &= INVENTORY_ITEM_ID_MASK;
                            possessives  = LocalizedWordItemPossessives;
                            kind         = LocalizedWordItemGenders[argument];
                            word         = possessives.text[kind & 3];
#        else
                            mnMessageArgumentLookup(MESSAGE_ARGUMENT_ITEM, 0);
                            word = LocalizedWordItemPronoun;
#        endif
                            for (i = 0; i < POSSESSIVE_MAX_LETTERS; i++)
                            {
                                if ((letter = *word++) == 0)
                                    break;
                                if (i == 0
                                    && lastLetter == LAST_LETTER_SENTENCE_END)
                                    letter -= 'a' - 'A';
                                TEXT_APPEND(entry, writePos, letter);
                            }
                            lastLetter = LAST_LETTER_OTHER;
                            break;
#    endif
                        case MESSAGE_POSSESSIVE_SUFFIX:
#    if LANGUAGE == LANGUAGE_GERMAN
                            if (lastLetter == LAST_LETTER_S)
                                entry[writePos] = '\'';
                            else
                                entry[writePos] = 's';
                            writePos = (writePos + 1) & TEXT_BUFFER_MASK;
#    elif LANGUAGE == LANGUAGE_ENGLISH
                            TEXT_APPEND(entry, writePos, '\'');
                            if (lastLetter == LAST_LETTER_OTHER)
                            {
                                TEXT_APPEND(entry, writePos, 's');
                            }
#    endif
                            break;
                        case -1                : break;
                        case MESSAGE_PAGE_BREAK:
                        case MESSAGE_LINE_BREAK:
#    if LANGUAGE == LANGUAGE_ENGLISH
                            lineStart = 1;
#    endif
                            // Keep the break in the decoded text. Fall through.
                        default: TEXT_APPEND(entry, writePos, (Uint16)code);
#    if LANGUAGE == LANGUAGE_ENGLISH
                            if (code == 's' || code == 'S')
                                lastLetter = LAST_LETTER_S;
                            else
                                lastLetter = LAST_LETTER_OTHER;
#    endif
                            break;
                    }
                }
            }
        }

        // The code that ended the message goes in too (TEXT_END, TEXT_WAIT_KEY
        // or TEXT_END_ALT, or the last code of a message cut at the ring's
        // length), then a 0; the next message starts after both.
        TEXT_APPEND(entry, writePos, (Uint16)code);
        entry[writePos]   = 0;
        nextPos           = (writePos + 1) & TEXT_BUFFER_MASK;
        state->textBufEnd = (Uint16)nextPos;
        syHeapSlotRelease(HEAP_SLOT_MESSAGE_DECODER);
        state->lastMsgStart = (Uint16)start;
    }

    if (clear != 0)
        mnMessageArgumentClearAll();

    return start;
}

#endif

#if LANGUAGE == LANGUAGE_JAPANESE

// The most codes the Japanese decoder takes of the name it gives the Mystery
// Man or the Mystery Woman in battle.
#    define MYSTERY_PERSON_NAME_CODES 10

// The Japanese form: Japanese has no articles, so the name is copied as it is.
extern __inline__ Uint32 mnMessageAppendArticleName(Sint32  inBattleMsg,
                                                    Uint16 *name,
                                                    Uint32  writePos,
                                                    Uint16 *entries,
                                                    Sint32  articleForm,
                                                    Sint32  plural,
                                                    Sint32 *lastLetter)
{
    Uint16 code;

    if (inBattleMsg != 0)
    {
        TEXT_APPEND(entries, writePos, ' ');
        TEXT_APPEND(entries, writePos, TEXT_LINE_SPACING);
        TEXT_APPEND(entries, writePos, TEXT_DEFAULT_LINE_SPACING);
    }
    while (*name != 0)
    {
        code = *name++;
        TEXT_APPEND(entries, writePos, code);
    }
    if (inBattleMsg != 0)
    {
        TEXT_APPEND(entries, writePos, TEXT_LINE_SPACING);
        TEXT_APPEND(entries, writePos, 8);
        TEXT_APPEND(entries, writePos, ' ');
    }
    return writePos;
}

// The Japanese mnMessageDecode: the European decoder's loop without its
// articles, plurals, possessives, dashes, button icons and opening quotes. What
// only this one does: halting speech breaks off with ・・・。 rather than
// "...", a battle message doubles each space and sets off each name with spaces
// and line spacing codes (mnMessageAppendArticleName above), and in battle the
// Mystery Man and Mystery Woman take their names from MsgMysteryPersonName.
Sint32 mnMessageDecode(Sint32 script, Sint32 clear)
{
    WIN_STATE     *state        = WINDOW_STATE;
    Uint32         code         = 0;
    Sint32         lineStart    = 1;
    Uint32         start        = state->textBufEnd;
    Uint32         decodedCount = 0;
    Bool           running      = TRUE;
    Uint32         writePos     = start;
    Uint16        *entry        = state->textBuf;
    Uint8          inBattleMsg  = state->battleMode & WINDOW_BATTLE_MESSAGE;
    Sint32         (*decode)(MESSAGE_READER *);
    Bool           overflow = FALSE;
    Uint32         prevCode;
    Uint32         nextPos;
    Uint32         i;
    Uint32         j;
    Sint32         argument;
    Sint32         msg;
    Sint32         value;
    Uint8         *numberText;
    Uint8         *nameBytes;
    Uint16        *nameOutput;
    UNIT          *unit;
    Uint16         name[MESSAGE_NAME_HALFWORDS];
    Uint8          numberBuf[TEXT_NUMBER_BUFFER_SIZE];
    MESSAGE_READER reader;

    if (script == -1)
    {
        start = state->lastMsgStart;
    }
    else
    {
        RAM_CODE_LOAD_SLOT(HEAP_SLOT_MESSAGE_DECODER,
                           TextDecodeSymbol,
                           TextDecodeSymbolCodeSize);
        // The decoder runs from a copy in RAM, one symbol at a time.
        decode = (Sint32 (*)(MESSAGE_READER *))HEAP_SLOT_BLOCK(
            HEAP_SLOT_MESSAGE_DECODER);
        mnMessageFind(&reader, script);
        for (; running != 0 && decodedCount <= TEXT_BUFFER_MASK; decodedCount++)
        {
            prevCode = code;
            code     = (Uint32)decode(&reader);
            // Once halting speech has broken off, the rest of the message is
            // skipped, though its arguments are still taken from the table.
            if (overflow != 0)
            {
                if (code < TEXT_SPACE)
                {
                    switch (code)
                    {
                        case MESSAGE_ARGUMENT_CLASS_NAME:
                            mnMessageArgumentLookup(MESSAGE_ARGUMENT_CLASS,
                                                    clear);
                            break;
                        case MESSAGE_END        :
                        case MESSAGE_END_WAIT   :
                        case MESSAGE_END_NOW    : running = FALSE; break;
                        case MESSAGE_TEXT_COLOR :
                        case MESSAGE_TEXT_EFFECT: decode(&reader); break;
                        case MESSAGE_ARGUMENT_SIGNED_NUMBER:
                            mnMessageArgumentLookup(MESSAGE_ARGUMENT_NUMBER,
                                                    clear);
                            break;
                        case MESSAGE_ARGUMENT_ITEM_NAME:
                            mnMessageArgumentLookup(MESSAGE_ARGUMENT_ITEM,
                                                    clear);
                            break;
                        case MESSAGE_ARGUMENT_ABILITY_NAME:
                            mnMessageArgumentLookup(MESSAGE_ARGUMENT_ABILITY,
                                                    clear);
                            break;
                        case MESSAGE_ARGUMENT_LOCATION_NAME:
                            mnMessageArgumentLookup(MESSAGE_ARGUMENT_LOCATION,
                                                    clear);
                            break;
                        case MESSAGE_ACTOR_NAME: decode(&reader); break;
                        case MESSAGE_ARGUMENT_ACTOR_NAME: break;
                        case MESSAGE_PAGE_BREAK:
                            running = FALSE;
                            code    = TEXT_WAIT_KEY;
                            break;
                        case MESSAGE_PROTAGONIST_NAME: break;
                        case -1                      : break;
                        default                      : break;
                    }
                }
            }
            else
            {
                // Halting speech pauses before each character.
                if (state->haltingSpeech != 0 && lineStart == 0
                    && code != TEXT_MARK_VOICED && code != TEXT_MARK_SEMIVOICED)
                {
                    TEXT_APPEND(entry, writePos, HALTING_SPEECH_PAUSE);
                }
                if (state->voicedSpeech != 0 && lineStart == 0
                    && code != TEXT_MARK_VOICED && code != TEXT_MARK_SEMIVOICED
                    && prevCode <= KANJI_FIRST_CODE
                    && prevCode >= KANA_FIRST_CODE
                    && prevCode != TEXT_MARK_VOICED
                    && prevCode != TEXT_MARK_SEMIVOICED
                    && prevCode != TEXT_SPACE
                    && prevCode != TEXT_JAPANESE_MIDDLE_DOT
                    && prevCode != TEXT_JAPANESE_FULL_STOP
                    && prevCode != TEXT_JAPANESE_COMMA)
                {
                    TEXT_APPEND(entry, writePos, VOICED_SPEECH_MARK);
                }
                // A character.
                if (code >= TEXT_SPACE)
                {
                    // A battle message doubles each space. Halting speech
                    // breaks off with ・・・。.
                    if (inBattleMsg != 0 && code == ' ')
                    {
                        TEXT_APPEND(entry, writePos, code);
                    }
                    if (state->haltingSpeech != 0
                        && (code == TEXT_SPACE
                            || decodedCount > HALTING_SPEECH_MAX_CODES))
                    {
                        TEXT_APPEND(entry, writePos, TEXT_JAPANESE_MIDDLE_DOT);
                        TEXT_APPEND(entry, writePos, TEXT_JAPANESE_MIDDLE_DOT);
                        TEXT_APPEND(entry, writePos, TEXT_JAPANESE_MIDDLE_DOT);
                        TEXT_APPEND(entry, writePos, TEXT_JAPANESE_FULL_STOP);
                        overflow = TRUE;
                        if (decodedCount > HALTING_SPEECH_MAX_CODES)
                            code = TEXT_SPACE;
                    }
                    TEXT_APPEND(entry, writePos, (Uint16)code);
                    lineStart = 0;
                }
                else
                {
                    // A control code: write out names and numbers, and keep
                    // style codes with their operands.
                    switch (code)
                    {
                        case MESSAGE_END       :
                        case MESSAGE_END_WAIT  :
                        case MESSAGE_END_NOW   : running = FALSE; break;
                        case MESSAGE_TEXT_COLOR:
                        case MESSAGE_TEXT_EFFECT:
                            TEXT_APPEND(entry, writePos, (Uint16)code);
                            TEXT_APPEND(entry,
                                        writePos,
                                        OPERAND_VALUE(decode(&reader)));
                            break;
                        case MESSAGE_ARGUMENT_SIGNED_NUMBER:
                            value = mnMessageArgumentLookup(
                                MESSAGE_ARGUMENT_NUMBER, clear);
                            numberText =
                                mnStringFormatNumber(numberBuf, value, 0);
                            i = numberText - numberBuf;
                            while (i != TEXT_NUMBER_BUFFER_SIZE
                                   && numberBuf[i] != 0)
                            {
                                TEXT_APPEND(entry, writePos, numberBuf[i]);
                                i++;
                            }
                            break;
                        case MESSAGE_ARGUMENT_CLASS_NAME:
                            argument = mnMessageArgumentLookup(
                                MESSAGE_ARGUMENT_CLASS, clear);
                            mnMessageDecodeRaw(argument + MsgClassName,
                                               name,
                                               MESSAGE_NAME_HALFWORDS);
                            writePos = mnMessageAppendArticleName(
                                inBattleMsg, name, writePos, entry, 0, 0, 0);
                            break;
                        case MESSAGE_ARGUMENT_ITEM_NAME:
                            argument = mnMessageArgumentLookup(
                                MESSAGE_ARGUMENT_ITEM, clear);
                            mnMessageDecodeRaw(
                                (argument & INVENTORY_ITEM_ID_MASK)
                                    + MsgItemName,
                                name,
                                MESSAGE_NAME_HALFWORDS);
                            writePos = mnMessageAppendArticleName(
                                inBattleMsg, name, writePos, entry, 0, 0, 0);
                            break;
                        case MESSAGE_ARGUMENT_ABILITY_NAME:
                            argument = mnMessageArgumentLookup(
                                MESSAGE_ARGUMENT_ABILITY, clear);
                            mnMessageDecodeRaw(argument + MsgAbilityName,
                                               name,
                                               MESSAGE_NAME_HALFWORDS);
                            writePos = mnMessageAppendArticleName(
                                inBattleMsg, name, writePos, entry, 0, 0, 0);
                            break;
                        case MESSAGE_ARGUMENT_LOCATION_NAME:
                            mnMessageDecodeRaw(
                                fdAreaGetNameIndexStub(
                                    mnMessageArgumentLookup(
                                        MESSAGE_ARGUMENT_LOCATION, clear),
                                    1)
                                    + MsgDebugAreaName,
                                name,
                                MESSAGE_NAME_HALFWORDS);
                            writePos = mnMessageAppendArticleName(
                                inBattleMsg, name, writePos, entry, 0, 0, 0);
                            break;
                        case MESSAGE_PROTAGONIST_NAME:
                            UNIT_NAME_WIDEN(
                                name,
                                gmUnitGetStub(
                                    MainRoutineStateWork.leaderActorId)
                                    ->name,
                                i);
                            writePos = mnMessageAppendArticleName(
                                inBattleMsg, name, writePos, entry, 0, 0, 0);
                            break;
                        case MESSAGE_ARGUMENT_ACTOR_NAME:
                            unit = gmUnitGetStub(mnMessageArgumentLookup(
                                MESSAGE_ARGUMENT_ACTOR, clear));
                            // In battle ENEMY_MYSTERY_MAN is called Mystery Man
                            // and ENEMY_MYSTERY_WOMAN Mystery Woman
                            // (MsgMysteryPersonName and the next).
                            if (state->battleMode != WINDOW_FIELD
                                && (unit->id == ENEMY_MYSTERY_MAN
                                    || unit->id == ENEMY_MYSTERY_WOMAN))
                            {
                                msg = MsgMysteryPersonName;
                                if (unit->id == ENEMY_MYSTERY_WOMAN)
                                    msg++;
                                mnMessageDecodeRaw(
                                    msg, name, MYSTERY_PERSON_NAME_CODES);
                                writePos =
                                    mnMessageAppendArticleName(inBattleMsg,
                                                               name,
                                                               writePos,
                                                               entry,
                                                               0,
                                                               0,
                                                               0);
                            }
                            else
                            {
                                UNIT_NAME_WIDEN(name, unit->name, j);
                                writePos =
                                    mnMessageAppendArticleName(inBattleMsg,
                                                               name,
                                                               writePos,
                                                               entry,
                                                               0,
                                                               0,
                                                               0);
                            }
                            break;
                        case MESSAGE_ACTOR_NAME:
                            argument = decode(&reader) - 1;
                            UNIT_NAME_WIDEN(
                                name, gmUnitGetStub(argument)->name, j);
                            writePos = mnMessageAppendArticleName(
                                inBattleMsg, name, writePos, entry, 0, 0, 0);
                            break;
                        case -1                : break;
                        case MESSAGE_PAGE_BREAK:
                        case MESSAGE_LINE_BREAK:
                            lineStart = 1;
                            // Keep the break in the decoded text. Fall through.
                        default:
                            TEXT_APPEND(entry, writePos, (Uint16)code);
                            break;
                    }
                }
            }
        }
        TEXT_APPEND(entry, writePos, (Uint16)code);
        entry[writePos]   = 0;
        nextPos           = (writePos + 1) & TEXT_BUFFER_MASK;
        state->textBufEnd = (Uint16)nextPos;
        syHeapSlotRelease(HEAP_SLOT_MESSAGE_DECODER);
        state->lastMsgStart = (Uint16)start;
    }
    if (clear != 0)
        mnMessageArgumentClearAll();
    return start;
}

#    undef MYSTERY_PERSON_NAME_CODES
#endif

#undef ARTICLE_MAX_LETTERS
#undef POSSESSIVE_MAX_LETTERS
#undef CHARACTER_CODE_MAX
#undef KANA_FIRST_CODE
#undef HALTING_SPEECH_MAX_CODES
#undef BUTTON_ICON_FIRST_CODE
#undef OPERAND_VALUE
#undef UNIT_NAME_WIDEN
#undef HALTING_SPEECH_PAUSE
#undef VOICED_SPEECH_MARK
