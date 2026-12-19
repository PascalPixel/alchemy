// Script commands that move the leader by the pad, on the map and the world
// map, and the configured keys checked from a script.

#include "field_internal.h"
#include "field_movement.h"
#include "flags.h"
#include "macros.h"
#include "field/facing.h"
#include "field/field_state.h"
#include "field/map_grid.h"
#include "field/perspective.h"
#include "game/stubs.h"

// Speeds and accelerations in 16.16 pixels per tick.
#define FIELD_FAST_WALK_SPEED        toFIXED(4) // 4, B held with FLAG_FAST_WALK
#define FIELD_FAST_WALK_ACCELERATION toFIXED(1)
#define WORLD_MAP_WALK_SPEED         (toFIXED(1) / 2) // half a pixel a tick
#define WORLD_MAP_RUN_SPEED          toFIXED(1)       // 1, with a dash key held
#define WORLD_MAP_RUN_ACCELERATION   (toFIXED(1) / 2)
#define WORLD_MAP_ACCELERATION       (toFIXED(1) / 4)

// The flying ship's animation once it is 4 pixels up: its picture moved 10
// pixels (ANIMCMD_OFFSET_Y) and its wings beating, the seventh of
// winged_ship_flying_small.tsv.
#define ANIM_SHIP_FLY_HIGH           6

// The flying ship's camera turns toward the pad's yaw by at most this a tick.
#define FLYING_YAW_STEP_MAX          (TRIG_TURN / 2048)
// How high the flying ship climbs, in pixels, and the height from which it
// flies high: wings beating (ANIM_SHIP_FLY_HIGH), its shadow flickering and no
// ripples left on the water.
#define FLYING_SHIP_CEILING          12
#define FLYING_SHIP_HIGH             4

// SPRITE_SPLASH_RING's two rings, each widening over 30 ticks
// (splash_ring.tsv): a pale one that fades, drawn semi-transparent where the
// leader wades and under the low-flying ship, and a blue one behind the sailing
// ship.
#define SPLASH_RING_ANIMATION_PALE   1
#define SPLASH_RING_ANIMATION_BLUE   2
// Ticks between two rings left behind.
#define SPLASH_RING_INTERVAL         10

