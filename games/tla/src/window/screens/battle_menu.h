#ifndef ALCHEMY_WINDOW_BATTLE_MENU_H
#define ALCHEMY_WINDOW_BATTLE_MENU_H

// Battle lists, their page arrows and the commands that open them.

#include "../screens_internal.h"
#include "djinn_ids.h"
#include "battle/battle_action.h"

// Clear the page's tiles for a redraw, keeping the window sprites.
#define BATTLE_CLEAR_PAGE(window)                                              \
    do                                                                         \
    {                                                                          \
        mnWindowSpriteRedrawSavedRect(window);                                 \
    } while (0)

// The battle menus' message buffers, in halfwords, and the copier that fills
// them: the Japanese edition decodes the message (mnMessageDecodeRaw), the
// others copy its text (mnMessageCopyExpanded).
#define BATTLE_MENU_MESSAGE_CAPACITY JAPANESE_OR(32, 52)
#define BATTLE_MENU_MESSAGE_COPY                                               \
    JAPANESE_OR(mnMessageDecodeRaw, mnMessageCopyExpanded)

// The two BG tiles of the Djinn menu's arrow: DJINN_MENU_ARROW_TILE blinks, the
// one after it stays (DjinnMenuBlinkTile).
#define DJINN_MENU_ARROW_TILE 808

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

// A battle Djinn list entry, as the battle Status screen's Djinn page and the
// battle Djinn menu pack it: bits 21..17 the recovery turns left, 16 set for a
// Djinni not set (on standby or recovering), 11..8 its element and 7..0 its
// number (DJINN_COMMAND); BATTLE_DJINN_END ends the list.
#define BATTLE_DJINN_ELEMENT_SHIFT 8
#define BATTLE_DJINN_ELEMENT       (0xf << BATTLE_DJINN_ELEMENT_SHIFT)
#define BATTLE_DJINN_NUMBER        0xff
#define BATTLE_DJINN_UNSET         0x10000
#define BATTLE_DJINN_TURNS_SHIFT   17
#define BATTLE_DJINN_TURNS         (0x1f << BATTLE_DJINN_TURNS_SHIFT)
#define BATTLE_DJINN_END           0x80000000
// An entry's element.
#define BATTLE_DJINN_ELEMENT_OF(entry)                                         \
    (((entry) & BATTLE_DJINN_ELEMENT) >> BATTLE_DJINN_ELEMENT_SHIFT)
// An entry's Djinni, for its name and effect messages.
#define BATTLE_DJINNI(entry)                                                   \
    (BATTLE_DJINN_ELEMENT_OF(entry) * DJINN_PER_ELEMENT                        \
     + ((entry) & BATTLE_DJINN_NUMBER))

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

Sint32  mnBattleDjinnMenuRun(Sint32 member, Sint32 unused);
WINDOW *mnBattleDjinnMenuShowChangePreview(WINDOW *window,
                                           Sint32  member,
                                           Sint32  encodedDjinn,
                                           Sint32  page,
                                           Sint32 *pageCount);
Sint32  mnBattlePartySplitChoosers(Uint16         *ready,
                                   BATTLE_ACTION **cursor,
                                   Sint32         *forcedCount);

#endif
