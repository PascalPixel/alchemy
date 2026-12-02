// Actor script commands: waits, jumps, flags, moves and state values.
//
// Each `SC_` handler here is reached through ActorScriptCommandTable
// (actor_script.c), which fdActorUpdateAll and fdActorUpdateAllOnField call for
// each live actor; each returns 1 to run on and 0 to end the actor's tick (the
// protocol is in this folder's README).

#include "field_internal.h"

// The script commands' limits, distances and turns.
enum
{
    SCRIPT_LABEL_SEARCH_WORDS    = 1024,           // Script words a jump
                                                   // searches.
    SCRIPT_BLOCKED_MOVE_TICKS    = 60,             // Refused ticks SC_SYNC
                                                   // waits through.
    SCRIPT_WANDER_TRIES          = 7,              // Random points a wander
                                                   // tries a tick.
    SCRIPT_WANDER_PROBE_DISTANCE = toFIXED(8),     // The wander probes'
                                                   // distance, 8 pixels in
                                                   // 16.16: past the point for
                                                   // ground, and along the
                                                   // heading for solid actors
                                                   // (SC_WANDER_HOME).
    SCRIPT_WANDER_DIAGONAL_ANGLE = DEGtoANG(45),   // One eighth of a turn.
    SCRIPT_WANDER_SIDE_ANGLE     = DEGtoANG(90),   // One quarter of a turn.
    SCRIPT_HALF_TURN             = DEGtoANG(180),
    SCRIPT_APPROACH_DISTANCE     = 16,             // Whole pixels
                                                   // SC_APPROACH_WATCHED stays
                                                   // short of its watched
                                                   // actor.
    CAMERA_FOLLOW_FINE_DISTANCE  = toFIXED(64),    // Under 64 pixels (16.16)
                                                   // SC_CAMERA measures its
                                                   // distance in 16.16.
    CAMERA_FOLLOW_SNAP_DISTANCE  = toFIXED(1) / 4, // Within a quarter pixel
                                                   // (16.16) SC_CAMERA lands on
                                                   // its point.
    // Within half a pixel (16.16) SC_CAMERA takes the leader's height at once.
    CAMERA_FOLLOW_HEIGHT_SNAP    = toFIXED(1) / 2
};

// SC_LABEL and SC_TO differ only in bit 30; a jump searches for the label.
#define SCRIPT_LABEL_KEY_MASK 0xbfffffff

// SC_WAIT(n): waits n ticks; this tick counts as the first.
Sint32 fdActorScriptWait(ACTOR *actor)
{
    Sint16 commandCursor  = actor->scriptCursor;

    actor->wait           = actor->script[commandCursor + 1] - 1;
    actor->scriptCursor  += 2;
    return 0;
}

// SC_SYNC: waits until the actor arrives at its target, or until a solid actor
// has blocked it for 60 ticks (refused is the blocked count, which
// fdActorUpdateAllOnField raises).
Bool fdActorScriptWaitForArrival(ACTOR *actor)
{
    if (actor->refused > SCRIPT_BLOCKED_MOVE_TICKS - 1)
    {
        actor->refused = 0;
        actor->scriptCursor++;
        return TRUE;
    }
    if (fdActorIsTargetUnset(actor) != 0)
    {
        actor->scriptCursor++;
        return TRUE;
    }
    return FALSE;
}

// SC_CALL(fn): calls fn with the actor.
Bool fdActorScriptInvokeCallback(ACTOR *actor)
{
    Sint16         initCursor = actor->scriptCursor;
    SCRIPT_COMMAND callback   = (SCRIPT_COMMAND)actor->script[initCursor + 1];

    if (callback(actor) != 0)
        return FALSE;
    if (actor->scriptCursor == initCursor)
        actor->scriptCursor = actor->scriptCursor + 2;
    return TRUE;
}

// Returns the cursor just past the script's label key (SC_LABEL or SC_TO,
// matched without the bit that tells them apart), searching its first 1024
// words, or 0 (the start) when key is 0 or not found, so a missing label
// restarts the script. Clears the wait.
Sint32 fdActorScriptFindLabel(ACTOR *actor, Uint32 labelKey)
{
    Uint32 *scriptWords;
    Sint32  wordIndex;

    actor->wait = 0;
    if (labelKey == 0)
    {
        return 0;
    }

    labelKey    &= SCRIPT_LABEL_KEY_MASK;
    scriptWords  = (Uint32 *)actor->script;
    for (wordIndex = 0; wordIndex < SCRIPT_LABEL_SEARCH_WORDS; wordIndex++)
    {
        if (*scriptWords++ == labelKey)
        {
            return wordIndex + 1;
        }
    }
    return 0;
}

// SC_LOOP(n, to): jumps to label to until it has done so n - 1 times, then
// moves on; with n = SC_FOREVER it always jumps.
Sint32 fdActorScriptRepeatOrJump(ACTOR *actor)
{
    const Sint32 *arguments;
    Sint32        repeatLimit;
    Sint32        jumpKey;
    Sint32        nextCount;

    arguments   = &actor->script[actor->scriptCursor + 1];
    repeatLimit = *arguments++;
    jumpKey     = *arguments;
    if (repeatLimit == SC_FOREVER)
    {
        actor->scriptCursor = fdActorScriptFindLabel(actor, jumpKey);
    }
    else
    {
        nextCount          = actor->repeatCount + 1;
        actor->repeatCount = nextCount;
        if ((Uint8)nextCount < (Sint16)repeatLimit)
        {
            actor->scriptCursor = fdActorScriptFindLabel(actor, jumpKey);
        }
        else
        {
            actor->repeatCount   = 0;
            actor->scriptCursor += 3;
        }
    }
    return 1;
}

