// Planet Diver.

#include "../battle_effect_internal.h"
#include "../effect_pictures.h"
#include "../effect_projection.h"
#include "resource_ids.h"
#include "battle/battle_actor.h"
#include "field/stubs.h"
#include "sound/stubs.h"

// One chip of Planet Diver's impact. Chips are kept in particle-sized slots,
// but with their own layout: the x velocity where a particle keeps z.
typedef struct IMPACT_CHIP
{
    FIXED  x;               // canvas position, 16.16 fixed point
    FIXED  y;               // canvas position, 16.16; the ground is y 112
    FIXED  velocityX;       // 16.16 pixels a tick, damped to 56/64 each tick
    Sint32 unusedVelocityX; // a Particle's velocityX; never read
    FIXED  velocityY;       // 16.16 pixels a tick, with 1/8 pixel of gravity
    Sint32 unusedVelocityZ; // a Particle's velocityZ; never read
    Sint32 life;            // ticks left; 0 is free
} IMPACT_CHIP;

// RamMapGridMetatileBuffer seen as Planet Diver's chips.
#define PLANET_DIVER_IMPACT_CHIPS  ((IMPACT_CHIP *)RamMapGridMetatileBuffer)

#define PLANET_DIVER_TICKS         88
#define PLANET_DIVER_CLEARED_CHIPS 1024 // map grid buffer slots cleared first
#define PLANET_DIVER_CHIPS         256  // chips the fireball bursts into
#define PLANET_DIVER_FLASH_BURSTS  16   // the ring of flashes round the user