// SC_WORLD: moves the player on the world map by the direction pad, as
// SC_PLAYER does on the field, and turns the world map camera with the pad. In
// forest the leader shows his second layer and no shadow, wading in shallow
// water leaves pale rings, and A raises the cue that boards the ship.
Sint32 fdActorMoveOnWorldMap(ACTOR *actor)
{
    POS             pos;
    POS             leftPos;
    POS             rightPos;
    Sint16          headingsToTry[22];
    Sint32          collision;
    Sint32          angle;
    Uint16          direction;
    Sint32          angleIndex;
    Sint32          movementAnimation;
    Sint32          count;
    Sint32          terrainCollision;
    FIXED           speed;
    Sint32          targetCameraYaw;
    WORLD_MAP_VIEW *camera;
    Sint32          yawStep;
    SPR            *playerSprite;
    ACTOR          *ripple;
    SPR            *rippleSprite;
    FIELD_STATE    *state;

    movementAnimation = ANIM_WALK;
    collision         = 0;
    count             = 0;
    if (PerWork.data & MainRoutineStateWork.dashKeys)
    {
        actor->speedLimit   = WORLD_MAP_RUN_SPEED;
        actor->acceleration = WORLD_MAP_RUN_ACCELERATION;
        movementAnimation   = ANIM_LEADER_RUN;
    }
    else
    {
        actor->speedLimit   = WORLD_MAP_WALK_SPEED;
        actor->acceleration = WORLD_MAP_ACCELERATION;
    }

    angle     = WorldMapKeyHeadings[DPAD_INDEX(PerWork.data)];
    direction = angle;
    if (direction == WORLD_MAP_KEY_HEADING_NONE)
    {
        collision |= PLAYER_STEP_STOPPED;
    }
    else
    {
        collision = 0;
        SET_POSITION(&pos, actor->x.fixed, actor->y.fixed, actor->z.fixed);
        slVectorAddPolarOffset(WORLD_MAP_PROBE_RADIUS, direction, &pos);
        if (DebugMode == 0
            || ((PerWork.data & KEY_L) == 0
                && slGameFlagGet(FLAG_DEBUG_STEPS_OFF) == 0))
        {
            SET_POSITION(
                &leftPos, actor->x.fixed, actor->y.fixed, actor->z.fixed);
            slVectorAddPolarOffset(
                WORLD_MAP_PROBE_RADIUS, direction + DEGtoANG(30), &leftPos);
            SET_POSITION(
                &rightPos, actor->x.fixed, actor->y.fixed, actor->z.fixed);
            slVectorAddPolarOffset(
                WORLD_MAP_PROBE_RADIUS, direction - DEGtoANG(30), &rightPos);
            if ((fdWorldMapIsWalkable(actor, &pos)
                 | fdWorldMapIsWalkable(actor, &leftPos)
                 | fdWorldMapIsWalkable(actor, &rightPos))
                != 0)
            {
                headingsToTry[count++] = direction + FIELD_PROBE_ANGLE;
                headingsToTry[count++] = direction - FIELD_PROBE_ANGLE;
                headingsToTry[count++] = direction + DEGtoANG(45);
                headingsToTry[count++] = direction - DEGtoANG(45);
                headingsToTry[count++] = direction + FIELD_PROBE_ANGLE * 3;
                headingsToTry[count++] = direction - FIELD_PROBE_ANGLE * 3;
                for (angleIndex = 0; angleIndex < count; angleIndex++)
                {
                    direction = headingsToTry[angleIndex];
                    SET_POSITION(
                        &pos, actor->x.fixed, actor->y.fixed, actor->z.fixed);
                    slVectorAddPolarOffset(
                        WORLD_MAP_PROBE_RADIUS, direction, &pos);
                    SET_POSITION(&leftPos,
                                 actor->x.fixed,
                                 actor->y.fixed,
                                 actor->z.fixed);
                    slVectorAddPolarOffset(WORLD_MAP_PROBE_RADIUS,
                                           direction + DEGtoANG(30),
                                           &leftPos);
                    SET_POSITION(&rightPos,
                                 actor->x.fixed,
                                 actor->y.fixed,
                                 actor->z.fixed);
                    slVectorAddPolarOffset(WORLD_MAP_PROBE_RADIUS,
                                           direction - DEGtoANG(30),
                                           &rightPos);
                    if ((fdWorldMapIsWalkable(actor, &pos)
                         | fdWorldMapIsWalkable(actor, &leftPos)
                         | fdWorldMapIsWalkable(actor, &rightPos))
                        != 0)
                        continue;
                    angle = (Sint16)direction;
                    goto record_step;
                }
                collision |= PLAYER_STEP_BLOCKED_BY_MAP;
            }
        }
    }

record_step:
    state = RamHeapSlots->fieldState;
    if (state != NULL)
    {
        if ((collision & PLAYER_STEP_BLOCKED) != 0)
            state->blockedSteps++;
        else
            state->blockedSteps = 0;
    }
    if (collision != 0)
        fdActorSelectAnimation(actor, ANIM_LEADER_LOOK_AROUND);
    else
        fdActorSelectAnimation(actor, movementAnimation);

    if (collision != 0)
    {
        actor->targetX   = ACTOR_NO_TARGET;
        actor->targetY   = ACTOR_NO_TARGET;
        actor->targetZ   = ACTOR_NO_TARGET;
        actor->velocityX = 0;
        actor->velocityZ = 0;
        if ((collision & PLAYER_STEP_BLOCKED) != 0)
            fdTurnToward(actor, angle);
        actor->footprintTicks = 0;
        actor->footprintSide  = FOOTPRINT_BOTH_FEET;
    }
    else
    {
        fdActorSetMoveTarget(actor, pos.x, pos.y, pos.z);
        speed = slSquartFX(slMulFX(actor->velocityX, actor->velocityX)
                           + slMulFX(actor->velocityZ, actor->velocityZ));
        actor->velocityX = collision;
        actor->velocityZ = collision;
        slVectorAddPolarOffset(speed, (Uint16)angle, (POS *)&actor->velocityX);
        FIELD_STEP_TRAIL_TIMER(actor, footprintTicks);
    }

    camera          = (WORLD_MAP_VIEW *)RamHeapSlots->mapGrid;
    targetCameraYaw = WorldMapKeyYaws[DPAD_INDEX(PerWork.data)];
    yawStep         = (Sint16)(targetCameraYaw - camera->yaw) / 8;
    if (yawStep > WORLD_MAP_YAW_STEP_MAX)
        yawStep = WORLD_MAP_YAW_STEP_MAX;
    if (yawStep < -WORLD_MAP_YAW_STEP_MAX)
        yawStep = -WORLD_MAP_YAW_STEP_MAX;
    if (yawStep > -WORLD_MAP_YAW_SNAP && yawStep < WORLD_MAP_YAW_SNAP)
        yawStep = targetCameraYaw - camera->yaw;
    camera->yaw += yawStep;

    if (actor->spriteStorageKind == ACTOR_SPRITE_ONE)
    {
        playerSprite     = actor->sprite;
        terrainCollision = fdWorldMapGetCollision((WORLD_POS *)&actor->x.fixed);
        if (terrainCollision == WORLD_MAP_COLLISION_FOREST)
        {
            playerSprite->entries[1]->priority = 1;
            playerSprite->flags                = 0;
        }
        else
        {
            playerSprite->entries[1]->priority = SPRITE_LAYER_NOT_DRAWN;
            playerSprite->flags                = SPRITE_FLAG_SHADOW;
        }
        if (terrainCollision == WORLD_MAP_COLLISION_SHALLOW_WATER
            && actor->footprintTicks == 0 && collision == 0)
        {
            ripple = fdActorCreate(SPRITE_SPLASH_RING,
                                   actor->x.fixed,
                                   actor->y.fixed,
                                   actor->z.fixed);
            if (ripple != 0)
            {
                rippleSprite = ripple->sprite;
                fdActorStartScript(ripple, ActorRippleScript);
                ripple->motionFlags = collision;
                ripple->layer       = 1;
                if (rippleSprite != 0)
                {
                    fdSpriteStartAnimation(rippleSprite,
                                           SPLASH_RING_ANIMATION_PALE);
                    rippleSprite->flags            = collision;
                    rippleSprite->image.objectMode = OBJ_MODE_SEMI_TRANSPARENT;
                    rippleSprite->image.priority   = 2;
                }
                actor->footprintTicks = SPLASH_RING_INTERVAL;
            }
        }
    }
    fdCheckConfiguredKeys();
    if (PerWork.push & MainRoutineStateWork.aKeys)
        FieldStateWork->raisedCue = WORLD_MAP_RAISED_BOARD_SHIP;
    actor->scriptCursor++;
    return 1;
}

