#include "fixes.h"
#if !FIX_FUNCTION_SIGNATURES
#    define OWN_fdMapGridGetMetatileBehavior
#endif
#include "field/field_effect.h"
#include "field/field_engine.h"
#include "field/field_sprite.h"
#include "field/field_state.h"
#include "field/map_grid.h"
#include "field/script_inline.h"
#include "flags.h"
#include "scene/scene_effects.h"
#include "scene/whirlwind_catch.h"
#include "sounds.h"
#include "system.h"

#if !FIX_FUNCTION_SIGNATURES
Sint32 fdMapGridGetMetatileBehavior(Sint32 x, Sint32 z, Sint32 layer);
#endif
extern Sint32 WhirlwindEndScript[];
extern Sint32 WhirlwindRiding;
Sint32        scPosFlatDistance(FIXED *a, FIXED *b);

// Unused: the lower floors' copy of a whirlwind's update (whirlwind_update.c),
// for nothing in these rooms spawns a whirlwind. It travels forward, catches
// the leader it reaches and ends off screen or at a wall.
void          scWhirlwindUpdate(ACTOR *self)
{
    FIELD_STATE *state  = RamHeapSlots->fieldState;
    ACTOR       *leader = fdActorGet(MainRoutineStateWork.leaderActorId);
    FIXED        pos[3];
    FIXED        distance;
    Sint32       near;

    if (state->psynergy != 0 || state->fieldMenu != 0 || state->pauseMenu != 0
        || state->item != 0)
    {
        fdActorSetAnimationSpeed(self, 0);
        return;
    }
    fdActorSetAnimationSpeed(self, ANIM_STEP_NORMAL);
    self->timer++;
    if ((self->timer & 31) == 31)
        fdScriptPlaySound(SE_WATER_LEVEL);
    ((FIELD_SPR *)self->sprite)->priority =
        ((FIELD_SPR *)leader->sprite)->priority;
    if (fdMapGridGetMetatileBehavior(
            self->x.fixed, self->z.fixed, MAPGRID_LAYER_OVERHEAD)
        != METATILE_BEHAVIOR_WALL)
    {
        pos[0] = self->x.fixed;
        pos[1] = self->y.fixed;
        pos[2] = self->z.fixed;
        fdCameraWorldToScreen(pos);
        distance = pos[0];
        if (distance <= toFIXED(DISPLAY_WIDTH + 32))
        {
            if (distance >= -toFIXED(32))
            {
                if (self->sceneCount == 0)
                {
                    distance = leader->y.fixed - self->y.fixed;
                    if (distance < 0)
                        distance = self->y.fixed - leader->y.fixed;
                    near = 0;
                    if (scPosFlatDistance(&leader->x.fixed, &self->x.fixed)
                            <= WHIRLWIND_CATCH_REACH
                        && distance < toFIXED(WHIRLWIND_CATCH_REACH))
                        near = 1;
                    if (near && !fdScriptGetFlag(FLAG_FIELD_HANDLING_REQUESTS))
                    {
                        leader->facing         = self->facing;
                        leader->watchedActor   = (FIELD_OBJECT *)self;
                        leader->priorityFlags &= ~ACTOR_PRIORITY_AUTOMATIC;
                        state->raisedCue       = RAISED_RIDE_WHIRLWIND;
                        MainRoutineStateWork.movementMode =
                            LEADER_MOVEMENT_WALK;
                        self->sceneCount = 1;
                        self->sceneByte  = 1;
                    }
                }
                self->x.fixed +=
                    slIWRAMMulFX(slCos(self->facing), self->speedLimit);
                self->z.fixed +=
                    slIWRAMMulFX(slSin(self->facing), self->speedLimit);
                return;
            }
        }
    }
    self->sceneByte = 0;
    self->update    = NULL;
    fdActorStartScript(self, WhirlwindEndScript);
    fdScriptPlaySound(SE_SPARKLING_PASSAGE);
    WhirlwindRiding = 0;
}
