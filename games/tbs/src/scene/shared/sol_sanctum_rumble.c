// The initialization that two rooms of Sol Sanctum share, SceneIdSolSanctumMaze
// and SceneIdSolSanctumCorridor.

#include "field/actor.h"
#include "field/field_engine.h"
#include "field/field_engine_functions.h"
#include "field/field_functions.h"
#include "field/field_state.h"
#include "field/scene_tables.h"
#include "field/screen_transition.h"
#include "flags.h"
#include "game/game.h"
#include "sounds.h"

// The scene opens in the window transition over 16 ticks; after the eruption
// the ground rumbles and shakes, and the weather's sparkles start
// (fdEffectInitSparkles).
Sint32 scInit(void)
{
    FIELD_STATE *state;

    FIXED        shakeX     = toFIXED(1);
    FIXED        shakeY     = toFIXED(1);
    FIXED        shakeDecay = toFIXED(1);

    state                   = FieldStateWork;
    state->transition =
        SCENE_TRANSITION(TRANSITION_WINDOW, WINDOW_TRANSITION_INTERLACED_WIPE);
    state->transitionFrame = MAP_TRANSITION_TICKS;
    if (gmFlagGet(FLAG_SOL_SANCTUM_ERUPTED) != 0)
    {
        fdQueueMusic(SE_RUMBLE);
        fdMapGridSetScreenShake(shakeX, shakeY, shakeDecay);
        fdEffectInitSparkles();
    }
    return 0;
}
