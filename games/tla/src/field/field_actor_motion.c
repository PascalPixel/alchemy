// Actors' motion each tick: their scripts, steering toward a target, falling,
// floating and riding a platform, and being sent somewhere.

#include "field_internal.h"
#include "field/engine_stubs.h"

// SC_GOTO(script): goes on in script, from its first command, this tick.
Sint32 fdActorScriptGoto(ACTOR *interpreter)
{
    interpreter->script =
        (const Sint32 *)interpreter->script[interpreter->scriptCursor + 1];
    interpreter->scriptCursor = 0;
    return 1;
}

// SC_HIDE_SPRITES: clears spriteStorageKind, hiding the sprites, and moves on
// to the next command.
Sint32 fdActorScriptHideSprites(ACTOR *interpreter)
{
    interpreter->spriteStorageKind = ACTOR_SPRITE_NONE;
    interpreter->scriptCursor++;
    return 1;
}

// SC_SHOW_SPRITE: shows the actor's one sprite again (ACTOR_SPRITE_ONE) and
// moves on to the next command.
Sint32 fdActorScriptShowSprite(ACTOR *interpreter)
{
    interpreter->spriteStorageKind = ACTOR_SPRITE_ONE;
    interpreter->scriptCursor++;
    return 1;
}

// Waits, at most ACTOR_WAIT_TICKS_MAX ticks, for an actor to reach where it is
// going.
void fdActorWaitForMove(ACTOR *actor)
{
    Sint32 waitedTicks;

    for (waitedTicks = 0;
         waitedTicks < ACTOR_WAIT_TICKS_MAX && fdActorIsTargetUnset(actor) == 0;
         waitedTicks++)
    {
        slSynch(1);
    }
}

// TRUE when the actor has no movement target: none of its target coordinates
// set, or for an actor moved by the ground (any motion flag) neither its target
// x nor z.
Bool fdActorIsTargetUnset(ACTOR *actor)
{
    Sint32 first;
    Sint32 second;

    // One compare of three values: all must equal ACTOR_NO_TARGET, or with
    // motion flags only x and z.
    if (actor->motionFlags == 0)
    {
        second = actor->targetX;
        if (second != ACTOR_NO_TARGET)
            return FALSE;
        first = actor->targetY;
    }
    else
    {
        first  = actor->targetX;
        second = ACTOR_NO_TARGET;
    }
    if (first != second || actor->targetZ != first)
        return FALSE;
    return TRUE;
}

// fdActorIsTargetUnset, for the scenes: 1 once the actor has reached its
// destination. Airs Rock waits on it while the lift carries the leader up.
Sint32 fdActorHasArrived(ACTOR *actor)
{
    return fdActorIsTargetUnset(actor);
}

extern const SCRIPT_COMMAND_FN ActorScriptCommandTable[];
extern const Sint32            ActorScriptCycleTable[];

// The highest script word read as a command, an index of
// ActorScriptCommandTable; a larger one is stepped over.
#define SCRIPT_COMMAND_MAX 63
// A floating actor's bob, one cycle of ActorScriptCycleTable over this many
// ticks; its rise and fall each tick is the table's value times its gravity
// over FLOAT_DIVISOR, or FLOAT_HIGH_DIVISOR with ACTOR_FLOATS_HIGH.
#define FLOAT_CYCLE_TICKS  64
#define FLOAT_DIVISOR      64
#define FLOAT_HIGH_DIVISOR 16

// A whole-pixel distance squared.
static __inline__ Sint32 fdSquare(Sint32 value)
{
    return value * value;
}

