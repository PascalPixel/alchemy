#ifndef ALCHEMY_BATTLE_EFFECT_INTERNAL_H
#define ALCHEMY_BATTLE_EFFECT_INTERNAL_H

// The state, battle calls and timing conventions shared by effect handlers.

#include "rom_table.h"
#include "types.h"
#include "system.h"
#include "battle/battle_effect_state.h"
#include "battle_effect/battle_effect.h"
#include "battle/battle.h"
#include "battle/stubs.h"
#include "sound/stubs.h"
#include "sounds.h"
#include "macros.h"

// The whole pixels of a stored 16.16 value, read as its upper halfword. UB: the
// Sint32 is read through an Sint16.
#if FIX_TYPE_PUNNING
#    define FIXED_INTEGER_PART(v) FIXEDtoINT((Sint32)(v))
#else
#    define FIXED_INTEGER_PART(v) (((Sint16 *)&(v))[1])
#endif

// The particles an effect keeps in the map cell buffer, from its start.
#define PARTICLES               ((PARTICLE *)RamMapMetatileBuffer)
// The particles an effect keeps in the map cell buffer from its second 16 KB
// on, past PARTICLES or the pictures and meshes it keeps in the first: a
// second, larger table, always reached at its fixed address, where the effects
// that throw more sparks, motes or trails than the state's 64 particles keep
// them.
#define EXTRA_PARTICLES         ((PARTICLE *)(RamMapMetatileBuffer + 16384))

// In the map cell buffer some effects walk just the variant words, one per
// particle. Keep the cursor in bytes so each step stays in the buffer.
// UB: the word accesses alias the byte buffer. UBFIX copies the words.
#define PARTICLE_VARIANTS(pool) ((Uint8 *)(pool) + offsetof(PARTICLE, variant))

static inline void btAdvanceParticleVariant(Uint8 **cursor)
{
    *cursor += sizeof(PARTICLE);
}

static inline void btWriteParticleVariant(Uint8 *cursor, Sint32 value)
{
#if FIX_TYPE_PUNNING
    memcpy(cursor, &value, sizeof(value));
#else
    *(Sint32 *)cursor = value;
#endif
}

// The particles the map cell buffer holds when an effect lays its particles
// over it from the start.
#define PARTICLE_POOL_COUNT       1024

// The ticks the battle background darkens behind an effect's canvas
// (state->fadeFrame, btEffectDarkenBackgroundStep).
#define BACKGROUND_DARKEN_TICKS   24
// The level btBackgroundLoadStub darkens the battle's own background to as it
// comes back after an effect: as dark as the canvas's fade left it.
#define BACKGROUND_DARKENED_LEVEL BACKGROUND_DARKEN_TICKS

// The damping that keeps a particle's whole speed.
#define PARTICLE_DAMPING_NONE     DAMPING_SCALE

// Starts a tick's 3D projection from the battle camera.
#define EFFECT_VIEW_FROM_CAMERA(camera)                                        \
    (slInitMatrix(), slLookAtLoad((camera)->eye, (camera)->focus))

// The bytes an effect's state is lent: more than struct BATTLE_EFFECT_STATE
// holds.
#define BATTLE_EFFECT_STATE_SIZE 31612

// Strikes target `i`: it flashes white in its damage pose and is knocked back
// by `motion`.
#define EFFECT_STRIKE_TARGET(effect, i, ticks, motion)                         \
    (btEffectTintBattler(                                                      \
         (effect)->targets[i], SPRITE_COLOR_WHITE, POSE_DAMAGE, i, ticks),     \
     btMotionApplyKnockbackStub((effect)->targets[i], motion))

// Horizontal distance from the middle of the battlefield. Read the signed
// coordinate once, keeping the original position for checks of which side
// the particle is on.
#define EFFECT_DISTANCE_FROM_CENTER(distance, worldX)                          \
    do                                                                         \
    {                                                                          \
        FIXED x_ = (worldX);                                                   \
        if (x_ < 0)                                                            \
            x_ = -x_;                                                          \
        (distance) = x_;                                                       \
    } while (0)

// Marks particles[0] to particles[count - 1] free: a particle whose variant is
// -1 is not drawn or moved until an effect gives it a life.
#define EFFECT_FREE_PARTICLES(i, particles, count)                             \
    for ((i) = 0; (i) != (count); (i)++)                                       \
    (particles)[i].variant = -1

// Bias a signed local before an arithmetic right shift by bits so the
// quotient rounds towards zero, including for negative velocities and delays.
#define EFFECT_BIAS_FOR_SHIFT(value, bits)                                     \
    do                                                                         \
    {                                                                          \
        if ((value) < 0)                                                       \
            (value) += (1 << (bits)) - 1;                                      \
    } while (0)

