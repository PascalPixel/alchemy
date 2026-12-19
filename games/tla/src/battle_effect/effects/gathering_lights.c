// Demon Night, Rumble, Haunting and Thorny Grave.

#include "../battle_effect_internal.h"
#include "../effect_canvas.h"
#include "../effect_pictures.h"
#include "battle/battle_actor.h"

// The gathering lights' motes for each target, and the ticks before the
// targets' share, by mode.
extern ROM_TABLE Uint8 GatheringLightsCounts[];

// The evil spirits' modes (btEffectRunGatheringLights), each named for the
// effect that plays it, and its row of GatheringLightsCounts.
typedef enum GATHERING_SPIRITS_MODE
{
    GATHERING_SPIRITS_DEMON_NIGHT, // pink
    GATHERING_SPIRITS_RUMBLE,      // Mars Djinn colours
    GATHERING_SPIRITS_HAUNTING,    // Mercury Djinn colours
    GATHERING_SPIRITS_THORNY_GRAVE // pink, the ramp reversed
} GATHERING_SPIRITS_MODE;

// Sixteen pink spirits burst out of the user and are pulled into each target.
//
// Abilities: Demon Night.
void btEffectRunDemonNight(BATTLE_EFFECT_PARM *args)
{
    btEffectRunGatheringLights(args, GATHERING_SPIRITS_DEMON_NIGHT);
}

// Eight spirits in Mars Djinn colours burst out of the user and are pulled into
// each target.
//
// Abilities: Rumble.
void btEffectRunRumble(BATTLE_EFFECT_PARM *args)
{
    btEffectRunGatheringLights(args, GATHERING_SPIRITS_RUMBLE);
}

// Twelve spirits in Mercury Djinn colours burst out of the user and are pulled
// into each target.
//
// Abilities: Haunting.
void btEffectRunHaunting(BATTLE_EFFECT_PARM *args)
{
    btEffectRunGatheringLights(args, GATHERING_SPIRITS_HAUNTING);
}

// Sixteen dark spirits edged in white burst out of the user, are pulled into
// each target and push it back as they arrive.
//
// Abilities: Thorny Grave.
void btEffectRunThornyGrave(BATTLE_EFFECT_PARM *args)
{
    btEffectRunGatheringLights(args, GATHERING_SPIRITS_THORNY_GRAVE);
}

// particles reserved for each target
#define GATHERING_SPIRITS_SLOTS          128
// The targets' turns, this many ticks apart: each is struck by its spirits from
// GATHERING_SPIRITS_HIT_TICK.
#define GATHERING_SPIRITS_TARGET_TICKS   20
#define GATHERING_SPIRITS_HIT_TICK       70
#define GATHERING_SPIRITS_DAMAGE_TICK    80
// The background's widest sway, in pixels, at the effect's midpoint.
#define GATHERING_SPIRITS_SWAY           16
// A layer's BGnHOFS and BGnVOFS as one word, as an HBlank DMA writes them.
#define BG_OFFSETS(horizontal, vertical) ((horizontal) | (vertical) << 16)
// The spirits' pictures, three of the sprite sheet's four drawn.
#define SPIRIT_WIDTH                     20
#define SPIRIT_HEIGHT                    32

