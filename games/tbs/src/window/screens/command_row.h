#ifndef ALCHEMY_WINDOW_COMMAND_ROW_H
#define ALCHEMY_WINDOW_COMMAND_ROW_H

// The command icons shared by the menu loader and the row animation.

#include "graphics/glyph.h"
#include "system/video.h"
#include "window/menu_list.h"

// One icon of the command row (BATTLE_COMMAND_ROW_STATE): its sprite, where it
// stands and the command it stands for. screens/menu_titles.c loads it,
// screens/battle_command_row.c runs the row.
typedef struct BATTLE_COMMAND_ROW_ICON
{
    MENU_SPR sprite;           // The icon as a 32x32 sprite, drawn only while
                               // it is selected (pulsing); the others show as
                               // tiles of BG1.
    Uint16   resource, unused; // resource: the VRAM cache entry its sprite's
                               // tiles go into, one 1 KB entry that every icon
                               // of the row shares, reloaded with the selected
                               // icon. unused is never read.
    Sint32   posX, posY;       // Screen pixels: the sprite's top left before
                               // the pulse moves it.
    Sint32   kind;             // its command: MsgCommandName + kind names it
} BATTLE_COMMAND_ROW_ICON;

// The command row's state block: the icons' shared palette, up to six icons,
// the label window, the pulsing icon's transform and the selection.
typedef struct BATTLE_COMMAND_ROW_STATE
{
    ICON_PALETTE            palette; // BG palette slots for the icons'
                                     // 256-colour pixels, filled as each icon
                                     // is loaded
                                     // (mnBattleCommandRowLoadIconTiles).
    BATTLE_COMMAND_ROW_ICON entries[6];
    WINDOW                 *window;  // shows the selected command's name
    Sint32                  iconCount;
    AFFINE_TRANSFORM        affine;  // The selected icon's scale, 8.8 fixed
                                     // point: it pulses between 304 and 336
                                     // (1.19 and 1.31 times) every 16 ticks.
    Sint32 affineIndex, selectedIndex, drawnIndex; // affineIndex: the OAM
                                                   // matrix built from affine
                                                   // this tick. selectedIndex:
                                                   // the icon under the cursor.
                                                   // drawnIndex: the icon whose
                                                   // name the window shows, -1
                                                   // before the first is drawn.
    Sint32 commandKinds[6];                        // The commands in row order,
                                                   // ended by -1 when fewer
                                                   // than six (see
                                                   // mnBattleCommandRowRun for
                                                   // the kinds).
} BATTLE_COMMAND_ROW_STATE;

#endif
