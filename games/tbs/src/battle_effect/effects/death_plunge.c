// Death Plunge.

#include "../battle_effect_internal.h"

#define DEATH_PLUNGE_TICKS         96
// Both turn upside down in mid-leap at DEATH_PLUNGE_FLIP_TICK and right side up
// again at DEATH_PLUNGE_RIGHTING_TICK.
#define DEATH_PLUNGE_FLIP_TICK     11
#define DEATH_PLUNGE_RIGHTING_TICK 64
// The plunge strikes: the target flashes, the user flashes and the damage
// shows.
#define DEATH_PLUNGE_STRIKE_TICK   54
// How far toward the target the user runs, in hundredths of the way.
#define DEATH_PLUNGE_RUN_PERCENT   90
// The flashes thrown in a ring after the strike.
#define DEATH_PLUNGE_RING_FLASHES  16

// The user runs at the first target, both leap and turn upside down, and on the
// hit they bounce apart while a ring of flashes bursts out over them.
//
// Abilities: Death Plunge.
void btEffectRunDeathPlunge(BATTLE_EFFECT_PARM *args)
{
    BATTLE_EFFECT_STATE *state;
    void                *canvas;
    // LEFTOVER(frame): draw[1], the idle half of the pair.
    BLITTER_PAIR         draw;
    BATTLE_OBJECT       *first;
    BATTLE_OBJECT       *second;
    ACTOR               *user;
    ACTOR               *target;
    FIXED                x;
    FIXED                z;
    Sint32               userHeight;
    Sint32               targetHeight;
    Sint32               point[3];
    SCREEN_POINT         screen;
    Sint32               tick;

    state       = HEAP_SLOT_BLOCK(HEAP_SLOT_BATTLE_EFFECT);
    canvas      = HEAP_SLOT_BLOCK(HEAP_SLOT_BATTLE_CANVAS);
    state->args = args;
    btEffectStartCanvasLayer(0);
    btResourceLoadAndDecompress(RESOURCE_FLASH_BURST_SHEET, state->sheet, 1, 1);
    EFFECT_LOAD_BLITTER(
        HEAP_SLOT_RAM_CODE, EFFECT_CLIP_BOUNDS, COMPOSITE_LIGHTEN);
    state->transferMode  = CANVAS_COPY_AND_FADE;
    state->transferValue = CANVAS_FADE_THREE_QUARTERS;
    draw[0]              = EFFECT_BLITTER(HEAP_SLOT_RAM_CODE);
    slSetEvent(btEffectTransferCanvas, EVENT_PASS_VBLANK);
    // The run, most of the way to the target.
    first  = btObjectGetStub(state->args->user);
    second = btObjectGetStub(state->args->targets[0]);
    user   = first->actor;
    target = second->actor;
    {
        Sint32 percent = DEATH_PLUNGE_RUN_PERCENT;

        x = user->x.fixed + percent * (target->x.fixed - user->x.fixed) / 100;
        z = user->z.fixed + percent * (target->z.fixed - user->z.fixed) / 100;
    }
    userHeight   = btUnitGetEffectHeightStub(state->args->user);
    targetHeight = btUnitGetEffectHeightStub(state->args->targets[0]);
    fdActorStartIdleStub(user);
    fdActorSetMoveTargetStub(user, x, 0, z);
    fdActorSelectAnimationStub(user, POSE_LEAP);
    user->snapToTarget  = 1;
    user->steeringFlags = 1;
    user->acceleration  = toFIXED(2);
    user->speedLimit    = toFIXED(8);
    slSynch(20);
    for (tick = 0; tick != DEATH_PLUNGE_TICKS; tick++)
    {
        BATTLE_CAMERA *camera = BattleCameraWork;

        EFFECT_VIEW_FROM_CAMERA(camera);

        // Both leap at 15 pixels a tick.
        if (tick == 0)
        {
            target->velocityY = toFIXED(15);
            target->gravity   = toFIXED(57) / 100;
            user->velocityY   = toFIXED(15);
            user->gravity     = toFIXED(57) / 100;
        }
        if (tick == DEATH_PLUNGE_FLIP_TICK)
        {
            target->scaleY   = -target->scaleY;
            user->scaleY     = -user->scaleY;
            user->y.fixed   += userHeight;
            target->y.fixed += targetHeight;
        }

        // The target flashes and both bounce; the user heads back towards the
        // middle of the field.
        if (tick == DEATH_PLUNGE_STRIKE_TICK)
        {
            btEffectTintBattler(state->args->targets[0],
                                SPRITE_COLOR_WHITE,
                                POSE_DAMAGE,
                                0,
                                10);
            target->velocityY   = toFIXED(8);
            target->gravity     = BATTLE_UNIT_GRAVITY;
            user->velocityY     = toFIXED(5);
            user->gravity       = toFIXED(47) / 100;
            user->acceleration  = toFIXED(1);
            user->speedLimit    = toFIXED(2);
            user->steeringFlags = 0;
            fdActorStartIdleStub(user);
            fdActorSetMoveTargetStub(user, 0, 0, user->z.fixed);
        }
        EFFECT_VIEW_FROM_CAMERA(camera);
        SET_VECTOR(point, user->x.fixed, user->y.fixed, user->z.fixed);
        btProjectionPoint(point, &screen);
        screen.x >>= 1;

        // One big flash on the user.
        if (tick == DEATH_PLUNGE_STRIKE_TICK
            || tick == DEATH_PLUNGE_STRIKE_TICK + 1)
            draw[0](canvas,
                    state->sheet,
                    screen.x - FLASH_BURST_WIDTH / 2,
                    screen.y - 16,
                    FLASH_BURST_WIDTH,
                    FLASH_BURST_HEIGHT);
        if (tick >= 56 && tick <= 67)
        {
            Sint32 i;

            for (i = 0; i != DEATH_PLUNGE_RING_FLASHES; i++)
            {
                Sint32 angle;
                Sint32 flashX;
                Sint32 flashY;

                angle  = i * (TRIG_TURN / DEATH_PLUNGE_RING_FLASHES);
                flashX = screen.x + FIXEDtoINT(slSin(angle) * (tick - 46));
                flashY = FIXEDtoINT(slCos(angle) * (tick - 46)) - tick + 100;
                draw[0](canvas,
                        state->sheet
                            + (tick - 56) / 2 * PICTURE_BYTES(FLASH_BURST),
                        flashX - FLASH_BURST_WIDTH / 2,
                        flashY,
                        FLASH_BURST_WIDTH,
                        FLASH_BURST_HEIGHT);
            }
        }

        // Both turn right side up again.
        if (tick == DEATH_PLUNGE_RIGHTING_TICK)
        {
            target->scaleY   = -target->scaleY;
            user->scaleY     = -user->scaleY;
            user->y.fixed   -= userHeight;
            target->y.fixed -= targetHeight;
            fdActorSelectAnimationStub(user, POSE_STILL);
        }
        if (tick == DEATH_PLUNGE_STRIKE_TICK)
            EFFECT_SHOW_DAMAGE(SE_HEAVY_IMPACT);
        if (tick == 0)
        {
            slSoundPlayStub(SE_WHOOSH);
            state->shakeFrame = 6;
        }
        if (tick == 53)
            state->shakeFrame = 6;
        btCameraShake(16, 16);
        EFFECT_PRESENT_CANVAS(state);
    }
    EFFECT_FINISH_CANVAS_ONE_BLITTER();
}

#undef DEATH_PLUNGE_STRIKE_TICK
#undef DEATH_PLUNGE_FLIP_TICK
#undef DEATH_PLUNGE_RIGHTING_TICK
#undef DEATH_PLUNGE_TICKS
#undef DEATH_PLUNGE_RUN_PERCENT
#undef DEATH_PLUNGE_RING_FLASHES
