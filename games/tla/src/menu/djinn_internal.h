#ifndef ALCHEMY_MENU_DJINN_INTERNAL_H
#define ALCHEMY_MENU_DJINN_INTERNAL_H

#include "menu/djinn_choice.h"
#include "menu/djinn_menu.h"
#include "window/window.h"

// DJINN_MENU_BACKDROP.tutorialStep: where the Djinn tutorial is. The tutorial
// plays the menu itself, one scripted press a step, after a wait counted in
// ticks (mnDjinnMenuSelectDjinn and, on the preview screens,
// mnDjinnMenuRunPreview).
typedef enum DJINN_TUTORIAL_STEP
{
    DJINN_TUTORIAL_OFF            = 0,
    DJINN_TUTORIAL_GIVE           = 1, // Giving a Djinni and setting it:
                                       // "To give your Djinni to someone
                                       // else, move it like this."
    DJINN_TUTORIAL_GIVE_PICK      = 2, // A on the Djinni.
    DJINN_TUTORIAL_GIVE_MOVE      = 3, // Right, to the next party member.
    DJINN_TUTORIAL_GIVE_DROP      = 4, // A there.
    DJINN_TUTORIAL_GIVE_PREVIEW   = 5, // A on the preview.
    DJINN_TUTORIAL_SET_AFTER_GIVE = 6, // "After choosing who gets the
                                       // Djinni, you can "set" it."
    DJINN_TUTORIAL_SET_SPARE   = 7, // As DJINN_TUTORIAL_SET_AFTER_GIVE; no step
                                    // leads here.
    DJINN_TUTORIAL_SET_PICK    = 8, // A on the Djinni.
    DJINN_TUTORIAL_SET_CHOOSE  = 9, // A on its own column.
    DJINN_TUTORIAL_SET_CHANGES = 10,       // The preview: "Setting a Djinni
                                           // changes your attributes and
                                           // sometimes even your class."
    DJINN_TUTORIAL_CLASS_PSYNERGY    = 11, // The preview: "When your class
                                           // changes, the Psynergy you can use
                                           // may also change."
    DJINN_TUTORIAL_SET_PREVIEW       = 12, // A on the preview.
    DJINN_TUTORIAL_SET_DONE          = 13, // B, out of the menu.
    // The Djinn's powers: a wait, then "Each Djinni has different, unique
    // powers." and the two lines after it.
    DJINN_TUTORIAL_POWERS            = 14,
    DJINN_TUTORIAL_POWERS_TALK       = 15,
    DJINN_TUTORIAL_POWERS_WAIT       = 16,
    DJINN_TUTORIAL_POWERS_WAIT_MORE  = 17,
    DJINN_TUTORIAL_POWERS_PICK       = 18, // A on the Djinni.
    DJINN_TUTORIAL_POWERS_PICK_SPARE = 20, // As DJINN_TUTORIAL_POWERS_PICK; no
                                           // step leads here.
    DJINN_TUTORIAL_POWERS_MOVE       = 21, // Left.
    DJINN_TUTORIAL_POWERS_CHOOSE     = 22, // A there.
    DJINN_TUTORIAL_POWERS_PREVIEW    = 23, // A on the preview.
    DJINN_TUTORIAL_POWERS_DONE       = 24, // B, out of the menu.
    DJINN_TUTORIAL_POWERS_END        = 25, // Nothing more is pressed.
    DJINN_TUTORIAL_RECOVERY          = 27, // Recovery after a summon.
    // Waits for the player's A, then presses B.
    DJINN_TUTORIAL_CLOSE             = 28
} DJINN_TUTORIAL_STEP;

// The tile of BG character block 1 the Djinn backdrop's border tile is copied
// to (menu_djinn.c); the preview screens blink it (menu_djinn_preview.c).
#define DJINN_BACKDROP_BORDER_TILE 150
#define DJINN_BACKDROP_BORDER_VRAM                                             \
    (BG_CHAR_BLOCK(1) + DJINN_BACKDROP_BORDER_TILE * TILE_SIZE_4BPP)

// One 4-bit tile (class_change_arrow.4bpp) the Djinn menus copy into the
// backdrop's frame; the Djinn preview blinks it, drawing it and a fill of the
// window background in turn every four ticks.
extern Uint8       MenuBackdropBorderTile[];
// The level label (`Lv`, `Nv.`, `Niv`) and `/` between current and maximum
// figures in the Djinn menu (djinn_menu_strings.c).
extern const Uint8 DjinnMenuTextLevel[];
extern const Uint8 DjinnMenuTextSlash[];

void   mnDjinnMenuDrawEntry(WINDOW *window, Sint32 x, Sint32 y, Sint32 entry);
Sint32 mnDjinnMenuDrawPairPreview(Sint32 mode, Sint32 pageIndex);
Sint32 mnDjinnMenuDrawStatPreview(void  *window,
                                  Sint32 x,
                                  Sint32 y,
                                  Sint32 memberId,
                                  Sint32 removePairSlot,
                                  Sint32 addPairSlot,
                                  Sint32 previewMode,
                                  Sint32 page,
                                  Sint32 side);
Sint32 mnGetDjinnGiveMessage(void);

Sint32 mnWrapIndex(Sint32 value, Sint32 modulus) __attribute__((const));

Sint32 mnDjinnMenuPlacePartyFigures(Sint32 yOffset);
void   mnDjinnMenuAdjustPalettes(Sint32 brightnessDelta);
Sint32 mnDjinnMenuGetEntryState(Uint32 entry);
void   mnDjinnMenuDrawFirstPage(DJINN_MENU_BACKDROP *backdrop);
void   mnWindowSetInteriorPaletteBitRect(WINDOW *panel,
                                         Sint32  x,
                                         Sint32  y,
                                         Sint32  width,
                                         Sint32  height,
                                         Sint32  palette);
void   mnUiPanelHighlightGridCell(WINDOW *panel,
                                  Sint32  index,
                                  Sint32  row,
                                  Sint32  selected);
void   mnWindowSetRectPalette(
      Sint32 x, Sint32 y, Sint32 width, Sint32 height, Sint32 palette);
void   mnWindowSetInteriorRectPalette(WINDOW *panel,
                                      Sint32  x,
                                      Sint32  y,
                                      Sint32  width,
                                      Sint32  height,
                                      Sint32  palette);
Sint32 mnDjinnMenuRunPreview(Uint32 mode);
Sint32 mnDjinnMenuShowMemberStatus(void);
Sint32 mnDjinnMarkTradeOnlyRecipients(Sint8 *requiresTrade,
                                      Sint32 srcMemberColumn);

#endif