// For each target in turn, spirits burst out of the user every way and from 30
// ticks on are pulled toward the middle of the target's body, vanishing once
// they have crossed it, in the mode's colours. The battle background sways
// sideways, swelling and dying away over the effect. In Thorny Grave every
// spirit that arrives also pushes its target back.
void btEffectRunGatheringLights(BATTLE_EFFECT_PARM *args, Sint32 mode)
{
    SCREEN_POINT         screenPos;
    DRAW_RECTANGLE       draw[2];
    BATTLE_EFFECT_STATE *state;
    void                *canvas;
    Sint32               frame;
    Sint32               k;
    BATTLE_CAMERA       *camera;
    Sint32               paletteId;
    Sint32               i;

    state  = RamHeapSlots->battleEffect;
    canvas = RamHeapSlots->battleCanvas;
    camera = RamHeapSlots->cameraState;
    btEffectStartCanvasLayer(BGCNT_PRIORITY(1));
    btResourceLoadAndDecompress(
        RESOURCE_MEMBER_BURST_IMAGE, state->sheet, 0, 0);
    if (mode == GATHERING_SPIRITS_DEMON_NIGHT
        || mode == GATHERING_SPIRITS_THORNY_GRAVE)
        paletteId = RESOURCE_PINK_BURST_SHEET;
    else if (mode == GATHERING_SPIRITS_RUMBLE)
        paletteId = RESOURCE_MARS_DJINN_SHEET;
    else
        paletteId = RESOURCE_MERCURY_DJINN_SHEET;
    LOAD_BG_PALETTE(paletteId);
    if (mode == GATHERING_SPIRITS_THORNY_GRAVE)
        btPaletteMirrorBgColors();
    btEffectBuildCanvasBlitters(args->side, draw);

    // The spirits fly off the user's body every way, at up to two pixels a
    // tick.
    EFFECT_FREE_PARTICLES(i, PARTICLES, PARTICLE_POOL_COUNT);
    EFFECT_FOR_EACH_TARGET(k, args)
    {
        MOTION_OBJECT *src    = btObjectGetStub(args->user)->object;
        Sint32         height = btUnitGetEffectHeightStub(args->user);

        for (i = 0; i != GATHERING_SPIRITS_SLOTS; i++)
        {
            PARTICLE *spirit = &PARTICLES[k * GATHERING_SPIRITS_SLOTS + i];

            SET_POSITION(spirit, src->x, height, src->z);
            SET_VELOCITY(spirit,
                         ((slRandom() & 255) - 128) << 10,
                         ((slRandom() & 255) - 128) << 10,
                         ((slRandom() & 255) - 128) << 10);
            spirit->variant = 0;
        }
    }

    slSetEvent(btEffectArmBg1HBlankDMA, EVENT_PASS_VBLANK);
    EFFECT_START_TRANSFER(
        state, CANVAS_COPY_AND_FADE, CANVAS_FADE_THREE_QUARTERS);
    slSoundPlayStub(SE_ENEMY_CRY);

    for (frame = 0; frame
                    != GatheringLightsCounts[mode * 2 + 1]
                           + args->targetCount * GATHERING_SPIRITS_TARGET_TICKS;
         frame++)
    {
        Sint32 *row;
        Sint32  sway;
        Sint32  scrollX;

        if (frame == GATHERING_SPIRITS_DAMAGE_TICK)
        {
            if (mode == GATHERING_SPIRITS_DEMON_NIGHT)
                EFFECT_SHOW_DAMAGE(SE_HEAVY_IMPACT);
            else if (mode == GATHERING_SPIRITS_THORNY_GRAVE)
                EFFECT_SHOW_DAMAGE(SE_HEAVY_IMPACT);
            else
                EFFECT_SHOW_DAMAGE(SE_IMPACT);
        }
        EFFECT_VIEW_FROM_CAMERA(camera);

        // The battle background sways line by line, by up to
        // GATHERING_SPIRITS_SWAY pixels at the effect's midpoint. A negative
        // scroll wraps into the halfword one short of 65536.
        row  = state->bg2xLines;
        sway = FIXEDtoINT(
            slSin(frame * (TRIG_TURN / 2)
                  / (GatheringLightsCounts[mode * 2 + 1]
                     + args->targetCount * GATHERING_SPIRITS_TARGET_TICKS))
            * GATHERING_SPIRITS_SWAY);
        scrollX = BgScrollWork[1].x;
        for (i = 0; i != DISPLAY_HEIGHT; i++)
        {
            Sint32 x =
                (FIXEDtoINT(slSin((frame + i) * (TRIG_TURN / 64)) * sway))
                + scrollX;

            if (x < 0)
                x += 65535;
            *row++ = BG_OFFSETS(x, BATTLE_BACKGROUND_SCROLL_Y);
        }

        EFFECT_FOR_EACH_TARGET(k, args)
        {
            MOTION_OBJECT *target = btObjectGetStub(args->targets[k])->object;
            Sint32 half = btUnitGetEffectHeightStub(args->targets[k]) / 2;

            if (frame
                == k * GATHERING_SPIRITS_TARGET_TICKS
                       + GATHERING_SPIRITS_HIT_TICK + 1)
            {
                if (mode == GATHERING_SPIRITS_DEMON_NIGHT)
                    slSoundPlayStub(SE_HEAVY_IMPACT);
                else if (mode != GATHERING_SPIRITS_THORNY_GRAVE)
                    slSoundPlayStub(SE_IMPACT);
            }
            if (frame
                == k * GATHERING_SPIRITS_TARGET_TICKS
                       + GATHERING_SPIRITS_HIT_TICK)
                btEffectTintBattler(
                    args->targets[k], SPRITE_COLOR_WHITE, POSE_DAMAGE, k, 26);
            if (frame > k * GATHERING_SPIRITS_TARGET_TICKS)
            {
                for (i = 0; i != GatheringLightsCounts[mode * 2]; i++)
                {
                    PARTICLE *spirit =
                        &PARTICLES[k * GATHERING_SPIRITS_SLOTS + i];

                    if (frame > k * GATHERING_SPIRITS_TARGET_TICKS + i * 2
                        && spirit->variant >= 0)
                    {
                        btEffectPosProjectPoint((Sint32 *)spirit, &screenPos);
                        screenPos.x >>= 1;
                        draw[0](canvas,
                                state->sheet + i % 3 * PICTURE_BYTES(SPIRIT),
                                screenPos.x - SPIRIT_WIDTH / 2,
                                screenPos.y - SPIRIT_HEIGHT / 2,
                                SPIRIT_WIDTH,
                                SPIRIT_HEIGHT);
                        btParticleAdvanceWithGravity3D(spirit, 62, 0);

                        if (frame > k * GATHERING_SPIRITS_TARGET_TICKS + i + 30)
                        {
                            Sint32 x  = spirit->x;
                            Sint32 dx = (target->x - x) >> 8;
                            Sint32 dy = (target->y + half - spirit->y) >> 9;
                            Sint32 dz = (target->z - spirit->z) >> 8;
                            Sint32 targetDistance;
                            Sint32 distance; // From the middle, then from the
                                             // damage tick.
                            Sint32 crossed;

                            spirit->velocityX += dx;
                            spirit->velocityY += dy;
                            spirit->velocityZ += dz;
                            // It has crossed once it is as far out from the
                            // middle of the field as its target is, on the
                            // target's side.
                            targetDistance =
                                target->x < 0 ? -target->x : target->x;
                            distance = x;
                            if (distance < 0)
                                distance = -distance;
                            // DEAD: each arm stores its sign test in crossed,
                            // which is never read; the ROM keeps the 0/1 value
                            // each store makes.
                            if (targetDistance <= distance
                                && ((x < 0 && (crossed = target->x < 0))
                                    || (x >= 0 && (crossed = target->x >= 0))))
                            {
                                spirit->variant = -1;
                                if (mode == GATHERING_SPIRITS_THORNY_GRAVE)
                                {
                                    btEffectStartActorMotion(args->targets[k],
                                                             1,
                                                             toFIXED(2),
                                                             toFIXED(2),
                                                             toFIXED(2),
                                                             i * 8 + 100);
                                    // Odd spirits sound on impact unless the
                                    // damage display already plays the sound.
                                    if (i & 1)
                                    {
                                        distance =
                                            frame
                                            - GATHERING_SPIRITS_DAMAGE_TICK;
                                        if (distance != 0)
                                            slSoundPlayStub(SE_HEAVY_IMPACT);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        EFFECT_END_TICK(state);
    }

    slCloseEvent(btEffectTransferCanvas);
    EFFECT_RELEASE_BLITTERS();
    slCloseEvent(btEffectArmBg1HBlankDMA);
    btEffectEndCanvasLayer();
}