// SC_JUMP(to): jumps to label to.
Sint32 fdActorScriptJumpToLabel(ACTOR *actor)
{
    actor->scriptCursor =
        fdActorScriptFindLabel(actor, actor->script[actor->scriptCursor + 1]);
    return 1;
}

// SC_IF(to): jumps to label to when the last test was true.
Sint32 fdActorScriptJumpIfTrue(ACTOR *actor)
{
    Sint32        commandCursor = actor->scriptCursor;
    const Sint32 *script        = actor->script;
    Uint32        labelKey      = script[commandCursor + 1];

    if (actor->conditionResult != 0)
    {
        actor->scriptCursor = fdActorScriptFindLabel(actor, labelKey);
    }
    else
    {
        actor->scriptCursor += 2;
    }
    return 1;
}

// SC_IFNOT(to): jumps to label to when the last test was false.
Sint32 fdActorScriptJumpIfFalse(ACTOR *actor)
{
    Sint32        commandCursor = actor->scriptCursor;
    const Sint32 *script        = actor->script;
    Uint32        labelKey      = script[commandCursor + 1];

    if (actor->conditionResult == 0)
    {
        actor->scriptCursor = fdActorScriptFindLabel(actor, labelKey);
    }
    else
    {
        actor->scriptCursor += 2;
    }
    return 1;
}

// SC_END: hands the actor back to the idle script, ActorScriptEndScript, whose
// lone SC_END runs again each tick. Returns 0.
Sint32 fdActorScriptEnd(ACTOR *actor)
{
    actor->script       = ActorScriptEndScript;
    actor->scriptCursor = 0;
    return 0;
}

// SC_FLAG_CHECK(f): tests game flag f.
Sint32 fdActorScriptTestFlag(ACTOR *actor)
{
    actor->conditionResult =
        gmFlagGetStub(actor->script[actor->scriptCursor + 1]);
    actor->scriptCursor += 2;
    return 1;
}

// Defines a flag command: stores the flag's current value in conditionResult,
// then changes the flag with change.
#define SCRIPT_DEFINE_FLAG_COMMAND(name, change)                               \
    Sint32 name(ACTOR *actor)                                                  \
    {                                                                          \
        Sint32 flagId;                                                         \
        flagId                 = actor->script[actor->scriptCursor + 1];       \
        actor->conditionResult = gmFlagGetStub(flagId);                        \
        change(flagId);                                                        \
        actor->scriptCursor += 2;                                              \
        return 1;                                                              \
    }

// SC_FLAG_ON(f): tests game flag f, then sets it.
SCRIPT_DEFINE_FLAG_COMMAND(fdActorScriptSetFlagAndTest, gmFlagSetStub)
// SC_FLAG_OFF(f): tests game flag f, then clears it.
SCRIPT_DEFINE_FLAG_COMMAND(fdActorScriptClearFlagAndTest, gmFlagClearStub)

// SC_FLAG_REV(f): tests game flag f, then flips it.
Sint32 fdActorScriptToggleFlagAndTest(ACTOR *actor)
{
    Sint32 flagId;
    Sint32 prevFlagsValue;

    flagId                 = actor->script[actor->scriptCursor + 1];
    prevFlagsValue         = gmFlagGetStub(flagId);
    actor->conditionResult = prevFlagsValue;
    if ((Uint8)prevFlagsValue == 1)
    {
        gmFlagClearStub(flagId);
    }
    else
    {
        gmFlagSetStub(flagId);
    }
    actor->scriptCursor += 2;
    return 1;
}

// SC_ANIMATION(v): switches the actor's sprites to animation v.
Sint32 fdActorScriptSetAnimation(ACTOR *actor)
{
    fdActorSelectAnimation(actor, actor->script[actor->scriptCursor + 1]);
    actor->scriptCursor += 2;
    return 1;
}

// SC_RELEASE: releases the actor through fdActorRelease, which releases its
// sprites and zeroes its slot.
Sint32 fdActorScriptRelease(ACTOR *actor)
{
    fdActorRelease(actor);
    return 0;
}

// SC_NOP(v): does nothing with its operand.
Sint32 fdActorScriptNoOperation(ACTOR *actor)
{
    actor->scriptCursor += 2;
    return 1;
}

// SC_SE(n): sends sound command n.
Sint32 fdActorScriptPlaySound(ACTOR *actor)
{
    sySoundPlayStub(actor->script[actor->scriptCursor + 1]);
    actor->scriptCursor += 2;
    return 1;
}

// Returns -1 when the actor, moved to pos (x, y, z), would overlap a solid
// actor (ACTOR_SOLID), each radius less 2 pixels; otherwise 0.
Sint32 fdActorScriptCheckOverlap(ACTOR *actor, Sint32 *pos)
{
    Sint32 actorIndex;
    ACTOR *candidate = ActorsWork;

    for (actorIndex = 0; actorIndex < ACTOR_COUNT; actorIndex++, candidate++)
    {
        if (candidate->script != NULL
            && (candidate->collisionFlags & ACTOR_SOLID) && candidate != actor)
        {
            if (fdCheckSpheresOverlap(&candidate->x.fixed,
                                      candidate->radius - 2,
                                      pos,
                                      actor->radius - 2)
                >= 0)
                return -1;
        }
    }
    return 0;
}

