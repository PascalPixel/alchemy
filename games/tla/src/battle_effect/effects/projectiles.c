// The Djinni entrance that opens the Djinn effects; the projectile volleys,
// from Slash and Shuriken to the stings, the wing attacks and the fire and ice
// volleys of Cutting Edge, Heat Wave and Blizzard; and a battler sent leaping
// toward another.

#include "../battle_effect_internal.h"

// The axis each of the Djinni entrance's sparks spins on, by its number.
typedef enum SPIN_AXIS
{
    SPIN_YAW,
    SPIN_PITCH,
    SPIN_ROLL,
    SPIN_PITCH_AND_ROLL
} SPIN_AXIS;

// The sparks that spin into the Djinni, the ticks their centre takes from the
// user to the anchor, and the depths that size them: one size smaller every
// DJINNI_SPARK_DEPTH_STEP from DJINNI_SPARK_DEPTH_NEAR, held below
// DJINNI_SPARK_DEPTH_FAR.
#define DJINNI_ENTRANCE_SPARKS       32
#define DJINNI_ENTRANCE_TRAVEL_TICKS 40
#define DJINNI_SPARK_DEPTH_NEAR      250
#define DJINNI_SPARK_DEPTH_STEP      64
#define DJINNI_SPARK_DEPTH_FAR       634

// Sparks swirl around a point that travels from the user to the anchor and
// gather into a Djinni, which sways for 16 ticks and bursts into motes. packed
// is a DJINNI_ENTRANCE() value: the Djinni's element, the side casting and the
// anchor; the anchor's screen point goes to screen and its world point to
// world.
void btEffectRunDjinniEntrance(BATTLE_EFFECT_PARM *args,
                               Uint32              packed,
                               Sint32             *screen,
                               Sint32             *world)
{
    FIXED                center[3];
#if FIX_UNINITIALIZED_READ
    FIXED goal[3] = {0, 0, 0};
#else
    FIXED                goal[3];
#endif
    FIXED                step[3];
    Sint32               point[3];
    SCREEN_POINT         pos;
    BATTLE_EFFECT_STATE *state;
    void                *canvas;
    DRAW_RECTANGLE       draw[2];
    Uint8               *sheet;
    Sint32               tickCount;
    MOTION_OBJECT       *target;
    MOTION_OBJECT       *actor;
    Uint8               *palette;
    Sint32               resource;
    Sint32               tick;
    Sint32               i;
    Sint32               element;
    Sint32               side;
    Sint32               anchor;

    state   = RamHeapSlots->battleEffect;
    canvas  = RamHeapSlots->battleCanvas;
    sheet   = RamHeapSlots->battleSheet;
    element = DJINNI_ENTRANCE_ELEMENT(packed);
    side    = DJINNI_ENTRANCE_SIDE(packed);
    anchor  = DJINNI_ENTRANCE_ANCHOR_OF(packed);
    if (anchor == DJINNI_ANCHOR_CENTRE_BRIGHTENING)
    {
        tickCount = 40;
    }
    else if (anchor == DJINNI_ANCHOR_OVER_TARGET_SHORT)
    {
        state->fadeFrame = BACKGROUND_DARKEN_TICKS;
        state->fadeStep  = 0;
        tickCount        = 54;
    }
    else
    {
        state->fadeFrame = BACKGROUND_DARKEN_TICKS;
        state->fadeStep  = 0;
        if (element > ELEMENT_JUPITER)
        {
            element   -= DJINNI_ENTRANCE_LONG;
            tickCount  = 84;
        }
        else
        {
            tickCount = 55;
        }
    }

    // The Djinni's palette, then its small picture.
    switch (element)
    {
        case ELEMENT_VENUS: resource = RESOURCE_BLAST_SHEET; break;
        case ELEMENT_MERCURY:
            resource = RESOURCE_MERCURY_DJINN_SMALL_SHEET;
            break;
        case ELEMENT_MARS: resource = RESOURCE_MARS_DJINN_SMALL_SHEET; break;
        default          : resource = RESOURCE_JUPITER_DJINN_SMALL_SHEET; break;
    }
    palette = slResourceGetTableEntry(resource);
    slWordsCopy((void *)BG_PLTT, palette, SHEET_PALETTE_BYTES);
    switch (element)
    {
        case ELEMENT_VENUS:
            palette = slResourceGetTableEntry(RESOURCE_VENUS_DJINN_SMALL_SHEET);
            break;
        case ELEMENT_MERCURY:
            palette =
                slResourceGetTableEntry(RESOURCE_MERCURY_DJINN_SMALL_SHEET);
            break;
        case ELEMENT_MARS:
            palette = slResourceGetTableEntry(RESOURCE_MARS_DJINN_SMALL_SHEET);
            break;
        default:
            palette =
                slResourceGetTableEntry(RESOURCE_JUPITER_DJINN_SMALL_SHEET);
            break;
    }
    palette += SHEET_PALETTE_BYTES;
    slDecompressTaggedLZ(palette, state->sheet);
    btResourceLoadAndDecompress(RESOURCE_YELLOW_GLOW_SHEET, sheet, 0, 0);

    // Additive and max blitters, clipped, and mirrored when the party casts.
    if (side == EFFECT_SIDE_PARTY)
    {
        EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE,
                            EFFECT_CLIP_BOUNDS | COMPOSITE_FLIP_X,
                            BLITTER_ADDITIVE);
        EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE_PAIRED,
                            EFFECT_CLIP_BOUNDS | COMPOSITE_FLIP_X,
                            BLITTER_MAX);
    }
    else
    {
        EFFECT_LOAD_BLITTER(
            HEAP_SLOT_RAM_CODE, EFFECT_CLIP_BOUNDS, BLITTER_ADDITIVE);
        EFFECT_LOAD_BLITTER(
            HEAP_SLOT_RAM_CODE_PAIRED, EFFECT_CLIP_BOUNDS, BLITTER_MAX);
    }
    draw[0] = RamHeapSlots->ramCode;
    draw[1] = RamHeapSlots->ramCodePaired;
    actor   = btObjectGetStub(args->user)->object;
    target  = btObjectGetStub(args->targets[0])->object;

    // 64 sparks start on the ground around the caster, flying outward.
    for (i = 0; i != ARRAY_COUNT(state->particles); i++)
    {
        PARTICLE *spark = &state->particles[i];
        Sint32    angle = slRandom() & TRIG_ANGLE_MASK;
        Sint32    speed = (slRandom() & 255) + 128;

        SET_POSITION(spark, 0, INTtoFIXED((slRandom() & 31) + 20), 0);
        spark->velocityX = (slSin(angle) * speed) >> 5;
        spark->velocityY = 0;
        spark->velocityZ = (slCos(angle) * speed) >> 5;
        spark->variant   = 0;
    }
    EFFECT_START_TRANSFER(
        state, CANVAS_COPY_AND_FADE, CANVAS_FADE_THREE_QUARTERS);

    // The spin's centre moves from the caster to the anchor over ticks 6-45.
    center[0] = actor->x;
    center[1] = 0;
    center[2] = actor->z;
    switch (anchor)
    {
        case DJINNI_ANCHOR_OVER_TARGET:
            goal[0] = target->x;
            goal[1] = toFIXED(60);
            goal[2] = target->z;
            break;
        case DJINNI_ANCHOR_OVER_TARGET_SHORT:
            goal[0] = target->x;
            goal[1] = toFIXED(60);
            goal[2] = target->z;
            break;
        case DJINNI_ANCHOR_TARGET_X:
            goal[0] = target->x;
            goal[1] = toFIXED(60);
            goal[2] = 0;
            break;
        case DJINNI_ANCHOR_HIGH_TARGET_X:
            goal[0] = target->x;
            goal[1] = toFIXED(120);
            goal[2] = 0;
            break;
        case DJINNI_ANCHOR_OVER_USER:
            goal[0] = actor->x;
            goal[1] = toFIXED(60);
            goal[2] = actor->z;
            break;
        case DJINNI_ANCHOR_USER_X:
            goal[0] = actor->x;
            goal[1] = toFIXED(60);
            goal[2] = 0;
            break;
        case DJINNI_ANCHOR_CENTRE:
        case DJINNI_ANCHOR_CENTRE_BRIGHTENING:
            goal[0] = 0;
            goal[1] = toFIXED(60);
            goal[2] = 0;
            break;
        case DJINNI_ANCHOR_LOW_CENTRE:
            goal[0] = 0;
            goal[1] = toFIXED(20);
            goal[2] = 0;
            break;
        case DJINNI_ANCHOR_HIGH_USER_X:
            goal[0] = actor->x;
            goal[1] = toFIXED(80);
            goal[2] = 0;
            break;
        case DJINNI_ANCHOR_LOW_USER_X:
            goal[0] = actor->x;
            goal[1] = toFIXED(30);
            goal[2] = 0;
            break;
    }
    step[0] = (goal[0] - center[0]) / DJINNI_ENTRANCE_TRAVEL_TICKS;
    step[1] = (goal[1] - center[1]) / DJINNI_ENTRANCE_TRAVEL_TICKS;
    step[2] = (goal[2] - center[2]) / DJINNI_ENTRANCE_TRAVEL_TICKS;

    for (tick = 0; tick != tickCount; tick++)
    {
        BATTLE_CAMERA *camera = RamHeapSlots->cameraState;

        // The long entrance fades its canvas out over its last eight ticks; the
        // centre-brightening one lightens the battle background from tick 24.
        if (tick > 75)
            REG_BLDALPHA = EFFECT_BLEND_CANVAS(168 - tick * 2);
        if (anchor == DJINNI_ANCHOR_CENTRE_BRIGHTENING && tick > 23)
            btPaletteBrightenBattleBg(2, 2, 2);
        if (tick == 8)
            slSoundPlayStub(SE_POWER_UP);
        slInitMatrix();
        slLookAtLoad(camera->eye, camera->focus);
        if (tick >= 6 && tick <= 45)
        {
            center[0] += step[0];
            center[1] += step[1];
            center[2] += step[2];
        }
        slMatrixTranslateVector(center);
        if (tick == 0)
            btEffectTintBattler(
                args->user, SPRITE_COLOR_WHITE, TINT_KEEP, TINT_KEEP, 0);
        if (tick == 24)
            btEffectTintBattler(
                args->user, SPRITE_COLOR_NORMAL, TINT_KEEP, TINT_KEEP, 0);

        // The sparks spin about the centre, each on its own axis, and from
        // their 24th tick fall into it; a spark that has arrived stops.
        if (tick <= 63)
        {
            for (i = 0; i != DJINNI_ENTRANCE_SPARKS; i++)
            {
                PARTICLE *spark = &state->particles[i];

                if (tick >= i / 8 && spark->variant == 0)
                {
                    Sint32 size;

                    slPushMatrix();
                    switch (i & 3)
                    {
                        case SPIN_YAW:
                            slRotY(tick * ((i + 8) * (TRIG_TURN / 2048)));
                            break;
                        case SPIN_PITCH:
                            slRotX(-tick * ((i + 8) * (TRIG_TURN / 2048)));
                            break;
                        case SPIN_ROLL:
                            slRotZ(-tick * ((i + 8) * (TRIG_TURN / 2048)));
                            break;
                        case SPIN_PITCH_AND_ROLL:
                            slRotX(-tick * ((i + 8) * (TRIG_TURN / 2048)));
                            slRotZ(-tick * ((i + 8) * (TRIG_TURN / 2048)));
                            break;
                    }
                    btEffectPosProjectPoint(&spark->x, &pos);
                    pos.x >>= 1;
                    slPopMatrix();
                    CLAMP(pos.depth,
                          DJINNI_SPARK_DEPTH_NEAR,
                          DJINNI_SPARK_DEPTH_FAR);
                    size = 8
                         - (pos.depth - DJINNI_SPARK_DEPTH_NEAR)
                               / DJINNI_SPARK_DEPTH_STEP;
                    EFFECT_DRAW_MOTE(
                        draw[1], canvas, sheet, pos.x, pos.y, size);
                    btParticleAdvanceWithGravity3D(spark, 60, 0);
                    if (tick >= i / 8 + 24)
                    {
                        Sint32 pullX      = -spark->x >> 7;
                        Sint32 pullY      = -spark->y >> 7;
                        Sint32 pullZ      = -spark->z >> 7;

                        spark->velocityX += pullX;
                        spark->velocityY += pullY;
                        spark->velocityZ += pullZ;
                        spark->velocityX =
                            spark->velocityX * 62 / DAMPING_SCALE;
                        spark->velocityY =
                            spark->velocityY * 62 / DAMPING_SCALE;
                        spark->velocityZ =
                            spark->velocityZ * 62 / DAMPING_SCALE;
                        if ((pullX > -2048 && pullX < 2048)
                            && (pullZ > -2048 && pullZ < 2048))
                            spark->variant = -1;
                    }
                }
            }
        }

        // The small Djinni sways at the anchor for ticks 54 to 69.
        if (tick >= 54 && tick <= 69)
        {
            point[0] = slSin(tick * (TRIG_TURN / 64)) * 4;
            point[1] = 0;
            point[2] = 0;
            world[0] = goal[0] + slSin(tick * (TRIG_TURN / 64)) * 4;
            world[1] = goal[1];
            world[2] = goal[2];
            btEffectPosProjectPoint(point, &pos);
            screen[0]   = pos.x;
            screen[1]   = pos.y;
            pos.x     >>= 1;
            draw[0](canvas,
                    state->sheet,
                    pos.x - SMALL_DJINNI_WIDTH / 2,
                    pos.y - SMALL_DJINNI_HEIGHT / 2,
                    SMALL_DJINNI_WIDTH,
                    SMALL_DJINNI_HEIGHT);
        }

        // At tick 64 it bursts into 64 motes that fall away.
        if (tick == 64)
        {
            for (i = 0; i != ARRAY_COUNT(state->particles); i++)
            {
                PARTICLE *mote  = &state->particles[i];
                Sint32    angle = slRandom() & TRIG_ANGLE_MASK;
                Sint32    speed = (slRandom() & 255) + 128;

                mote->x         = screen[0] * (toFIXED(1) / 2);
                mote->y         = toFIXED(screen[1]);
                mote->velocityX = (slSin(angle) * speed) >> 6;
                mote->velocityY = (slCos(angle) * speed) >> 5;
                mote->variant   = (slRandom() & 15) + 8;
            }
        }
        if (tick > 63)
        {
            for (i = 0; i != ARRAY_COUNT(state->particles); i++)
            {
                PARTICLE *mote = &state->particles[i];

                if (mote->variant >= 0)
                {
                    Sint32 size = (mote->variant >> 3) + 2;

                    EFFECT_DRAW_MOTE(draw[0],
                                     canvas,
                                     sheet,
                                     (Sint16)FIXEDtoINT(mote->x),
                                     (Sint16)FIXEDtoINT(mote->y),
                                     size);
                    btParticleAdvanceWithGravity2D(mote, 60, 0);
                    mote->variant--;
                }
            }
        }
        EFFECT_PRESENT_CANVAS(state);
    }
    slCloseEvent(btEffectTransferCanvas);
    EFFECT_RELEASE_BLITTERS();
    slWordsClear((void *)BG_CHAR_BLOCK(1), CANVAS_BYTES);
    slWordsClear(canvas, CANVAS_BYTES);
    REG_BLDALPHA = EFFECT_BLEND_ADD;
}

