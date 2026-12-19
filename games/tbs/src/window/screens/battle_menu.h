#ifndef ALCHEMY_WINDOW_BATTLE_MENU_H
#define ALCHEMY_WINDOW_BATTLE_MENU_H

// Battle lists, their page arrows and the commands that open them.

#include "system.h"
#include "window/window.h"

// The two UI tiles of the PP label before a Psynergy's cost in the lists.
#define PSYNERGY_COST_FIRST_TILE  WINDOW_TILE_PP_LABEL
#define PSYNERGY_COST_SECOND_TILE WINDOW_TILE_PP_LABEL_END

// Places a battle menu's pointing hand at its list window's selected row:
// `position` takes the hand's spot, `margin` pixels left of the window and 20
// below the row's top, and `sprite` becomes a plain 16x16 sprite, its position
// still to come.
#define MENU_PLACE_CURSOR(position, window, row, margin, sprite)               \
    do                                                                         \
    {                                                                          \
        (position).x            = (window)->x * 8 - (margin);                  \
        (position).y            = ((row) * 2 + (window)->y) * 8 + 20;          \
        ((Uint32 *)(sprite))[1] = OBJ_SIZE_16X16;                              \
        ((Uint32 *)(sprite))[2] = 0;                                           \
    } while (0)

// The battle menus' message buffers, in halfwords, and the copier that fills
// them: the Japanese edition decodes the message (mnMessageDecodeRaw), the
// others copy its text (mnMessageCopyExpanded).
#define BATTLE_MENU_MESSAGE_CAPACITY JAPANESE_OR(32, 52)
#define BATTLE_MENU_MESSAGE_COPY                                               \
    JAPANESE_OR(mnMessageDecodeRaw, mnMessageCopyExpanded)

// Tiles the battle lists draw over their window's top edge beside the page
// numbers (PAGE_NUMBER_TILE): the page arrows, and the summon list's element
// icon.
enum
{
    LIST_TILE_SUMMON_ELEMENT =
        BG_TILE_PALETTE(BASIC_COLORS_PALETTE) | 1, // Element icon: + ELEMENT,
                                                   // in BASIC_COLORS_PALETTE.
    LIST_TILE_PAGES_LEFT  = WINDOW_TILE(820), // Left arrow, tile 820, which
                                              // mnPageArrowsDraw slides.
    LIST_TILE_PAGES_RIGHT = WINDOW_TILE(821)  // Right arrow, tile 821
};

// The battle lists' two page arrow tiles in VRAM, which mnPageArrowsDraw draws
// each tick (LIST_TILE_PAGES_LEFT and LIST_TILE_PAGES_RIGHT).
#define LIST_PAGE_ARROW_VRAM                                                   \
    ((Sint32)BG_CHAR_BLOCK(0)                                                  \
     + (LIST_TILE_PAGES_LEFT & TILE_NUMBER_MASK) * TILE_SIZE_4BPP)

// What mnBattleCommandRowRun returns besides the command icon chosen.
#define COMMAND_ROW_CANCELLED -1 // B, in a party member's row
// L or R in a party member's row: the party's Status screens.
#define COMMAND_ROW_STATUS    -2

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
    TARGET_HINT_REVIVE      = 5, // Revives (gmBattleIsReviveEffectStub): starts
                                 // on a downed party member.
    TARGET_HINT_CURE_ALL    = 6, // Cures Restore's statuses, poison and the
                                 // evil spirit, as Tonic does
                                 // (ABILITY_EFFECT_CURE_ALL).
    // Setting a Djinni: "Set Djinni".
    TARGET_HINT_SET_DJINNI  = 7
} BATTLE_TARGET_HINT;

// Whether a party member can use an item in battle (mnItemCheckBattleUse).
typedef enum BATTLE_ITEM_USE
{
    BATTLE_ITEM_USABLE        = 0,
    BATTLE_ITEM_NO_EFFECT     = 1, // "Using this will have no effect.": no
                                   // item, one that only teaches Psynergy while
                                   // equipped, one with no action, or equipment
                                   // the party member cannot equip.
    // "Cannot be used during battle.": its action lacks
    // ABILITY_USABLE_IN_BATTLE.
    BATTLE_ITEM_NOT_IN_BATTLE = 2
} BATTLE_ITEM_USE;

// The two BG tiles of the Djinn menu's arrow: DJINN_MENU_ARROW_TILE blinks, the
// one after it stays.
#define DJINN_MENU_ARROW_TILE 808

#endif
