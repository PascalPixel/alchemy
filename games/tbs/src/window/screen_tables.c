// The screens' tables from the save summary's level label to the range icons'
// patterns: the name entry's marks and labels, the Djinn and party sprites, and
// the window sprites' motions.

#include "edition.h"
#include "sprite_ids.h"
#include "battle/battle_unit.h"
#include "game/character_ids.h"
#include "game/game.h"
#include "graphics/graphics.h"
#include "menu/menu.h"
#include "window/screens.h"

// Unused: an eight-step bob wave before the save summary's level label that
// nothing reads.
const Uint8 WindowUnusedBobOffsets[8] = {0, 0, 1, 2, 3, 3, 2, 1};

// The save summary's level label; German's fills a word.
#if LANGUAGE == LANGUAGE_GERMAN
const Uint8 StatusScreenLevelLetterString[4] = "L";
#elif LANGUAGE == LANGUAGE_SPANISH
const Uint8 StatusScreenLevelLetterString[] = "Nv.";
#elif LANGUAGE == LANGUAGE_FRENCH
const Uint8 StatusScreenLevelLetterString[] = "Niv";
#else
const Uint8 StatusScreenLevelLetterString[] = "L";
#endif
// The kana that take a dakuten, as ranges of first and last font code
// (charmap_ja.tsv), ending at 0.
const Uint8 NameEntryVoicedMarkRanges[] = {
    182,
    196, // カ to ト
    202,
    206, // ハ to ホ
    150,
    159, // か to そ
    224,
    228, // た to と
    234,
    238, // は to ほ
    147,
    147, // う
    179,
    179,
    0,   // ウ
};

// The kana that take a handakuten, as NameEntryVoicedMarkRanges.
const Uint8 NameEntrySemivoicedMarkRanges[] = {
    202,
    206, // ハ to ホ
    234,
    238,
    0,   // は to ほ
};

// The name entry caret's sway, in pixels by tick.
const Sint8 NameEntryCaretWave[8] = {0, 1, 2, 3, 3, 2, 1, 0};

// The name entry's labels for its delete and end keys in German, Spanish and
// French.
#if LANGUAGE == LANGUAGE_GERMAN
const Uint8 NameEntryDeleteKeyLabel[] = "ENT";
const Uint8 NameEntryEndKeyLabel[]    = "ENDE";
#elif LANGUAGE == LANGUAGE_SPANISH
const Uint8 NameEntryDeleteKeyLabel[] = "SUP";
const Uint8 NameEntryEndKeyLabel[]    = "FIN";
#elif LANGUAGE == LANGUAGE_FRENCH
const Uint8 NameEntryDeleteKeyLabel[] = "EFF";
const Uint8 NameEntryEndKeyLabel[]    = "FIN";
#endif
// The Djinni sprite of each element.
const Sint16 DjinnElementSprites[ELEMENT_COUNT] = {
    SPRITE_VENUS_DJINNI,
    SPRITE_MERCURY_DJINNI,
    SPRITE_MARS_DJINNI,
    SPRITE_JUPITER_DJINNI,
};

// Each party member's sprite; Piers, who has none, keeps his character number,
// an empty row of the sprites.
const Sint16 CharacterSpriteTable[8] = {
    SPRITE_ISAAC,
    SPRITE_GARET,
    SPRITE_IVAN,
    SPRITE_MIA,
    SPRITE_FELIX,
    SPRITE_JENNA,
    SPRITE_SHEBA,
    PIERS,
};

// Each party member's sprite as a child (while FLAG_CHILDHOOD is set).
const Sint16 CharacterChildSpriteTable[8] = {
    SPRITE_ISAAC_CHILD,
    SPRITE_GARET_CHILD,
    SPRITE_IVAN,
    SPRITE_MIA,
    SPRITE_FELIX_CHILD,
    SPRITE_JENNA_CHILD,
    SPRITE_SHEBA,
    PIERS,
};

// A window sprite pair's bob, in pixels, one step every four ticks.
const Uint8 MenuTitleBobOffsets[8]     = {0, 0, 1, 2, 3, 3, 2, 1};

// The scale of mnWindowSpritePulse's eight steps: about 1.10 up to 1.22 and
// back.
const FIXED WindowSpritePulseScales[8] = {
    toFIXED(1.1),
    toFIXED(1.13),
    toFIXED(1.16),
    toFIXED(1.19),
    toFIXED(1.22),
    toFIXED(1.19),
    toFIXED(1.16),
    toFIXED(1.13),
};

// A row of 4-bit pixels for the centre tile and one for the end tile, colour 5
// where the pattern marks (mnRangeIconBuildTiles); a word's lowest nibble is
// its leftmost pixel.
const TILE_MASK MenuBarPatternRows[6] = {
    {0x00055000, 0x00000000},
    {0x05055050, 0x00000000},
    {0x05055050, 0x00000005},
    {0x05055050, 0x00000505},
    {0x05055050, 0x00050505},
    {0x05055050, 0x05050505},
};
