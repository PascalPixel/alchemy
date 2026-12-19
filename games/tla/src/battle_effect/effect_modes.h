#ifndef ALCHEMY_EFFECT_MODES_H
#define ALCHEMY_EFFECT_MODES_H

// Variants passed between effects that share a handler.

#include "battle/battle_effect_params.h"

// The tumbling quads' modes (btEffectRunTumblingQuads), each named for the
// effect that plays it.
typedef enum TUMBLING_QUADS_MODE
{
    TUMBLING_QUADS_BALM,   // over a prepared canvas, with the Mercury Djinn
    TUMBLING_QUADS_TINDER, // over a prepared canvas, with the Mars Djinn
    TUMBLING_QUADS_PHOENIX // rising from the first target
} TUMBLING_QUADS_MODE;

// The gasp family's modes (btEffectRunGaspFamily), each named for the effect
// that plays it.
typedef enum GASP_MODE
{
    GASP_MODE_GASP,
    // Unused: no wrapper passes it; a Mercury Djinni and a burst of light.
    GASP_MODE_UNUSED,
    GASP_MODE_REFLUX,
    GASP_MODE_DJINN_COUNTER,
    GASP_MODE_MOLD,
    GASP_MODE_SHINE,
    GASP_MODE_LULL,
    GASP_MODE_COUNTER_RUSH,
    GASP_MODE_DEMON_EYE,
    GASP_MODE_EMU,
    GASP_MODE_CALL_DULLAHAN,
    GASP_MODE_BEAT_DANCE,
    GASP_MODE_ELEMENT_SWAP,
    GASP_MODE_CAGE,
    GASP_MODE_CLARION_CRY,
    GASP_MODE_PSY_BOOST
} GASP_MODE;

void btEffectRunGaspFamily(BATTLE_EFFECT_PARM *effect, Sint32 mode);

// The twisting column's modes (btEffectRunTwistingColumn), each named for the
// effect that plays it.
typedef enum TWISTING_COLUMN_MODE
{
    TWISTING_COLUMN_WHORL,
    TWISTING_COLUMN_GALE,
    TWISTING_COLUMN_LETHE_ALBION,
    TWISTING_COLUMN_POISON_FLOW,
    TWISTING_COLUMN_RAGING_FLOOD
} TWISTING_COLUMN_MODE;

void btEffectRunTwistingColumn(BATTLE_EFFECT_PARM *effect, Uint32 mode);

// The ball lightning's modes (btEffectRunBallLightning).
typedef enum BALL_LIGHTNING_MODE
{
    BALL_LIGHTNING_THUNDER_MINE,
    BALL_LIGHTNING_EARTH_FORCE
} BALL_LIGHTNING_MODE;

void btEffectRunBallLightning(BATTLE_EFFECT_PARM *effect, Sint32 mode);

// The Djinni charge's modes (btEffectRunDjinniCharge).
typedef enum DJINNI_CHARGE_MODE
{
    DJINNI_CHARGE_CORE,
    DJINNI_CHARGE_CANNON
} DJINNI_CHARGE_MODE;

void btEffectRunDjinniCharge(BATTLE_EFFECT_PARM *effect, Sint32 mode);

// The heavy blow's modes (btEffectRunHeavyBlow).
typedef enum HEAVY_BLOW_MODE
{
    HEAVY_BLOW_HEAVY_DIVIDE,
    HEAVY_BLOW_STRONG_HIT
} HEAVY_BLOW_MODE;

void btEffectRunHeavyBlow(BATTLE_EFFECT_PARM *effect, Sint32 mode);

// The Djinni sign's modes (btEffectRunDjinniSign).
typedef enum DJINNI_SIGN_MODE
{
    DJINNI_SIGN_RIME,
    DJINNI_SIGN_HAZE
} DJINNI_SIGN_MODE;

void btEffectRunDjinniSign(BATTLE_EFFECT_PARM *effect, Sint32 mode);

// The cards (btEffectRunCards).
typedef enum CARD_KIND
{
    CARD_SLEEP,  // Sleep Card: sheep jump from the card.
    CARD_BAFFLE, // Baffle Card: butterflies, and the screen waves.
    CARD_DEATH,  // Death Card: a skeleton reaps the target.
    CARD_SWORD,  // Sword Card: a dagger strikes, and shards fly.
} CARD_KIND;

void btEffectRunCards(BATTLE_EFFECT_PARM *effect, Sint32 mode);

// The breaths (btEffectRunBreaths).
typedef enum BREATH_KIND
{
    BREATH_BEAM,          // Beam: a beam of fading rings.
    BREATH_ROLLING_FLAME, // Rolling Flame: a ball rolls to the target.
    BREATH_PIKE,          // Ghost Soldier and Pike Assault.
    BREATH_BLAST,         // Blast Breath: a blast and a jet.
} BREATH_KIND;

void btEffectRunBreaths(BATTLE_EFFECT_PARM *effect, Sint32 mode);

// Where btEffectRunSparkGroups' bursts go off.
typedef enum SPARK_GROUPS_MODE
{
    SPARK_GROUPS_NOVA,     // Nova's
    SPARK_GROUPS_DYNAMITE, // Dynamite's, orange
    SPARK_GROUPS_RISING    // below the user, in the LightningBolt colours, the
                           // sparks rising
} SPARK_GROUPS_MODE;

// The burst shower's styles (shared by burst_shower.c and breaths.c).
typedef enum BURST_SHOWER_MODE
{
    BURST_SHOWER_MODE_FLASH,
    BURST_SHOWER_MODE_ICE,
    BURST_SHOWER_MODE_SPRAY,
    BURST_SHOWER_MODE_PINK,
    BURST_SHOWER_MODE_DJINNI,
    BURST_SHOWER_MODE_LIGHTNING,
    BURST_SHOWER_MODE_GREY,
    BURST_SHOWER_MODE_FACES,
    BURST_SHOWER_MODE_PETRA,
    BURST_SHOWER_MODE_FUGUE,
    BURST_SHOWER_MODE_AGING_GAS,
    BURST_SHOWER_MODE_FIRE_DANCE,
    BURST_SHOWER_MODE_TOXIC_BREATH,
    BURST_SHOWER_MODE_SAND_BREATH,
    BURST_SHOWER_MODE_DESERT_GASP,
    BURST_SHOWER_MODE_BLACK_ICE,
    BURST_SHOWER_MODE_TYPHOON_BLOW,
    BURST_SHOWER_MODE_DJINNFEST,
    BURST_SHOWER_MODE_HEAT_KISS,
    BURST_SHOWER_MODE_FIRE_DANCE_PHOENIX,
    BURST_SHOWER_MODE_GRAVEL_BLOW,
    BURST_SHOWER_MODE_DARKSOL_GASP,
    BURST_SHOWER_MODE_FURY,
    BURST_SHOWER_MODE_STORM_BREATH_STRONG,
    BURST_SHOWER_MODE_CHAR
} BURST_SHOWER_MODE;

void btEffectRunCriticalHit(BATTLE_EFFECT_PARM *effect);
void btEffectRunAttackSlash(BATTLE_EFFECT_PARM *effect);
void btEffectRunCastingImpact(BATTLE_EFFECT_PARM *action, Sint32 kind);
void btEffectRunBallAttack(BATTLE_EFFECT_PARM *effect);

#endif