// Six comets fly at each target, three ticks apart, and burst into a flash and
// sparks; the effect's variant picks one of three comets.
//
// Abilities: Slash, Wind Slash, Sonic Slash.
void btEffectRunSlash(BATTLE_EFFECT_PARM *args)
{
    btEffectRunProjectileVolley(args, PROJECTILE_VOLLEY_SLASH);
}

// Four spinning shurikens fly at each target, five ticks apart, and vanish once
// past it.
//
// Abilities: Shuriken.
void btEffectRunShuriken(BATTLE_EFFECT_PARM *args)
{
    btEffectRunProjectileVolley(args, PROJECTILE_VOLLEY_SHURIKEN);
}

// Ten musical notes fly slowly at each target and bounce off it, up or down at
// random.
//
// Abilities: Crazy Voice.
void btEffectRunCrazyVoice(BATTLE_EFFECT_PARM *args)
{
    btEffectRunProjectileVolley(args, PROJECTILE_VOLLEY_CRAZY_VOICE);
}

// Five yellow sparks fly level at each target, five ticks apart.
//
// Abilities: Wing Flutter.
void btEffectRunWingFlutter(BATTLE_EFFECT_PARM *args)
{
    btEffectRunProjectileVolley(args, PROJECTILE_VOLLEY_WING_FLUTTER);
}

// Ten large yellow sparks stream level at each target, one a tick, spread up
// and down.
//
// Abilities: Wing Stroke.
void btEffectRunWingStroke(BATTLE_EFFECT_PARM *args)
{
    btEffectRunProjectileVolley(args, PROJECTILE_VOLLEY_WING_STROKE);
}

// Ten small yellow sparks stream level at each target, one a tick.
//
// Abilities: Wing Beat.
void btEffectRunWingBeat(BATTLE_EFFECT_PARM *args)
{
    btEffectRunProjectileVolley(args, PROJECTILE_VOLLEY_WING_BEAT);
}

// Fires the volley from the user's leap pose, animated three times as fast.
static inline void btEffectRunVolleyWithAction(BATTLE_EFFECT_PARM *args,
                                               Sint32              mode)
{
    ACTOR *actor;

    actor = (ACTOR *)btObjectGetStub(args->user)->object;
    fdActorSelectAnimationStub(actor, POSE_LEAP);
    fdActorSetAnimationSpeedStub(actor, ANIM_STEP_NORMAL * 3);
    btEffectRunProjectileVolley(args, mode);
    fdActorSetAnimationSpeedStub(actor, ANIM_STEP_NORMAL);
}

// From the user's leap pose, one large comet in ice colours flies at each
// target and bursts into 80 sparks.
//
// Abilities: Cutting Edge.
void btEffectRunCuttingEdge(BATTLE_EFFECT_PARM *args)
{
    btEffectRunVolleyWithAction(args, PROJECTILE_VOLLEY_CUTTING_EDGE);
}

// From the user's leap pose, seven fireballs trailing embers fly at each
// target, two ticks apart, each bursting into 40 sparks.
//
// Abilities: Heat Wave.
void btEffectRunHeatWave(BATTLE_EFFECT_PARM *args)
{
    btEffectRunVolleyWithAction(args, PROJECTILE_VOLLEY_HEAT_WAVE);
}

// Thirty ice chips fall from high above the user onto each target.
//
// Abilities: Sleet.
void btEffectRunSleet(BATTLE_EFFECT_PARM *args)
{
    btEffectRunProjectileVolley(args, PROJECTILE_VOLLEY_SLEET);
}

// From the user's leap pose, sixty ice chips stream at each target, one a tick,
// scattered up and down, without knocking it back.
//
// Abilities: Blizzard.
void btEffectRunBlizzard(BATTLE_EFFECT_PARM *args)
{
    btEffectRunVolleyWithAction(args, PROJECTILE_VOLLEY_BLIZZARD);
}

