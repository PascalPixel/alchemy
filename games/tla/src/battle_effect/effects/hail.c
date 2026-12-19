// Hail and Ground, and the battle camera's shakes.

#include "../battle_effect_internal.h"
#include "../effect_canvas.h"
#include "../effect_pictures.h"
#include "battle/battle_actor.h"

// Hail's four ice chip pictures.
extern const Uint8     HailPictureWidths[];
extern ROM_TABLE Uint8 HailPictureHeights[];
extern const Uint16    HailPictures[];
// Ground: the crackles' flips, and the portals' pictures and places.
extern const Uint8     GroundCrackleFlips[];
extern const Uint8     GroundPortalWidths[];
extern const Uint8     GroundPortalHeights[];
extern const Uint16    GroundPortalPictures[];
extern const Uint8     GroundPortalX[];
extern const Uint8     GroundPortalY[];

#define HAIL_CHIPS      64        // ice chips in PARTICLES

#define GROUND_TICKS    96        // ticks of Ground
#define HAIL_TICKS      64        // ticks of Hail
#define HAIL_FADE_TICKS 16        // Hail's last ticks, fading the canvas out

#define HAIL_CHIP_PICTURES                                                     \
    PICTURE_BYTES(WATER_WAVE)     // the ice chips, after the wave
#define PORTAL_WIDTH        24    // PortalSheet's portal
#define PORTAL_HEIGHT       48
#define HAIL_DJINNI_PICTURE 26048 // the small Mercury Djinni

