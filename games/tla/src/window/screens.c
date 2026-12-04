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
#include "screens/window_sprites.c"
#include "screens/party_status.c"
#include "screens/save.c"
#include "screens/name_entry.c"
#include "screens/joined.c"
#include "screens/menu_titles.c"
#include "screens/battle_command_row.c"
#include "screens/battle_djinn_preview.c"
#include "screens/battle_status.c"
#include "screens/battle_djinn_menu.c"
#include "screens/battle_summon_menu.c"
#include "screens/battle_item_menu.c"
#include "screens/battle_psynergy_menu.c"

#include "screens/battle_targets.c"
#include "screens/link_timer.c"
#include "screens/battle_party_commands.c"
#include "screens/icon_menu.c"
#include "screens/debug.c"