// SC_CHECK_KEYS: checks the configured keys (fdCheckConfiguredKeys) and steps
// the script on. Returns 1.
Sint32 fdActorScriptCheckKeys(ACTOR *actor)
{
    fdCheckConfiguredKeys();
    actor->scriptCursor++;
    return 1;
}

// The ship turns toward the pad by this much a tick, once the turn left is
// wider than FIELD_BLOCKED_TURN_MAX; a narrower one it makes at once.
#define SHIP_TURN_STEP    (TRIG_TURN / 64)
// The ship on a field map tests the way ahead this far from its centre, in
// pixels; it pushes what lies this far ahead of it, and a pushed actor first
// tests the way this far beyond it.
#define SHIP_PROBE_RADIUS 19
#define SHIP_PUSH_REACH   15
#define SHIP_PUSHED_PROBE 21

// SC_SAIL (LEADER_MOVEMENT_SHIP_ON_MAP): the ship moved by the direction pad on
// a field map, as the party's actor (MainRoutineStateWork.ownerOverride), as at
// Lemuria's entrance; A leaves the ship.
Sint32 fdActorSailOnMap(ACTOR *actor)
{
    POS          pos;
    POS          testPos;
    POS          contact;
    Sint16       headingsToTry[22];
    Sint32       collision;
    Sint32       pushed;
    Sint16       heading;
    Uint16       angle;
    Uint16       direction;
    Sint32       angleIndex;
    Sint32       headingCount;
    Bool         onPlatform;
    Sint32       difference;
    ACTOR       *other;
    FIELD_STATE *state;

    collision    = 0;
    pushed       = 0;
    headingCount = 0;
    // Debug: holding L counts the free sprite VRAM blocks, cache entries,
    // actors and sprites. DEAD: nothing reads the four counts, so the tests are
    // gone; the ROM keeps each loop's count and its branch (512, 96, 64 and 64
    // passes).
    if (DebugMode != 0)
    {
        if (PerWork.data & KEY_L)
        {
            UNUSED Sint32 freeBlocks  = 0;
            UNUSED Sint32 freeEntries = 0;
            UNUSED Sint32 freeActors  = 0;
            UNUSED Sint32 freeSprites = 0;
            Sint32        i;

            for (i = 0; i < VRAM_BLOCK_COUNT; i++)
                if (VramCacheBlockOwners[i] == VRAM_BLOCK_OWNER_FREE)
                    freeBlocks++;
            for (i = 0; i < VRAM_CACHE_ENTRY_COUNT; i++)
                if (VramCacheEntries[i].offset == VRAM_CACHE_OFFSET_FREE)
                    freeEntries++;
            for (i = 0; i < ACTOR_COUNT; i++)
                if (((ACTOR *)RamHeapSlots->actors)[i].script == NULL)
                    freeActors++;
            for (i = 0; i < ANIM_OBJECT_COUNT; i++)
                if (((SPR *)RamHeapSlots->sprites)[i].width == 0)
                    freeSprites++;
        }
    }
    actor->speedLimit   = FIELD_WALK_SPEED;
    actor->acceleration = FIELD_ACCELERATION;
    if (slGameFlagGet(FLAG_FAST_WALK) != 0 && (PerWork.data & KEY_B))
    {
        actor->speedLimit   = FIELD_FAST_WALK_SPEED;
        actor->acceleration = FIELD_FAST_WALK_ACCELERATION;
    }

    angle = WorldMapKeyHeadings[DPAD_INDEX(PerWork.data)];
    if ((Uint16)angle == WORLD_MAP_KEY_HEADING_NONE)
    {
        collision |= PLAYER_STEP_STOPPED;
        goto record_step;
    }
    collision = 0;
    SET_POSITION(&pos, actor->x.fixed, actor->y.fixed, actor->z.fixed);
    slVectorAddPolarOffset(toFIXED(SHIP_PROBE_RADIUS), (Uint16)angle, &pos);
    if (actor->priorityFlags & ACTOR_PRIORITY_WALKS_ON_PLATFORMS)
    {
        onPlatform = FALSE;
        other      = (ACTOR *)RamHeapSlots->actors;
        for (angleIndex = 0; angleIndex < ACTOR_COUNT; angleIndex++, other++)
        {
            FIXED dy;

            if (other->script == NULL)
                continue;
            if (!(other->priorityFlags & ACTOR_PRIORITY_PLATFORM))
                continue;
            if (other == actor)
                continue;
            // Only a platform 16 pixels below the ship, give or take 7, can
            // carry it.
            dy = actor->y.fixed - other->y.fixed;
            if ((dy - toFIXED(16) < 0 ? -(dy - toFIXED(16)) : dy - toFIXED(16))
                > toFIXED(8) - 1)
                continue;
            if (SAME_METATILE(actor->x.fixed, other->x.fixed)
                && SAME_METATILE(actor->z.fixed, other->z.fixed))
                onPlatform = TRUE;
            if (SAME_METATILE(pos.x, other->x.fixed)
                && SAME_METATILE(pos.z, other->z.fixed))
            {
                collision = 0;
                heading   = angle;
                goto record_step;
            }
        }
        if (onPlatform && !fdMapGridCheckCollision(actor, &pos))
        {
            collision = 0;
            heading   = angle;
            goto record_step;
        }
    }
    if (DebugMode != 0 && (PerWork.data & KEY_L))
    {
        collision = 0;
        heading   = angle;
        goto record_step;
    }
    if (!fdMapGridCheckCollision(actor, &pos)
        && SIDE_PROBES_CLEAR(fdMapGridCheckCollision,
                             actor,
                             toFIXED(SHIP_PROBE_RADIUS),
                             (Uint16)angle,
                             &testPos))
    {
        heading = angle;
        goto push_actors;
    }
    direction                     = angle;
    headingsToTry[headingCount++] = direction + FIELD_PROBE_ANGLE;
    headingsToTry[headingCount++] = direction - FIELD_PROBE_ANGLE;
    headingsToTry[headingCount++] = direction + DEGtoANG(45);
    headingsToTry[headingCount++] = direction - DEGtoANG(45);
    headingsToTry[headingCount++] = direction + FIELD_PROBE_ANGLE * 3;
    headingsToTry[headingCount++] = direction - FIELD_PROBE_ANGLE * 3;
    for (angleIndex = 0; angleIndex < headingCount; angleIndex++)
    {
        heading = headingsToTry[angleIndex];
        if (PROBE_CLEAR(fdMapGridCheckCollision,
                        actor,
                        toFIXED(SHIP_PROBE_RADIUS),
                        (Uint16)heading,
                        &pos)
            && SIDE_PROBES_CLEAR(fdMapGridCheckCollision,
                                 actor,
                                 toFIXED(SHIP_PROBE_RADIUS),
                                 (Uint16)heading,
                                 &testPos))
            goto push_actors;
    }
    SET_POSITION(&pos, actor->x.fixed, actor->y.fixed, actor->z.fixed);
    collision |= PLAYER_STEP_BLOCKED_BY_MAP;

push_actors:
    SET_POSITION(&contact, actor->x.fixed, actor->y.fixed, actor->z.fixed);
    slVectorAddPolarOffset(toFIXED(SHIP_PUSH_REACH), (Uint16)heading, &contact);
    other = (ACTOR *)RamHeapSlots->actors;
    for (angleIndex = 0; angleIndex < ACTOR_COUNT; angleIndex++, other++)
    {
        Sint32 radius;

        radius = actor->radius - 2;
        if (other->script == NULL)
            continue;
        if (!(other->collisionFlags & ACTOR_SOLID))
            continue;
        if (other == actor)
            continue;
        if (fdCheckSpheresOverlap(
                &other->x.fixed, radius, &contact.x, other->radius - 2)
            < 0)
            continue;
        if ((other->collisionFlags & ACTOR_PUSHABLE) && other->paused == 0)
        {
            direction = slAtan(other->z.fixed - actor->z.fixed,
                               other->x.fixed - actor->x.fixed);
            SET_POSITION(
                &testPos, other->x.fixed, other->y.fixed, other->z.fixed);
            heading = direction;
            slVectorAddPolarOffset(toFIXED(1) / 4, direction, &testPos);
            if (!fdActorScriptCheckOverlap(other, &testPos.x))
            {
                SET_POSITION(
                    &testPos, other->x.fixed, other->y.fixed, other->z.fixed);
                slVectorAddPolarOffset(
                    toFIXED(SHIP_PUSHED_PROBE), direction, &testPos);
                if (!fdMapGridCheckCollision(other, &testPos))
                {
                    SET_POSITION(&testPos,
                                 other->x.fixed,
                                 other->y.fixed,
                                 other->z.fixed);
                    slVectorAddPolarOffset(toFIXED(SHIP_PUSHED_PROBE),
                                           direction + FIELD_PROBE_ANGLE,
                                           &testPos);
                    // The same probe is tested twice.
                    if (!fdMapGridCheckCollision(other, &testPos)
                        && !fdMapGridCheckCollision(other, &testPos))
                    {
                        SET_POSITION(&testPos,
                                     other->x.fixed,
                                     other->y.fixed,
                                     other->z.fixed);
                        slVectorAddPolarOffset(toFIXED(SHIP_PUSHED_PROBE),
                                               direction - FIELD_PROBE_ANGLE,
                                               &testPos);
                        if (!fdMapGridCheckCollision(other, &testPos))
                        {
                            slVectorAddPolarOffset(toFIXED(1) / 4,
                                                   direction,
                                                   (POS *)&other->x.fixed);
                            other->targetX  = ACTOR_NO_TARGET;
                            other->targetY  = ACTOR_NO_TARGET;
                            other->targetZ  = ACTOR_NO_TARGET;
                            pushed         |= 1;
                            continue;
                        }
                    }
                }
            }
        }
        collision |= PLAYER_STEP_BLOCKED_BY_ACTOR;
    }
    if (collision == 0 && pushed != 0)
    {
        actor->speedLimit   = toFIXED(1) / 4;
        actor->acceleration = toFIXED(1) / 8;
    }

record_step:
    state = RamHeapSlots->fieldState;
    if (state != NULL)
    {
        if (collision & PLAYER_STEP_BLOCKED)
            state->blockedSteps++;
        else
            state->blockedSteps = 0;
        state->heldKeys = PerWork.data;
    }
    if (pushed != 0 || collision != 0)
        fdActorSelectAnimation(actor, ANIM_STAND);
    else
        fdActorSelectAnimation(actor, ANIM_WALK);

    if (PerWork.push & MainRoutineStateWork.aKeys)
    {
        FieldStateWork->raisedCue  = WORLD_MAP_RAISED_LEAVE_SHIP;
        collision                 |= PLAYER_STEP_STOPPED;
    }

    if (collision != 0)
    {
        actor->targetX   = ACTOR_NO_TARGET;
        actor->targetY   = ACTOR_NO_TARGET;
        actor->targetZ   = ACTOR_NO_TARGET;
        actor->velocityX = 0;
        actor->velocityZ = 0;
        if (collision & PLAYER_STEP_BLOCKED)
        {
            difference = (Sint16)((Uint16)angle - actor->facing);
            if (difference > FIELD_BLOCKED_TURN_MAX)
                difference = SHIP_TURN_STEP;
            if (difference < -FIELD_BLOCKED_TURN_MAX)
                difference = -SHIP_TURN_STEP;
            actor->facing += difference;
        }
        actor->footprintTicks = 0;
        actor->footprintSide  = FOOTPRINT_BOTH_FEET;
    }
    else
    {
        FIXED speed;

        fdActorSetMoveTarget(actor, pos.x, pos.y, pos.z);
        speed = slSquartFX(slMulFX(actor->velocityX, actor->velocityX)
                           + slMulFX(actor->velocityZ, actor->velocityZ));
        actor->velocityX = collision;
        actor->velocityZ = collision;
        slVectorAddPolarOffset(
            speed, (Uint16)heading, (POS *)&actor->velocityX);
        FIELD_STEP_TRAIL_TIMER(actor, footprintTicks);
        actor->steeringFlags &= ~ACTOR_FACES_MOTION;
        difference            = (Sint16)((Uint16)angle - actor->facing);
        if (difference > FIELD_BLOCKED_TURN_MAX)
            difference = SHIP_TURN_STEP;
        if (difference < -FIELD_BLOCKED_TURN_MAX)
            difference = -SHIP_TURN_STEP;
        actor->facing += difference;
    }
    if (actor->spriteStorageKind == ACTOR_SPRITE_ONE)
        fdWorldMapGetCollision((WORLD_POS *)&actor->x.fixed);
    fdCheckConfiguredKeys();
    actor->scriptCursor++;
    return 1;
}