// After a Mercury Djinni enters, ice chips burst out of the first target and
// waves of water rise along the bottom of the screen.
//
// Abilities: Hail.
void btEffectRunHail(BATTLE_EFFECT_PARM *args)
{
    BATTLE_EFFECT_STATE *state;
    void                *canvas;
    Sint32               screen[3];
    Sint32               world[3];
    SCREEN_POINT         origin;
    BLITTER_PAIR         draw;
    PARTICLE            *chip;
    Sint32               i;
    Sint32               frame;
    Sint32               rise;

    state  = RamHeapSlots->battleEffect;
    canvas = RamHeapSlots->battleCanvas;
    btEffectStartCanvasLayer(0);
    btEffectRunDjinniEntrance(
        args,
        DJINNI_ENTRANCE(ELEMENT_MERCURY, args->side, DJINNI_ANCHOR_OVER_USER),
        screen,
        world);
    btEffectBuildCanvasBlitters(args->side, draw);
    btResourceLoadAndDecompress(RESOURCE_WATER_SPRAY_SHEET, state->sheet, 1, 1);
    EFFECT_START_TRANSFER(
        state, CANVAS_COPY_AND_FADE, CANVAS_FADE_THREE_QUARTERS);

    // The chips burst up from just above the first target.
    btEffectPosProjectBattler(args->targets[0], &origin);
    for (i = 0; i != HAIL_CHIPS; i++)
    {
        Sint32 angle;
        Sint32 speed;

        angle          = (slRandom() & (DEGtoANG(180) - 1)) + DEGtoANG(90);
        speed          = (slRandom() & 511) + 128;
        PARTICLES[i].x = toFIXED((origin.x / 2 + (slRandom() & 15)) - 8);
        PARTICLES[i].y = INTtoFIXED(origin.y + 8);
        PARTICLES[i].velocityX = (slSin(angle) * speed) >> 9;
        PARTICLES[i].velocityY = (slCos(angle) * speed) >> 6;
        PARTICLES[i].z         = slRandom() & 127;
        PARTICLES[i].velocityZ = slRandom() & 127;
        PARTICLES[i].variant   = (slRandom() & 15) + 32;
    }

    for (frame = 0; frame != HAIL_TICKS; frame++)
    {
        if (frame >= HAIL_TICKS - HAIL_FADE_TICKS)
            REG_BLDALPHA = EFFECT_BLEND_CANVAS(HAIL_TICKS - frame);
        // The chips and the Djinni load on tick 1, so on tick 0 the prelude
        // draws whatever the sprite sheet holds.
        if (frame == 1)
        {
            btResourceLoadAndDecompress(RESOURCE_ICE_CHIP_SHEET,
                                        state->sheet + HAIL_CHIP_PICTURES,
                                        1,
                                        1);
            btResourceLoadAndDecompress(RESOURCE_MERCURY_DJINN_SMALL_SHEET,
                                        state->sheet + HAIL_DJINNI_PICTURE,
                                        1,
                                        0);
        }

        // The small Djinni circles.
        if (args->prelude == 1)
        {
            Sint32 orbit;
            Sint32 x;
            Sint32 y;

            orbit = frame * (TRIG_TURN / 32);
            x     = FIXEDtoINT(-slSin(orbit) * 4) + screen[0] / 2
              - SMALL_DJINNI_WIDTH / 2;
            y = FIXEDtoINT(slCos(orbit) * 2) + screen[1] - 22;
            // DEAD: tick never passes 69, the loop ending at tick 63; the ROM
            // keeps the compare and the rise.
            if (frame > 69)
                y = (y - frame * 2) + 138;
            draw[1](canvas,
                    state->sheet + HAIL_DJINNI_PICTURE,
                    x,
                    y,
                    SMALL_DJINNI_WIDTH,
                    SMALL_DJINNI_HEIGHT);
            if (frame <= 3)
                draw[1](canvas,
                        state->sheet + HAIL_DJINNI_PICTURE,
                        x,
                        y,
                        SMALL_DJINNI_WIDTH,
                        SMALL_DJINNI_HEIGHT);
        }

        // The chips fly up, odd ones mirrored.
        for (i = 0, chip = PARTICLES; i != HAIL_CHIPS; i++, chip++)
        {
            if (frame >= i / 4 + 4)
            {
                Sint32 picture;
                Uint32 width;
                Uint32 height;

                picture = (chip->z / 128) & 3;
                // UB: width is assigned in one argument and read in another.
#if FIX_UNSEQUENCED_SIDE_EFFECT
                width  = HailPictureWidths[picture];
                height = HailPictureHeights[picture];
                draw[i & 1](canvas,
                            state->sheet + HAIL_CHIP_PICTURES
                                + HailPictures[picture],
                            FIXED_INTEGER_PART(chip->x) - width / 2,
                            FIXED_INTEGER_PART(chip->y) - height / 2,
                            width,
                            height);
#else
                draw[i & 1](canvas,
                            state->sheet + HAIL_CHIP_PICTURES
                                + HailPictures[picture],
                            FIXED_INTEGER_PART(chip->x)
                                - (width = HailPictureWidths[picture]) / 2,
                            FIXED_INTEGER_PART(chip->y)
                                - (height = HailPictureHeights[picture]) / 2,
                            width,
                            height);
#endif
                btParticleAdvanceWithGravity3D(chip, 63, toFIXED(1) / 16);
            }
        }

        if (frame == 8)
        {
            state->shakeFrame = frame;
            EFFECT_SHOW_DAMAGE(SE_HEAVY_IMPACT);
            EFFECT_STRIKE_TARGET(args, 0, 16, KNOCKBACK_LAUNCH);
        }

        // Waves rise along the bottom, drifting away from the user.
        rise = frame * 4;
        if (rise > WATER_WAVE_HEIGHT)
            rise = WATER_WAVE_HEIGHT;
        if (args->side == EFFECT_SIDE_ENEMIES)
        {
            for (i = 0; i != 5; i++)
                draw[0](canvas,
                        state->sheet,
                        (i << 5) - (frame / 4 & 31),
                        120 - rise,
                        WATER_WAVE_WIDTH,
                        WATER_WAVE_HEIGHT);
        }
        else
        {
            for (i = 0; i != 5; i++)
                draw[0](canvas,
                        state->sheet,
                        ((i << 5) + (frame / 4 & 31)) - WATER_WAVE_WIDTH,
                        120 - rise,
                        WATER_WAVE_WIDTH,
                        WATER_WAVE_HEIGHT);
        }

        btCameraShake(4, 8);
        EFFECT_END_TICK(state);
    }

    EFFECT_FINISH_CANVAS();
}

