// A whirlwind blows out of the stone face at `src`. Mars Lighthouse keeps a
// copy nothing calls, its whirlwinds starting from a gust.
#include "field/field_effect.h"
#include "field/field_engine.h"
#include "field/script_inline.h"
#include "sounds.h"
#include "sprite_ids.h"

void   scWhirlwindUpdate(ACTOR *self);

ACTOR *scWhirlwindSpawn(ACTOR *src)
{
    VECTOR3        pos;
    EFFECT_OPTIONS options;
    ACTOR         *actor;

    fdScriptPlaySound(SE_WHIRLWIND);
    pos.x = src->x.fixed + slMathMulFX(toFIXED(8), slCos(src->facing));
    pos.z = src->z.fixed + slMathMulFX(toFIXED(8), slSin(src->facing));
    actor = scFieldActorCreate(SPRITE_WHIRLWIND, pos.x, src->y.fixed, pos.z);
    fdActorSelectAnimation(actor, 2);
    fdActorSetSpriteFlags(actor, 0);
    actor->motionFlags    = 0;
    actor->priorityFlags &= ~ACTOR_PRIORITY_AUTOMATIC;
    actor->facing         = src->facing;
    actor->timer          = 0;
    actor->sceneCount     = 0;
    actor->sceneByte      = 0;
    actor->update         = scWhirlwindUpdate;
    actor->speedLimit     = toFIXED(3) / 2;
    options.priority      = 1;
    options.palette       = SPRITE_COLOR_WHITE;
    scFieldEffectSpawn(pos.x,
                       src->y.fixed,
                       pos.z - toFIXED(6),
                       0,
                       0,
                       0,
                       EFFECT_USE_PALETTE | EFFECT_USE_PRIORITY,
                       &options);
    return actor;
}