// From the user's leap pose, seven fireballs trailing smoke fly level at each
// target, two ticks apart, scattered up and down, each bursting into 40 sparks.
//
// Abilities: Steel, Blaze Rush.
void btEffectRunBlazeRush(BATTLE_EFFECT_PARM *args)
{
    btEffectRunVolleyWithAction(args, PROJECTILE_VOLLEY_BLAZE_RUSH);
}

// From the user's leap pose, twenty blue bubbles stream at each target, one a
// tick, scattered up and down, each bursting into 40 drops of spray.
//
// Abilities: Hydro Slash.
void btEffectRunHydroSlash(BATTLE_EFFECT_PARM *args)
{
    btEffectRunVolleyWithAction(args, PROJECTILE_VOLLEY_HYDRO_SLASH);
}

// From the user's leap pose, thirty turning ice crystals stream at each target,
// two ticks apart, scattered up and down.
//
// Abilities: Diamond Dust.
void btEffectRunDiamondDust(BATTLE_EFFECT_PARM *args)
{
    btEffectRunVolleyWithAction(args, PROJECTILE_VOLLEY_DIAMOND_DUST);
}

// Thirty white needles stream at each target, one a tick.
//
// Abilities: Beast Needle.
void btEffectRunBeastNeedle(BATTLE_EFFECT_PARM *args)
{
    btEffectRunProjectileVolley(args, PROJECTILE_VOLLEY_BEAST_NEEDLE);
}

// Thirty lime needles stream at each target, one a tick, and lime smoke billows
// where they land.
//
// Abilities: Poison Sting.
void btEffectRunPoisonSting(BATTLE_EFFECT_PARM *args)
{
    btEffectRunProjectileVolley(args, PROJECTILE_VOLLEY_POISON_STING);
}

// Thirty blue needles stream at each target, one a tick, and blue glints flash
// about it where they land.
//
// Abilities: Stun Sting.
void btEffectRunStunSting(BATTLE_EFFECT_PARM *args)
{
    btEffectRunProjectileVolley(args, PROJECTILE_VOLLEY_STUN_STING);
}

// Sixty ice chips stream at each target, one a tick, without knocking it back.
// The Broken Seal plays it for Ice Blessing, whose three ability slots The Lost
// Age calls Ice Breath.
//
// Abilities: Ice Breath, Blue Dragon.
void btEffectRunIceBlessing(BATTLE_EFFECT_PARM *args)
{
    btEffectRunProjectileVolley(args, PROJECTILE_VOLLEY_ICE_BLESSING);
}

// Sixty ice chips stream at each target, one a tick, from the user's breath.
//
// Abilities: Chill Breath.
void btEffectRunChillBreath(BATTLE_EFFECT_PARM *args)
{
    btEffectRunProjectileVolley(args, PROJECTILE_VOLLEY_CHILL_BREATH);
}

// The particle buffer at the map cell buffer: flashes from 0, sparks from 100,
// the smoke trails from 512, the falling-streak particles from 960.
#define PROJECTILE_VOLLEY_PARTICLE_COUNT PARTICLE_POOL_COUNT
#define PROJECTILE_VOLLEY_FIRST_SPARK    100
#define PROJECTILE_VOLLEY_FIRST_TRAIL    512
#define PROJECTILE_VOLLEY_FIRST_STREAK   960
#define PROJECTILE_VOLLEY_STREAKS                                              \
    (PROJECTILE_VOLLEY_PARTICLE_COUNT - PROJECTILE_VOLLEY_FIRST_STREAK)
// The stings' short streak, then what each draws where it lands: Poison Sting's
// smoke, Stun Sting's glints.
#define SHORT_STREAK_WIDTH                       17
#define SHORT_STREAK_HEIGHT                      2
#define PROJECTILE_VOLLEY_STING_HIT_PICTURES     PICTURE_BYTES(SHORT_STREAK)
// Hydro Slash's bubble, BlueBeamSheet's first picture, decoded at the sprite
// sheet's start; its three pictures copied at every second byte after it, which
// nothing draws.
#define PROJECTILE_VOLLEY_HALVED_BUBBLE_PICTURES 4096
#define PROJECTILE_VOLLEY_HALVED_BUBBLE_BYTES                                  \
    ((2 * PICTURE_BYTES(BLUE_BUBBLE) + PICTURE_BYTES(BLUE_LARGE_SPLASH)) / 2)
// A hit's sparks fly at up to 4 pixels a tick each way, as a random -128 to 127
// shifted up; Cutting Edge's at up to 8.
#define PROJECTILE_VOLLEY_SPARK_SPEED_SHIFT 11
#define CUTTING_EDGE_SPARK_SPEED_SHIFT      12

// The volley's comets, its CometSheet resources: Slash, Wind Slash and Sonic
// Slash fire the one their variant picks.
typedef enum PROJECTILE_VOLLEY_COMET
{
    PROJECTILE_VOLLEY_COMET_SLASH,      // CometSheetA
    PROJECTILE_VOLLEY_COMET_WIND_SLASH, // CometSheetB
    PROJECTILE_VOLLEY_COMET_SONIC_SLASH // CometSheetC, also Cutting Edge's
} PROJECTILE_VOLLEY_COMET;

// The second blitter, loaded again for each draw that needs its own.
#define DRAW_ALTERNATE                    (RamHeapSlots->ramCodePaired)

#define PROJECTILE_VOLLEY_STREAK_PICTURES 8192  // wind streaks
#define PROJECTILE_VOLLEY_DJINNI_PICTURE  26048 // the small Mercury Djinni

// The comet's picture, its upper half, which is drawn again flipped for the
// lower.
#define PROJECTILE_VOLLEY_COMET_PICTURES  4096
// The hit flashes turned on their side, after the upright ones.
#define PROJECTILE_VOLLEY_FLASH_TURNED                                         \
    (12 * 10 + 18 * 15 + 24 * 18 + 30 * 22 + 36 * 27 + 39 * 28 + 40 * 30)
// The yellow spark sprite sheet: the small spark first, then the medium one,
// then the large one.
#define PROJECTILE_VOLLEY_SMALL_SPARK_PICTURE_WIDTH   12
#define PROJECTILE_VOLLEY_SMALL_SPARK_PICTURE_HEIGHT  8
#define PROJECTILE_VOLLEY_MEDIUM_SPARK_PICTURE_WIDTH  18
#define PROJECTILE_VOLLEY_MEDIUM_SPARK_PICTURE_HEIGHT 13
#define PROJECTILE_VOLLEY_LARGE_SPARK_PICTURE_WIDTH   29
#define PROJECTILE_VOLLEY_LARGE_SPARK_PICTURE_HEIGHT  23
#define PROJECTILE_VOLLEY_SMALL_SPARK_PICTURE         0
#define PROJECTILE_VOLLEY_MEDIUM_SPARK_PICTURE                                 \
    PICTURE_BYTES(PROJECTILE_VOLLEY_SMALL_SPARK_PICTURE)
#define PROJECTILE_VOLLEY_LARGE_SPARK_PICTURE                                  \
    (PROJECTILE_VOLLEY_MEDIUM_SPARK_PICTURE                                    \
     + PICTURE_BYTES(PROJECTILE_VOLLEY_MEDIUM_SPARK_PICTURE))
// Sleet's, Blizzard's, Ice Blessing's and Chill Breath's ice pellets, and Crazy
// Voice's musical notes, six pictures of ProjectileVolleyImage.
#define PROJECTILE_VOLLEY_PELLET_SIZE 8
#define PROJECTILE_VOLLEY_NOTE_WIDTH  8
#define PROJECTILE_VOLLEY_NOTE_HEIGHT 16
// The comets' width, and the shuriken's six pictures.
#define PROJECTILE_VOLLEY_COMET_WIDTH 32
#define SHURIKEN_WIDTH                32
#define SHURIKEN_HEIGHT               24