// The small Venus Djinni in the portal sprite sheet.
#define GROUND_DJINNI_PICTURE      26048
// The crackles round the portals, four a portal, in state->particles from
// GROUND_FIRST_CRACKLE.
#define GROUND_FIRST_CRACKLE       32
#define GROUND_CRACKLES            32
#define GROUND_CRACKLES_PER_PORTAL 4
#define GROUND_PORTALS             6

// After a Venus Djinni enters, six glowing portals leave the user, swirl and
// close in on the first target, each striking it as it arrives.
//
// Abilities: Ground.
void btEffectRunGround(BATTLE_EFFECT_PARM *args)
{
    BATTLE_EFFECT_STATE *state;
    void                *canvas;
    Sint32               i;
    Sint32               frame;
    BLITTER_PAIR         draw;
    BATTLE_CAMERA       *camera;
    MOTION_OBJECT       *user;
    Sint32               screen[3];
    Sint32               world[3];
    SCREEN_POINT         pos;
    Sint32               j;

    state  = RamHeapSlots->battleEffect;
    canvas = RamHeapSlots->battleCanvas;
    camera = RamHeapSlots->cameraState;
    btEffectStartCanvasLayer(0);
    btEffectRunDjinniEntrance(
        args,
        DJINNI_ENTRANCE(ELEMENT_VENUS, args->side, DJINNI_ANCHOR_OVER_USER),
        screen,
        world);
    REG_BLDALPHA = EFFECT_BLEND_ADD;
    if (args->side == EFFECT_SIDE_PARTY)
        EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE,
                            EFFECT_CLIP_BOUNDS | COMPOSITE_FLIP_X,
                            BLITTER_MAX);
    else
        EFFECT_LOAD_BLITTER(
            HEAP_SLOT_RAM_CODE, EFFECT_CLIP_BOUNDS, BLITTER_MAX);
    draw[0] = RamHeapSlots->ramCode;
    btResourceLoadAndDecompress(RESOURCE_PORTAL_SHEET, state->sheet, 1, 0);
    btResourceLoadAndDecompress(RESOURCE_VENUS_DJINN_SMALL_SHEET,
                                state->sheet + GROUND_DJINNI_PICTURE,
                                1,
                                1);
    EFFECT_START_TRANSFER(
        state, CANVAS_COPY_AND_FADE, CANVAS_FADE_THREE_QUARTERS);
    user = btObjectGetStub(args->user)->object;
    {
        MOTION_OBJECT *target = btObjectGetStub(args->targets[0])->object;

        // The portals fan out from above the user: eight set out, of which the
        // first GROUND_PORTALS fly.
        for (i = 0; i != 8; i++)
        {
            PARTICLE *portal = &state->particles[i];

            SET_POSITION(portal, user->x, toFIXED(66), user->z);
            portal->velocityX = (i * toFIXED(80)) >> 5;
            portal->velocityY = (Sint32)toFIXED((slRandom() & 127) - 64) >> 6;
            portal->velocityZ = (Sint32)toFIXED((slRandom() & 255) - 127) >> 5;
            if (portal->x > 0)
                portal->velocityX = -portal->velocityX;
            portal->variant = 1;
        }

        for (frame = 0; frame != GROUND_TICKS; frame++)
        {
            // The canvas's colours step towards the portal sprite sheet's, and
            // the portals turn from yellow to violet.
            if (frame > 16)
                btEffectStepPaletteToResource(RESOURCE_PORTAL_SHEET);
            // The Djinni circles above the user, then rises away.
            if (args->prelude == 1)
            {
                Sint32 angle = frame * (TRIG_TURN / 32);
                Sint32 x     = FIXEDtoINT(-slSin(angle) * 4) + screen[0] / 2
                         - SMALL_DJINNI_WIDTH / 2;
                Sint32 y = FIXEDtoINT(slCos(angle) * 2) + screen[1] - 22;

                if (frame > 16)
                    y = y - frame * 2 + 32;
                if (args->side == EFFECT_SIDE_PARTY)
                    EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE_PAIRED,
                                        EFFECT_CLIP_BOUNDS | COMPOSITE_FLIP_X,
                                        BLITTER_ADDITIVE);
                else
                    EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE_PAIRED,
                                        EFFECT_CLIP_BOUNDS,
                                        BLITTER_ADDITIVE);
                if (frame <= 3)
                    (RamHeapSlots->ramCodePaired)(canvas,
                                                  state->sheet
                                                      + GROUND_DJINNI_PICTURE,
                                                  x,
                                                  y,
                                                  SMALL_DJINNI_WIDTH,
                                                  SMALL_DJINNI_HEIGHT);
                slHeapSlotRelease(HEAP_SLOT_RAM_CODE_PAIRED);
                draw[0](canvas,
                        state->sheet + GROUND_DJINNI_PICTURE,
                        x,
                        y,
                        SMALL_DJINNI_WIDTH,
                        SMALL_DJINNI_HEIGHT);
            }
            // Crackles flicker round each portal.
            if ((frame & 1) == 0)
            {
                for (i = 0; i != GROUND_CRACKLES; i++)
                {
                    PARTICLE *crackle =
                        &state->particles[GROUND_FIRST_CRACKLE + i];

                    crackle->velocityX = slRandom() % 6 + 3;
                    crackle->velocityY = GroundCrackleFlips[slRandom() & 3];
                }
            }
            EFFECT_VIEW_FROM_CAMERA(camera);
            for (i = 0; i != GROUND_PORTALS; i++)
            {
                PARTICLE *portal = &state->particles[i];

                if (portal->variant == 1)
                {
                    if (frame > i * 2)
                    {
                        Sint32 x;
                        Sint32 y;

                        btEffectPosProjectPoint(&portal->x, &pos);
                        pos.x >>= 1;
                        x       = pos.x - PORTAL_WIDTH / 2;
                        y       = pos.y - PORTAL_HEIGHT / 2;
                        draw[0](canvas,
                                state->sheet,
                                x,
                                y,
                                PORTAL_WIDTH,
                                PORTAL_HEIGHT);
                        // Its glow flickers between the sheet's next two
                        // pictures.
                        if ((frame & 3) <= 1)
                            draw[0](canvas,
                                    state->sheet + GroundPortalPictures[1],
                                    x + GroundPortalX[1],
                                    y + GroundPortalY[1],
                                    GroundPortalWidths[1],
                                    GroundPortalHeights[1]);
                        else
                            draw[0](canvas,
                                    state->sheet + GroundPortalPictures[2],
                                    x + GroundPortalX[2],
                                    y + GroundPortalY[2],
                                    GroundPortalWidths[2],
                                    GroundPortalHeights[2]);
                        for (j = 0; j != GROUND_CRACKLES_PER_PORTAL; j++)
                        {
                            PARTICLE *crackle =
                                &state->particles
                                     [GROUND_FIRST_CRACKLE
                                      + i * GROUND_CRACKLES_PER_PORTAL + j];
                            Sint32 crackleX;
                            Sint32 crackleY;

                            EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE_PAIRED,
                                                crackle->velocityY,
                                                BLITTER_MAX);
                            draw[1] = RamHeapSlots->ramCodePaired;
                            if (crackle->velocityY & COMPOSITE_FLIP_X)
                                crackleX =
                                    x - GroundPortalWidths[crackle->velocityX]
                                    - GroundPortalX[crackle->velocityX]
                                    + PORTAL_WIDTH;
                            else
                                crackleX =
                                    x + GroundPortalX[crackle->velocityX];
                            if (crackle->velocityY & COMPOSITE_FLIP_Y)
                                crackleY =
                                    y - GroundPortalHeights[crackle->velocityX]
                                    - GroundPortalY[crackle->velocityX]
                                    + PORTAL_HEIGHT;
                            else
                                crackleY =
                                    y + GroundPortalY[crackle->velocityX];
                            draw[1](
                                canvas,
                                state->sheet
                                    + GroundPortalPictures[crackle->velocityX],
                                crackleX,
                                crackleY,
                                GroundPortalWidths[crackle->velocityX],
                                GroundPortalHeights[crackle->velocityX]);
                            slHeapSlotRelease(HEAP_SLOT_RAM_CODE_PAIRED);
                        }
                        portal->x += portal->velocityX;
                        portal->y += portal->velocityY;
                        portal->z += portal->velocityZ;
                    }
                    // The portal homes in on the target and strikes it.
                    if (frame > i * 2 + 16)
                    {
                        portal->velocityX += (target->x - portal->x) >> 8;
                        portal->velocityY += (toFIXED(20) - portal->y) >> 8;
                        portal->velocityZ += (target->z - portal->z) >> 8;
                        if (frame < i * 2 + 85)
                        {
                            portal->velocityX =
                                portal->velocityX * 60 / DAMPING_SCALE;
                            portal->velocityY =
                                portal->velocityY * 60 / DAMPING_SCALE;
                            portal->velocityZ =
                                portal->velocityZ * 60 / DAMPING_SCALE;
                        }
                        if (portal->y < toFIXED(20))
                        {
                            state->shakeFrame = 8;
                            portal->variant   = 0;
                            slSoundPlayStub(SE_HEAVY_IMPACT);
                            EFFECT_STRIKE_TARGET(args, 0, 4, KNOCKBACK_HURL);
                        }
                    }
                }
            }
            btCameraShake(16, 16);
            EFFECT_END_TICK(state);
        }
    }

    EFFECT_FINISH_CANVAS_ONE_BLITTER();
}

