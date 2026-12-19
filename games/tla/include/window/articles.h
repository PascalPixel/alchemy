#ifndef ALCHEMY_ARTICLES_H
#define ALCHEMY_ARTICLES_H

// The words messages put before and after a name in each edition (articles,
// possessives, the German counted nouns), the kana marks and the window
// sprites' motion curves (window/articles.c).

#include "edition.h"
#include "types.h"

// The grammatical gender of an item's name (LocalizedWordItemGenders), in
// German and Italian, which picks its possessive ("your",
// LocalizedWordItemPossessives): "dein" or "deine", "Il tuo" or "la tua".
typedef enum ITEM_GENDER
{
    ITEM_MASCULINE = 0, // "dein", "Il tuo"
    ITEM_FEMININE  = 1, // "deine", "la tua"
    ITEM_NEUTER    = 2  // "dein"; "Il tuo" in Italian
} ITEM_GENDER;

extern const Sint8 ArticleEmpty[];
#if LANGUAGE == LANGUAGE_GERMAN
extern const Uint8 LocalizedWordBattles[];
extern const Uint8 LocalizedWordBattle[];
extern const Uint8 LocalizedWordTickets[];
extern const Uint8 LocalizedWordTicket[];
extern const Uint8 LocalizedWordRounds[];
extern const Uint8 LocalizedWordRound[];
extern const Uint8 LocalizedWordCoins[];
extern const Uint8 LocalizedWordCoin[];
extern const Uint8 LocalizedWordPoints[];
extern const Uint8 LocalizedWordPoint[];
#endif
extern const Uint16 FontMarkGlyphCodes[];
extern const Uint8  WindowSpriteCursorBobOffsets[80];
extern const Uint8  WindowSpriteWobbleTail[16];

#if LANGUAGE != LANGUAGE_JAPANESE
// The number of article kinds in each edition's table (articles.c).
#    define ARTICLE_KINDS BY_LANGUAGE(8, 8, 8, 5, 8, 11)

// The article strings of one language, by kind, copied whole by
// mnMessageAppendArticleName.
typedef struct ARTICLE_TABLE
{
    const Sint8 *text[ARTICLE_KINDS];
} ARTICLE_TABLE;

// The articles a message puts before a name, by article class, in the languages
// that have them.
extern const ARTICLE_TABLE ArticleTable;
#    if LANGUAGE == LANGUAGE_SPANISH
// Spanish's indefinite articles, by article class; ArticleTable holds its
// definite ones.
extern const ARTICLE_TABLE ArticleIndefinite;
#    endif
#    if LANGUAGE == LANGUAGE_FRENCH
// The French "de" articles, elided and whole, copied whole (articles.c).
typedef struct DE_ARTICLES
{
    const Sint8 *text[2];
} DE_ARTICLES;

extern const DE_ARTICLES TextDeArticles;
extern const Sint8       LocalizedWordItemPronoun[];
#    elif LANGUAGE != LANGUAGE_ENGLISH
// The possessives (articles.c), copied whole: Spanish {singular, plural},
// German and Italian one for each item gender (LocalizedWordItemGenders).
#        define POSSESSIVE_COUNT SPANISH_OR(2, 4)

typedef struct POSSESSIVE_TABLE
{
    const Sint8 *text[POSSESSIVE_COUNT];
} POSSESSIVE_TABLE;

extern const POSSESSIVE_TABLE LocalizedWordItemPossessives;
#        if LANGUAGE == LANGUAGE_GERMAN || LANGUAGE == LANGUAGE_ITALIAN
extern const Sint8 LocalizedWordItemGenders[];
#        endif
#        if LANGUAGE == LANGUAGE_GERMAN
extern const Uint8 *const LocalizedWordCountedNouns[16];
#        endif
#    endif
#endif

#endif
