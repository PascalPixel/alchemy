#ifndef ALCHEMY_BATTLE_STAGING_H
#define ALCHEMY_BATTLE_STAGING_H

// How a command appears on the battlefield in both games.

#include "fixed_math.h"
#include "system.h"
#include "battle/ability_staging.h"
#include "battle_effect/stubs.h"

// The camera's yaw while a party member acts, and while an enemy does, in
// 1/65536 turns: an eighth of a turn either side of 0. The camera eases
// toward it in btCameraUpdate.
#define YAW_PARTY_ACTION       (DEGtoANG(45))
#define YAW_ENEMY_ACTION       (-(DEGtoANG(45)))

// The camera's yaw from behind the enemies, which an enemy's staged effect and
// cast take in place of YAW_ENEMY_ACTION.
#define YAW_BEHIND_ENEMIES     (TRIG_TURN * 5 / 16)

// REG_BLDCNT: blend the semi-transparent sprites (SPRITE_SEMI_TRANSPARENT) over
// every layer, to fade them.
#define BLEND_SPRITES_OVER_ALL (BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_ALL)

// btStagingRunPsynergyCast's mode: what is cast, which decides the glow.
typedef enum BATTLE_CAST_KIND
{
    CAST_PSYNERGY = 0, // the star field gathers on the caster
    CAST_DJINNI   = 1, // no glow; the effect plays its prelude
    CAST_ENEMY    = 2  // the element's streaks
} BATTLE_CAST_KIND;

// EFFECT_BY_ID_RANGE selects the second range of effects. The rest use
// the table of handlers.
#define BATTLE_EFFECT_RUN(args, battleEffect)                                  \
    ((battleEffect) & EFFECT_BY_ID_RANGE ? btEffectRunByIdRangeStub(args)      \
                                         : btEffectRunFromTableStub(args))

#endif
