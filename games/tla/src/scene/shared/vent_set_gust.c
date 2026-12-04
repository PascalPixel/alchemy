// Sets the speed of vent index's gust, in 16.16 pixels a tick.
#include "game/game.h"
#include "scene/scene_effects.h"

void scVentSetGust(Sint32 index, Sint32 value)
{
    VENT_WORK *state;

    state                                   = VENT_STATE;
    VENT_AT(state, index)->entries[0].value = value;
}