// Returns the first solid actor that the actor, moved to pos, would overlap, as
// fdActorScriptCheckOverlap tests, or NULL.
ACTOR *fdActorScriptFindOverlappingActor(ACTOR *actor, Sint32 *pos)
{
    Sint32 actorIndex;
    ACTOR *candidate = ActorsWork;

    for (actorIndex = 0; actorIndex < ACTOR_COUNT; actorIndex++, candidate++)
    {
        if (candidate->script != NULL
            && (candidate->collisionFlags & ACTOR_SOLID) && candidate != actor)
        {
            if (fdCheckSpheresOverlap(&candidate->x.fixed,
                                      candidate->radius - 2,
                                      pos,
                                      actor->radius - 2)
                >= 0)
                return candidate;
        }
    }
    return NULL;
}

// SC_POSITION's and SC_MOVE's shared body: calls applyPos with the command's
// (x, y, z) and steps past them.
static __inline__ Sint32 fdActorScriptApplyPosCommand(
    ACTOR *actor, void (*applyPos)(ACTOR *actor, Sint32 x, Sint32 y, Sint32 z))
{
    Sint32        x;
    Sint32        y;
    Sint32        z;
    const Sint32 *coordinates;

    coordinates = actor->script + actor->scriptCursor;
    coordinates++;
    x = *coordinates;
    coordinates++;
    y = *coordinates;
    coordinates++;
    z = *coordinates;
    applyPos(actor, x, y, z);
    actor->scriptCursor += 4;
    return 1;
}

// SC_POSITION(x, y, z): places the actor at (x, y, z) and stops it.
Sint32 fdActorScriptSetPosAndResetMotion(ACTOR *actor)
{
    return fdActorScriptApplyPosCommand(actor, fdActorSetPosAndResetMotion);
}

// SC_MOVE(x, y, z): sends the actor towards (x, y, z).
Sint32 fdActorScriptMove(ACTOR *actor)
{
    return fdActorScriptApplyPosCommand(actor, fdActorSetMoveTarget);
}

// SC_MOVE_BY(x, y, z): sends the actor towards its position plus (x, y, z).
Sint32 fdActorScriptMoveBy(ACTOR *actor)
{
    Uint8  *commandBytes = (Uint8 *)(actor->script + actor->scriptCursor);
    Sint32 *arguments    = (Sint32 *)(commandBytes + 4);
    Sint32  deltaX       = *arguments++;
    Sint32  deltaY       = *arguments++;
    Sint32  deltaZ       = *arguments;

    fdActorSetMoveTarget(actor,
                         actor->x.fixed + deltaX,
                         actor->y.fixed + deltaY,
                         actor->z.fixed + deltaZ);
    actor->scriptCursor += 4;
    return 1;
}

// SC_FACE_WATCHED: turns the actor to face its watched actor across the ground.
Sint32 fdActorScriptFaceWatched(ACTOR *actor)
{
    ACTOR *target;

    target        = (ACTOR *)actor->watchedActor;
    actor->facing = syAtan((target->z.fixed - actor->z.fixed),
                           (target->x.fixed - actor->x.fixed));
    actor->scriptCursor++;
    return 1;
}

// SC_MOVE_TO_WATCHED: sends the actor towards its watched actor.
Sint32 fdActorScriptMoveToWatched(ACTOR *actor)
{
    ACTOR *target;

    target = (ACTOR *)actor->watchedActor;
    fdActorSetMoveTarget(
        actor, target->x.fixed, target->y.fixed, target->z.fixed);
    actor->scriptCursor++;
    return 1;
}

// SC_MOVE_LOCAL(a, b): sends the actor towards its position plus an offset that
// is never filled in; the operands are skipped unread.
Sint32 fdActorScriptMoveLocal(ACTOR *actor)
{
    Sint32 localOffset[3];

    // BUG: offset is never set, so the target is the position plus whatever the
    // stack held.
#if FIX_UNINITIALIZED_READ
    localOffset[0] = localOffset[1] = localOffset[2] = 0;
#endif
    fdActorSetMoveTarget(actor,
                         actor->x.fixed + localOffset[0],
                         actor->y.fixed + localOffset[1],
                         actor->z.fixed + localOffset[2]);
    actor->scriptCursor += 3;
    return 1;
}

