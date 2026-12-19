#ifndef ALCHEMY_MENU_DJINN_INTERNAL_H
#define ALCHEMY_MENU_DJINN_INTERNAL_H

#include "menu/djinn_choice.h"
#include "menu/djinn_menu.h"

// DJINN_MENU_BACKDROP.tutorialStep: where the Djinn tutorial is. Each lesson's
// own steps follow it: each waits its ticks, then presses a key for the player
// and goes on to the next. mnDjinnMenuSelectDjinn runs most;
// mnDjinnMenuRunPreview presses A on each preview.
typedef enum DJINN_TUTORIAL_STEP
{
    DJINN_TUTORIAL_OFF               = 0,
    DJINN_TUTORIAL_GIVE              = 1,  // Giving a Djinni and setting it:
                                           // "To give your Djinni to someone
                                           // else..."
    DJINN_TUTORIAL_GIVE_PICK         = 2,  // A, taking the Djinni.
    DJINN_TUTORIAL_GIVE_MOVE         = 3,  // Right, to the next party member.
    DJINN_TUTORIAL_GIVE_DROP         = 4,  // A there.
    DJINN_TUTORIAL_GIVE_PREVIEW      = 5,  // A on the give preview.
    DJINN_TUTORIAL_SET_AFTER_GIVE    = 6,  // "After choosing who will take the
                                           // Djinni, you can set it."
    DJINN_TUTORIAL_SET_SPARE         = 7,  // As DJINN_TUTORIAL_SET_AFTER_GIVE;
                                           // no step leads here.
    DJINN_TUTORIAL_SET_PICK          = 8,  // A, taking the Djinni.
    DJINN_TUTORIAL_SET_CHOOSE        = 9,  // A on its own column.
    DJINN_TUTORIAL_SET_CHANGES       = 10, // "Setting a Djinni changes your
                                           // attributes and maybe even your
                                           // class."
    DJINN_TUTORIAL_CLASS_PSYNERGY    = 11, // "When your class changes, the
                                           // Psynergy you can use may also
                                           // change."
    DJINN_TUTORIAL_SET_PREVIEW       = 12, // A on the set preview.
    DJINN_TUTORIAL_SET_DONE          = 13, // B, out of the menu.
    DJINN_TUTORIAL_POWERS            = 14, // The Djinn's powers: "Each Djinni
                                           // has different powers."
    DJINN_TUTORIAL_POWERS_TALK       = 15, // Flint's three lines on the powers.
    DJINN_TUTORIAL_POWERS_WAIT       = 16, // A wait.
    DJINN_TUTORIAL_POWERS_WAIT_MORE  = 17, // Another wait.
    DJINN_TUTORIAL_POWERS_PICK       = 18, // A, taking the Djinni.
    DJINN_TUTORIAL_POWERS_PICK_SPARE = 20, // As DJINN_TUTORIAL_POWERS_PICK; no
                                           // step leads here.
    DJINN_TUTORIAL_POWERS_MOVE       = 21, // Left.
    DJINN_TUTORIAL_POWERS_CHOOSE     = 22, // A there.
    DJINN_TUTORIAL_POWERS_PREVIEW    = 23, // A on the preview.
    DJINN_TUTORIAL_POWERS_DONE       = 24, // B, out of the menu.
    DJINN_TUTORIAL_POWERS_END        = 25, // Nothing more is pressed.
    DJINN_TUTORIAL_RECOVERY          = 27, // Recovery after a summon: "After a
                                           // Djinni has been used to summon..."
    // Waits for the player's A, then presses B.
    DJINN_TUTORIAL_CLOSE             = 28
} DJINN_TUTORIAL_STEP;

// The window map entry of the first element icon, in BASIC_COLORS_PALETTE; the
// four elements follow it in order (ELEMENT).
#define DJINN_ELEMENT_TILE         (BG_TILE_PALETTE(BASIC_COLORS_PALETTE) | 1)

// The tile of BG character block 1 the Djinn backdrop's border tile is copied
// to (menu_djinn.c); the preview screens blink it (menu_djinn_preview.c).
#define DJINN_BACKDROP_BORDER_TILE 150
#define DJINN_BACKDROP_BORDER_VRAM                                             \
    (BG_CHAR_BLOCK(1) + DJINN_BACKDROP_BORDER_TILE * TILE_SIZE_4BPP)

#endif
