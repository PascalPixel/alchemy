// Steps the vents' counter, wrapping at `limit`.
#include "field/script_inline.h"
#include "flags.h"
#include "game/game.h"
#include "scene/scene_effects.h"

Sint32 scVentAdvanceCounter(Sint32 limit)
{
    VENT_WORK *state = VENT_STATE;

    if (fdScriptGetFlag(FLAG_FIELD_HANDLING_REQUESTS) == 0)
    {
        if (++state->count >= limit)
            state->count = 0;
    }
    return state->count;
}