// SC_CAMERA: keeps the camera actor on its leader (watchedActor), clamped so
// the view stays on the map.
Sint32 fdCameraFollowLeaderInBounds(ACTOR *cameraActor)
{
    ACTOR                 *leader;
    MAP_GRID_SCROLL_STATE *grid;
    Sint32                 minX;
    FIXED                  minZ;
    Sint32                 maxX;
    FIXED                  maxZ;
    FIXED                  x;
    FIXED                  y;
    FIXED                  z;
    Sint32                 dz;
    Sint32                 dy;
    Sint32                 dx;
    FIXED                  distance;
    FIXED                  moveStep;

    // The map's camera bounds, which fdMapGridUpdateLayerScroll also keeps the
    // view in.
    grid   = MapGridState[0];
    leader = (ACTOR *)cameraActor->watchedActor;
    // UB: the bounds read the leader's height before the null check below.
#if FIX_NULL_DEREFERENCE
    if (leader == NULL)
    {
        cameraActor->motionFlags = 0;
        cameraActor->scriptCursor++;
        return 1;
    }
#endif
    // A layered map draws a point at screen row z - y, so the z bounds move
    // with the leader's height and the clamp keeps that row inside the map.
    minX = grid->minX + FIELD_VIEW_FOCUS_X;
    minZ = grid->minY + leader->y.fixed + FIELD_VIEW_FOCUS_Y;
    maxX = grid->maxX - FIELD_VIEW_FOCUS_X;
    maxZ =
        grid->maxY + leader->y.fixed - (FIELD_VIEW_HEIGHT - FIELD_VIEW_FOCUS_Y);
    cameraActor->motionFlags = 0;
    if (leader != NULL && leader->script != NULL)
    {
        x                    = leader->x.fixed;
        y                    = leader->y.fixed;
        z                    = leader->z.fixed;
        cameraActor->targetX = ACTOR_NO_TARGET;
        cameraActor->targetY = ACTOR_NO_TARGET;
        cameraActor->targetZ = ACTOR_NO_TARGET;
        if (x < minX)
            x = minX;
        if (z < minZ)
            z = minZ;
        if (x > maxX)
            x = maxX;
        if (z > maxZ)
            z = maxZ;
        if (cameraActor->timer != 0)
        {
            SET_ACTOR_POSITION(cameraActor, x, y, z);
        }
        else
        {
            // The distance in the XZ plane.
            dx       = (x - cameraActor->x.fixed) / toFIXED(1);
            // LEFTOVER(template): this whole-pixel dy, overwritten below and
            // not used for the distance, as fdActorSetMoveTarget
            // (field_actor_motion.c) computes the same three whole-pixel deltas
            // and uses y's in its distance; as the line removed.
            dy       = (y - cameraActor->y.fixed) / toFIXED(1);
            dz       = (z - cameraActor->z.fixed) / toFIXED(1);
            distance = toFIXED(sySquartIWRAM(dx * dx + dz * dz));
            dx       = x - cameraActor->x.fixed;
            dy       = y - cameraActor->y.fixed;
            dz       = z - cameraActor->z.fixed;
            // The whole-pixel root is coarse; under 64 pixels the distance is
            // measured again in 16.16 for a finer result.
            if (distance < CAMERA_FOLLOW_FINE_DISTANCE)
                distance = sySquartFX(syMulFX(dx, dx) + syMulFX(dz, dz));
            if ((moveStep = distance / 8) > cameraActor->speedLimit)
                moveStep = cameraActor->speedLimit;
            // Within a quarter pixel the camera snaps to the point.
            if (distance < CAMERA_FOLLOW_SNAP_DISTANCE)
            {
                cameraActor->x.fixed = x;
                cameraActor->z.fixed = z;
            }
            else
            {
                // Shorten the offset to moveStep along the same direction: dx
                // over the distance is a 16.16 fraction, times the step.
                if (distance > moveStep)
                {
                    dx = syMulFX(syDivFX(distance, dx), moveStep);
                    dz = syMulFX(syDivFX(distance, dz), moveStep);
                }
                cameraActor->x.fixed += dx;
                cameraActor->z.fixed += dz;
            }
            // Height follows at once within half a pixel, else a quarter a
            // tick.
            if ((dy < 0 ? -dy : dy) > CAMERA_FOLLOW_HEIGHT_SNAP)
                dy /= 4;
            cameraActor->y.fixed += dy;
        }
    }
    cameraActor->scriptCursor++;
    return 1;
}

// SC_APPROACH_WATCHED: follows the watched actor at its speed.
Bool fdActorApproachWatchedActor(ACTOR *actor)
{
    Sint32 distancePixels;
    FIXED  moveZ;
    FIXED  dx;
    FIXED  dz;
    Sint32 deltaZPixels;
    Sint32 deltaXPixels;
    Sint32 remainingDistance;
    FIXED  moveX;
    ACTOR *watchedActor;

    watchedActor        = (ACTOR *)actor->watchedActor;
    actor->speedLimit   = watchedActor->speedLimit;
    actor->acceleration = watchedActor->acceleration;
    dx                  = watchedActor->x.fixed - actor->x.fixed;
    dz                  = watchedActor->z.fixed - actor->z.fixed;
    deltaXPixels        = FIXEDtoINT(dx);
    deltaZPixels        = FIXEDtoINT(dz);
    distancePixels      = sySquartIWRAM((deltaXPixels * deltaXPixels)
                                        + (deltaZPixels * deltaZPixels));
    // Further than 16 pixels: aim at the point 16 pixels short of the watched
    // actor along the line to it (the 16.16 offset scaled by the whole-pixel
    // ratio) and run on to SC_WAIT(1); otherwise stand and stay on this
    // command.
    if (distancePixels > SCRIPT_APPROACH_DISTANCE)
    {
        remainingDistance = distancePixels - SCRIPT_APPROACH_DISTANCE;
        moveX             = dx * remainingDistance / distancePixels;
        moveZ             = dz * remainingDistance / distancePixels;
        fdActorSetMoveTarget(actor,
                             actor->x.fixed + moveX,
                             actor->y.fixed,
                             actor->z.fixed + moveZ);
        fdActorSelectAnimation(actor, ANIM_WALK);
        actor->scriptCursor++;
        return TRUE;
    }
    fdActorSelectAnimation(actor, ANIM_STAND);
    return FALSE;
}

