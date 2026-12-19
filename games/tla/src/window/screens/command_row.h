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
    Sint32   kind;             // Its command: MsgCommandName + kind names it.
} BATTLE_COMMAND_ROW_ICON;

// The command row's state: the icons' shared palette, up to six icons, the
// label window, the pulsing icon's transform and the selection.
typedef struct BATTLE_COMMAND_ROW_STATE
{
    // BG palette slots for the icons' 256-colour pixels, filled as each icon is
    // loaded (mnBattleCommandRowLoadIconTiles).
    ICON_PALETTE            palette;
    BATTLE_COMMAND_ROW_ICON entries[6];
    void                   *window;
    Sint32                  iconCount;
    AFFINE_TRANSFORM        affine;
    Sint32                  affineIndex;
    Sint32                  selectedIndex;
    Sint32                  drawnIndex;
    Sint32                  commandKinds[6];
} BATTLE_COMMAND_ROW_STATE;

// Command-row VBlank priority callbacks (screens/menu_titles.c, used by
// screens/battle_command_row.c).
void mnCommandRowPutBg1Behind(void);
void mnCommandRowPutBg1InFront(void);

void mnBattleCommandRowLoadIcon(BATTLE_COMMAND_ROW_STATE *state,
                                Sint32                    index,
                                Uint32                    icon);

#endif