// Shakes the battle view while the effect's shake lasts: BG1 and the
// projection's centre move by a random offset each tick, and once the shake
// runs out BG1 goes back to where it was.
//
// rangeX, rangeY: the offsets' ranges, powers of two. Both offsets are centred
//                                 on half of rangeY, so with rangeX the smaller
// the view only shakes to the left.
void btCameraShake(Sint32 rangeX, Uint32 rangeY)
{
    BATTLE_EFFECT_STATE *state = RamHeapSlots->battleEffect;

    if (state->shakeFrame > 0)
    {
        Sint32 randomX         = (rangeX - 1) & slRandom();
        Sint32 halfRange       = (Sint32)rangeY / 2;
        Sint32 offsetY         = ((rangeY - 1) & slRandom()) - halfRange;
        Sint32 offsetX         = randomX - halfRange;

        BgScrollWork[1].x      = offsetX;
        BgScrollWork[1].y      = offsetY + BATTLE_BACKGROUND_SCROLL_Y;
        ProjectionWork.centerX = BATTLE_PROJECTION_CENTER_X - offsetX;
        ProjectionWork.centerY = BATTLE_PROJECTION_CENTER_Y - offsetY;
        state->shakeFrame--;
        return;
    }
    BgScrollWork[1].x      = state->savedBg1X;
    BgScrollWork[1].y      = state->savedBg1Y;
    ProjectionWork.centerX = BATTLE_PROJECTION_CENTER_X;
    ProjectionWork.centerY = BATTLE_PROJECTION_CENTER_Y;
}

// Shakes the battle view up and down only, by a random offset within range,
// while the effect's shake lasts.
void btCameraApplyVerticalShake(Sint32 range)
{
    BATTLE_EFFECT_STATE *state = RamHeapSlots->battleEffect;

    if (state->shakeFrame > 0)
    {
        Sint32 offsetY         = ((range - 1) & slRandom()) - range / 2;

        BgScrollWork[1].y      = offsetY + BATTLE_BACKGROUND_SCROLL_Y;
        ProjectionWork.centerY = BATTLE_PROJECTION_CENTER_Y - offsetY;
        state->shakeFrame--;
    }
    else
    {
        BgScrollWork[1].y      = state->savedBg1Y;
        ProjectionWork.centerY = BATTLE_PROJECTION_CENTER_Y;
    }
}