// Shots fly from the user to each target and burst into a flash and sparks when
// they pass it. The hit sound plays at most once every 8 ticks.
void btEffectRunProjectileVolley(BATTLE_EFFECT_PARM *args, Sint32 mode)
{
    SCREEN_POINT         screen;
    SCREEN_POINT         world;
    SCREEN_POINT         origin;
    SCREEN_POINT         pos;
    BATTLE_EFFECT_STATE *state;
    void                *canvas;
    Sint32               i;
    Sint32               j;
    Sint32               tick;
    DRAW_RECTANGLE       draw[2];
    BATTLE_CAMERA       *camera;
    Uint8               *sheet;
    Sint32               soundCooldown;
    Sint32               total;
    Sint32               comet;
    Sint32               shots;
    Sint32               steps;
    MOTION_OBJECT       *user;
    Sint32               k;
    // The smoke puffs placed, and later the sparks' speed shift.
    Sint32               trailsOrShift;
    Sint32               x;

    state         = RamHeapSlots->battleEffect;
    canvas        = RamHeapSlots->battleCanvas;
    camera        = RamHeapSlots->cameraState;
    sheet         = RamHeapSlots->battleSheet;
    soundCooldown = 0;
    comet         = args->variant;
    btEffectStartCanvasLayer(BGCNT_PRIORITY(1));
    // With a prelude, a Mercury Djinni appears over the user first.
    if (args->prelude == 1)
#if FIX_POINTER_OUTSIDE_OBJECT
        btEffectRunDjinniEntrance(args,
                                  DJINNI_ENTRANCE(ELEMENT_MERCURY,
                                                  args->side,
                                                  DJINNI_ANCHOR_OVER_USER),
                                  fdScreenPointCoordinates(&screen),
                                  fdScreenPointCoordinates(&world));
#else
        btEffectRunDjinniEntrance(args,
                                  DJINNI_ENTRANCE(ELEMENT_MERCURY,
                                                  args->side,
                                                  DJINNI_ANCHOR_OVER_USER),
                                  (Sint32 *)&screen,
                                  (Sint32 *)&world);
#endif
    REG_BLDALPHA = EFFECT_BLEND_ADD;

    // A 128x128 blitter, mirrored for the other side.
    if (mode == PROJECTILE_VOLLEY_CUTTING_EDGE
        || mode == PROJECTILE_VOLLEY_BLAZE_RUSH
        || mode == PROJECTILE_VOLLEY_HYDRO_SLASH)
    {
        if (args->side == EFFECT_SIDE_PARTY)
            EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE,
                                EFFECT_CLIP_BOUNDS | COMPOSITE_FLIP_X,
                                BLITTER_MAX);
        else
            EFFECT_LOAD_BLITTER(
                HEAP_SLOT_RAM_CODE, EFFECT_CLIP_BOUNDS, BLITTER_MAX);
    }
    else
    {
        if (args->side == EFFECT_SIDE_PARTY)
            EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE,
                                EFFECT_CLIP_BOUNDS | COMPOSITE_FLIP_X,
                                BLITTER_ADDITIVE);
        else
            EFFECT_LOAD_BLITTER(
                HEAP_SLOT_RAM_CODE, EFFECT_CLIP_BOUNDS, BLITTER_ADDITIVE);
    }
    draw[0] = RamHeapSlots->ramCode;

    // The shot pictures.
    btResourceLoadAndDecompress(RESOURCE_YELLOW_GLOW_SHEET, sheet, 0, 0);
    if (mode == PROJECTILE_VOLLEY_SLASH
        || mode == PROJECTILE_VOLLEY_CUTTING_EDGE
        || mode == PROJECTILE_VOLLEY_IMPACT_COMETS)
    {
        if (mode == PROJECTILE_VOLLEY_CUTTING_EDGE)
            comet = PROJECTILE_VOLLEY_COMET_SONIC_SLASH;
        if (mode == PROJECTILE_VOLLEY_IMPACT_COMETS)
            comet = PROJECTILE_VOLLEY_COMET_SLASH;
        if (comet == PROJECTILE_VOLLEY_COMET_SLASH)
            btResourceLoadAndDecompress(RESOURCE_COMET_SHEET_A,
                                        state->sheet
                                            + PROJECTILE_VOLLEY_COMET_PICTURES,
                                        1,
                                        1);
        else if (comet == PROJECTILE_VOLLEY_COMET_WIND_SLASH)
            btResourceLoadAndDecompress(RESOURCE_COMET_SHEET_B,
                                        state->sheet
                                            + PROJECTILE_VOLLEY_COMET_PICTURES,
                                        1,
                                        1);
        else
            btResourceLoadAndDecompress(RESOURCE_COMET_SHEET_C,
                                        state->sheet
                                            + PROJECTILE_VOLLEY_COMET_PICTURES,
                                        1,
                                        1);
        if (mode == PROJECTILE_VOLLEY_CUTTING_EDGE)
        {
            LOAD_BG_PALETTE(RESOURCE_ICE_BLOCK_SHEET);
        }
        btResourceLoadAndDecompress(RESOURCE_WIND_STREAK_SHEET,
                                    state->sheet
                                        + PROJECTILE_VOLLEY_STREAK_PICTURES,
                                    1,
                                    0);
        if (mode == PROJECTILE_VOLLEY_CUTTING_EDGE)
        {
            LOAD_BG_PALETTE(RESOURCE_ICE_BLOCK_SHEET);
        }
        EFFECT_SET_TRANSFER(
            state, CANVAS_COPY_AND_FADE, CANVAS_FADE_THREE_QUARTERS);
    }
    else if (mode >= PROJECTILE_VOLLEY_BEAST_NEEDLE
             && mode <= PROJECTILE_VOLLEY_STUN_STING)
    {
        // DEAD: eight bytes of level 60 that the streak's picture, decoded over
        // them next, replaces; the ROM keeps the loop.
        for (i = 0; i != 8; i++)
            state->sheet[i] = 60;
        btResourceLoadAndDecompress(
            RESOURCE_SHORT_STREAK_PICTURE, state->sheet, 1, 1);
        EFFECT_SET_TRANSFER(state, CANVAS_COPY_AND_CLEAR, 0);
        if (mode == PROJECTILE_VOLLEY_BEAST_NEEDLE)
        {
            REG_BLDCNT = 0;
        }
        else if (mode == PROJECTILE_VOLLEY_POISON_STING)
        {
            slWordsCopyEntry((void *)BG_PLTT,
                             slResourceGetTableEntry(RESOURCE_LIME_PALETTE),
                             SHEET_PALETTE_BYTES);
            btResourceLoadAndDecompress(
                RESOURCE_SMOKE_SHEET,
                state->sheet + PROJECTILE_VOLLEY_STING_HIT_PICTURES,
                1,
                0);
        }
        else
        {
            slWordsCopyEntry(
                (void *)BG_PLTT,
                slResourceGetTableEntry(RESOURCE_WATER_SPRAY_SHEET),
                SHEET_PALETTE_BYTES);
            btResourceLoadAndDecompress(
                RESOURCE_TORNADO_SHEET,
                state->sheet + PROJECTILE_VOLLEY_STING_HIT_PICTURES,
                1,
                0);
        }
    }
    else if (mode == PROJECTILE_VOLLEY_SHURIKEN)
    {
        btResourceLoadAndDecompress(
            RESOURCE_SHURIKEN_SHEET, state->sheet, 1, 1);
        REG_BLDCNT = 0;
        EFFECT_SET_TRANSFER(state, CANVAS_COPY_AND_CLEAR, 0);
    }
    else if (mode == PROJECTILE_VOLLEY_CRAZY_VOICE)
    {
        slWordsCopyEntry((void *)BG_PLTT,
                         slResourceGetTableEntry(RESOURCE_COMET_SHEET_A),
                         SHEET_PALETTE_BYTES);
        btResourceLoadAndDecompress(
            RESOURCE_PROJECTILE_VOLLEY_IMAGE, state->sheet, 0, 0);
        EFFECT_SET_TRANSFER(state, CANVAS_COPY_AND_FADE, CANVAS_FADE_HALF);
    }
    else if (mode == PROJECTILE_VOLLEY_WING_FLUTTER
             || mode == PROJECTILE_VOLLEY_WING_BEAT
             || mode == PROJECTILE_VOLLEY_WING_STROKE)
    {
        btResourceLoadAndDecompress(
            RESOURCE_YELLOW_SPARK_SHEET, state->sheet, 1, 1);
        EFFECT_SET_TRANSFER(state, CANVAS_COPY_AND_FADE, CANVAS_FADE_HALF);
    }
    else if (mode == PROJECTILE_VOLLEY_HEAT_WAVE
             || mode == PROJECTILE_VOLLEY_BLAZE_RUSH)
    {
        btResourceLoadAndDecompress(
            RESOURCE_FIREBALL_SHEET, state->sheet, 1, 1);
        EFFECT_SET_TRANSFER(state, CANVAS_COPY_AND_FADE, CANVAS_FADE_HALF);
    }
    else if (mode == PROJECTILE_VOLLEY_DIAMOND_DUST)
    {
        btResourceLoadAndDecompress(RESOURCE_CRYSTAL_SHEET, state->sheet, 1, 1);
        EFFECT_SET_TRANSFER(state, CANVAS_COPY_AND_CLEAR, 0);
    }
    else if (mode == PROJECTILE_VOLLEY_HYDRO_SLASH)
    {
        Uint8 *bubble;

        btResourceLoadAndDecompress(
            RESOURCE_BLUE_BEAM_SHEET, bubble = state->sheet, 1, 1);
        // DEAD: the pictures narrowed to every second byte, which nothing
        // draws; the ROM keeps the loop.
        for (i = 0; i != PROJECTILE_VOLLEY_HALVED_BUBBLE_BYTES; i++)
        {
            state->sheet[PROJECTILE_VOLLEY_HALVED_BUBBLE_PICTURES + i] =
                *bubble;
            bubble += 2;
        }
        EFFECT_SET_TRANSFER(state, CANVAS_COPY_AND_FADE, CANVAS_FADE_HALF);
    }
    else
    {
        btResourceLoadAndDecompress(
            RESOURCE_ICE_CHIP_SHEET, state->sheet, 1, 1);
        btResourceLoadAndDecompress(RESOURCE_MERCURY_DJINN_SMALL_SHEET,
                                    state->sheet
                                        + PROJECTILE_VOLLEY_DJINNI_PICTURE,
                                    1,
                                    0);
        EFFECT_SET_TRANSFER(state, CANVAS_COPY_AND_FADE, CANVAS_FADE_HALF);
    }
    slSetEvent(btEffectTransferCanvas, EVENT_PASS_VBLANK);

    // Where each shot starts and how fast it flies.
    user  = btObjectGetStub(args->user)->object;
    shots = ProjectileVolleyModes[mode][PROJECTILE_VOLLEY_SHOTS];
    steps = ProjectileVolleyModes[mode][PROJECTILE_VOLLEY_STEPS];
    {
        Sint32 stagger = ProjectileVolleyModes[mode][PROJECTILE_VOLLEY_STAGGER];
        Sint32 delay   = ProjectileVolleyModes[mode][PROJECTILE_VOLLEY_DELAY];
        Sint32 height  = btUnitGetEffectHeightStub(args->user);

        // Too many shots for the particles: only the first target is shot at.
        if (shots * args->targetCount >= (Sint32)ARRAY_COUNT(state->particles))
            args->targetCount = 1;

        for (i = 0; i != args->targetCount; i++)
        {
            MOTION_OBJECT *target = btObjectGetStub(args->targets[i])->object;
            Sint32 targetHeight   = btUnitGetEffectHeightStub(args->targets[i]);

            for (j = 0; j != shots; j++)
            {
                PARTICLE *shot = &state->particles[i * shots + j];

                if (mode >= PROJECTILE_VOLLEY_BLAZE_RUSH
                    && mode <= PROJECTILE_VOLLEY_DIAMOND_DUST)
                    shot->x = user->x * 2;
                else
                    shot->x = user->x;
                if (mode == PROJECTILE_VOLLEY_SLEET)
                    shot->y = user->y + toFIXED(slRandom() & 15) + toFIXED(58);
                else if (mode == PROJECTILE_VOLLEY_ICE_BLESSING)
                    shot->y = user->y + height / 2;
                else if (mode == PROJECTILE_VOLLEY_CHILL_BREATH)
                    shot->y = user->y + toFIXED(50);
                else if (mode == PROJECTILE_VOLLEY_HEAT_WAVE)
                    shot->y = user->y + height / 2;
                else if (mode >= PROJECTILE_VOLLEY_BLAZE_RUSH
                         && mode <= PROJECTILE_VOLLEY_DIAMOND_DUST)
                    shot->y =
                        user->y + height / 2 + toFIXED(slRandom() % 80 - 16);
                else if (mode == PROJECTILE_VOLLEY_BLIZZARD)
                    shot->y =
                        user->y + height / 2 + toFIXED(16 - (slRandom() & 31));
                else if (mode == PROJECTILE_VOLLEY_WING_FLUTTER
                         || mode == PROJECTILE_VOLLEY_WING_BEAT)
                    shot->y =
                        user->y + height / 2 + toFIXED(16 - (slRandom() & 31));
                else if (mode == PROJECTILE_VOLLEY_WING_STROKE)
                    shot->y =
                        user->y + height / 2 + toFIXED(32 - (slRandom() & 63));
                else if (mode == PROJECTILE_VOLLEY_CUTTING_EDGE)
                    shot->y = user->y + height / 2;
                else if (mode >= PROJECTILE_VOLLEY_BEAST_NEEDLE
                         && mode <= PROJECTILE_VOLLEY_STUN_STING)
                    shot->y = user->y + toFIXED(slRandom() % 24);
                else
                    shot->y = user->y + height;
                shot->z         = user->z;
                shot->velocityX = (target->x - shot->x) / steps;
                shot->velocityZ = (target->z - shot->z) / steps;
                if (mode == PROJECTILE_VOLLEY_SLEET)
                {
                    shot->velocityY =
                        (Sint32)(target->y + toFIXED(slRandom() & 63) - shot->y
                                 - toFIXED(12))
                        / steps;
                }
                else if (mode == PROJECTILE_VOLLEY_IMPACT_COMETS)
                {
                    shot->velocityY =
                        (Sint32)(target->y + toFIXED(slRandom() & 7) - shot->y
                                 + toFIXED(22))
                        / steps;
                }
                else if (mode == PROJECTILE_VOLLEY_DIAMOND_DUST)
                {
                    shot->velocityY =
                        (Sint32)(target->y + toFIXED(64 - (slRandom() & 63))
                                 - shot->y)
                        / steps;
                }
                else if (mode == PROJECTILE_VOLLEY_BLIZZARD)
                {
                    shot->velocityY =
                        (Sint32)(target->y + toFIXED(64 - (slRandom() & 63))
                                 - shot->y)
                        / steps;
                }
                else if (mode >= PROJECTILE_VOLLEY_BEAST_NEEDLE
                         && mode <= PROJECTILE_VOLLEY_STUN_STING)
                {
                    shot->velocityY = shot->y / 32;
                }
                else if (mode == PROJECTILE_VOLLEY_ICE_BLESSING)
                {
                    // These start two steps along their flight.
                    shot->velocityY =
                        (Sint32)(target->y + toFIXED(slRandom() & 31) - shot->y
                                 + toFIXED(4))
                        / steps;
                    shot->x += shot->velocityX * 2;
                    shot->y += shot->velocityY * 2;
                    shot->z += shot->velocityZ * 2;
                }
                else if (mode == PROJECTILE_VOLLEY_CHILL_BREATH)
                {
                    shot->velocityY =
                        (Sint32)(target->y + toFIXED(slRandom() & 31) - shot->y
                                 + toFIXED(4))
                        / steps;
                    shot->x += shot->velocityX * 2;
                    shot->y += shot->velocityY * 2;
                    shot->z += shot->velocityZ * 2;
                }
                else if (mode == PROJECTILE_VOLLEY_WING_FLUTTER
                         || mode == PROJECTILE_VOLLEY_WING_BEAT
                         || mode == PROJECTILE_VOLLEY_WING_STROKE
                         || mode == PROJECTILE_VOLLEY_CUTTING_EDGE
                         || mode == PROJECTILE_VOLLEY_BLAZE_RUSH)
                {
                    shot->velocityY = 0;
                }
                else if (mode == PROJECTILE_VOLLEY_HEAT_WAVE)
                {
                    shot->velocityY =
                        (Sint32)(target->y + targetHeight / 2
                                 + toFIXED(slRandom() & 15) - shot->y)
                        / steps;
                }
                else
                {
                    shot->velocityY =
                        (Sint32)(target->y + targetHeight
                                 - toFIXED(slRandom() & 15) - shot->y)
                        / steps;
                }
                shot->variant = 0;
            }
        }
        for (i = 0; i != PROJECTILE_VOLLEY_PARTICLE_COUNT; i++)
            PARTICLES[i].variant = 0;

        // The falling-streak particles start on the first target, held.
        btEffectPosProjectBattler(args->targets[0], &origin);
        for (i = 0; i != PROJECTILE_VOLLEY_STREAKS; i++)
        {
            PARTICLE *p = &PARTICLES[PROJECTILE_VOLLEY_FIRST_STREAK + i];

            SET_POSITION(p, toFIXED(origin.x / 2), toFIXED(80), 0);
            p->velocityX = ((slRandom() & 255) - 128) << 9;
            p->velocityY = ((slRandom() & 255) - 128) << 9;
            p->velocityZ = 0;
            p->variant   = -1;
        }

        if (mode == PROJECTILE_VOLLEY_HEAT_WAVE
            || mode == PROJECTILE_VOLLEY_SLEET)
            total = (args->targetCount - 1) * delay + shots * stagger + 52;
        else if (mode == PROJECTILE_VOLLEY_CRAZY_VOICE
                 || mode == PROJECTILE_VOLLEY_BLAZE_RUSH
                 || mode == PROJECTILE_VOLLEY_HYDRO_SLASH
                 || mode == PROJECTILE_VOLLEY_DIAMOND_DUST
                 || mode == PROJECTILE_VOLLEY_POISON_STING)
            total = (args->targetCount - 1) * delay + shots * stagger + 48;
        else
            total = (args->targetCount - 1) * delay + shots * stagger + 32;

        // Each tick: the sounds, the Djinni, the shots and their impacts, then
        // the flashes, sparks, smoke and streaks.
        for (tick = 0; tick != total; tick++)
        {
            Sint32 index;

            if (soundCooldown > 0)
                soundCooldown--;
            if (mode == PROJECTILE_VOLLEY_HEAT_WAVE
                || mode == PROJECTILE_VOLLEY_BLAZE_RUSH
                || mode == PROJECTILE_VOLLEY_HYDRO_SLASH
                || mode == PROJECTILE_VOLLEY_DIAMOND_DUST)
            {
                if (tick == 4)
                    slSoundPlayStub(SE_WHOOSH);
                if (tick == 32)
                    EFFECT_SHOW_DAMAGE(SE_HEAVY_IMPACT);
            }
            else if (mode == PROJECTILE_VOLLEY_CRAZY_VOICE)
            {
                if (tick == 32)
                    EFFECT_SHOW_DAMAGE(SE_IMPACT);
            }
            else if (mode == PROJECTILE_VOLLEY_SLEET)
            {
                if (tick == 48)
                    EFFECT_SHOW_DAMAGE(SE_IMPACT);
            }
            else if (mode != PROJECTILE_VOLLEY_CUTTING_EDGE)
            {
                if (tick == 16)
                    EFFECT_SHOW_DAMAGE(SE_IMPACT);
            }

            // The prelude's small Mercury Djinni circles, then from tick 70
            // flies off upwards.
            if (args->prelude == 1)
            {
                Sint32 djinniX = FIXEDtoINT(-slSin(tick * (TRIG_TURN / 32)) * 4)
                               + screen.x / 2 - SMALL_DJINNI_WIDTH / 2;
                Sint32 djinniY = FIXEDtoINT(slCos(tick * (TRIG_TURN / 32)) * 2)
                               + screen.y - 24;

                if (tick > 69)
                    djinniY = djinniY - tick * 2 + 138;
                if (args->side == EFFECT_SIDE_PARTY)
                    EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE_PAIRED,
                                        EFFECT_CLIP_BOUNDS | COMPOSITE_FLIP_X,
                                        BLITTER_ADDITIVE);
                else
                    EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE_PAIRED,
                                        EFFECT_CLIP_BOUNDS,
                                        BLITTER_ADDITIVE);
                draw[1] = DRAW_ALTERNATE;
                // Drawn twice over its first four ticks, it flashes in at twice
                // its brightness.
                if (tick <= 3)
                    draw[1](canvas,
                            state->sheet + PROJECTILE_VOLLEY_DJINNI_PICTURE,
                            djinniX,
                            djinniY,
                            SMALL_DJINNI_WIDTH,
                            SMALL_DJINNI_HEIGHT);
                draw[1](canvas,
                        state->sheet + PROJECTILE_VOLLEY_DJINNI_PICTURE,
                        djinniX,
                        djinniY,
                        SMALL_DJINNI_WIDTH,
                        SMALL_DJINNI_HEIGHT);
                slHeapSlotRelease(HEAP_SLOT_RAM_CODE_PAIRED);
            }

            // The shots.
            slInitMatrix();
            slLookAtLoad(camera->eye, camera->focus);
            index = 0;
            for (i = 0; i != args->targetCount; i++)
            {
                MOTION_OBJECT *target =
                    btObjectGetStub(args->targets[i])->object;

                for (j = 0; j != shots; j++, index++)
                {
                    PARTICLE *shot;
                    Sint32    targetDelay = i * delay;

                    if (j * stagger + targetDelay >= tick)
                        continue;
                    shot = &state->particles[i * shots + j];
                    if (mode >= PROJECTILE_VOLLEY_BEAST_NEEDLE
                        && mode <= PROJECTILE_VOLLEY_STUN_STING
                        && shot->variant == 1)
                        continue;

                    // The screen position (the canvas is half as wide).
                    btEffectPosProjectPoint((Sint32 *)shot, &pos);
                    pos.x   >>= 1;
                    shot->x  += shot->velocityX;
                    shot->y  += shot->velocityY;
                    shot->z  += shot->velocityZ;
                    if (mode == PROJECTILE_VOLLEY_HEAT_WAVE
                        || mode == PROJECTILE_VOLLEY_BLAZE_RUSH)
                    {
                        // Two puffs of smoke behind the fireball.
                        trailsOrShift = 0;
                        for (k = PROJECTILE_VOLLEY_FIRST_TRAIL;
                             k != PROJECTILE_VOLLEY_FIRST_STREAK;
                             k++)
                        {
                            PARTICLE *p = &PARTICLES[k];

                            if (p->variant == 0)
                            {
                                p->x         = toFIXED(pos.x);
                                p->y         = toFIXED(pos.y);
                                p->velocityX = ((slRandom() & 255) - 128) << 11;
                                p->velocityY = ((slRandom() & 255) - 128) << 11;
                                p->variant   = (slRandom() & 7) + 32;
                                trailsOrShift++;
                                if (trailsOrShift == 2)
                                    break;
                            }
                        }
                    }
                    if (shot->variant == 0)
                    {
                        Sint32 hit;

                        // The shot hits when it passes the target's x on its
                        // side.
                        x = shot->x;
                        if (target->x < 0)
                        {
                            hit = x < 0;
                            // FAKEMATCH(dead): the twin's cancelling updates
                            // * under a test that does nothing.
                            if (target)
                            {
                                hit ^= x;
                                hit ^= x;
                            }
                            if (!hit)
                                goto draw_shot;
                        }
                        else
                        {
                            hit = x >= 0;
                            // FAKEMATCH(dead): the same for the other side.
                            if (target)
                            {
                                hit ^= x;
                                hit ^= x;
                            }
                            if (!hit)
                                goto draw_shot;
                        }
                        if (ABS(x) >= ABS(target->x))
                        {
                            Sint32    spawned = 0;
                            PARTICLE *flash   = &PARTICLES[index];

                            shot->variant     = 1;
                            if (mode == PROJECTILE_VOLLEY_CUTTING_EDGE)
                            {
                                EFFECT_SHOW_DAMAGE(SE_HEAVY_IMPACT);
                            }
                            else if (mode != PROJECTILE_VOLLEY_HEAT_WAVE
                                     && mode != PROJECTILE_VOLLEY_BLAZE_RUSH
                                     && mode != PROJECTILE_VOLLEY_HYDRO_SLASH
                                     && mode != PROJECTILE_VOLLEY_DIAMOND_DUST
                                     && soundCooldown == 0)
                            {
                                soundCooldown = 8;
                                slSoundPlayStub(SE_WATER);
                            }
                            if (mode == PROJECTILE_VOLLEY_CRAZY_VOICE)
                            {
                                // The note bounces off.
                                Sint32 kick = ((slRandom() & 31) + 32) << 12;

                                if (slRandom() & 1)
                                    shot->velocityY += kick;
                                else
                                    shot->velocityY -= kick;
                                shot->velocityX = -shot->velocityX;
                            }
                            flash->variant = 1;
                            SET_POSITION(flash, pos.x, pos.y, 0);
                            if (mode != PROJECTILE_VOLLEY_SLEET)
                                state->shakeFrame = 2;
                            btEffectTintBattler(args->targets[i],
                                                SPRITE_COLOR_WHITE,
                                                POSE_DAMAGE,
                                                i,
                                                8);
                            if (mode != PROJECTILE_VOLLEY_SLEET
                                && mode != PROJECTILE_VOLLEY_BLIZZARD
                                && mode != PROJECTILE_VOLLEY_ICE_BLESSING
                                && mode != PROJECTILE_VOLLEY_CHILL_BREATH
                                && mode != PROJECTILE_VOLLEY_DIAMOND_DUST
                                && mode != PROJECTILE_VOLLEY_BEAST_NEEDLE
                                && mode != PROJECTILE_VOLLEY_POISON_STING
                                && mode != PROJECTILE_VOLLEY_STUN_STING)
                            {
                                if (mode == PROJECTILE_VOLLEY_CUTTING_EDGE)
                                    btMotionApplyKnockbackStub(args->targets[i],
                                                               KNOCKBACK_HURL);
                                else
                                    btMotionApplyKnockbackStub(args->targets[i],
                                                               KNOCKBACK_SKID);
                            }
                            if (mode == PROJECTILE_VOLLEY_POISON_STING
                                || mode == PROJECTILE_VOLLEY_STUN_STING)
                            {
                                // The streak lets its particle loose.
                                Sint32 n;
                                // FAKEMATCH(temporary): held stands for the 0
                                // * stored.
                                Sint32 held;

                                // DEAD: a loop that runs once, for the one
                                // streak; the ROM keeps its counter, its test
                                // against 1 and its branch back.
                                for (n = 0, held = 0; n != 1; n++)
                                {
                                    // FAKEMATCH(dead): updates of held that
                                    // * cancel out.
                                    held ^= n;
                                    held ^= n;
                                    PARTICLES[PROJECTILE_VOLLEY_FIRST_STREAK + j
                                              + n]
                                        .variant = held;
                                }
                            }
                            else if (mode != PROJECTILE_VOLLEY_BEAST_NEEDLE)
                            {
                                // Sparks fly from the hit.
                                trailsOrShift =
                                    mode == PROJECTILE_VOLLEY_CUTTING_EDGE
                                        ? CUTTING_EDGE_SPARK_SPEED_SHIFT
                                        : PROJECTILE_VOLLEY_SPARK_SPEED_SHIFT;
                                for (k = PROJECTILE_VOLLEY_FIRST_SPARK;
                                     k != PROJECTILE_VOLLEY_FIRST_TRAIL;
                                     k++)
                                {
                                    PARTICLE *p = &PARTICLES[k];

                                    if (p->variant == 0)
                                    {
                                        p->x = toFIXED(pos.x);
                                        p->y = toFIXED(pos.y);
                                        p->velocityX =
                                            ((slRandom() & 255) - 128)
                                            << trailsOrShift;
                                        p->velocityY =
                                            ((slRandom() & 255) - 128)
                                            << trailsOrShift;
                                        p->variant = (slRandom() & 7) + 16;
                                        spawned++;
                                        if (spawned
                                            == ProjectileVolleyModes
                                                [mode]
                                                [PROJECTILE_VOLLEY_SPARKS])
                                            break;
                                    }
                                }
                            }
                        }
                    }
                draw_shot:
                    if (mode == PROJECTILE_VOLLEY_SLASH
                        || mode == PROJECTILE_VOLLEY_CUTTING_EDGE
                        || mode == PROJECTILE_VOLLEY_IMPACT_COMETS)
                    {
                        // Only the comet's upper half is drawn; the lower half
                        // is the same picture flipped.
                        if (args->side == EFFECT_SIDE_PARTY)
                            EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE_PAIRED,
                                                EFFECT_CLIP_BOUNDS
                                                    | COMPOSITE_FLIP_X,
                                                BLITTER_MAX);
                        else
                            EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE_PAIRED,
                                                EFFECT_CLIP_BOUNDS,
                                                BLITTER_MAX);
                        DRAW_ALTERNATE(
                            canvas,
                            state->sheet + PROJECTILE_VOLLEY_COMET_PICTURES,
                            pos.x - PROJECTILE_VOLLEY_COMET_WIDTH / 2,
                            pos.y - ProjectileVolleyCometHeights[comet],
                            PROJECTILE_VOLLEY_COMET_WIDTH,
                            ProjectileVolleyCometHeights[comet]);
                        slHeapSlotRelease(HEAP_SLOT_RAM_CODE_PAIRED);
                        if (args->side == EFFECT_SIDE_PARTY)
                            EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE_PAIRED,
                                                EFFECT_CLIP_BOUNDS
                                                    | COMPOSITE_FLIP,
                                                BLITTER_MAX);
                        else
                            EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE_PAIRED,
                                                EFFECT_CLIP_BOUNDS
                                                    | COMPOSITE_FLIP_Y,
                                                BLITTER_MAX);
                        DRAW_ALTERNATE(
                            canvas,
                            state->sheet + PROJECTILE_VOLLEY_COMET_PICTURES,
                            pos.x - PROJECTILE_VOLLEY_COMET_WIDTH / 2,
                            pos.y,
                            PROJECTILE_VOLLEY_COMET_WIDTH,
                            ProjectileVolleyCometHeights[comet]);
                        slHeapSlotRelease(HEAP_SLOT_RAM_CODE_PAIRED);
                    }
                    else if (mode == PROJECTILE_VOLLEY_SHURIKEN)
                    {
                        if (ABS(shot->x) <= ABS(target->x))
                            draw[0](canvas,
                                    state->sheet
                                        + tick % 6 * PICTURE_BYTES(SHURIKEN),
                                    pos.x - SHURIKEN_WIDTH / 2,
                                    pos.y - SHURIKEN_HEIGHT / 2,
                                    SHURIKEN_WIDTH,
                                    SHURIKEN_HEIGHT);
                    }
                    else if (mode == PROJECTILE_VOLLEY_SLEET
                             || mode == PROJECTILE_VOLLEY_BLIZZARD
                             || mode == PROJECTILE_VOLLEY_ICE_BLESSING
                             || mode == PROJECTILE_VOLLEY_CHILL_BREATH)
                    {
                        draw[0](canvas,
                                state->sheet
                                    + ProjectileVolleyPelletPictures[j & 3],
                                pos.x - PROJECTILE_VOLLEY_PELLET_SIZE / 2,
                                pos.y - PROJECTILE_VOLLEY_PELLET_SIZE / 2,
                                PROJECTILE_VOLLEY_PELLET_SIZE,
                                PROJECTILE_VOLLEY_PELLET_SIZE);
                    }
                    else if (mode == PROJECTILE_VOLLEY_CRAZY_VOICE)
                    {
                        draw[0](
                            canvas,
                            state->sheet
                                + j % 6 * PICTURE_BYTES(PROJECTILE_VOLLEY_NOTE),
                            pos.x - PROJECTILE_VOLLEY_NOTE_WIDTH / 2,
                            pos.y - PROJECTILE_VOLLEY_NOTE_HEIGHT / 2,
                            PROJECTILE_VOLLEY_NOTE_WIDTH,
                            PROJECTILE_VOLLEY_NOTE_HEIGHT);
                    }
                    else if (mode == PROJECTILE_VOLLEY_WING_FLUTTER)
                    {
                        EFFECT_DRAW_PICTURE(
                            draw[0],
                            canvas,
                            state->sheet,
                            PROJECTILE_VOLLEY_MEDIUM_SPARK_PICTURE,
                            pos.x
                                - PROJECTILE_VOLLEY_MEDIUM_SPARK_PICTURE_WIDTH
                                      / 2,
                            pos.y
                                - (PROJECTILE_VOLLEY_MEDIUM_SPARK_PICTURE_HEIGHT
                                   + 1)
                                      / 2);
                    }
                    else if (mode == PROJECTILE_VOLLEY_WING_BEAT)
                    {
                        EFFECT_DRAW_PICTURE(
                            draw[0],
                            canvas,
                            state->sheet,
                            PROJECTILE_VOLLEY_SMALL_SPARK_PICTURE,
                            pos.x
                                - PROJECTILE_VOLLEY_SMALL_SPARK_PICTURE_WIDTH
                                      / 2,
                            pos.y
                                - PROJECTILE_VOLLEY_SMALL_SPARK_PICTURE_HEIGHT
                                      / 2);
                    }
                    else if (mode >= PROJECTILE_VOLLEY_BEAST_NEEDLE
                             && mode <= PROJECTILE_VOLLEY_STUN_STING)
                    {
                        draw[0](canvas,
                                state->sheet,
                                pos.x - SHORT_STREAK_WIDTH / 2,
                                pos.y - SHORT_STREAK_HEIGHT / 2,
                                SHORT_STREAK_WIDTH,
                                SHORT_STREAK_HEIGHT);
                    }
                    else if (mode == PROJECTILE_VOLLEY_HYDRO_SLASH)
                    {
                        draw[0](canvas,
                                state->sheet,
                                pos.x - BLUE_BUBBLE_WIDTH / 2,
                                pos.y - BLUE_BUBBLE_HEIGHT / 2,
                                BLUE_BUBBLE_WIDTH,
                                BLUE_BUBBLE_HEIGHT);
                    }
                    else if (mode == PROJECTILE_VOLLEY_DIAMOND_DUST)
                    {
                        // Five crystals, each turning through three pictures.
                        Sint32 shard = (i * shots + j) % 5 * 3 + tick / 4 % 3;
                        Uint32 width;
                        Uint32 height;
                        Uint8 *picture = state->sheet
                                       + PrismShardPictures[shard]
                                       + PICTURE_BYTES(CRYSTAL);
                        Sint32 left;
                        Sint32 top;

                        width  = PrismShardWidths[shard];
                        left   = pos.x - (width >> 1);
                        height = PrismShardHeights[shard];
                        top    = pos.y - (height >> 1);
                        draw[0](canvas, picture, left, top, width, height);
                    }
                    else if (mode == PROJECTILE_VOLLEY_WING_STROKE)
                    {
                        EFFECT_DRAW_PICTURE(
                            draw[0],
                            canvas,
                            state->sheet,
                            PROJECTILE_VOLLEY_LARGE_SPARK_PICTURE,
                            pos.x
                                - (PROJECTILE_VOLLEY_LARGE_SPARK_PICTURE_WIDTH
                                   + 1)
                                      / 2,
                            pos.y
                                - (PROJECTILE_VOLLEY_LARGE_SPARK_PICTURE_HEIGHT
                                   + 1)
                                      / 2);
                    }
                    else
                    {
                        draw[0](canvas,
                                state->sheet,
                                pos.x - FLAMEBALL_WIDTH / 2,
                                pos.y - FLAMEBALL_HEIGHT / 2,
                                FLAMEBALL_WIDTH,
                                FLAMEBALL_HEIGHT);
                    }
                }
            }

            // The comets' flashes, 12 ticks: half the picture, then the same
            // half flipped (odd flashes use the picture turned on its side).
            if (mode == PROJECTILE_VOLLEY_SLASH
                || mode == PROJECTILE_VOLLEY_CUTTING_EDGE
                || mode == PROJECTILE_VOLLEY_IMPACT_COMETS)
            {
                for (i = 0; i != args->targetCount * shots; i++)
                {
                    PARTICLE *flash = &PARTICLES[i];

                    if (flash->variant == 1)
                    {
                        Sint32 step = flash->z / 2;
                        Sint32 flags;

                        if (!(i & 1))
                        {
                            flags = EFFECT_CLIP_BOUNDS;
                            EFFECT_LOAD_BLITTER(
                                HEAP_SLOT_RAM_CODE_PAIRED, flags, BLITTER_MAX);
                            DRAW_ALTERNATE(
                                canvas,
                                state->sheet
                                    + ProjectileVolleyFlashPictures[step],
                                flash->x - ProjectileVolleyFlashWidths[step],
                                flash->y - ProjectileVolleyFlashRises[step],
                                ProjectileVolleyFlashWidths[step],
                                ProjectileVolleyFlashHeights[step]);
                            slHeapSlotRelease(HEAP_SLOT_RAM_CODE_PAIRED);
                            flags = EFFECT_CLIP_BOUNDS | COMPOSITE_FLIP;
                            EFFECT_LOAD_BLITTER(
                                HEAP_SLOT_RAM_CODE_PAIRED, flags, BLITTER_MAX);
                            DRAW_ALTERNATE(
                                canvas,
                                state->sheet
                                    + ProjectileVolleyFlashPictures[step],
                                flash->x,
                                flash->y + ProjectileVolleyFlashSteps[step]
                                    - ProjectileVolleyFlashRises[step],
                                ProjectileVolleyFlashWidths[step],
                                ProjectileVolleyFlashHeights[step]);
                            slHeapSlotRelease(HEAP_SLOT_RAM_CODE_PAIRED);
                        }
                        else
                        {
                            flags = EFFECT_CLIP_BOUNDS;
                            EFFECT_LOAD_BLITTER(
                                HEAP_SLOT_RAM_CODE_PAIRED, flags, BLITTER_MAX);
                            DRAW_ALTERNATE(
                                canvas,
                                state->sheet
                                    + ProjectileVolleyFlashPictures[step]
                                    + PROJECTILE_VOLLEY_FLASH_TURNED,
                                flash->x - ProjectileVolleyFlashRises[step],
                                flash->y - ProjectileVolleyFlashWidths[step],
                                ProjectileVolleyFlashHeights[step],
                                ProjectileVolleyFlashWidths[step]);
                            slHeapSlotRelease(HEAP_SLOT_RAM_CODE_PAIRED);
                            flags = EFFECT_CLIP_BOUNDS | COMPOSITE_FLIP;
                            EFFECT_LOAD_BLITTER(
                                HEAP_SLOT_RAM_CODE_PAIRED, flags, BLITTER_MAX);
                            DRAW_ALTERNATE(
                                canvas,
                                state->sheet
                                    + ProjectileVolleyFlashPictures[step]
                                    + PROJECTILE_VOLLEY_FLASH_TURNED,
                                flash->x + ProjectileVolleyFlashSteps[step]
                                    - ProjectileVolleyFlashRises[step],
                                flash->y,
                                ProjectileVolleyFlashHeights[step],
                                ProjectileVolleyFlashWidths[step]);
                            slHeapSlotRelease(HEAP_SLOT_RAM_CODE_PAIRED);
                        }
                        flash->z++;
                        if (flash->z == 12)
                            flash->variant = 0;
                    }
                }
            }

            // Sparks fall and bounce at y = 112; Hydro Slash's spray falls
            // faster.
            for (i = PROJECTILE_VOLLEY_FIRST_SPARK;
                 i != PROJECTILE_VOLLEY_FIRST_TRAIL;
                 i++)
            {
                PARTICLE *p = &PARTICLES[i];

                if (p->variant > 0)
                {
                    Sint32 size = (p->variant >> 3) + 1;

                    EFFECT_DRAW_MOTE(draw[0],
                                     canvas,
                                     sheet,
                                     FIXED_INTEGER_PART(p->x),
                                     FIXED_INTEGER_PART(p->y),
                                     size);
                    if (mode == PROJECTILE_VOLLEY_HYDRO_SLASH)
                        btParticleAdvanceWithGravity2D(p, 60, toFIXED(1) / 4);
                    else
                        btParticleAdvanceWithGravity2D(p, 60, toFIXED(1) / 16);
                    if (p->y > toFIXED(112))
                        p->velocityY = -p->velocityY / 2;
                    p->variant--;
                }
            }

            // Smoke rises.
            for (i = PROJECTILE_VOLLEY_FIRST_TRAIL;
                 i != PROJECTILE_VOLLEY_FIRST_STREAK;
                 i++)
            {
                PARTICLE *p = &PARTICLES[i];

                if (p->variant > 0)
                {
                    Sint32 size = (p->variant >> 4) + 1;

                    EFFECT_DRAW_MOTE(draw[0],
                                     canvas,
                                     sheet,
                                     FIXED_INTEGER_PART(p->x),
                                     FIXED_INTEGER_PART(p->y),
                                     size);
                    btParticleAdvanceWithGravity2D(p, 60, -toFIXED(1) / 4);
                    p->variant--;
                }
            }

            if (mode == PROJECTILE_VOLLEY_POISON_STING)
            {
                // Smoke billows up where each streak landed: six pictures, four
                // ticks each.
                for (i = 0; i != PROJECTILE_VOLLEY_STREAKS; i++)
                {
                    PARTICLE *p =
                        &PARTICLES[PROJECTILE_VOLLEY_FIRST_STREAK + i];

                    if ((Uint32)p->variant < SMOKE_PUFF_TICKS)
                    {
                        draw[0](
                            canvas,
                            state->sheet + PROJECTILE_VOLLEY_STING_HIT_PICTURES
                                + p->variant / 4 * PICTURE_BYTES(SMOKE_PUFF),
                            FIXED_INTEGER_PART(p->x) - SMOKE_PUFF_WIDTH / 2,
                            FIXED_INTEGER_PART(p->y) - SMOKE_PUFF_HEIGHT / 2,
                            SMOKE_PUFF_WIDTH,
                            SMOKE_PUFF_HEIGHT);
                        btParticleAdvanceWithGravity2D(p, 62, -toFIXED(1) / 64);
                        p->variant++;
                    }
                }
            }
            else if (mode == PROJECTILE_VOLLEY_STUN_STING)
            {
                // Glints scatter about each landed streak, each flipped at
                // random.
                for (i = 0; i != PROJECTILE_VOLLEY_STREAKS; i++)
                {
                    PARTICLE *p =
                        &PARTICLES[PROJECTILE_VOLLEY_FIRST_STREAK + i];

                    if ((Uint32)p->variant <= 7)
                    {
                        Sint32 glint  = tick & 3;
                        Sint32 angle  = slRandom() & TRIG_ANGLE_MASK;
                        Sint32 radius = (slRandom() & 31) + 4;
                        Sint32 glintX =
                            FIXED_INTEGER_PART(p->x)
                            + (FIXEDtoINT(slSin(angle) * radius) >> 1)
                            - (BattleEffectGlintPictureWidths[glint] >> 1);
                        Sint32 glintY =
                            FIXED_INTEGER_PART(p->y)
                            - (FIXEDtoINT(slCos(angle) * radius) >> 1)
                            - (BattleEffectGlintPictureHeights[glint] >> 1);
                        Uint32 flip = slRandom();

                        EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE_PAIRED,
                                            ProjectileVolleyGlintFlips[flip & 3]
                                                | EFFECT_CLIP_BOUNDS,
                                            BLITTER_ADDITIVE);
                        DRAW_ALTERNATE(
                            canvas,
                            state->sheet + PROJECTILE_VOLLEY_STING_HIT_PICTURES
                                + BattleEffectGlintPictures[glint],
                            glintX,
                            glintY,
                            BattleEffectGlintPictureWidths[glint],
                            BattleEffectGlintPictureHeights[glint]);
                        slHeapSlotRelease(HEAP_SLOT_RAM_CODE_PAIRED);
                        p->variant++;
                    }
                }
            }
            btCameraShake(4, 4);
            EFFECT_END_TICK(state);
        }
    }

    EFFECT_FINISH_CANVAS_ONE_BLITTER();
}