// The user flashes and leaps into the air, turns into a ball of fire, falls
// onto the first target and bursts into chips that bounce on the ground.
//
// Abilities: Planet Diver.
void btEffectRunPlanetDiver(BATTLE_EFFECT_PARM *args)
{
    SCREEN_POINT         screenPos;
    BLITTER_PAIR         draw;
    BATTLE_EFFECT_STATE *state;
    void                *canvas;
    Uint8               *motes;
    ACTOR               *target;
    FIXED                stepX;
    ACTOR               *user;
    Uint8               *resource;
    Sint32               frame;
    Sint32               i;

    state       = HEAP_SLOT_BLOCK(HEAP_SLOT_BATTLE_EFFECT);
    canvas      = HEAP_SLOT_BLOCK(HEAP_SLOT_BATTLE_CANVAS);
    motes       = HEAP_SLOT_BLOCK(HEAP_SLOT_BATTLE_SHEET);
    state->args = args;
    btEffectStartCanvasLayer(0);
    slDecompressTaggedLZ(slResourceGetTableEntry(RESOURCE_YELLOW_GLOW_SHEET),
                         motes);
    resource = slResourceGetTableEntry(RESOURCE_FLASH_BURST_SHEET);
    slWordsCopy(BG_PLTT, resource, SHEET_PALETTE_BYTES);
    resource += SHEET_PALETTE_BYTES;
    slDecompressTaggedLZ(resource, state->sheet);
    EFFECT_LOAD_BLITTER(
        HEAP_SLOT_RAM_CODE, EFFECT_CLIP_BOUNDS, COMPOSITE_LIGHTEN);
    draw[0] = EFFECT_BLITTER(HEAP_SLOT_RAM_CODE);
    EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE_PAIRED,
                        EFFECT_CLIP_BOUNDS | COMPOSITE_FLIP_X,
                        COMPOSITE_LIGHTEN);
    draw[1] = EFFECT_BLITTER(HEAP_SLOT_RAM_CODE_PAIRED);
    EFFECT_START_TRANSFER(
        state, CANVAS_COPY_AND_FADE, CANVAS_FADE_THREE_QUARTERS);

    for (i = 0; i != PLANET_DIVER_CLEARED_CHIPS; i++)
        PLANET_DIVER_IMPACT_CHIPS[i].life = 0;
    user   = btObjectGetStub(state->args->user)->actor;
    target = btObjectGetStub(state->args->targets[0])->actor;
    if (user->x.fixed > 0)
        stepX = -toFIXED(15);
    else
        stepX = toFIXED(15);

    for (frame = 0; frame != PLANET_DIVER_TICKS; frame++)
    {
        BATTLE_CAMERA *camera = BattleCameraWork;

        EFFECT_VIEW_FROM_CAMERA(camera);
        if (frame > 17 || frame == 0)
        {
            btProjectionUnit(state->args->user, &screenPos);
            screenPos.x /= 2;
        }

        // The flash spreads from the user.
        if (frame >= 2 && frame <= 3)
            draw[0](canvas,
                    state->sheet,
                    screenPos.x - FLASH_BURST_WIDTH / 2,
                    screenPos.y - FLASH_BURST_HEIGHT,
                    FLASH_BURST_WIDTH,
                    FLASH_BURST_HEIGHT);
        if (frame >= 4 && frame <= 15)
        {
            for (i = 0; i != PLANET_DIVER_FLASH_BURSTS; i++)
            {
                Sint32 angle = i * (TRIG_TURN / PLANET_DIVER_FLASH_BURSTS);
                Sint32 x     = screenPos.x + FIXEDtoINT(frame * slSin(angle));
                Sint32 y =
                    screenPos.y + FIXEDtoINT(frame * slCos(angle)) - frame;

                draw[0](canvas,
                        state->sheet
                            + (frame - 4) / 2 * PICTURE_BYTES(FLASH_BURST),
                        x - FLASH_BURST_WIDTH / 2,
                        y - FLASH_BURST_HEIGHT,
                        FLASH_BURST_WIDTH,
                        FLASH_BURST_HEIGHT);
            }
        }
        // The user leaps, heading out past its own position.
        if (frame == 4)
        {
            user->velocityY     = toFIXED(20);
            user->acceleration  = toFIXED(1);
            user->speedLimit    = toFIXED(3);
            user->gravity       = BATTLE_UNIT_GRAVITY;
            user->steeringFlags = 0;
            user->snapToTarget  = 0;
            fdActorSetMoveTargetStub(user, user->x.fixed * 3, 0, user->z.fixed);
            fdActorSelectAnimationStub(user, POSE_LEAP);
            state->shakeFrame = 4;
            slSoundPlayStub(SE_WHOOSH);
        }
        if (frame == 16)
        {
            resource = slResourceGetTableEntry(RESOURCE_FLAMEBALL_SHEET);
            slWordsCopy(BG_PLTT, resource, SHEET_PALETTE_BYTES);
            resource += SHEET_PALETTE_BYTES;
            slDecompressTaggedLZ(resource, state->sheet);
            user->gravity   = 0;
            user->velocityX = 0;
            user->velocityY = 0;
            user->z.fixed   = target->z.fixed;
            fdActorStartIdleStub(user);
        }
        if (frame > 17)
        {
            if (user->y.fixed > 0)
            {
                user->x.fixed += stepX;
                user->y.fixed -= toFIXED(8);
                // The nudge after drawing lasts only to this tick's landing
                // test, where the chips start; the next tick projects the user
                // afresh. On EFFECT_SIDE_PARTY the nudge moves y, so the chips
                // start 8 pixels lower rather than 8 pixels across. XXX (no
                // evidence): whether the party side's nudge was meant to move
                // x, as the enemies' side does; The Lost Age's Planet Diver was
                // rewritten without it, and nothing else shows the intent.
                if (state->args->side == EFFECT_SIDE_ENEMIES)
                {
                    draw[0](canvas,
                            state->sheet,
                            screenPos.x - FLAMEBALL_WIDTH / 2,
                            screenPos.y - 52,
                            FLAMEBALL_WIDTH,
                            FLAMEBALL_HEIGHT);
                    screenPos.x -= 8;
                }
                else
                {
                    draw[1](canvas,
                            state->sheet,
                            screenPos.x - 26,
                            screenPos.y - 52,
                            FLAMEBALL_WIDTH,
                            FLAMEBALL_HEIGHT);
                    screenPos.y += 8;
                }
            }
            if (user->y.fixed < 0)
            {
                user->y.fixed = 0;
                // Chips fly off the landing.
                for (i = 0; i != PLANET_DIVER_CHIPS; i++)
                {
                    IMPACT_CHIP *chip = &PLANET_DIVER_IMPACT_CHIPS[i];
                    Sint32       speed;
                    Sint32       angle;

                    speed           = (slRandom() & 0x3ff) + 32;
                    angle           = slRandom() & TRIG_ANGLE_MASK;
                    chip->x         = toFIXED(screenPos.x);
                    chip->y         = INTtoFIXED(screenPos.y - 24);
                    chip->velocityX = slSin(angle) * speed >> 6;
                    chip->velocityY = -(slCos(angle) * speed << 1) >> 6;
                    chip->life      = (slRandom() & 7) + 32;
                }
                state->shakeFrame = 8;
                EFFECT_SHOW_DAMAGE(SE_CRASH);
                btMotionApplyKnockbackStub(state->args->targets[0],
                                           KNOCKBACK_HURL);
                btEffectTintBattler(state->args->targets[0],
                                    SPRITE_COLOR_WHITE,
                                    POSE_DAMAGE,
                                    0,
                                    8);
            }
        }

        // Chips slow, fall and bounce.
        for (i = 0; i != PLANET_DIVER_CHIPS; i++)
        {
            IMPACT_CHIP *chip = &PLANET_DIVER_IMPACT_CHIPS[i];
            Sint32       y;

            if (chip->life > 0)
            {
                chip->x += chip->velocityX;
                y        = chip->y + chip->velocityY;
                chip->life--;
                chip->y         = y;
                chip->velocityX = chip->velocityX * 56 / DAMPING_SCALE;
                chip->velocityY =
                    chip->velocityY * 56 / DAMPING_SCALE + toFIXED(1) / 8;
                if (chip->y > toFIXED(112))
                {
                    chip->velocityY = -chip->velocityY / 2;
                }
                else if ((chip->x >= 0 && chip->x < toFIXED(127))
                         && chip->y >= 0)
                {
                    Sint32 size = chip->life / 8 + 1;

                    EFFECT_DRAW_MOTE(draw[i & 1],
                                     canvas,
                                     motes,
                                     FIXEDtoINT(chip->x),
                                     FIXEDtoINT(chip->y),
                                     size);
                }
            }
        }
        btCameraShake(16, 16);
        EFFECT_END_TICK(state);
    }

    EFFECT_FINISH_CANVAS();
}