// SC_WORLD_SAIL (LEADER_MOVEMENT_SHIP): the ship sailing the world map. It
// keeps the kind of water under the ship in FIELD_STATE.terrainKind, sails at a
// run and turns a little at a time, leaving ripples; A goes ashore, and a dash
// key takes off once the ship has its wings (FIELD_STATE.hoverReady).
Sint32 fdActorSailOnWorldMap(ACTOR *actor)
{
    POS             pos;
    POS             testPos;
    Sint16          headingsToTry[28];
    Sint32          collision;
    Sint32          angle;
    Uint16          direction;
    Sint32          angleIndex;
    Sint32          count;
    Sint32          difference;
    Sint32          terrain;
    FIXED           speed;
    Sint32          targetCameraYaw;
    WORLD_MAP_VIEW *camera;
    Sint32          yawStep;
    ACTOR          *ripple;
    SPR            *rippleSprite;
    FIELD_STATE    *state;
    FIELD_STATE    *worldState;
    Uint32          kind;

    count      = 0;
    terrain    = fdWorldMapGetCollision((WORLD_POS *)&actor->x.fixed);
    worldState = RamHeapSlots->fieldState;
    if (terrain >= WORLD_MAP_COLLISION_SEA_FIRST
        && terrain < WORLD_MAP_COLLISION_SEA_LAST)
        worldState->terrainKind = SHIP_TERRAIN_SEA;
    if (terrain >= WORLD_MAP_COLLISION_WALKABLE_FIRST
        && terrain <= WORLD_MAP_COLLISION_SHALLOW_WATER)
        worldState->terrainKind = SHIP_TERRAIN_SHALLOWS;
    if (terrain == WORLD_MAP_COLLISION_SEA_LAST)
        worldState->terrainKind = SHIP_TERRAIN_SEA_LAST;
    if (terrain >= WORLD_MAP_COLLISION_DEFAULT
        && terrain <= WORLD_MAP_COLLISION_WALKABLE_LAST)
        worldState->terrainKind = SHIP_TERRAIN_GROUND;

    collision           = 0;
    actor->speedLimit   = toFIXED(5) / 4;
    actor->acceleration = toFIXED(1) / 2;
    angle               = WorldMapKeyHeadings[DPAD_INDEX(PerWork.data)];
    direction           = angle;
    if (direction == WORLD_MAP_KEY_HEADING_NONE)
    {
        collision |= PLAYER_STEP_STOPPED;
    }
    else
    {
        SET_POSITION(&pos, actor->x.fixed, actor->y.fixed, actor->z.fixed);
        slVectorAddPolarOffset(WORLD_MAP_PROBE_RADIUS, direction, &pos);
        if (DebugMode == 0 || (PerWork.data & KEY_L) == 0)
        {
            if (fdWorldMapIsSailable(actor, &pos) == 0
                && SIDE_PROBES_CLEAR(fdWorldMapIsSailable,
                                     actor,
                                     WORLD_MAP_PROBE_RADIUS,
                                     direction,
                                     &testPos))
                goto record_step;
            headingsToTry[count++] = direction + FIELD_PROBE_ANGLE;
            headingsToTry[count++] = direction - FIELD_PROBE_ANGLE;
            headingsToTry[count++] = direction + DEGtoANG(45);
            headingsToTry[count++] = direction - DEGtoANG(45);
            headingsToTry[count++] = direction + FIELD_PROBE_ANGLE * 3;
            headingsToTry[count++] = direction - FIELD_PROBE_ANGLE * 3;
            for (angleIndex = 0; angleIndex < count; angleIndex++)
            {
                direction = headingsToTry[angleIndex];
                if (PROBE_CLEAR(fdWorldMapIsSailable,
                                actor,
                                WORLD_MAP_PROBE_RADIUS,
                                direction,
                                &pos)
                    && SIDE_PROBES_CLEAR(fdWorldMapIsSailable,
                                         actor,
                                         WORLD_MAP_PROBE_RADIUS,
                                         direction,
                                         &testPos))
                {
                    angle = (Sint16)direction;
                    goto record_step;
                }
            }
            collision |= PLAYER_STEP_BLOCKED_BY_MAP;
        }
    }

record_step:
    state = RamHeapSlots->fieldState;
    if (state != NULL)
    {
        if ((collision & PLAYER_STEP_BLOCKED) != 0)
            state->blockedSteps++;
        else
            state->blockedSteps = 0;
        state->heldKeys = PerWork.data;
    }
    if (collision != 0)
        fdActorSelectAnimation(actor, ANIM_STAND);
    else
        fdActorSelectAnimation(actor, ANIM_WALK);

    if (PerWork.push & MainRoutineStateWork.aKeys)
    {
        FieldStateWork->raisedCue  = WORLD_MAP_RAISED_LEAVE_SHIP;
        collision                 |= PLAYER_STEP_STOPPED;
    }
    if (PerWork.push & MainRoutineStateWork.dashKeys)
    {
        FIELD_STATE *fieldState = RamHeapSlots->fieldState;
        if (fieldState->hoverReady != 0)
        {
            slGameFlagClear(FLAG_SHIP_HOVERING);
            ((FIELD_STATE *)fieldState)->raisedCue = WORLD_MAP_RAISED_TAKE_OFF;
        }
    }

    if (collision != 0)
    {
        actor->targetX   = ACTOR_NO_TARGET;
        actor->targetY   = ACTOR_NO_TARGET;
        actor->targetZ   = ACTOR_NO_TARGET;
        actor->velocityX = 0;
        actor->velocityZ = 0;
        if ((collision & PLAYER_STEP_BLOCKED) != 0)
        {
            direction  = angle;
            difference = (Sint16)(direction - actor->facing);
            if (difference > FIELD_BLOCKED_TURN_MAX)
                difference = FIELD_BLOCKED_TURN_MAX;
            if (difference < -FIELD_BLOCKED_TURN_MAX)
                difference = -FIELD_BLOCKED_TURN_MAX;
            actor->facing += difference;
        }
        actor->footprintTicks = 0;
        actor->footprintSide  = FOOTPRINT_BOTH_FEET;
    }
    else
    {
        fdActorSetMoveTarget(actor, pos.x, pos.y, pos.z);
        speed = slSquartFX(slMulFX(actor->velocityX, actor->velocityX)
                           + slMulFX(actor->velocityZ, actor->velocityZ));
        actor->velocityX = collision;
        actor->velocityZ = collision;
        direction        = angle;
        slVectorAddPolarOffset(speed, direction, (POS *)&actor->velocityX);
        FIELD_STEP_TRAIL_TIMER(actor, footprintTicks);
        actor->steeringFlags &= ~ACTOR_FACES_MOTION;
        difference            = (Sint16)(direction - actor->facing);
        if (difference > FIELD_BLOCKED_TURN_MAX)
            difference = SHIP_TURN_STEP;
        if (difference < -FIELD_BLOCKED_TURN_MAX)
            difference = -SHIP_TURN_STEP;
        actor->facing += difference;
    }

    camera          = (WORLD_MAP_VIEW *)RamHeapSlots->mapGrid;
    targetCameraYaw = WorldMapKeyYaws[DPAD_INDEX(PerWork.data)];
    yawStep         = (Sint16)(targetCameraYaw - camera->yaw) / 8;
    if (yawStep > WORLD_MAP_YAW_STEP_MAX)
        yawStep = WORLD_MAP_YAW_STEP_MAX;
    if (yawStep < -WORLD_MAP_YAW_STEP_MAX)
        yawStep = -WORLD_MAP_YAW_STEP_MAX;
    if (yawStep > -WORLD_MAP_YAW_SNAP && yawStep < WORLD_MAP_YAW_SNAP)
        yawStep = targetCameraYaw - camera->yaw;
    camera->yaw += yawStep;

    // A ripple behind the ship as it sails; kind, ACTOR_SPRITE_ONE inside, is
    // also its layer.
    kind         = actor->spriteStorageKind;
    if (kind == ACTOR_SPRITE_ONE)
    {
        fdWorldMapGetCollision((WORLD_POS *)&actor->x.fixed);
        if (actor->footprintTicks == 0 && collision == 0)
        {
            ripple = fdActorCreate(SPRITE_SPLASH_RING,
                                   actor->x.fixed,
                                   actor->y.fixed,
                                   actor->z.fixed);
            if (ripple != 0)
            {
                rippleSprite = ripple->sprite;
                fdActorStartScript(ripple, ActorRippleScript);
                ripple->motionFlags = 0;
                ripple->layer       = kind;
                if (rippleSprite != 0)
                {
                    fdSpriteStartAnimation(rippleSprite,
                                           SPLASH_RING_ANIMATION_BLUE);
                    rippleSprite->flags            = 0;
                    rippleSprite->image.objectMode = OBJ_MODE_NORMAL;
                    rippleSprite->image.priority   = 2;
                }
                actor->footprintTicks = SPLASH_RING_INTERVAL;
            }
        }
    }
    fdCheckConfiguredKeys();
    actor->scriptCursor++;
    return 1;
}

