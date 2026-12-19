// Adds an actor to the glow list, its glow showing `frame`.
#include "field/field_engine.h"
#include "field/script_inline.h"
#include "scene/scene_effects.h"

extern Sint16 LightSpriteCount;
extern ACTOR *LightSpriteActors[16];

void          scLightSpritesAdd(Sint32 id, Sint32 frame)
{
    ACTOR *actor = fdActorGet(id);

    if (actor != NULL)
    {
        Sint16 *count;

        actor->lightFrame         = frame;
        count                     = &LightSpriteCount;
        LightSpriteActors[*count] = (__typeof__(LightSpriteActors[0]))actor;
        (*count)++;
    }
}
