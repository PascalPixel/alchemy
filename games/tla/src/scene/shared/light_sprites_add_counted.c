// scLightSpritesAdd with the count kept in a plain global.
#include "field/field_engine.h"
#include "field/script_inline.h"
#include "scene/scene_effects.h"

extern Sint16 LightSpriteCount;
extern ACTOR *LightSpriteActors[16];

void          scLightSpritesAddCounted(Sint32 id, Sint32 frame)
{
    ACTOR *actor = fdActorGet(id);

    if (actor != NULL)
    {
        actor->lightFrame = frame;
        LightSpriteActors[LightSpriteCount] =
            (__typeof__(LightSpriteActors[0]))actor;
        LightSpriteCount++;
    }
}