// Unused: nothing calls it. Sends a unit back to its place (its anchor) with a
// hop.
UNUSED void btEffectHopBackToSpot(Sint32 id)
{
    BATTLE_OBJECT *slot  = btObjectGetStub(id);
    ACTOR         *actor = (ACTOR *)slot->object;

    actor->acceleration  = toFIXED(2);
    actor->speedLimit    = toFIXED(8);
    actor->velocityY     = toFIXED(4);
    actor->gravity       = BATTLE_UNIT_GRAVITY;
    actor->bounce        = 0;
    actor->steeringFlags = 0;
    actor->snapToTarget  = 1;
    fdActorStartIdleStub(actor);
    fdActorSetMoveTargetStub(actor, slot->anchorX, 0, slot->anchorZ);
    fdActorSelectAnimationStub(actor, POSE_STANDING);
}

// Sends a battler leaping rate percent of the way toward another, to arrive in
// the given ticks.
void btEffectSetApproachMotion(Sint32 id,
                               Sint32 targetId,
                               Sint32 ticks,
                               Sint32 rate)
{
    BATTLE_OBJECT *slot        = btObjectGetStub(id);
    BATTLE_OBJECT *targetSlot  = btObjectGetStub(targetId);
    ACTOR         *object      = (ACTOR *)slot->object;
    ACTOR         *target      = (ACTOR *)targetSlot->object;
    FIXED          differenceX = target->x.fixed - object->x.fixed;
    FIXED          startX      = object->x.fixed;
    FIXED          dx          = rate * differenceX / 100;
    FIXED          differenceZ = target->z.fixed - object->z.fixed;
    FIXED          startZ      = object->z.fixed;
    FIXED          dz          = rate * differenceZ / 100;
    FIXED          x           = startX + dx;
    FIXED          z           = startZ + dz;
    Sint32         sx          = dx >> 8; // the distance in 1/256 pixels
    Sint32         sz          = dz >> 8;
    Sint32         distance;

    distance              = slSquartIWRAM(sx * sx + sz * sz);
    distance              = (distance << 8) / ticks;
    object->acceleration  = distance;
    object->speedLimit    = distance;
    object->snapToTarget  = 1;
    object->gravity       = BATTLE_UNIT_GRAVITY;
    object->velocityY     = 0;
    object->bounce        = 0;
    object->steeringFlags = ACTOR_FACES_MOTION;
    fdActorStartIdleStub(object);
    fdActorSetMoveTargetStub(object, x, 0, z);
    fdActorSelectAnimationStub(object, POSE_LEAP);
}

