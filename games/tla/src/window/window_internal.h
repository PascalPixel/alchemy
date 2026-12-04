#ifndef ALCHEMY_WINDOW_INTERNAL_H
#define ALCHEMY_WINDOW_INTERNAL_H

// What the parts of the window object share: their includes, the codes of
// decoded message text and the sizes several parts read. window.c includes it
// before the parts, and each part includes it too, so that a part read on its
// own still resolves.

// The window and screens objects call slOAMAddSpriteAtDepth in a form of their
// own, declared below.
#define OWN_slOAMAddSpriteAtDepth

#include "battle/battle.h"
#include "debug/debug.h"
#include "djinn_ids.h"
#include "enemy_ids.h"
#include "field/field.h"
#include "game/game.h"
#include "graphics/graphics.h"
#include "system.h"
#include "game/main_routine_state.h"
#include "menu/menu.h"
#include "sound/sound.h"
#include "types.h"
#include "edition.h"
#include "window/window.h"
#include "window/articles.h"
#include "window/battle_status.h"
#include "window/scales.h"
#include "window/window_sprite.h"
#include "graphics/glyph.h"
#include "edition_values.h"
#include "window/text_font.h"
#include "fixed_math.h"
#include "window/message_reader.h"
#include "battle/battle_unit.h"
#include "game/item.h"
#include "window/select.h"
#include "text/msg_ids.h"
#include "static_assert.h"
#include "macros.h"
#include "stddef.h"
#include "battle/battle_state.h"
#include "battle/battle_side.h"
#include "game/character.h"
#include "field/field_sprite.h"
#include "battle/battle_sprites.h"
#include "game/stubs.h"
#include "field/script.h"
#include "window/screens.h"
#include "battle/stubs.h"
#include "menu/stubs.h"
#include "shop/stubs.h"
#include "field/actor.h"
#include "battle/battle_action.h"
#include "window/icon_menu.h"
#include "graphics/display_transition.h"
#include "field/sprite.h"

// Queues a sprite at a depth slot of this tick's OAM list. The window and
// screens objects' ROM code is compiled with no declaration in scope, as
// against this form: no parameter list and an Sint32 result, where the
// definition takes the entry and the slot and returns nothing.
Sint32 slOAMAddSpriteAtDepth();

// The window animation a message can start (its window-state code): the
// window's frame flashes as it swells, for the message's countdown.
#define WINDOW_ANIMATION_SWELL 4

// Window animation lengths.
#define WINDOW_OPEN_TICKS      8
#define WINDOW_CLOSE_TICKS     4

// Writes code at position in the ring of decoded text and steps position on,
// wrapping at the ring's end.
#define TEXT_APPEND(entries, position, code)                                   \
    ((entries)[position] = (code),                                             \
     (position)          = ((position) + 1) & TEXT_BUFFER_MASK)

// The space a decoded em dash opens with: a plain space in the European
// editions, code 143 in the others.
#if LANGUAGE == LANGUAGE_GERMAN || LANGUAGE == LANGUAGE_SPANISH                \
    || LANGUAGE == LANGUAGE_FRENCH || LANGUAGE == LANGUAGE_ITALIAN
#    define TEXT_ARGUMENT_SPACE ' '
#else
#    define TEXT_ARGUMENT_SPACE 143
#endif

// The message argument table's places.
#define MESSAGE_ARGUMENT_COUNT       8
// A name the decoder writes out into a message, decoded first into a buffer of
// this many halfwords.
#define MESSAGE_NAME_HALFWORDS       24
// mnStringFormatNumber writes 14 of them.
#define TEXT_NUMBER_BUFFER_SIZE      16
// A byte string widened to codes: 255 bytes and the terminator.
#define TEXT_WIDE_STRING_BUFFER_SIZE 512
// Entries a selection row can list.
#define SELECTION_MENU_ENTRY_LIMIT   16
// How long the area's name shows.
#define AREA_NAME_WINDOW_TICKS       90

// WIN_STATE owns three messages, each with four line gaps.
#define MESSAGE_COUNT                3
// Lines a page; spacing has one gap each.
#define MESSAGE_LINE_COUNT           4
// A message's line spacing at start.
#define TEXT_DEFAULT_LINE_SPACING    10
// The glyph spacing text starts with (WIN_STATE.letterSpacing): a glyph sprite
// sits half of it right of its place in the line.
#define TEXT_DEFAULT_GLYPH_SPACING   9
// The glyph tiles' size in sprite VRAM: the four tiles of a 16x16 glyph for
// each window sprite.
#define GLYPH_TILES_SIZE             (WINDOW_SPRITE_COUNT * 4 * TILE_SIZE_4BPP)
// The pixels a line of text takes in a window fitted to it.
#define TEXT_LINE_HEIGHT             15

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

// The window system's state, as ☀️'s WINDOW_STATE.
#define WINDOW_STATE ((WIN_STATE *)RamHeapSlots->windowState)