// SC_WANDER(base, range, limit): walks to a random point base to base + range
// away, within 90 degrees either side of the way it faces, that no solid actor
// or wall blocks, with clear ground 8 pixels further at 45 degrees either side,
// and within limit pixels of home.
Bool fdActorWander(ACTOR *actor)
{
    FIELD_POS     candidatePos;
    FIELD_POS     probePos;
    Sint32        minimumDistance;
    const Sint32 *operands;
    Sint32        distanceRange;
    Sint32        homeRadiusSquared;
    FIXED         travelDistance;
    Sint32        heading;
    Sint32        attempts;
    Sint32        dx;
    Sint32        dz;
#if FIX_WANDER_AHEAD_PROBE
    Sint32 aheadBlocked;
#endif

    // base and range are 16.16 pixels; limit is compared in whole pixels,
    // against homeX and homeZ.
    operands          = &actor->script[actor->scriptCursor + 1];
    minimumDistance   = *operands++;
    distanceRange     = *operands++;
    homeRadiusSquared = *operands / toFIXED(1);
    attempts          = 0;
    homeRadiusSquared = homeRadiusSquared * homeRadiusSquared;
retry:
    attempts++;
    if (attempts <= SCRIPT_WANDER_TRIES)
    {
        SET_POSITION(
            &candidatePos, actor->x.fixed, actor->y.fixed, actor->z.fixed);
        // syRandom is a 16.16 fraction below 1, so the distance is base plus up
        // to range.
        travelDistance = minimumDistance + syMulFX(syRandom(), distanceRange);
        heading        = actor->facing + (syRandom() >> 2) - (syRandom() >> 2);
        syVectorAddPolarOffset(travelDistance, heading, (FIXED *)&candidatePos);
        if (fdActorScriptCheckOverlap(actor, (Sint32 *)&candidatePos) != 0
            || fdMapGridCheckCollision(actor, &candidatePos) != COLLISION_NONE)
            goto retry;
        // Probes 8 pixels past the point, ahead and at 45 degrees
        // (DEGtoANG(45)) either side.
        travelDistance += SCRIPT_WANDER_PROBE_DISTANCE;
        SET_POSITION(&probePos, actor->x.fixed, actor->y.fixed, actor->z.fixed);
        syVectorAddPolarOffset(travelDistance, heading, (FIXED *)&probePos);
        // BUG: the probe straight ahead is placed but never tested, so only the
        // two at 45 degrees need clear ground; SC_WANDER_HOME tests all three.
#if FIX_WANDER_AHEAD_PROBE
        aheadBlocked = fdMapGridCheckCollision(actor, &probePos);
#endif
        SET_POSITION(&probePos, actor->x.fixed, actor->y.fixed, actor->z.fixed);
        syVectorAddPolarOffset(travelDistance,
                               heading + SCRIPT_WANDER_DIAGONAL_ANGLE,
                               (FIXED *)&probePos);
#if FIX_WANDER_AHEAD_PROBE
        if (aheadBlocked != 0
            || fdMapGridCheckCollision(actor, &probePos) != COLLISION_NONE)
#else
        if (fdMapGridCheckCollision(actor, &probePos) != COLLISION_NONE)
#endif
            goto retry;
        SET_POSITION(&probePos, actor->x.fixed, actor->y.fixed, actor->z.fixed);
        syVectorAddPolarOffset(travelDistance,
                               heading - SCRIPT_WANDER_DIAGONAL_ANGLE,
                               (FIXED *)&probePos);
        if (fdMapGridCheckCollision(actor, &probePos) != COLLISION_NONE)
            goto retry;
        // FAKEMATCH(dead): the offsets in both arms of a test of actor.
        if (actor != 0)
        {
            dx = candidatePos.x / toFIXED(1) - actor->homeX;
            dz = candidatePos.z / toFIXED(1) - actor->homeZ;
        }
        else
        {
            dx = candidatePos.x / toFIXED(1) - actor->homeX;
            dz = candidatePos.z / toFIXED(1) - actor->homeZ;
        }
        if (dx * dx + dz * dz > homeRadiusSquared)
            goto retry;
    }
    else
    {
        // Out of tries: face the other way (half a turn) and stay on this
        // command, to try again next tick.
        actor->facing += SCRIPT_HALF_TURN;
        actor->wait    = 1;
        return FALSE;
    }
    fdActorSetMoveTarget(actor, candidatePos.x, candidatePos.y, candidatePos.z);
    actor->scriptCursor += 4;
    return TRUE;
}