#undef DJINNI_ENTRANCE_SPARKS
#undef DJINNI_ENTRANCE_TRAVEL_TICKS
#undef DJINNI_SPARK_DEPTH_NEAR
#undef DJINNI_SPARK_DEPTH_STEP
#undef DJINNI_SPARK_DEPTH_FAR
#undef PROJECTILE_VOLLEY_PARTICLE_COUNT
#undef PROJECTILE_VOLLEY_FIRST_SPARK
#undef PROJECTILE_VOLLEY_FIRST_TRAIL
#undef PROJECTILE_VOLLEY_FIRST_STREAK
#undef PROJECTILE_VOLLEY_STREAKS
#undef SHORT_STREAK_WIDTH
#undef SHORT_STREAK_HEIGHT
#undef PROJECTILE_VOLLEY_STING_HIT_PICTURES
#undef PROJECTILE_VOLLEY_HALVED_BUBBLE_PICTURES
#undef PROJECTILE_VOLLEY_HALVED_BUBBLE_BYTES
#undef PROJECTILE_VOLLEY_SPARK_SPEED_SHIFT
#undef CUTTING_EDGE_SPARK_SPEED_SHIFT
#undef DRAW_ALTERNATE
#undef PROJECTILE_VOLLEY_STREAK_PICTURES
#undef PROJECTILE_VOLLEY_DJINNI_PICTURE
#undef PROJECTILE_VOLLEY_COMET_PICTURES
#undef PROJECTILE_VOLLEY_FLASH_TURNED
#undef PROJECTILE_VOLLEY_SMALL_SPARK_PICTURE_WIDTH
#undef PROJECTILE_VOLLEY_SMALL_SPARK_PICTURE_HEIGHT
#undef PROJECTILE_VOLLEY_MEDIUM_SPARK_PICTURE_WIDTH
#undef PROJECTILE_VOLLEY_MEDIUM_SPARK_PICTURE_HEIGHT
#undef PROJECTILE_VOLLEY_LARGE_SPARK_PICTURE_WIDTH
#undef PROJECTILE_VOLLEY_LARGE_SPARK_PICTURE_HEIGHT
#undef PROJECTILE_VOLLEY_SMALL_SPARK_PICTURE
#undef PROJECTILE_VOLLEY_MEDIUM_SPARK_PICTURE
#undef PROJECTILE_VOLLEY_LARGE_SPARK_PICTURE
#undef PROJECTILE_VOLLEY_PELLET_SIZE
#undef PROJECTILE_VOLLEY_NOTE_WIDTH
#undef PROJECTILE_VOLLEY_NOTE_HEIGHT
#undef PROJECTILE_VOLLEY_COMET_WIDTH
#undef SHURIKEN_WIDTH
#undef SHURIKEN_HEIGHT