// mnWindowFitOnScreen's flags.
typedef enum WINDOW_FIT_FLAG
{
    WINDOW_FIT_ALL_PAGES  = 1, // size the window for every page, not the first
    // take the size given, in tiles, rather than measuring the text
    WINDOW_FIT_SIZE_GIVEN = 2
} WINDOW_FIT_FLAG;

// The window object's functions its parts call before their definitions, or
// with declarations of their own that disagree.
void mnTextResetStyle();
#ifndef ALCHEMY_SCREENS_INTERNAL_H
// Called before their definitions in window.c; the screens object calls them
// with no declaration in scope.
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
Sint32 mnDebugSceneSelectHandleRowInput(WINDOW *arg,
                                        Sint16  value,
                                        Sint16 *sub,
                                        Sint16 *mode);

// The stub calls the window object makes into the field, menu and shop modules.
// Writes an actor's position on screen, in pixels, to out[0] and out[1];
// returns -1 when the actor does not exist.
Sint32 fdActorGetScreenPosStub(Sint32 object, Sint32 *out);
// The party leader's actor id.
Sint32 fdPartyGetLeaderActorStub(void);
// The cell behavior 16 pixels ahead of the leader when there is something to
// search there, else 0.
Sint32 fdActorGetCueMetatileAheadOfCurrentStub(void);

// Tiles the battle lists draw over their window's top edge beside the page
// numbers (PAGE_NUMBER_TILE and PAGE_NUMBER_LIT_TILE, window/window.h): the
// arrows.
enum
{
    LIST_TILE_PAGES_LEFT    = WINDOW_TILE(820), // Left arrow, tile 820, which
                                                // mnPageArrowsDraw slides.
    LIST_TILE_PAGES_RIGHT   = WINDOW_TILE(821), // Right arrow, tile 821.
    STATUS_TILE_PAGES_LEFT  = WINDOW_TILE(822), // The Status screen's own two
                                                // arrows, tiles 822 and 823,
                                                // which
                                                // mnBattleStatusDrawPageArrows
                                                // slides.
    STATUS_TILE_PAGES_RIGHT = WINDOW_TILE(823)
};

// The battle lists' two page arrow tiles in VRAM, which mnPageArrowsDraw draws
// each tick (LIST_TILE_PAGES_LEFT and LIST_TILE_PAGES_RIGHT).
#define LIST_PAGE_ARROW_VRAM                                                   \
    ((Sint32)BG_CHAR_BLOCK(0)                                                  \
     + (LIST_TILE_PAGES_LEFT & TILE_NUMBER_MASK) * TILE_SIZE_4BPP)
// The Status screen's arrow tiles in VRAM.
#define STATUS_PAGE_ARROW_VRAM                                                 \
    ((Sint32)BG_CHAR_BLOCK(0)                                                  \
     + (STATUS_TILE_PAGES_LEFT & TILE_NUMBER_MASK) * TILE_SIZE_4BPP)

// Which selection icon records mnSelectionMenuFindFreeIcon looks in.
typedef enum SELECTION_ICON_GROUP
{
    SELECTION_ICON_ROW    = 0, // the seven icons of the row
    SELECTION_ICON_CHOSEN = 1  // the five icons already chosen; any nonzero
} SELECTION_ICON_GROUP;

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

// The two battle command rows mnBattleCommandRowRun runs.
typedef enum COMMAND_ROW_MODE
{
    COMMAND_ROW_PARTY  = 0, // the start of a turn: Fight, Flee and Status
    COMMAND_ROW_MEMBER = 1  // a party member's commands; any mode but 0 is this
                            // row
} COMMAND_ROW_MODE;

// What mnBattleTargetRunSelection shows on a party member for the action being
// aimed (mnBattleClassifyEntryKind), and which party member it starts on.
typedef enum BATTLE_TARGET_HINT
{
    TARGET_HINT_NONE        = 0,
    TARGET_HINT_HP          = 1, // Heals HP: the party member's HP.
    TARGET_HINT_PP          = 2, // Restores PP: the party member's PP.
    TARGET_HINT_CURE_POISON = 3, // Cures poison (ABILITY_EFFECT_CURE_POISON):
                                 // starts on a poisoned party member.
    TARGET_HINT_RESTORE     = 4, // Cures what Restore cures
                                 // (ABILITY_EFFECT_RESTORE): starts on a party
                                 // member who has one of those statuses, and
                                 // lists them.
    TARGET_HINT_REVIVE      = 5, // Revives: starts on a downed party member.
    TARGET_HINT_CURE_ALL    = 6, // Cures Restore's statuses, poison and the
                                 // evil spirit, as Tonic does
                                 // (ABILITY_EFFECT_CURE_ALL).
    TARGET_HINT_SET_DJINNI  = 7, // Setting a Djinni: "Set Djinni".
    // Switch: starts on the party member the last command was aimed at
    // (BATTLE_MENU_STATE.lastTarget).
    TARGET_HINT_LAST_TARGET = 8
} BATTLE_TARGET_HINT;

