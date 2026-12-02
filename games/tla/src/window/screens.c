// The screens object: the screens built on the windows, from the window
// sprites, the party status window and the file list to the battle menus, the
// icon menus and the Pause menu, as in The Broken Seal's screens.c. Its code
// calls several window functions with no declaration in scope, as The Broken
// Seal's does.
//
// window_internal.h holds what both objects share; the code is in the
// screens_*.c files under window/, included here in the order it has in the
// ROM.

#include "screens_internal.h"

// The parts, in ROM order (The Broken Seal's src/README.md, "Objects and
// parts").
#include "screens_window_sprites.c"
#include "screens_party_status.c"
#include "screens_save.c"
#include "screens_name_entry.c"
#include "screens_joined.c"
#include "screens_menu_titles.c"
#include "screens_battle_command_row.c"
#include "screens_battle_djinn_preview.c"
#include "screens_battle_status.c"
#include "screens_battle_djinn_menu.c"
#include "screens_battle_summon_menu.c"
#include "screens_battle_item_menu.c"
#include "screens_battle_psynergy_menu.c"

#include "screens_battle_targets.c"
#include "screens_link_timer.c"
#include "screens_battle_party_commands.c"
#include "screens_icon_menu.c"
#include "screens_debug.c"
