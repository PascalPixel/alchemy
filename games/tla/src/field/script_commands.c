// The script_commands object, its parts in script_commands/ in ROM order,
// ending with the script commands that follow it: the effect scene, Mind Read
// to Cloak, the rest of Cloak and Carry. script_commands_internal.h holds the
// includes every part shares.

#include "script_commands_internal.h"

// The parts, in ROM order.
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
#include "script_commands/ropes.c"
#include "script_commands/psynergy_dispatch.c"
#include "script_commands/field_psynergy.c"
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