// SC_WANDER_HOME(base, range, limit): wanders as SC_WANDER does, testing more
// ground around the point, while it is within limit pixels of home; outside
// that, or when no point works, it heads back towards home.
Sint32 fdActorScriptWanderNearHome(ACTOR *actor)
{
    FIELD_POS     candidatePosition;
    FIELD_POS     probePosition;
    Sint32        minimumDistance;
    const Sint32 *operands;
    Sint32        distanceRange;
    Sint32        homeRadiusSquared;
    FIXED         travelDistance;
    Uint16        heading;
    Uint16        angle;
    Sint32        attempts;
    Sint32        dx;
    Sint32        dz;

    operands           = &actor->script[actor->scriptCursor + 1];
    minimumDistance    = *operands++;
    distanceRange      = *operands++;
    homeRadiusSquared  = *operands / toFIXED(1);
    angle              = actor->facing;
    homeRadiusSquared *= homeRadiusSquared;
    attempts           = 0;
    dx                 = actor->x.fixed / toFIXED(1) - actor->homeX;
    dz                 = actor->z.fixed / toFIXED(1) - actor->homeZ;
    if (dx * dx + dz * dz <= homeRadiusSquared)
    {
    roam:
        attempts++;
        if (attempts <= SCRIPT_WANDER_TRIES)
        {
            travelDistance =
                minimumDistance + syMulFX(syRandom(), distanceRange);
            heading = angle + (syRandom() >> 2) - (syRandom() >> 2);
            SET_POSITION(&candidatePosition,
                         actor->x.fixed,
                         actor->y.fixed,
                         actor->z.fixed);
            // First no solid actor 8 pixels along the heading, then the point
            // itself, then clear ground 8 pixels past it ahead, at 45 degrees
            // and at 90 degrees either side.
            syVectorAddPolarOffset(SCRIPT_WANDER_PROBE_DISTANCE,
                                   heading,
                                   (FIXED *)&candidatePosition);
            if (fdActorScriptCheckOverlap(actor, (Sint32 *)&candidatePosition)
                != 0)
                goto roam;
            SET_POSITION(&candidatePosition,
                         actor->x.fixed,
                         actor->y.fixed,
                         actor->z.fixed);
            syVectorAddPolarOffset(
                travelDistance, heading, (FIXED *)&candidatePosition);
            if (fdMapGridCheckCollision(actor, &candidatePosition)
                != COLLISION_NONE)
                goto roam;
            probePosition.x  = actor->x.fixed;
            probePosition.y  = actor->y.fixed;
            travelDistance  += SCRIPT_WANDER_PROBE_DISTANCE;
            probePosition.z  = actor->z.fixed;
            syVectorAddPolarOffset(
                travelDistance, heading, (FIXED *)&probePosition);
            if (fdMapGridCheckCollision(actor, &probePosition)
                != COLLISION_NONE)
                goto roam;
            SET_POSITION(
                &probePosition, actor->x.fixed, actor->y.fixed, actor->z.fixed);
            syVectorAddPolarOffset(travelDistance,
                                   heading + SCRIPT_WANDER_DIAGONAL_ANGLE,
                                   (FIXED *)&probePosition);
            if (fdMapGridCheckCollision(actor, &probePosition)
                != COLLISION_NONE)
                goto roam;
            SET_POSITION(
                &probePosition, actor->x.fixed, actor->y.fixed, actor->z.fixed);
            syVectorAddPolarOffset(travelDistance,
                                   heading - SCRIPT_WANDER_DIAGONAL_ANGLE,
                                   (FIXED *)&probePosition);
            if (fdMapGridCheckCollision(actor, &probePosition)
                != COLLISION_NONE)
                goto roam;
            SET_POSITION(
                &probePosition, actor->x.fixed, actor->y.fixed, actor->z.fixed);
            syVectorAddPolarOffset(travelDistance,
                                   heading + SCRIPT_WANDER_SIDE_ANGLE,
                                   (FIXED *)&probePosition);
            if (fdMapGridCheckCollision(actor, &probePosition)
                != COLLISION_NONE)
                goto roam;
            SET_POSITION(
                &probePosition, actor->x.fixed, actor->y.fixed, actor->z.fixed);
            syVectorAddPolarOffset(travelDistance,
                                   heading - SCRIPT_WANDER_SIDE_ANGLE,
                                   (FIXED *)&probePosition);
            if (fdMapGridCheckCollision(actor, &probePosition)
                != COLLISION_NONE)
                goto roam;
            dx = candidatePosition.x / toFIXED(1) - actor->homeX;
            dz = candidatePosition.z / toFIXED(1) - actor->homeZ;
            if (dx * dx + dz * dz > homeRadiusSquared)
                goto roam;
            actor->collisionFlags |= ACTOR_PUSHABLE;
            fdActorSetMoveTarget(actor,
                                 candidatePosition.x,
                                 candidatePosition.y,
                                 candidatePosition.z);
            goto done;
        }
    }
    // Head back: aim opposite the angle from home to the actor (dx and dz as
    // measured at the start, or at the last point found too far from home),
    // with the same spread, testing only the near and far points.
    attempts = 0;
    angle    = (Uint16)syAtan(dz, dx) + SCRIPT_HALF_TURN;
back:
    attempts++;
    if (attempts <= SCRIPT_WANDER_TRIES)
    {
        travelDistance = minimumDistance + syMulFX(syRandom(), distanceRange);
        heading        = angle + (syRandom() >> 2) - (syRandom() >> 2);
        SET_POSITION(
            &candidatePosition, actor->x.fixed, actor->y.fixed, actor->z.fixed);
        syVectorAddPolarOffset(
            SCRIPT_WANDER_PROBE_DISTANCE, heading, (FIXED *)&candidatePosition);
        if (fdActorScriptCheckOverlap(actor, (Sint32 *)&candidatePosition) != 0)
            goto back;
        SET_POSITION(
            &candidatePosition, actor->x.fixed, actor->y.fixed, actor->z.fixed);
        syVectorAddPolarOffset(
            travelDistance, heading, (FIXED *)&candidatePosition);
        if (fdMapGridCheckCollision(actor, &candidatePosition)
            != COLLISION_NONE)
            goto back;
        actor->collisionFlags &= ~ACTOR_PUSHABLE;
        fdActorSetMoveTarget(actor,
                             candidatePosition.x,
                             candidatePosition.y,
                             candidatePosition.z);
    }
done:
    actor->scriptCursor += 4;
    return 1;
}

