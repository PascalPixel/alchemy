#ifndef ALCHEMY_BATTLE_EFFECT_INTERNAL_H
#define ALCHEMY_BATTLE_EFFECT_INTERNAL_H

// Helpers shared by the battle effects for drawing, transfers and timing.

#include "macros.h"
#include "system.h"
#include "battle/battle.h"
#include "battle/stubs.h"
#include "battle_effect/battle_effect.h"
#include "battle_effect/battle_effect_table.h"
#include "field/sprite.h"

// The canvas added to the battle under it: both blend weights whole.
#define EFFECT_BLEND_ADD           BLEND_ALPHA(BLEND_WEIGHT_MAX, BLEND_WEIGHT_MAX)
// The canvas at `level` sixteenths over the whole battle under it.
#define EFFECT_BLEND_CANVAS(level) BLEND_ALPHA(level, BLEND_WEIGHT_MAX)
// The canvas's usual weight over the battle, in sixteenths: every canvas opens
// with it.
#define CANVAS_BLEND_LEVEL         14

// Marks particles[0] to particles[count - 1] free: a particle whose variant is
// -1 is not drawn or moved until an effect gives it a life.
#define EFFECT_FREE_PARTICLES(i, particles, count)                             \
    for ((i) = 0; (i) != (count); (i)++)                                       \
    (particles)[i].variant = -1

// Strikes target `i`: it flashes white in its damage pose and is knocked back
// by `motion`.
#define EFFECT_STRIKE_TARGET(effect, i, ticks, motion)                         \
    (btEffectTintBattler(                                                      \
         (effect)->targets[i], SPRITE_COLOR_WHITE, POSE_DAMAGE, i, ticks),     \
     btMotionApplyKnockbackStub((effect)->targets[i], motion))

// The canvas life cycle, shared by every canvas effect.

// Lets the battle show the damage, playing hitSound (0 keeps the one queued) as
// the targets react; a second use changes nothing.
#define EFFECT_SHOW_DAMAGE(hitSound) btPlaybackStartStub(hitSound)

// How far right the narrow canvas is set to show over the party: against the
// screen's right edge.
#define NARROW_CANVAS_PARTY_X        (DISPLAY_WIDTH - CANVAS_SIZE)

// The ticks the battle background darkens behind an effect's canvas
// (state->fadeFrame, btEffectDarkenBackgroundStep).
#define BACKGROUND_DARKEN_TICKS      24
// The level a canvas darkens the battle background to, a level a tick.
#define BACKGROUND_DARKENED_LEVEL    BACKGROUND_DARKEN_TICKS

// A sprite sheet resource opens with its 64 colours, ahead of its compressed
// pictures.
#define SHEET_PALETTE_COLORS         64
#define SHEET_PALETTE_BYTES          (SHEET_PALETTE_COLORS * 2)

// btParticleAdvanceWithGravity3D's and 2D's damping that keeps a particle's
// whole speed.
#define PARTICLE_DAMPING_NONE        DAMPING_SCALE

// Opens the canvas layer at the canvas's own width.
#define EFFECT_START_NARROW_CANVAS(bgControl)                                  \
    (btEffectStartCanvasLayer(bgControl), REG_BG2PA = Q_8_8(1))

// Builds a blitter for the 128x128 canvas (its width and height given to
// btEffectBuildBlitter as powers of two) in heap slot `slot`, for one clip,
// mirror and blend mode.
#define EFFECT_LOAD_BLITTER(slot, flags, mode)                                 \
    btEffectBuildBlitter(slot, 7, 7, flags, mode)

// The blitter built in heap slot `slot`.
#define EFFECT_BLITTER(slot) ((DRAW_RECTANGLE)HeapSlots[slot])

// Sets what the canvas transfer leaves in the canvas after each copy.
#define EFFECT_SET_TRANSFER(state, mode, value)                                \
    ((state)->transferMode = (mode), (state)->transferValue = (value))

// Sets the transfer, then starts copying the canvas to VRAM once a tick.
#define EFFECT_START_TRANSFER(state, mode, value)                              \
    (EFFECT_SET_TRANSFER(state, mode, value),                                  \
     slSetEvent(btEffectTransferCanvas, EVENT_PASS_VBLANK))

// Presents the canvas and waits for the next tick.
#define EFFECT_PRESENT_CANVAS(state) ((state)->transferPending = 1, slSynch(1))

