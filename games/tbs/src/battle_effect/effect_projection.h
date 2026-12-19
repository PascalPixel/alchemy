#ifndef ALCHEMY_EFFECT_PROJECTION_H
#define ALCHEMY_EFFECT_PROJECTION_H

// Projecting battlers and particles from the battle camera to the canvas.

#include "macros.h"
#include "system.h"
#include "battle/battle_camera.h"
#include "battle_effect/battle_effect.h"
#include "field/actor.h"

// Starts a tick's 3D projection from the battle camera.
#define EFFECT_VIEW_FROM_CAMERA(camera)                                        \
    (slInitMatrix(), slLookAtLoad((camera)->eye, (camera)->focus))

// Set the view from the battle camera and fill point with the actor's world
// position for projection. The caller supplies the three coordinates' storage.
static inline FIXED *btEffectActorViewPoint(BATTLE_CAMERA *camera,
                                            const ACTOR   *actor,
                                            FIXED          point[3])
{
    FIXED *vector = camera->eye;

    slInitMatrix();
    slLookAtLoad(vector, camera->focus);
    vector = point;
    SET_VECTOR(vector, actor->x.fixed, actor->y.fixed, actor->z.fixed);
    return vector;
}

// Project a point into canvas pixels. The wide canvas covers two screen
// pixels per column (shift 1). The narrow canvas uses screen pixels (shift 0)
// and a horizontal offset for the side of the battle it covers.
#define EFFECT_PROJECT_TO_CANVAS(point, pos, shift, offset)                    \
    do                                                                         \
    {                                                                          \
        btProjectionPoint((point), &(pos));                                    \
        (pos).x = ((pos).x >> (shift)) + (offset);                             \
    } while (0)

// Where Atalanta and Boreas centre the projection while their formations fly,
// lower than the battle's BATTLE_PROJECTION_CENTER_Y.
#define SUMMON_PROJECTION_CENTER_Y 240

#endif