// Advances every actor by one tick: their scripts and their motion, with free
// flight in 3D, following the ground, floating, and solid actors that refuse to
// overlap.
void fdActorUpdateAllOnField(void)
{
    ACTOR *actor;
    Sint32 actorsLeft;
    Sint32 x;
    FIXED  y;
    Sint32 z;
    FIXED  ground;
    Sint32 arrivedAtTarget;
    FIXED  pos[3];
    Sint32 dx;
    Sint32 dy;
    Sint32 dz;
    Sint32 velocityX;
    Sint32 velocityY;
    Sint32 velocityZ;
    Sint32 distance;
    FIXED  speed;
    FIXED  reducedSpeed;
    FIXED  ratio;
    Sint32 maximumChange;
    Sint32 standing;

    actor = RamHeapSlots->actors;
    for (actorsLeft = ACTOR_COUNT - 1; actorsLeft >= 0; actorsLeft--, actor++)
    {
        const Sint32 *script;

        arrivedAtTarget = 0;
        script          = actor->script;
        if (script == NULL)
            continue;
        if (actor->update != NULL)
        {
            ((OBJECT_UPDATE)actor->update)((union FIELD_OBJECT *)actor);
            script = actor->script;
        }
        if (script == NULL)
            continue;
        if (actor->paused != 0)
        {
            actor->stepX = arrivedAtTarget;
            actor->stepY = arrivedAtTarget;
            actor->stepZ = arrivedAtTarget;
            continue;
        }

        if (actor->wait != 0)
        {
            actor->wait--;
        }
        else
        {
            for (;;)
            {
                Uint32 command;

                // Run commands until one says to wait for the next tick.
                script  += actor->scriptCursor;
                command  = *script;

                if (command <= SCRIPT_COMMAND_MAX)
                {
                    if (ActorScriptCommandTable[command](actor) == 0)
                        break;
                }
                else
                {
                    actor->scriptCursor++;
                }
                script = actor->script;
            }
            if (actor->script == NULL)
                continue;
        }

        x = actor->x.fixed;
        y = actor->y.fixed;
        z = actor->z.fixed;
        if (actor->frozen == 0)
        {
            if (actor->motionFlags == 0)
            {
                if (actor->targetX != ACTOR_NO_TARGET)
                {
                    dx       = (actor->targetX - x) / toFIXED(1);
                    dy       = (actor->targetY - y) / toFIXED(1);
                    dz       = (actor->targetZ - z) / toFIXED(1);
                    distance = slSquartIWRAM(fdSquare(dx) + fdSquare(dy)
                                             + fdSquare(dz));
                    if (distance == 0)
                    {
                        x = actor->targetX;
                        y = actor->targetY;
                        z = actor->targetZ;
                    }
                    else
                    {
                        ratio = slDivFX(toFIXED(distance), actor->acceleration);
                        actor->velocityX += dx * ratio;
                        actor->velocityY += dy * ratio;
                        actor->velocityZ += dz * ratio;
                        velocityX         = actor->velocityX;
                        velocityY         = actor->velocityY;
                        velocityZ         = actor->velocityZ;
                        speed = slSquartFX(slMulFX(velocityX, velocityX)
                                           + slMulFX(velocityY, velocityY)
                                           + slMulFX(velocityZ, velocityZ));
                        if (speed > actor->speedLimit)
                        {
                            ratio = slDivFX(speed, actor->speedLimit);
                            actor->velocityX = slMulFX(velocityX, ratio);
                            actor->velocityY = slMulFX(velocityY, ratio);
                            actor->velocityZ = slMulFX(velocityZ, ratio);
                        }
                    }
                }
                else
                {
                    dx    = actor->velocityX;
                    dy    = actor->velocityY;
                    dz    = actor->velocityZ;
                    speed = slSquartFX(slMulFX(dx, dx) + slMulFX(dy, dy)
                                       + slMulFX(dz, dz));
                    if (speed != 0)
                    {
                        reducedSpeed = speed - actor->acceleration;
                        if (reducedSpeed < 0)
                            reducedSpeed = 0;
                        ratio            = slDivFX(speed, reducedSpeed);
                        actor->velocityX = slMulFX(dx, ratio);
                        actor->velocityY = slMulFX(dy, ratio);
                        actor->velocityZ = slMulFX(dz, ratio);
                    }
                    else
                    {
                        actor->velocityX = speed;
                        actor->velocityY = speed;
                        actor->velocityZ = speed;
                    }
                }
            }
            else
            {
                // On the ground: steer in the XZ plane the same way.
                if (actor->targetX != ACTOR_NO_TARGET)
                {
                    dx = (actor->targetX - x) / toFIXED(1);
                    dz = (actor->targetZ - z) / toFIXED(1);
                    distance =
                        toFIXED(slSquartIWRAM(fdSquare(dx) + fdSquare(dz)));
                    if (distance <= toFIXED(256) - 1)
                    {
                        dx = actor->targetX - x;
                        dz = actor->targetZ - z;
                        distance =
                            slSquartFX(slMulFX(dx, dx) + slMulFX(dz, dz));
                    }
                    if (distance == 0)
                    {
                        x = actor->targetX;
                        z = actor->targetZ;
                    }
                    else
                    {
                        ratio = slDivFX(distance, actor->acceleration);
                        actor->velocityX += slMulFX(dx, ratio);
                        actor->velocityZ += slMulFX(dz, ratio);
                        velocityX         = actor->velocityX;
                        velocityZ         = actor->velocityZ;
                        speed = slSquartFX(slMulFX(velocityX, velocityX)
                                           + slMulFX(velocityZ, velocityZ));
                        if (speed > actor->speedLimit)
                        {
                            ratio = slDivFX(speed, actor->speedLimit);
                            actor->velocityX = slMulFX(velocityX, ratio);
                            actor->velocityZ = slMulFX(velocityZ, ratio);
                        }
                    }
                }
                else
                {
                    dx    = actor->velocityX;
                    dz    = actor->velocityZ;
                    speed = slSquartFX(slMulFX(dx, dx) + slMulFX(dz, dz));
                    if (speed != 0)
                    {
                        reducedSpeed = speed - actor->acceleration;
                        if (reducedSpeed < 0)
                            reducedSpeed = 0;
                        ratio            = slDivFX(speed, reducedSpeed);
                        actor->velocityX = slMulFX(dx, ratio);
                        actor->velocityZ = slMulFX(dz, ratio);
                    }
                    else
                    {
                        actor->velocityX = speed;
                        actor->velocityZ = speed;
                    }
                }

                // Follow the ground, or the top of a platform 16 pixels below.
                // velocityX and velocityZ hold the place the actor steps to,
                // and velocityY its climb.
                if (actor->motionFlags & ACTOR_FOLLOWS_TERRAIN)
                {
                    velocityX      = x + actor->velocityX;
                    velocityZ      = z + actor->velocityZ;
                    standing       = 0;
                    actor->carrier = NULL;
                    if (actor->priorityFlags
                        & ACTOR_PRIORITY_WALKS_ON_PLATFORMS)
                    {
                        ACTOR *other = RamHeapSlots->actors;
                        Sint32 i;

                        for (i = 0; i < ACTOR_COUNT; i++, other++)
                        {
                            Sint32 dy;

                            if (other->script == NULL)
                                continue;
                            if (!(other->priorityFlags
                                  & ACTOR_PRIORITY_PLATFORM))
                                continue;
                            if (other == actor)
                                continue;
                            if ((FIELD_METATILE(velocityX - other->x.fixed
                                                + toFIXED(8)))
                                != 0)
                                continue;
                            if ((FIELD_METATILE(velocityZ - other->z.fixed
                                                + toFIXED(8)))
                                != 0)
                                continue;
                            dy = y - other->y.fixed;
                            if ((dy - toFIXED(16) < 0 ? -(dy - toFIXED(16))
                                                      : dy - toFIXED(16))
                                > toFIXED(8) - 1)
                                continue;
                            standing       = 1;
                            ground         = other->y.fixed + toFIXED(16);
                            actor->carrier = (union FIELD_OBJECT *)other;
                            break;
                        }
                    }
                    if (!standing)
                        ground = fdMapGridGetTerrainHeight(
                            actor->layer, velocityX, velocityZ);
                    velocityY = ground - actor->groundHeight;
                    if (ground - y > -toFIXED(4))
                        y += velocityY;
                    if (velocityY < 0)
                        velocityY = -velocityY;
                    maximumChange = actor->acceleration / 2;
                    if (velocityY > maximumChange)
                        velocityY = maximumChange;
                    velocityY *= 3;
                    if (velocityY != 0
                        && !(actor->motionFlags & ACTOR_KEEPS_SPEED_ON_SLOPES)
                        && !standing)
                    {
                        dx    = actor->velocityX;
                        dy    = actor->velocityY;
                        dz    = actor->velocityZ;
                        speed = slSquartFX(slIWRAMMulFX(dx, dx)
                                           + slIWRAMMulFX(dy, dy)
                                           + slIWRAMMulFX(dz, dz));
                        if (speed != 0)
                        {
                            reducedSpeed = speed - velocityY;
                            if (reducedSpeed < 0)
                                reducedSpeed = 0;
                            ratio            = slDivFX(speed, reducedSpeed);
                            actor->velocityX = slIWRAMMulFX(dx, ratio);
                            actor->velocityY = slIWRAMMulFX(dy, ratio);
                            actor->velocityZ = slIWRAMMulFX(dz, ratio);
                        }
                    }
                    actor->groundHeight = ground;
                }

                // Gravity, and a bounce that loses energy on landing.
                if (actor->motionFlags & ACTOR_FALLS)
                {
                    ground = actor->groundHeight;
                    if (y > ground)
                        actor->velocityY -= actor->gravity;
                    if (y + actor->velocityY <= ground)
                    {
                        if (actor->velocityY < 0)
                        {
                            FIXED rebound =
                                -slIWRAMMulFX(actor->velocityY, actor->bounce);

                            actor->velocityY = rebound;
                            y                = ground - rebound;
                            if ((rebound < 0 ? -rebound : rebound)
                                <= actor->gravity)
                            {
                                y                = ground;
                                actor->velocityY = 0;
                            }
                        }
                        else
                        {
                            y = ground;
                        }
                    }
                }

                // Float: bob up and down on a triangle wave.
                if (actor->motionFlags & ACTOR_FLOATS)
                {
                    Uint32 phase = actor->bounce & (FLOAT_CYCLE_TICKS - 1);

                    if (actor->motionFlags & ACTOR_FLOATS_HIGH)
                        actor->velocityY = ActorScriptCycleTable[phase >> 1]
                                         * actor->gravity / FLOAT_HIGH_DIVISOR;
                    else
                        actor->velocityY = ActorScriptCycleTable[phase >> 1]
                                         * actor->gravity / FLOAT_DIVISOR;
                    actor->bounce++;
                }
            }
        }

        x += actor->velocityX;
        y += actor->velocityY;
        z += actor->velocityZ;
        if (actor->collisionFlags & ACTOR_BLOCKED_BY_SOLID)
        {
            pos[0] = x;
            pos[1] = y;
            pos[2] = z;
            if (fdActorScriptCheckOverlap(actor, pos) != 0)
            {
                actor->refused++;
                continue;
            }
            actor->refused = 0;
        }

        switch (actor->arrivalAxis)
        {
            case ARRIVAL_AXIS_X:
                if (x == actor->targetX
                    || ((actor->x.fixed - actor->targetX)
                        ^ (x - actor->targetX))
                           < 0)
                    arrivedAtTarget = 1;
                break;
            case ARRIVAL_AXIS_Y:
                if (y == actor->targetY
                    || ((actor->y.fixed - actor->targetY)
                        ^ (y - actor->targetY))
                           < 0)
                    arrivedAtTarget = 1;
                break;
            case ARRIVAL_AXIS_Z:
                if (z == actor->targetZ
                    || ((actor->z.fixed - actor->targetZ)
                        ^ (z - actor->targetZ))
                           < 0)
                    arrivedAtTarget = 1;
                break;
        }
        if (arrivedAtTarget != 0)
        {
            if (actor->snapToTarget != 0)
            {
                x                = actor->targetX;
                actor->velocityX = 0;
                z                = actor->targetZ;
                actor->velocityZ = 0;
                if (actor->motionFlags == 0)
                {
                    y                = actor->targetY;
                    actor->velocityY = 0;
                }
            }
            actor->targetX     = ACTOR_NO_TARGET;
            actor->targetY     = ACTOR_NO_TARGET;
            actor->targetZ     = ACTOR_NO_TARGET;
            actor->arrivalAxis = ARRIVAL_AXIS_NONE;
        }

        actor->stepX = x - actor->x.fixed;
        actor->stepY = y - actor->y.fixed;
        actor->stepZ = z - actor->z.fixed;
        SET_ACTOR_POSITION(actor, x, y, z);

        // Turn to face the direction of travel, at most a sixteenth of a turn a
        // tick.
        if (actor->steeringFlags & ACTOR_FACES_MOTION)
        {
            x = actor->velocityX;
            z = actor->velocityZ;
            if (x != 0 || z != 0)
            {
                Sint32 facingStep;
                Sint32 maximumFacingStep;

                facingStep        = (Sint16)(slAtan(z, x) - actor->facing);

                maximumFacingStep = FACING_STEP;
                if (facingStep > maximumFacingStep)
                    facingStep = maximumFacingStep;
                maximumFacingStep = -FACING_STEP;
                if (facingStep < maximumFacingStep)
                    facingStep = maximumFacingStep;
                actor->facing += facingStep;
            }
        }
    }
}