// A code carrying the kana mark drawn with its character, in the top bits
// (TEXT_MARK_SHIFT, the index into FontMarkGlyphCodes).
#define TEXT_CODE_VOICED               (1 << TEXT_MARK_SHIFT)
#define TEXT_CODE_SEMIVOICED           (2 << TEXT_MARK_SHIFT)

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

// A battle Djinn list entry, as the battle Status screen's Djinn page and the
// battle Djinn menu pack it: bits 21..17 the recovery turns left, 16 set for a
// Djinni not set (on standby or recovering), 11..8 its element and 7..0 its
// number (DJINN_COMMAND); BATTLE_DJINN_END ends the list.
#define BATTLE_DJINN_ELEMENT_SHIFT     8
#define BATTLE_DJINN_ELEMENT           (0xf << BATTLE_DJINN_ELEMENT_SHIFT)
#define BATTLE_DJINN_NUMBER            0xff
#define BATTLE_DJINN_UNSET             0x10000
#define BATTLE_DJINN_TURNS_SHIFT       17
#define BATTLE_DJINN_TURNS             (0x1f << BATTLE_DJINN_TURNS_SHIFT)
#define BATTLE_DJINN_END               0x80000000
// An entry's element.
#define BATTLE_DJINN_ELEMENT_OF(entry)                                         \
    (((entry) & BATTLE_DJINN_ELEMENT) >> BATTLE_DJINN_ELEMENT_SHIFT)
// An entry's Djinni, for its name and effect messages.
#define BATTLE_DJINNI(entry)                                                   \
    (BATTLE_DJINN_ELEMENT_OF(entry) * DJINN_PER_ELEMENT                        \
     + ((entry) & BATTLE_DJINN_NUMBER))

// What mnSaveScanFileSummaries adds to its count of files when every file is
// cleared (its sendFlag set by saving at the game's end).
#define SAVE_SCAN_ALL_CLEARED 100

// Places a battle menu's pointing hand at its list window's selected row:
// `position` takes the hand's spot, `margin` pixels left of the window and 20
// below the row's top, and `sprite` becomes a plain 16x16 sprite, its position
// still to come. The Djinn, item, summon and Psynergy battle menus each place
// their cursor so.
#define MENU_PLACE_CURSOR(position, window, row, margin, sprite)               \
    do                                                                         \
    {                                                                          \
        (position).x              = (window)->x * 8 - (margin);                \
        (position).y              = ((row) * 2 + (window)->y) * 8 + 20;        \
        (sprite)->oam.word.attr01 = OBJ_SIZE_16X16;                            \
        (sprite)->oam.word.attr23 = 0;                                         \
    } while (0)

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
    MESSAGE_TEXT_EFFECT            = 9,  // Kept with its operand as
                                         // TEXT_OUTLINE.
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
    MESSAGE_ARGUMENT_SIGNED_NUMBER = 22,  // The number argument, with a minus
                                          // sign when negative; outside
                                          // Japanese any number but -1, 0 and 1
                                          // makes what follows plural.
    MESSAGE_ARGUMENT_LOCATION_NAME = 23,
    MESSAGE_PLURAL_SUFFIX          = 25,  // English: the plural suffix; German,
                                          // Spanish, French and Italian: the
                                          // item's possessive
    MESSAGE_BUTTON_ICON            = 26,  // A button drawn as two characters,
                                          // codes BUTTON_ICON_FIRST_CODE + 2 *
                                          // n and the next for operand value n.
    MESSAGE_POSSESSIVE_SUFFIX      = 27,  // English: an apostrophe, and an s
                                          // unless the name ended in s; German:
                                          // an apostrophe after s or z, else an
                                          // s; nothing in Spanish, French and
                                          // Italian.
    MESSAGE_ACTOR_NAME_START       = 28,  // The first letters of a unit's name,
                                          // a stammer: its operands are the
                                          // unit and how many letters (a kana
                                          // keeps its mark).
    MESSAGE_ARTICLE_CLASS          = 29,  // The article class of the name it
                                          // starts, in item and class names,
                                          // which mnMessageAppendArticleName
                                          // reads and drops.
    MESSAGE_END_NOW                = 30,  // Kept as TEXT_END_ALT, which the
                                          // message ends as it ends TEXT_END.
    MESSAGE_EM_DASH                = 176, // The em dash, stored as the
                                          // character ° rather than The Broken
                                          // Seal's code 24: TEXT_ARGUMENT_SPACE
                                          // and a hyphen, and outside English a
                                          // space after. The Japanese decoder
                                          // keeps it as it is.
};

// An operand is stored one more than its value, so that none is 0, the end
// code; adding this takes the one off in the halfword written.
#define OPERAND_UNBIAS ((Uint32)(Uint16)-1)

// Cross-unit internal prototypes shared by the split translation units.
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