// The usual end of an effect's tick: counts down the targets' flash timers,
// then presents the canvas.
#define EFFECT_END_TICK(state)                                                 \
    (btEffectCountDownBattlerTints(), EFFECT_PRESENT_CANVAS(state))

// Frees the two blitters, the alternate first.
#define EFFECT_RELEASE_BLITTERS()                                              \
    (slHeapSlotRelease(HEAP_SLOT_RAM_CODE_PAIRED),                             \
     slHeapSlotRelease(HEAP_SLOT_RAM_CODE))

// The usual end of a canvas effect: the transfer, the blitters, then the canvas
// layer.
#define EFFECT_FINISH_CANVAS()                                                 \
    (slCloseEvent(btEffectTransferCanvas),                                     \
     EFFECT_RELEASE_BLITTERS(),                                                \
     btEffectEndCanvasLayer())

// The same for an effect that drew through one blitter.
#define EFFECT_FINISH_CANVAS_ONE_BLITTER()                                     \
    (slCloseEvent(btEffectTransferCanvas),                                     \
     slHeapSlotRelease(HEAP_SLOT_RAM_CODE),                                    \
     btEffectEndCanvasLayer())

// The bytes of one set of the ten mote pictures: 2 * (1 + 4 + ... + 100).
#define MOTE_SET_BYTES        770
// A picture's dimmed copies: DIMMED_COPIES of it, copy i with every level
// capped at DIMMED_COPY_CAP(i), 7 levels lower than the copy before, copy 0 not
// at all. Thor's ring and Judgment's darken through copies of the mote
// pictures, a stat reduction's shards through copies of the shard.
#define DIMMED_COPIES         8
#define DIMMED_COPY_CAP(copy) (CANVAS_LEVEL_BRIGHTEST + 1 - (copy) * 7)

// Draws mote picture `size` (1 to MOTE_SIZE_MAX: size pixels wide, twice that
// tall), centred across x and standing on y.
#define EFFECT_DRAW_MOTE(draw, canvas, sheet, x, y, size)                      \
    (draw)(canvas,                                                             \
           (sheet) + BattleEffectMotePictures[(size) - 1],                     \
           (x) - (size) / 2,                                                   \
           (y) - (size),                                                       \
           size,                                                               \
           (size) * 2)
// The largest of the ten mote pictures.
#define MOTE_SIZE_MAX   10
// A mote sized by its depth is drawn one size smaller for every MOTE_DEPTH_STEP
// past MOTE_DEPTH_NEAR, its depth held between MOTE_DEPTH_NEAR and
// MOTE_DEPTH_FAR.
#define MOTE_DEPTH_NEAR 160
#define MOTE_DEPTH_FAR  799
#define MOTE_DEPTH_STEP 64

// Draws flare picture `size`, a square, centred on (x, y).
#define EFFECT_DRAW_FLARE(draw, canvas, sheet, x, y, size)                     \
    (draw)(canvas,                                                             \
           (sheet) + BattleEffectFlarePictures[(size) - 1],                    \
           (x) - (size),                                                       \
           (y) - (size),                                                       \
           (size) * 2,                                                         \
           (size) * 2)

// Swells a falling mote as the drops clear (Nereid's drops, Titan Blade's
// dust).
#define EFFECT_SWELL_MOTE(size, tick)                                          \
    ((void)((tick) > 68 && (size) <= 5 && ((size) = 6)),                       \
     (void)((tick) > 70 && (size) <= 6 && ((size) = 7)),                       \
     (void)((tick) > 72 && (size) <= 7 && ((size) = 8)),                       \
     (void)((tick) > 74 && (size) <= 8 && ((size) = 9)),                       \
     (void)((tick) > 76 && ((size) = 10)))

// A falling mote's vertical speed: it falls under `gravity`, then from tick 80
// rises.
#define EFFECT_FALL_MOTE(velocityY, gravity, tick)                             \
    ((tick) > 80 ? ((velocityY) -= toFIXED(1) / 2) : ((velocityY) += (gravity)))

// Caps a colour level at cap, and at 0 from below.
#define EFFECT_CAP_LEVEL(level, cap)                                           \
    {                                                                          \
        if ((level) > (cap))                                                   \
            (level) = (cap);                                                   \
        if ((level) < 0)                                                       \
            (level) = 0;                                                       \
    }

#endif