// Each tick: an actor that walks on platforms
// (ACTOR_PRIORITY_WALKS_ON_PLATFORMS) and rides one, its carrier, moves with
// the carrier's last step; one standing on it as it rises or sinks is set on
// its top, 16 pixels up.
void fdActorMoveWithCarriers(void)
{
    ACTOR *actor = RamHeapSlots->actors;
    Sint32 i;

    for (i = 0; i < ACTOR_COUNT; i++, actor++)
    {
        if (actor->script != NULL)
        {
            FIXED x = actor->x.fixed;
            FIXED y = actor->y.fixed;
            FIXED z = actor->z.fixed;

            if (actor->priorityFlags & ACTOR_PRIORITY_WALKS_ON_PLATFORMS)
            {
                ACTOR *carrier = (ACTOR *)actor->carrier;

                if (carrier != NULL)
                {
                    if (carrier->stepY != 0)
                    {
                        if (y == actor->groundHeight)
                        {
                            actor->groundHeight =
                                carrier->y.fixed + toFIXED(16);
                            y = actor->groundHeight;
                        }
                        else
                        {
                            actor->groundHeight += carrier->stepY;
                            y                   += carrier->stepY;
                        }
                    }
                    x += carrier->stepX;
                    z += carrier->stepZ;
                }
            }
            SET_ACTOR_POSITION(actor, x, y, z);
        }
    }
}