// Lets the battle show the damage, playing hitSound as the targets react: 0
// keeps the one queued, and HIT_SOUND_NONE plays none where the effect has
// played its own. A second use changes nothing.
#define EFFECT_SHOW_DAMAGE(hitSound) btPlaybackStartStub(hitSound)
#define HIT_SOUND_NONE               (-1)

// Passed to btEffectTintBattler as its palette, pose or timer slot: leave that
// one as it is.
#define TINT_KEEP                    (-1)

// state->cameraPhase, which btCameraApplyPhasedDelta and the effects that turn
// the camera through it (Fire, Froth) pass between them.
typedef enum CAMERA_PHASE
{
    CAMERA_PHASE_IDLE,       // nothing marked since the last turn
    CAMERA_PHASE_TICK_DONE,  // the effect has finished a tick: turn the whole
                             // delta
    CAMERA_PHASE_HALF_TURNED // half a delta turned on an unmarked tick
} CAMERA_PHASE;

void   btEffectCallNoOperation(Sint32 count);

void   btCameraApplyVerticalShake(Sint32 range);

void   btEffectBuildRepeatingTilemap(void);

// Internal battle effect helpers across battle_effect_*.c and effects/*.c.
void   btEffectApplyWindowBlendRegisters(void);
void   btEffectApplyBg2Reference(void);
void   btEffectOpenCanvasLayer(Sint32 bgControl);
void   btEffectPosAdvanceWithGravity2D(PARTICLE *particle,
                                       Sint32    damping,
                                       Sint32    gravity);
void   btEffectReadKeysForEnemyTarget(void);
void   btRenderFillMesh(Sint32 vertexCount, Sint32 faceCount);
void   btRenderDrawTexturedMesh(Sint32 vertexCount,
                                Sint32 faceCount,
                                Sint32 (*uvs)[3][2],
                                Sint32 textureShift);
void   btRenderDrawMeshWireframe(Sint32 vertexCount, Sint32 faceCount);
void   btEffectConvertBackgroundToBlueRamp(void);
void   btEffectOpenAndCloseTiledCanvas(void);
void   btEffectTransposeCopy(const Uint8 *src, Uint8 *dest, Sint32 w, Sint32 h);
void   btEffectRunBackgroundFadeIn(BATTLE_EFFECT_PARM *args);
void   btEffectTransferHalvedCanvas(void);
void   btEffectDrawStreaks(void);
void   btEffectDimBackgroundStep(void);
Sint32 btEffectBuildCenteredIndexList(BATTLE_EFFECT_INDEX_WINDOW *window,
                                      Sint16                     *output);
void   btEffectStartActorMotionOutward(Sint32 id);
void   btObjectSetSpritePriority(Sint32 objectId, Sint32 priority);
void   btEffectNoOperationA(void);
void   btEffectNoOperationB(void);
void   btEffectRunUnusedRestoreMotes(BATTLE_EFFECT_PARM *args);
void   btIrisChangeBackdrop(void);
void   btIrisDrawDrop(Uint32 tick, Sint32 x, Sint32 y, Sint32 small);
void   btIrisDrawPillar(Sint32 halfWidth, Sint32 x, Sint32 height);
void   btEffectDrawDiagonalCanvasLine(Sint32 x,
                                      Sint32 y,
                                      Sint32 length,
                                      Uint8  color);
void   btEffectResetBg2Pa(void);
void   btEffectSetBg2AffineScaleHalf(void);
void   btSpriteSetColorMode(SPR *sprite, Sint32 mode);
void   btEffectBuildShadeRamp(Uint8 *table, Uint32 count, Sint32 scale);
void   btEffectBuildShadeRampWave(Uint8 *table,
                                  Uint32 count,
                                  Uint32 repeats,
                                  Sint32 scale);
void   btEffectRunSwirlingStars(BATTLE_EFFECT_PARM *args);
void   btEffectRunTargetBursts(BATTLE_EFFECT_PARM *args);
void   btEffectHopBackToSpot(Sint32 id);
void   btEffectStartActorMotionRandomDistance(Sint32 id);
void   btEffectRunNereidCopy(BATTLE_EFFECT_PARM *args);
void   btEffectRunUnusedStatBoost(BATTLE_EFFECT_PARM *args);
void   btEffectRunUnusedStatReduction(void *action);
void   btEffectRunLimeStreaks(BATTLE_EFFECT_PARM *args);
void   btEffectRunDjinnHeal(BATTLE_EFFECT_PARM *args);
void   btEffectRunBladeRain(BATTLE_EFFECT_PARM *args);
void   btUlyssesFlutterFlake(void);
void   btEffectStartBubbleColumn(BATTLE_EFFECT_PARM *args);

#endif
