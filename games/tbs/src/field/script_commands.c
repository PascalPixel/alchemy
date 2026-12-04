// The field Psynergy and script command object: the commands scripts run
// (waits, items, questions, destinations, actors, messages and the camera),
// moving on the field (views, jumps and climbing), the field's weather and line
// scrolls, Djinn joining the party, each field Psynergy, the field effect
// sprites its particles use, and the map screen. script_commands_internal.h
// holds the includes and the macros, types and inline helpers more than one
// part uses; the code is in the script_commands_*.c files beside it, included
// here in link order, one group to a part, each opening with what it holds.
//
// A field Psynergy reaches its code through its field kind, the type column of
// games/tbs/src/game/ability_table.c; script_commands_field_psynergy.c runs the
// kind's handlers.
//
// README.md in this folder gives the words, prefixes and spellings the parts
// share.

#include "script_commands_internal.h"

// The parts, in ROM order (src/README.md, "Objects and parts").
#include "script_commands/scripts.c"
#include "script_commands/requests.c"
#include "script_commands/actor_commands.c"
#include "script_commands/messages.c"
#include "script_commands/camera.c"
#include "script_commands/view.c"
#include "script_commands/movement_types.c"
#include "script_commands/climbing.c"
#include "script_commands/exit_animations.c"
#include "script_commands/line_scroll.c"
#include "script_commands/weather.c"
#include "script_commands/ground_particles.c"
#include "script_commands/motes.c"
#include "script_commands/djinni.c"
#include "script_commands/jupiter.c"
#include "script_commands/mars.c"
#include "script_commands/venus.c"
#include "script_commands/mercury.c"
#include "script_commands/field_psynergy.c"
#include "script_commands/arcs.c"
#include "script_commands/field_psynergy_state.c"
#include "script_commands/mind_read.c"
#include "script_commands/move.c"
#include "script_commands/reveal.c"
#include "script_commands/growth.c"
#include "script_commands/lift.c"
#include "script_commands/force.c"
#include "script_commands/frost.c"
#include "script_commands/ply.c"
#include "script_commands/cloak.c"
#include "script_commands/douse.c"
#include "script_commands/carry.c"
#include "script_commands/whirlwind.c"
#include "script_commands/halt.c"
#include "script_commands/catch.c"
#include "script_commands/retreat.c"
#include "script_commands/avoid.c"
#include "script_commands/field_particles.c"
#include "script_commands/map_screen.c"