// Placing an actor, and sending it somewhere.

// Places the actor at (x, y, z), in 16.16 pixels, clears its movement target
// and stops it.
void fdActorSetPosAndResetMotion(ACTOR *actor, FIXED x, FIXED y, FIXED z)
{
    actor->z.fixed = z;
    actor->targetX = ACTOR_NO_TARGET;
    actor->targetY = ACTOR_NO_TARGET;
    actor->targetZ = ACTOR_NO_TARGET;
    actor->x.fixed = x;
    actor->y.fixed = y;
    SET_VELOCITY(actor, 0, 0, 0);
}

// Sends an actor towards (x, y, z), in 16.16 pixels. Within a pixel it arrives
// at once.
void fdActorSetMoveTarget(ACTOR *actor, FIXED x, FIXED y, FIXED z)
{
    Sint32 dx;
    FIXED  distance;
    Sint32 dz;
    Sint32 squaredZ;
    Sint32 dy;
    Uint8 *arrivalAxis;

    dx       = (x - actor->x.fixed) / toFIXED(1);
    dy       = (y - actor->y.fixed) / toFIXED(1);
    dz       = (z - actor->z.fixed) / toFIXED(1);
    squaredZ = dz * dz;
    distance = toFIXED(slSquartIWRAM(dx * dx + dy * dy + squaredZ));
    if (distance < toFIXED(16))
    {
        dx = x - actor->x.fixed;
        dy = y - actor->y.fixed;
        dz = z - actor->z.fixed;
        distance =
            slSquartFX(slMulFX(dx, dx) + slMulFX(dy, dy) + slMulFX(dz, dz));
    }
    if (distance < toFIXED(1))
    {
        SET_ACTOR_POSITION(actor, x, y, z);
        actor->targetX = ACTOR_NO_TARGET;
        actor->targetY = ACTOR_NO_TARGET;
        actor->targetZ = ACTOR_NO_TARGET;
        return;
    }
    if (actor->snapToTarget == 0)
    {
        FIXED brakingDistance;
        FIXED ratio;

        brakingDistance = slDivFX(
            actor->acceleration, slMulFX(actor->speedLimit, actor->speedLimit));
        if (distance > brakingDistance)
            brakingDistance = distance - brakingDistance / 2;
        else
            brakingDistance = distance / 2;
        ratio = slDivFX(distance, brakingDistance);
        x     = actor->x.fixed + slMulFX(x - actor->x.fixed, ratio);
        y     = actor->y.fixed + slMulFX(y - actor->y.fixed, ratio);
        z     = actor->z.fixed + slMulFX(z - actor->z.fixed, ratio);
    }
    actor->targetX = x;
    actor->targetY = y;
    actor->targetZ = z;
    dx             = x - actor->x.fixed;
    dy             = y - actor->y.fixed;
    dz             = z - actor->z.fixed;
    arrivalAxis    = &actor->arrivalAxis;
    *arrivalAxis   = ARRIVAL_AXIS_X;
    if ((dx < 0 ? -dx : dx) < (dz < 0 ? -dz : dz))
    {
        *arrivalAxis = ARRIVAL_AXIS_Z;
        dx           = dz;
    }
    if (actor->motionFlags == 0)
    {
        if (dx < 0)
            dx = -dx;
        if (dx < (dy < 0 ? -dy : dy))
            *arrivalAxis = ARRIVAL_AXIS_Y;
    }
}

// Lists those of the first RUNNING_LIST_SLOTS actors whose script is running,
// in slot order, ended by NULL; out holds one more.
void fdActorListRunning(ACTOR *actor, ACTOR **out)
{
    ACTOR *end = actor + RUNNING_LIST_SLOTS;

    do
    {
        // A running script's address is above 0xffff, so its upper half alone
        // tells a running actor from a free one.
        if (((Uint16 *)&actor->script)[1] != 0)
            *out++ = actor;
        actor++;
    } while (actor != end);
    *out = NULL;
}

#undef SCRIPT_COMMAND_MAX
#undef FLOAT_CYCLE_TICKS
#undef FLOAT_DIVISOR
#undef FLOAT_HIGH_DIVISOR