// What a state value handler does with its value, for SC_SET, SC_ADD and SC_CMP
// in turn.
typedef enum SCRIPT_OPERAND_OPERATION
{
    SCRIPT_OPERAND_SET,
    SCRIPT_OPERAND_ADD,
    SCRIPT_OPERAND_COMPARE // sets conditionResult to 1 when equal, else 0
} SCRIPT_OPERAND_OPERATION;

// Defines the handler for a 32-bit state value: set it, add to it, or compare
// it (into conditionResult).
#define SCRIPT_DEFINE_OPERAND_WORD(name, field)                                \
    void name(SCRIPT_OPERANDS *operands, Sint32 operation, Sint32 value)       \
    {                                                                          \
        if (operation == SCRIPT_OPERAND_SET)                                   \
        {                                                                      \
            operands->field = value;                                           \
            return;                                                            \
        }                                                                      \
        if (operation == SCRIPT_OPERAND_ADD)                                   \
        {                                                                      \
            operands->field += value;                                          \
            return;                                                            \
        }                                                                      \
        operands->conditionResult = operands->field == value;                  \
    }

// The same for an address: an add steps by value words (value * 4 bytes).
#define SCRIPT_DEFINE_OPERAND_ADDRESS(name, field)                             \
    void name(SCRIPT_OPERANDS *operands, Sint32 operation, Sint32 value)       \
    {                                                                          \
        if (operation == SCRIPT_OPERAND_SET)                                   \
        {                                                                      \
            operands->field = value;                                           \
            return;                                                            \
        }                                                                      \
        if (operation == SCRIPT_OPERAND_ADD)                                   \
        {                                                                      \
            operands->field += value * 4;                                      \
            return;                                                            \
        }                                                                      \
        operands->conditionResult = operands->field == value;                  \
    }

// The same for an 8- or 16-bit value: a compare narrows value to its type.
#define SCRIPT_DEFINE_OPERAND_NARROW(name, field, type)                        \
    void name(SCRIPT_OPERANDS *operands, Sint32 operation, Sint32 value)       \
    {                                                                          \
        if (operation == SCRIPT_OPERAND_SET)                                   \
        {                                                                      \
            operands->field = value;                                           \
        }                                                                      \
        else if (operation == SCRIPT_OPERAND_ADD)                              \
        {                                                                      \
            operands->field += value;                                          \
        }                                                                      \
        else                                                                   \
        {                                                                      \
            operands->conditionResult = operands->field == (type)value;        \
        }                                                                      \
    }

// The state value handlers, one for each SW_ value of ACTOR_SCRIPT_VALUE (see
// ActorScriptOperandHandlerTable in actor_script_operands.c): each sets, adds
// to or compares the actor field it is named for. The two addresses, the script
// and the sprite, add value * 4.
SCRIPT_DEFINE_OPERAND_ADDRESS(fdActorScriptSetOrCompareScriptAddress,
                              scriptAddr)

// SW_CURSOR: its add and compare take the cursor as a signed halfword.
void fdActorScriptSetOrCompareCursor(SCRIPT_OPERANDS *operands,
                                     Sint32           operation,
                                     Sint32           value)
{
    if (operation == SCRIPT_OPERAND_SET)
    {
        operands->cursor = value;
    }
    else if (operation == SCRIPT_OPERAND_ADD)
    {
        operands->cursor = ((Sint16)operands->cursor + value);
    }
    else
    {
        operands->conditionResult = (Sint16)operands->cursor == (Sint16)value;
    }
}

// SW_FACING; ActorScriptOperandHandlerTable also files the unnamed values 2 and
// 4 under it.
SCRIPT_DEFINE_OPERAND_NARROW(fdActorScriptSetOrCompareFacing, facing, Uint16)
SCRIPT_DEFINE_OPERAND_WORD(fdActorScriptSetOrCompareX, x)
SCRIPT_DEFINE_OPERAND_WORD(fdActorScriptSetOrCompareY, y)
SCRIPT_DEFINE_OPERAND_WORD(fdActorScriptSetOrCompareZ, z)

// SW_RADIUS: its compare takes value as a signed halfword.
void fdActorScriptSetOrCompareRadius(SCRIPT_OPERANDS *operands,
                                     Sint32           operation,
                                     Sint32           value)
{
    if (operation == SCRIPT_OPERAND_SET)
    {
        operands->radius = value;
        return;
    }
    if (operation == SCRIPT_OPERAND_ADD)
    {
        operands->radius += value;
        return;
    }
    operands->conditionResult = operands->radius == (Sint16)value;
}