// SC_WORLD_FLY (LEADER_MOVEMENT_FLYING_SHIP): the ship with its wings on the
// world map, flying over the ground the sea alone would stop
// (fdWorldMapIsFlyable). A or B climbs, up to 12 pixels, and the ship sinks
// otherwise, faster once the party's PP is spent; coming down after a climb
// lands it.
Sint32 fdActorFlyOnWorldMap(ACTOR *actor)
{
    POS             pos;
    POS             testPosition;
    Sint16          headingsToTry[28];
    Sint32          collision;
    Sint32          angle;
    Uint16          direction;
    Sint32          angleIndex;
    Sint32          count;
    Sint32          difference;
    Sint32          terrain;
    FIXED           speed;
    FIXED           targetCameraYaw;
    WORLD_MAP_VIEW *camera;
    Sint32          yawStep;
    ACTOR          *ripple;
    SPR            *rippleSprite;
    FIELD_STATE    *state;
    FIELD_STATE    *worldState;
    ACTOR          *other;
    Uint32          kind;
    FIELD_STATE    *flightState;

    count      = 0;
    terrain    = fdWorldMapGetCollision((WORLD_POS *)&actor->x.fixed);
    worldState = RamHeapSlots->fieldState;
    if (terrain >= WORLD_MAP_COLLISION_SEA_FIRST
        && terrain < WORLD_MAP_COLLISION_SEA_LAST)
        worldState->terrainKind = SHIP_TERRAIN_SEA;
    if (terrain >= WORLD_MAP_COLLISION_WALKABLE_FIRST
        && terrain <= WORLD_MAP_COLLISION_SHALLOW_WATER)
        worldState->terrainKind = SHIP_TERRAIN_SHALLOWS;
    if (terrain == WORLD_MAP_COLLISION_SEA_LAST)
        worldState->terrainKind = SHIP_TERRAIN_SEA_LAST;
    if (terrain >= WORLD_MAP_COLLISION_DEFAULT
        && terrain <= WORLD_MAP_COLLISION_WALKABLE_LAST)
        worldState->terrainKind = SHIP_TERRAIN_GROUND;

    actor->motionFlags  = 0;
    collision           = 0;
    // The higher the ship flies the faster it goes: 1.25 pixels a tick on the
    // water, 2 at its ceiling.
    actor->speedLimit   = actor->y.fixed / 16 + toFIXED(1.25);
    actor->acceleration = toFIXED(1) / 2;
    angle               = WorldMapKeyHeadings[DPAD_INDEX(PerWork.data)];
    direction           = angle;
    if (direction == WORLD_MAP_KEY_HEADING_NONE)
    {
        collision |= PLAYER_STEP_STOPPED;
    }
    else
    {
        SET_POSITION(&pos, actor->x.fixed, actor->y.fixed, actor->z.fixed);
        slVectorAddPolarOffset(WORLD_MAP_PROBE_RADIUS, direction, &pos);
        if (DebugMode == 0 || (PerWork.data & KEY_L) == 0)
        {
            if (fdWorldMapIsFlyable(actor, &pos) == 0
                && SIDE_PROBES_CLEAR(fdWorldMapIsFlyable,
                                     actor,
                                     WORLD_MAP_PROBE_RADIUS,
                                     direction,
                                     &testPosition))
                goto check_actors;
            headingsToTry[count++] = direction + FIELD_PROBE_ANGLE;
            headingsToTry[count++] = direction - FIELD_PROBE_ANGLE;
            headingsToTry[count++] = direction + DEGtoANG(45);
            headingsToTry[count++] = direction - DEGtoANG(45);
            headingsToTry[count++] = direction + FIELD_PROBE_ANGLE * 3;
            headingsToTry[count++] = direction - FIELD_PROBE_ANGLE * 3;
            for (angleIndex = 0; angleIndex < count; angleIndex++)
            {
                direction = headingsToTry[angleIndex];
                if (PROBE_CLEAR(fdWorldMapIsFlyable,
                                actor,
                                WORLD_MAP_PROBE_RADIUS,
                                direction,
                                &pos)
                    && SIDE_PROBES_CLEAR(fdWorldMapIsFlyable,
                                         actor,
                                         WORLD_MAP_PROBE_RADIUS,
                                         direction,
                                         &testPosition))
                {
                    angle = (Sint16)direction;
                    goto check_actors;
                }
            }
            collision |= PLAYER_STEP_BLOCKED_BY_MAP;

        check_actors:
            other = RamHeapSlots->actors;
            for (angleIndex = 0; angleIndex < ACTOR_COUNT;
                 angleIndex++, other++)
            {
                if (other->script != NULL
                    && (other->collisionFlags & ACTOR_SOLID) && other != actor
                    && fdCheckSpheresOverlap(&other->x.fixed,
                                             other->radius,
                                             &pos.x,
                                             actor->radius)
                           >= 0)
                    collision |= PLAYER_STEP_BLOCKED_BY_ACTOR;
            }
        }
    }
    state = RamHeapSlots->fieldState;
    if (state != NULL)
    {
        if ((collision & PLAYER_STEP_BLOCKED) != 0)
            state->blockedSteps++;
        else
            state->blockedSteps = 0;
        state->heldKeys = PerWork.data;
    }
    if (actor->y.fixed >= toFIXED(FLYING_SHIP_HIGH))
        fdActorSelectAnimation(actor, ANIM_SHIP_FLY_HIGH);
    else if (collision != 0)
        fdActorSelectAnimation(actor, ANIM_STAND);
    else
        fdActorSelectAnimation(actor, ANIM_WALK);

    if (collision != 0)
    {
        actor->targetX   = ACTOR_NO_TARGET;
        actor->targetY   = ACTOR_NO_TARGET;
        actor->targetZ   = ACTOR_NO_TARGET;
        actor->velocityX = 0;
        actor->velocityZ = 0;
        if ((collision & PLAYER_STEP_BLOCKED) != 0)
        {
            direction  = angle;
            difference = (Sint16)(direction - actor->facing);
            if (difference > FIELD_BLOCKED_TURN_MAX)
                difference = FIELD_BLOCKED_TURN_MAX;
            if (difference < -FIELD_BLOCKED_TURN_MAX)
                difference = -FIELD_BLOCKED_TURN_MAX;
            actor->facing += difference;
        }
        actor->footprintTicks = 0;
        actor->footprintSide  = FOOTPRINT_BOTH_FEET;
    }
    else
    {
        fdActorSetMoveTarget(actor, pos.x, pos.y, pos.z);
        speed = slSquartFX(slMulFX(actor->velocityX, actor->velocityX)
                           + slMulFX(actor->velocityZ, actor->velocityZ));
        actor->velocityX = collision;
        actor->velocityZ = collision;
        direction        = angle;
        slVectorAddPolarOffset(speed, direction, (POS *)&actor->velocityX);
        FIELD_STEP_TRAIL_TIMER(actor, footprintTicks);
        actor->steeringFlags &= ~ACTOR_FACES_MOTION;
        difference            = (Sint16)(direction - actor->facing);
        if (difference > FIELD_BLOCKED_TURN_MAX)
            difference = SHIP_TURN_STEP;
        if (difference < -FIELD_BLOCKED_TURN_MAX)
            difference = -SHIP_TURN_STEP;
        actor->facing += difference;
    }

    // The camera swings further with the pad the higher the ship flies.
    camera          = (WORLD_MAP_VIEW *)RamHeapSlots->mapGrid;
    targetCameraYaw = slMulFX(WorldMapKeyYaws[DPAD_INDEX(PerWork.data)],
                              actor->y.fixed / 4 + toFIXED(1));
    yawStep         = (Sint16)(targetCameraYaw - camera->yaw) / 8;
    if (yawStep > FLYING_YAW_STEP_MAX)
        yawStep = FLYING_YAW_STEP_MAX;
    if (yawStep < -FLYING_YAW_STEP_MAX)
        yawStep = -FLYING_YAW_STEP_MAX;
    if (yawStep >= -1 && yawStep <= 1)
        yawStep = targetCameraYaw - camera->yaw;
    camera->yaw += yawStep;

    // Low over the water the ship leaves ripples; higher up its shadow shows
    // every other tick. kind, ACTOR_SPRITE_ONE inside, is also the ripples'
    // layer and the flicker's mask.
    kind         = actor->spriteStorageKind;
    if (kind == ACTOR_SPRITE_ONE)
    {
        if (actor->y.fixed < toFIXED(FLYING_SHIP_HIGH))
        {
            if (actor->footprintTicks == 0 && collision == 0)
            {
                ripple = fdActorCreate(
                    SPRITE_SPLASH_RING, actor->x.fixed, 0, actor->z.fixed);
                if (ripple != 0)
                {
                    rippleSprite = ripple->sprite;
                    fdActorStartScript(ripple, ActorRippleScript);
                    ripple->motionFlags = 0;
                    ripple->layer       = kind;
                    if (rippleSprite != 0)
                    {
                        fdSpriteStartAnimation(rippleSprite,
                                               SPLASH_RING_ANIMATION_PALE);
                        rippleSprite->flags = 0;
                        rippleSprite->image.objectMode =
                            OBJ_MODE_SEMI_TRANSPARENT;
                        rippleSprite->image.priority = 2;
                    }
                    actor->footprintTicks = SPLASH_RING_INTERVAL;
                }
            }
        }
        else
        {
            fdActorSetSpriteFlags(actor, TickCount & kind);
        }
    }

    flightState = RamHeapSlots->fieldState;
    if (PerWork.data
        & (MainRoutineStateWork.aKeys | MainRoutineStateWork.bKeys))
    {
        flightState->climbing  = 1;
        actor->y.fixed        += toFIXED(1) / 8;
    }
    else
    {
        actor->y.fixed -= toFIXED(1) / 4;
    }
    if (gmPartyGetPpRatioStub() == 0)
        actor->y.fixed -= toFIXED(1) / 4;
    if (actor->y.fixed <= 0 && flightState->climbing != 0)
        ((FIELD_STATE *)flightState)->raisedCue = WORLD_MAP_RAISED_LAND;
    if (actor->y.fixed >= toFIXED(FLYING_SHIP_CEILING))
        actor->y.fixed = toFIXED(FLYING_SHIP_CEILING);
    if (actor->y.fixed <= 0)
        actor->y.fixed = 0;
    actor->scriptCursor++;
    return 1;
}