SCRIPT_DEFINE_OPERAND_WORD(fdActorScriptSetOrCompareScaleX, scaleX)
// SW_SCALE_Y; the table also files the unnamed value 11 under it.
SCRIPT_DEFINE_OPERAND_WORD(fdActorScriptSetOrCompareScaleY, scaleY)
SCRIPT_DEFINE_OPERAND_WORD(fdActorScriptSetOrCompareVelocityX, velocityX)
SCRIPT_DEFINE_OPERAND_WORD(fdActorScriptSetOrCompareVelocityY, velocityY)
SCRIPT_DEFINE_OPERAND_WORD(fdActorScriptSetOrCompareVelocityZ, velocityZ)
SCRIPT_DEFINE_OPERAND_WORD(fdActorScriptSetOrCompareSpeedLimit, speedLimit)
SCRIPT_DEFINE_OPERAND_WORD(fdActorScriptSetOrCompareAcceleration, acceleration)
SCRIPT_DEFINE_OPERAND_WORD(fdActorScriptSetOrCompareTargetX, targetX)
SCRIPT_DEFINE_OPERAND_WORD(fdActorScriptSetOrCompareTargetY, targetY)
SCRIPT_DEFINE_OPERAND_WORD(fdActorScriptSetOrCompareTargetZ, targetZ)
SCRIPT_DEFINE_OPERAND_WORD(fdActorScriptSetOrCompareBounce, bounce)
SCRIPT_DEFINE_OPERAND_WORD(fdActorScriptSetOrCompareGravity, gravity)
SCRIPT_DEFINE_OPERAND_WORD(fdActorScriptSetOrCompareTerrainHeight, groundHeight)
SCRIPT_DEFINE_OPERAND_WORD(fdActorScriptSetOrCompareSceneWord, sceneWord)
SCRIPT_DEFINE_OPERAND_ADDRESS(fdActorScriptSetOrCompareSprite, sprite)
SCRIPT_DEFINE_OPERAND_NARROW(fdActorScriptSetOrCompareSpriteStorageKind,
                             spriteStorageKind,
                             Uint8)
SCRIPT_DEFINE_OPERAND_NARROW(fdActorScriptSetOrCompareMotionFlags,
                             motionFlags,
                             Uint8)
SCRIPT_DEFINE_OPERAND_NARROW(fdActorScriptSetOrCompareArrivalAxis,
                             arrivalAxis,
                             Uint8)
SCRIPT_DEFINE_OPERAND_NARROW(fdActorScriptSetOrCompareConditionResult,
                             conditionResult,
                             Uint8)
SCRIPT_DEFINE_OPERAND_NARROW(fdActorScriptSetOrCompareSnapToTarget,
                             snapToTarget,
                             Uint8)
SCRIPT_DEFINE_OPERAND_NARROW(fdActorScriptSetOrCompareCollisionFlags,
                             collisionFlags,
                             Uint8)
SCRIPT_DEFINE_OPERAND_NARROW(fdActorScriptSetOrCompareSteeringFlags,
                             steeringFlags,
                             Uint8)
SCRIPT_DEFINE_OPERAND_NARROW(fdActorScriptSetOrComparePaused, paused, Uint8)
SCRIPT_DEFINE_OPERAND_NARROW(fdActorScriptSetOrCompareRepeatCount,
                             repeatCount,
                             Uint8)
SCRIPT_DEFINE_OPERAND_NARROW(fdActorScriptSetOrCompareWait, wait, Sint16)
SCRIPT_DEFINE_OPERAND_NARROW(fdActorScriptSetOrCompareTimer, timer, Sint16)
SCRIPT_DEFINE_OPERAND_NARROW(fdActorScriptSetOrCompareUserValue,
                             userValue,
                             Sint16)
SCRIPT_DEFINE_OPERAND_WORD(fdActorScriptSetOrCompareWatchedActor, watchedActor)
SCRIPT_DEFINE_OPERAND_WORD(fdActorScriptSetOrCompareUpdateAddress, update)
SCRIPT_DEFINE_OPERAND_NARROW(fdActorScriptSetOrCompareSceneCount,
                             sceneCount,
                             Uint8)
SCRIPT_DEFINE_OPERAND_NARROW(fdActorScriptSetOrCompareSceneByte,
                             sceneByte,
                             Uint8)

// Reads the two words after the command (a state value number and a value) and
// passes operation to that value's handler.
static __inline__ Sint32
fdActorScriptApplyOperandCommand(SCRIPT_OPERANDS *operands, Sint32 operation)
{
    Sint16        commandCursor = operands->cursor;
    const Sint32 *arguments =
        (const Sint32 *)operands->scriptAddr + commandCursor + 1;
    OPERAND_FUNC handler = ActorScriptOperandHandlerTable[arguments[0]];

    if (handler != 0)
        handler(operands, operation, arguments[1]);
    operands->cursor += 3;
    return 1;
}

// SC_SET(w, v): sets state value w to v.
Sint32 fdActorScriptApplyOperandSet(ACTOR *actor)
{
    SCRIPT_OPERANDS *operands = (SCRIPT_OPERANDS *)actor;

    return fdActorScriptApplyOperandCommand(operands, SCRIPT_OPERAND_SET);
}

// SC_ADD(w, v): adds v to state value w.
Sint32 fdActorScriptApplyOperandAdd(ACTOR *actor)
{
    SCRIPT_OPERANDS *operands = (SCRIPT_OPERANDS *)actor;

    return fdActorScriptApplyOperandCommand(operands, SCRIPT_OPERAND_ADD);
}

// SC_CMP(w, v): tests whether state value w equals v.
Sint32 fdActorScriptApplyOperandCompare(ACTOR *actor)
{
    SCRIPT_OPERANDS *operands = (SCRIPT_OPERANDS *)actor;

    return fdActorScriptApplyOperandCommand(operands, SCRIPT_OPERAND_COMPARE);
}

#undef SCRIPT_DEFINE_FLAG_COMMAND
#undef SCRIPT_DEFINE_OPERAND_WORD
#undef SCRIPT_DEFINE_OPERAND_ADDRESS
#undef SCRIPT_DEFINE_OPERAND_NARROW
#undef SCRIPT_LABEL_KEY_MASK
