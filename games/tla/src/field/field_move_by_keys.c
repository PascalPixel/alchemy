// Moving actors by the direction pad: the party's keys, crossing a rope or a
// tightrope, and moving as Sand, on a map and on the world map.

#include "field_internal.h"
#include "field/engine_stubs.h"
#include "field/map.h"

// SPRITE_SAND_RIPPLE's animations, the leader as Sand: the mound of sand
// shifting as it moves, and standing upright as it climbs a face.
#define SAND_ANIMATION_MOVE          1
#define SAND_ANIMATION_CLIMB         3
// The puff of sand the leader leaves behind, thinning away over 64 ticks
// (SPRITE_SAND_PUFF), and a grain dropping off as he climbs, a cloud that
// scatters into specks over 48 ticks (SPRITE_DUST_CLOUD).
#define SAND_PUFF_ANIMATION_THIN     1
#define DUST_CLOUD_ANIMATION_SCATTER 2
// Ticks between the puffs the leader leaves while he moves as Sand
// (actor->sandPuffTimer).
#define SAND_PUFF_INTERVAL           5
// How near, in pixels, the node the leader steps to on a rope or tightrope lies
// to his step. The offsets are cut to 8.8 fixed point first, so slMulFX of one
// with itself gives whole pixels squared.
#define ROPE_STEP_REACH              32

// A puff stays due at zero until the leader can leave it behind.
static inline void fdStepSandPuffTimer(Uint8 *timer)
{
    if (*timer != 0)
        (*timer)--;
}

// Sets probe to the place 8 pixels toward angle from an actor climbing a wall,
// the step's depth turned into height.
#define SET_CLIMB_STEP(probe, actor, angle)                                    \
    (SET_POSITION(probe, (actor)->x.fixed, 0, 0),                              \
     slVectorAddPolarOffset(FIELD_PROBE_RADIUS, angle, probe),                 \
     (probe)->y = (actor)->y.fixed - (probe)->z,                               \
     (probe)->z = (actor)->z.fixed)
// Whether an actor climbing a wall can step 8 pixels toward angle.
#define CLIMB_STEP_IS_CLEAR(actor, probe, angle)                               \
    (SET_CLIMB_STEP(probe, actor, angle),                                      \
     !fdMapGridCheckCollision(actor, probe))

// SC_KEYS (LEADER_MOVEMENT_KEYS), the leader's control on a climbable wall:
// moves it 8 pixels at a time by the direction pad, up and down changing its
// height rather than its depth, reaching east or west as it goes and clinging
// while the pad is not held. Refuses a step into a wall, from or onto a
// metatile that is not MAP_METATILE_CLIMBABLE, or onto ground too high (up) or
// too low (down), and records the held keys in the field state. Returns 1.
Sint32 fdActorMoveByKeys(ACTOR *actor)
{
    POS           pos;
    MAP_METATILE *srcMetatile;
    MAP_METATILE *destMetatile;
    FIELD_STATE  *state;
    Uint16        angle;
    Sint32        animation;
    Sint32        collisionFlags;
    Sint32        deltaZ;
    FIXED         terrainHeight;
    MAP_STATE    *map;

    actor->acceleration = toFIXED(1) / 4;
    animation           = ANIM_LEADER_CLING;
    actor->speedLimit   = toFIXED(1) / 2;
    // DEAD: a debug read of the held keys nothing uses; the ROM keeps the load.
    if (DebugMode != 0)
        (void)PerWork.data;
    angle = WorldMapKeyHeadings[DPAD_INDEX(PerWork.data)];
    if (angle == WORLD_MAP_KEY_HEADING_NONE)
    {
        collisionFlags = PLAYER_STEP_STOPPED;
    }
    else
    {
        animation = ANIM_LEADER_CLIMB_EAST;
        if (FACING_SIXTEENTH(angle) != FACING_EAST)
        {
            animation = ANIM_LEADER_CLIMB_WEST;
            if (FACING_SIXTEENTH(angle) != FACING_WEST)
                animation = ANIM_LEADER_CLIMB;
        }
        collisionFlags = 0;
        SET_POSITION(&pos, 0, 0, 0);
        slVectorAddPolarOffset(FIELD_PROBE_RADIUS, angle, &pos);
        pos.x  += actor->x.fixed;
        deltaZ  = pos.z;
        if (deltaZ < 0)
            actor->facing = DEGtoANG(270);
        if (deltaZ > 0)
            actor->facing = DEGtoANG(90);
        pos.y       = actor->y.fixed - pos.z;
        pos.z       = actor->z.fixed;
        map         = RamHeapSlots->mapGrid;
        srcMetatile = &map->layers[actor->layer]
                           .metatiles[fdActorGetMetatileIndexStub(actor)];
        destMetatile = &map->layers[actor->layer]
                            .metatiles[pos.x / toFIXED(16)
                                       + (pos.z / toFIXED(16)) * MAPGRID_SIZE];
        if (fdMapGridIsWallAt((Sint32 *)&pos) != 0
            || !(srcMetatile->attributeB & MAP_METATILE_CLIMBABLE)
            || !(destMetatile->attributeB & MAP_METATILE_CLIMBABLE))
        {
            collisionFlags = PLAYER_STEP_STOPPED;
            animation      = ANIM_LEADER_CLING;
        }
        else if (PerWork.data & KEY_UP)
        {
            terrainHeight = fdMapGridGetTerrainHeight(
                actor->layer, pos.x, pos.z - toFIXED(16));
            if (terrainHeight - actor->y.fixed < toFIXED(16))
                goto refused;
        }
        else if (PerWork.data & KEY_DOWN)
        {
            terrainHeight =
                fdMapGridGetTerrainHeight(actor->layer, pos.x, pos.z);
            if (terrainHeight - actor->y.fixed > -toFIXED(8))
            {
            refused:
                collisionFlags = PLAYER_STEP_BLOCKED_BY_MAP;
                animation      = ANIM_LEADER_CLING;
            }
        }
    }
    state = RamHeapSlots->fieldState;
    if (state != NULL)
    {
        if (collisionFlags & PLAYER_STEP_BLOCKED)
            state->blockedSteps++;
        else
            state->blockedSteps = 0;
        state->heldKeys = PerWork.data;
    }
    fdActorSelectAnimation(actor, animation);
    if (collisionFlags != 0)
    {
        actor->targetX   = ACTOR_NO_TARGET;
        actor->targetY   = ACTOR_NO_TARGET;
        actor->targetZ   = ACTOR_NO_TARGET;
        actor->velocityX = 0;
        actor->velocityY = 0;
        actor->velocityZ = 0;
    }
    else
    {
        fdActorSetMoveTarget(actor, pos.x, pos.y, pos.z);
    }
    actor->scriptCursor++;
    return 1;
}

// A resting tightrope walker takes only the height from the rope node.
static inline void
fdCopyRopePosition(POS *pos, const FIXED *x, const FIXED *y, const FIXED *z)
{
    SET_POSITION(pos, *x, *y, *z);
}

// SC_ROPE (LEADER_MOVEMENT_ROPE), the leader crossing a tied rope hand over
// hand: the pad moves him from node to node along it, a half metatile a step,
// and sets the rope swinging.
Sint32 fdActorCrossRope(ACTOR *actor)
{
    POS          pos;
    Sint32       collisionFlags;
    SPR         *sprite;
    ROPE_WORK   *rope;
    Sint32       bestDistance;
    Sint32       animationSpeed;
    FIXED        mirror;
    ROPE_NODE   *best;
    ROPE_NODE   *node;
    ROPE_SLOT   *slot;
    Sint32       count;
    Uint16       angle;
    Sint32       turn;
    ACTOR       *first;
    ACTOR       *second;
    FIELD_STATE *state;

    sprite              = actor->sprite;
    // The rope, in its heap slot.
    rope                = HEAP_SLOT_AT(RamHeapSlots, HEAP_SLOT_ROPE);
    mirror              = toFIXED(1);
    collisionFlags      = 0;
    actor->speedLimit   = toFIXED(1) / 2;
    actor->acceleration = toFIXED(1) / 2;
    actor->motionFlags  = 0;
    angle               = WorldMapKeyHeadings[DPAD_INDEX(PerWork.data)];
    if (angle == WORLD_MAP_KEY_HEADING_NONE)
    {
        best           = (ROPE_NODE *)actor->watchedActor;
        animationSpeed = 0;
    }
    else
    {
        animationSpeed = ANIM_STEP_NORMAL;
        SET_POSITION(&pos, 0, 0, 0);
        slVectorAddPolarOffset(FIELD_PROBE_RADIUS, angle, &pos);
        pos.x        += actor->x.fixed;
        pos.y         = actor->y.fixed - pos.z;
        pos.z         = actor->z.fixed;
        rope          = HEAP_SLOT_AT(RamHeapSlots, HEAP_SLOT_ROPE);
        node          = rope->nodes;
        best          = NULL;
        bestDistance  = ROPE_NODE_DISTANCE_NONE;
        if (rope == NULL)
        {
            collisionFlags = PLAYER_STEP_BLOCKED_BY_MAP;
            state          = RamHeapSlots->fieldState;
            goto record_step;
        }
        for (count = 0; count < ROPE_NODE_COUNT; count++, node++)
        {
            if (node->kind == ROPE_NODE_CROSSABLE)
            {
                Sint32 dx = (pos.x - node->x) >> 8;
                Sint32 dy = (pos.y - node->y) >> 8;
                Sint32 dz = (pos.z - node->z) >> 8;
                Sint32 distance =
                    slMulFX(dx, dx) + slMulFX(dy, dy) + slMulFX(dz, dz);

                if (distance <= ROPE_STEP_REACH * ROPE_STEP_REACH
                    && bestDistance > distance)
                {
                    bestDistance = distance;
                    best         = node;
                }
            }
        }
    }
    if (best == NULL)
    {
        collisionFlags |= PLAYER_STEP_BLOCKED_BY_MAP;
    }
    else
    {
        // The leader's sprite is mirrored and turned to hang along the rope
        // between its two posts.
        slot   = &rope->slots[best->slot - 1];
        first  = fdActorGetByIdStub(slot->first);
        second = fdActorGetByIdStub(slot->second);
        if (first->x.fixed > second->x.fixed)
            mirror = -mirror;
        first  = fdActorGetByIdStub(slot->first);
        second = fdActorGetByIdStub(slot->second);
        if (first->y.fixed > second->y.fixed)
        {
            mirror = -mirror;
            turn   = DEGtoANG(270);
        }
        else
        {
            turn = DEGtoANG(90);
        }
        actor->scaleX = mirror;
        if (best->x == actor->x.fixed && best->y == actor->y.fixed
            && best->z == actor->z.fixed)
        {
            collisionFlags = PLAYER_STEP_BLOCKED_BY_MAP;
        }
        else
        {
            slot->swinging   = 1;
            slot->amplitude += toFIXED(1) / 2;
            if (slot->amplitude > toFIXED(2))
                slot->amplitude = toFIXED(2);
            actor->watchedActor = (union FIELD_OBJECT *)best;
            fdCopyRopePosition(&pos, &best->x, &best->y, &best->z);
            sprite->rotation = best->angle + turn;
        }
    }
    state = RamHeapSlots->fieldState;
record_step:
    if (state != NULL)
    {
        if (collisionFlags & PLAYER_STEP_BLOCKED)
            state->blockedSteps++;
        else
            state->blockedSteps = 0;
        state->heldKeys = PerWork.data;
    }
    fdActorSelectAnimation(actor, ANIM_LEADER_CROSS_ROPE);
    fdActorSetAnimationSpeed(actor, animationSpeed);
    if (collisionFlags != 0)
    {
        actor->targetX   = ACTOR_NO_TARGET;
        actor->targetY   = ACTOR_NO_TARGET;
        actor->targetZ   = ACTOR_NO_TARGET;
        actor->velocityX = 0;
        actor->velocityY = 0;
        actor->velocityZ = 0;
    }
    else
    {
        fdActorSetMoveTarget(actor, pos.x, pos.y, pos.z);
    }
    actor->scriptCursor++;
    return 1;
}

// SC_TIGHTROPE (LEADER_MOVEMENT_TIGHTROPE): fdActorCrossRope on a tightrope,
// which the leader walks, the rope wobbling under him.
Sint32 fdActorCrossTightrope(ACTOR *actor)
{
    POS             pos;
    Sint32          collisionFlags;
    SPR            *sprite;
    Sint32          animation;
    TIGHTROPE_WORK *tightrope;
    TIGHTROPE_NODE *best;
    TIGHTROPE_NODE *point;
    TIGHTROPE_SLOT *slot;
    Sint32          bestDistance;
    Uint16          angle;
    Sint32          count;
    FIELD_STATE    *state;

    sprite              = actor->sprite;
    animation           = ANIM_STAND;
    collisionFlags      = 0;
    actor->speedLimit   = toFIXED(1) / 2;
    actor->acceleration = toFIXED(1) / 2;
    actor->motionFlags  = 0;
    angle               = WorldMapKeyHeadings[DPAD_INDEX(PerWork.data)];
    if (angle == WORLD_MAP_KEY_HEADING_NONE)
    {
        collisionFlags = PLAYER_STEP_STOPPED;
        best           = (TIGHTROPE_NODE *)actor->watchedActor;
        fdCopyRopePosition(&pos, &actor->x.fixed, &best->y, &actor->z.fixed);
        state = RamHeapSlots->fieldState;
    }
    else
    {
        fdCopyRopePosition(
            &pos, &actor->x.fixed, &actor->y.fixed, &actor->z.fixed);
        slVectorAddPolarOffset(FIELD_PROBE_RADIUS, angle, &pos);
        // The tightrope, in its heap slot.
        tightrope    = HEAP_SLOT_AT(RamHeapSlots, HEAP_SLOT_TIGHTROPE);
        point        = tightrope->nodes;
        best         = NULL;
        bestDistance = ROPE_NODE_DISTANCE_NONE;
        if (tightrope == NULL)
        {
            collisionFlags = PLAYER_STEP_BLOCKED_BY_MAP;
            state          = RamHeapSlots->fieldState;
        }
        else
        {
            for (count = 0; count < ROPE_NODE_COUNT; count++, point++)
            {
                if (point->kind == ROPE_NODE_CROSSABLE)
                {
                    Sint32 dx = (pos.x - point->x) >> 8;
                    Sint32 dy = (pos.y - point->y) >> 8;
                    Sint32 dz = (pos.z - point->z) >> 8;
                    Sint32 distance =
                        slMulFX(dx, dx) + slMulFX(dy, dy) + slMulFX(dz, dz);

                    if (distance <= ROPE_STEP_REACH * ROPE_STEP_REACH
                        && bestDistance > distance)
                    {
                        bestDistance = distance;
                        best         = point;
                    }
                }
            }
            if (best == NULL)
            {
                collisionFlags |= PLAYER_STEP_BLOCKED_BY_MAP;
            }
            else if (best->x == actor->x.fixed && best->y == actor->y.fixed
                     && best->z == actor->z.fixed)
            {
                collisionFlags = PLAYER_STEP_BLOCKED_BY_MAP;
            }
            else
            {
                if (best->slot != 0)
                {
                    slot             = &tightrope->slots[best->slot - 1];
                    slot->wobbling   = 1;
                    slot->amplitude += toFIXED(1) / 2;
                    if (slot->amplitude > toFIXED(2))
                        slot->amplitude = toFIXED(2);
                    actor->watchedActor = (union FIELD_OBJECT *)best;
                }
                fdCopyRopePosition(&pos, &best->x, &best->y, &best->z);
            }
            state = RamHeapSlots->fieldState;
        }
    }
    if (state != NULL)
    {
        if (collisionFlags & PLAYER_STEP_BLOCKED)
            state->blockedSteps++;
        else
            state->blockedSteps = 0;
        state->heldKeys = PerWork.data;
    }
    if (collisionFlags == 0)
        animation = ANIM_WALK;
    fdActorSelectAnimation(actor, animation);
    fdActorSetAnimationSpeed(actor, ANIM_STEP_NORMAL / 2);
    sprite->offsetY = 4;
    if (collisionFlags != 0)
    {
        actor->targetX   = ACTOR_NO_TARGET;
        actor->targetY   = ACTOR_NO_TARGET;
        actor->targetZ   = ACTOR_NO_TARGET;
        actor->velocityX = 0;
        actor->velocityY = 0;
        actor->velocityZ = 0;
        if (collisionFlags & PLAYER_STEP_BLOCKED)
            fdTurnToward(actor, angle);
        actor->y.fixed = pos.y;
    }
    else
    {
        actor->y.fixed = pos.y;
        fdActorSetMoveTarget(actor, pos.x, pos.y, pos.z);
        if (actor->x.fixed == pos.x && actor->z.fixed == pos.z)
            fdTurnToward(actor, angle);
    }
    actor->scriptCursor++;
    return 1;
}

// Update of a grain the Sand leaves as the leader moves: it turns and jitters
// sideways at random.
void fdSandJitterGrain(ACTOR *actor)
{
    Uint32 first;
    Uint32 second;
    FIXED  x;

    ((SPR *)actor->sprite)->rotation  += TRIG_TURN / 64;
    first                              = slRandom();
    second                             = slRandom();
    x                                  = actor->x.fixed;

    second                           >>= 1;
    first                            >>= 1;
    actor->x.fixed                     = x + (first - second);
}

// Whether the player ends Sand: when the Select, A or Start keys are pressed,
// plays SE_MENU_CANCEL where the leader is blocked (fdActorCheckBlockedStub),
// and otherwise, while FLAG_SAND_CANNOT_END is clear, asks for Sand again
// (ABILITY_SAND, packed), which ends it, and returns TRUE.
Bool fdSandCheckEndKeys(ACTOR *actor)
{
    FIELD_STATE *state   = RamHeapSlots->fieldState;
    Bool         pressed = FALSE;

    if (state == NULL)
        return FALSE;
    if (PerWork.push & MainRoutineStateWork.selectKeys)
        pressed = TRUE;
    else if (PerWork.push & MainRoutineStateWork.aKeys)
        pressed = TRUE;
    else if (PerWork.push & MainRoutineStateWork.startKeys)
        pressed = TRUE;
    if (pressed)
    {
        if (fdActorCheckBlockedStub(actor))
        {
            slSoundPlayStub(SE_MENU_CANCEL);
        }
        else if (!slGameFlagGet(FLAG_SAND_CANNOT_END))
        {
            state->psynergy = ABILITY_SAND | ACT_PACKED;
            return TRUE;
        }
    }
    return FALSE;
}

// SC_SAND (LEADER_MOVEMENT_SAND): the leader turned to sand by the Sand
// Psynergy, moved by the direction pad on a field map, leaving puffs of sand;
// up against a face, or down at a drop, he climbs it as sand.
Sint32 fdActorMoveAsSand(ACTOR *actor)
{
    POS    pos;
    POS    testPos;
    Sint16 headingsToTry[10];
    POS    spawn;
    Sint32 collision;
    Sint32 heading;
    FIXED  groundHere;
    FIXED  y;
    FIXED  groundAhead;
    Sint32 angle;
    Sint32 metatileX;
    Sint32 metatileZ;
    Sint32 angleIndex;
    Sint32 count;
    ACTOR *effect;
    SPR   *sprite;

    heading     = 0;
    count       = 0;
    metatileX   = actor->x.fixed & FIELD_METATILE_MASK;
    metatileZ   = actor->z.fixed & FIELD_METATILE_MASK;
    y           = actor->y.fixed;
    groundHere  = fdMapGridGetTerrainHeight(actor->layer, metatileX, metatileZ);
    groundAhead = fdMapGridGetTerrainHeight(
        actor->layer, metatileX, metatileZ - toFIXED(16));
    if (actor->sandMoving != 0)
    {
        if (actor->targetX != ACTOR_NO_TARGET)
            goto done;
        actor->sandMoving   = 0;
        actor->groundHeight = groundHere;
    }
    if (actor->sandClimbing != 0)
    {
        if (groundAhead < y)
        {
            FIXED topZ = metatileZ - toFIXED(8);

            if (fdMapGridCheckCollisionAt(
                    actor->x.fixed, topZ, actor->layer, actor->groundHeight)
                == COLLISION_IMPASSABLE)
            {
                actor->y.fixed -= toFIXED(1);
            }
            else
            {
                fdActorSetMoveTarget(actor, actor->x.fixed, groundAhead, topZ);
                actor->sandMoving   = 1;
                actor->sandClimbing = 0;
                goto done;
            }
        }
        if (groundHere > y)
        {
            actor->sandClimbing = 0;
            actor->groundHeight = groundHere;
            actor->motionFlags  = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
            goto done;
        }

        collision = 0;
        // DEAD: a debug read of the held keys nothing uses; the ROM keeps the
        // load.
        if (DebugMode != 0)
            (void)PerWork.data;
        actor->speedLimit   = toFIXED(1) / 2;
        actor->acceleration = toFIXED(1) / 4;
        angle               = WorldMapKeyHeadings[DPAD_INDEX(PerWork.data)];
        if ((Uint16)angle == WORLD_MAP_KEY_HEADING_NONE)
        {
            collision = PLAYER_STEP_STOPPED;
        }
        else
        {
            SET_CLIMB_STEP(&pos, actor, (Uint16)angle);
            fdActorSelectAnimation(actor, SAND_ANIMATION_CLIMB);
            if (!(CLIMB_STEP_IS_CLEAR(actor, &testPos, (Uint16)angle)
                  && CLIMB_STEP_IS_CLEAR(
                      actor, &testPos, (Uint16)angle + FIELD_PROBE_ANGLE)
                  && CLIMB_STEP_IS_CLEAR(
                      actor, &testPos, (Uint16)angle - FIELD_PROBE_ANGLE)
                  && CLIMB_STEP_IS_CLEAR(
                      actor, &testPos, (Uint16)angle + DEGtoANG(45))
                  && CLIMB_STEP_IS_CLEAR(
                      actor, &testPos, (Uint16)angle - DEGtoANG(45))))
            {
                SET_POSITION(
                    &pos, actor->x.fixed, actor->y.fixed, actor->z.fixed);
                collision |= PLAYER_STEP_BLOCKED_BY_MAP;
            }
        }
        if (collision != 0)
        {
            actor->targetX   = ACTOR_NO_TARGET;
            actor->targetY   = ACTOR_NO_TARGET;
            actor->targetZ   = ACTOR_NO_TARGET;
            actor->velocityX = 0;
            actor->velocityZ = 0;
        }
        else
        {
            FIXED speed;

            heading = (Sint16)angle;
            fdActorSetMoveTarget(actor, pos.x, pos.y, pos.z);
            speed = slSquartFX(slMulFX(actor->velocityX, actor->velocityX)
                               + slMulFX(actor->velocityZ, actor->velocityZ));
            actor->velocityX = 0;
            actor->velocityZ = 0;
            slVectorAddPolarOffset(
                speed, (Uint16)heading, (POS *)&actor->velocityX);
            actor->velocityY = -actor->velocityZ;
            actor->velocityZ = 0;
        }
        // Every 16th tick, a grain of sand drops beside the climber, up to 3
        // pixels to either side (slRandom's 0 to 65535 times 6 is up to 6
        // pixels in 16.16).
        if ((TickCount & 15) == 0)
        {
            SET_POSITION(&spawn,
                         actor->x.fixed - slRandom() * 6 + toFIXED(3),
                         actor->y.fixed,
                         actor->z.fixed);
            effect =
                fdActorCreate(SPRITE_DUST_CLOUD, spawn.x, spawn.y, spawn.z);
            if (effect != NULL)
            {
                effect->groundHeight = actor->groundHeight;
                sprite               = effect->sprite;
                fdActorStartScript(effect, SandGrainScript);
                effect->update      = fdSandJitterGrain;
                effect->motionFlags = ACTOR_FALLS;
                if (collision == 0)
                    slSoundPlayStub(SE_SAND_MOVE);
                effect->gravity   = toFIXED(1) / 25;
                effect->velocityY = 0;
                effect->scaleX    = toFIXED(0.3);
                effect->scaleY    = toFIXED(0.3);
                if (sprite != NULL)
                {
                    fdSpriteStartAnimation(sprite,
                                           DUST_CLOUD_ANIMATION_SCATTER);
                    sprite->flags          = 0;
                    sprite->image.priority = 0;
                }
            }
        }
        fdSandCheckEndKeys(actor);
    }
    else
    {
        // On foot.
        collision           = 0;
        actor->speedLimit   = toFIXED(1);
        actor->acceleration = toFIXED(1) / 4;
        angle               = WorldMapKeyHeadings[DPAD_INDEX(PerWork.data)];
        if ((Uint16)angle == WORLD_MAP_KEY_HEADING_NONE)
        {
            collision = PLAYER_STEP_STOPPED;
        }
        else
        {
            SET_POSITION(&pos, actor->x.fixed, actor->y.fixed, actor->z.fixed);
            slVectorAddPolarOffset(FIELD_PROBE_RADIUS, (Uint16)angle, &pos);
            if (DebugMode != 0 && (PerWork.data & KEY_L))
            {
                heading = (Sint16)angle;
            }
            else if (!fdMapGridCheckCollision(actor, &pos)
                     && SIDE_PROBES_CLEAR(fdMapGridCheckCollision,
                                          actor,
                                          FIELD_PROBE_RADIUS,
                                          (Uint16)angle,
                                          &testPos))
            {
                heading = (Sint16)angle;
            }
            else
            {
                Uint16 direction       = angle;

                headingsToTry[count++] = direction + FIELD_PROBE_ANGLE;
                headingsToTry[count++] = direction - FIELD_PROBE_ANGLE;
                headingsToTry[count++] = direction + DEGtoANG(45);
                headingsToTry[count++] = direction - DEGtoANG(45);
                headingsToTry[count++] = direction + FIELD_PROBE_ANGLE * 3;
                headingsToTry[count++] = direction - FIELD_PROBE_ANGLE * 3;
                for (angleIndex = 0; angleIndex < count; angleIndex++)
                {
                    heading = headingsToTry[angleIndex];
                    if (PROBE_CLEAR(fdMapGridCheckCollision,
                                    actor,
                                    FIELD_PROBE_RADIUS,
                                    (Uint16)heading,
                                    &pos)
                        && SIDE_PROBES_CLEAR(fdMapGridCheckCollision,
                                             actor,
                                             FIELD_PROBE_RADIUS,
                                             (Uint16)heading,
                                             &testPos))
                        goto record_step;
                }
                SET_POSITION(
                    &pos, actor->x.fixed, actor->y.fixed, actor->z.fixed);
                collision |= PLAYER_STEP_BLOCKED_BY_MAP;
                // Up against a face more than 8 pixels high: start climbing it.
                if ((PerWork.data & KEY_UP) && groundAhead > y + toFIXED(8))
                {
                    metatileX = (pos.x & FIELD_METATILE_MASK) + toFIXED(8);
                    metatileZ = (pos.z & FIELD_METATILE_MASK) - toFIXED(8);

                    if (fdMapGridIsClimbableMetatileStub(
                            metatileX, metatileZ, MAPGRID_LAYER_OVERHEAD))
                    {
                        actor->motionFlags   = 0;
                        actor->y.fixed      += toFIXED(1);
                        actor->sandClimbing  = 1;
                        actor->velocityX     = 0;
                        actor->velocityY     = 0;
                        actor->velocityZ     = 0;
                        fdActorSelectAnimation(actor, SAND_ANIMATION_CLIMB);
                        goto done;
                    }
                }
                // Down at a drop: climb down the face south of the metatile.
                if (PerWork.data & KEY_DOWN)
                {
                    metatileX =
                        (actor->x.fixed & FIELD_METATILE_MASK) + toFIXED(8);
                    metatileZ =
                        (actor->z.fixed & FIELD_METATILE_MASK) + toFIXED(24);

                    if (fdMapGridGetTerrainHeight(
                            actor->layer, metatileX, metatileZ)
                            < y
                        && fdMapGridIsClimbableMetatileStub(
                            metatileX, metatileZ, MAPGRID_LAYER_OVERHEAD))
                    {
                        actor->motionFlags = 0;
                        fdActorSetMoveTarget(actor,
                                             actor->x.fixed,
                                             groundHere - toFIXED(2),
                                             metatileZ);
                        actor->sandMoving   = 1;
                        actor->sandClimbing = 1;
                        actor->velocityX    = 0;
                        actor->velocityY    = 0;
                        actor->velocityZ    = 0;
                        fdActorSelectAnimation(actor, SAND_ANIMATION_CLIMB);
                        goto done;
                    }
                }
            }
        }
    record_step:
    {
        FIELD_STATE *state = RamHeapSlots->fieldState;

        if (state != NULL)
        {
            if (collision & PLAYER_STEP_BLOCKED)
                state->blockedSteps++;
            else
                state->blockedSteps = 0;
            state->heldKeys = PerWork.data;
        }
    }
        fdActorSelectAnimation(actor, SAND_ANIMATION_MOVE);
        if (collision != 0)
        {
            actor->targetX   = ACTOR_NO_TARGET;
            actor->targetY   = ACTOR_NO_TARGET;
            actor->targetZ   = ACTOR_NO_TARGET;
            actor->velocityX = 0;
            actor->velocityZ = 0;
            if (collision & PLAYER_STEP_BLOCKED)
                fdTurnToward(actor, angle);
            actor->sandPuffTimer = 0;
        }
        else
        {
            FIXED speed;

            fdActorSetMoveTarget(actor, pos.x, pos.y, pos.z);
            speed = slSquartFX(slMulFX(actor->velocityX, actor->velocityX)
                               + slMulFX(actor->velocityZ, actor->velocityZ));
            actor->velocityX = 0;
            actor->velocityZ = 0;
            slVectorAddPolarOffset(
                speed, (Uint16)heading, (POS *)&actor->velocityX);
            fdStepSandPuffTimer(&actor->sandPuffTimer);
        }
        // While the leader moves, a puff of sand is left behind every fifth
        // tick.
        if (actor->sandPuffTimer == 0 && collision == 0)
        {
            effect = fdActorCreate(SPRITE_SAND_PUFF,
                                   actor->x.fixed,
                                   actor->y.fixed,
                                   actor->z.fixed - toFIXED(2));
            if (effect != NULL)
            {
                effect->groundHeight = actor->groundHeight;
                sprite               = effect->sprite;
                fdActorStartScript(effect, ActorSandPuffScript);
                effect->priorityFlags = ACTOR_PRIORITY_OWN_DEPTH;
                effect->puffDepth     = 100;
                effect->motionFlags   = 0;
                slSoundPlayStub(SE_SAND_MOVE);
                if (sprite != NULL)
                {
                    FIELD_STATE *state = RamHeapSlots->fieldState;

                    fdSpriteStartAnimation(sprite, SAND_PUFF_ANIMATION_THIN);
                    sprite->flags          = 0;
                    // DEAD: overwritten by the next line; the ROM keeps its
                    // mask and OR.
                    sprite->image.priority = 2;
                    sprite->image.priority = state->sandTrailPriority;
                }
                actor->sandPuffTimer = SAND_PUFF_INTERVAL;
            }
        }
        fdSandCheckEndKeys(actor);
    }
done:
    actor->scriptCursor++;
    return 1;
}

// SC_WORLD_SAND (LEADER_MOVEMENT_WORLD_SAND): the leader as sand on the world
// map (the Sand Psynergy). Moves him on the world map by the direction pad at a
// fixed pace (faster while L repeats), trying six turned headings when the way
// is blocked, as fdActorMoveOnWorldMap does; records the held keys in the field
// state and leaves a puff of sand (SPRITE_SAND_PUFF) behind it every fifth tick
// it moves.
Sint32 fdActorMoveAsSandOnWorldMap(ACTOR *actor)
{
    POS             pos;
    POS             leftPos;
    POS             rightPos;
    Sint16          headingsToTry[22];
    Sint32          collision;
    Sint32          angle;
    Uint16          direction;
    Sint32          angleIndex;
    Sint32          count;
    Sint32          terrainCollision;
    FIXED           speed;
    Sint32          targetCameraYaw;
    WORLD_MAP_VIEW *camera;
    Sint32          yawStep;
    PLAYER_SPR     *playerSprite;
    ACTOR          *puff;
    PLAYER_SPR     *puffSprite;
    FIELD_STATE    *state;

    collision           = 0;
    count               = 0;
    actor->sandClimbing = 0;
    actor->sandMoving   = 1;
    actor->speedLimit   = toFIXED(1) / 2;
    actor->acceleration = toFIXED(1) / 4;
    if (PerWork.repeat & KEY_L)
        actor->speedLimit = toFIXED(4);

    angle     = WorldMapKeyHeadings[DPAD_INDEX(PerWork.data)];
    direction = angle;
    if (direction == WORLD_MAP_KEY_HEADING_NONE)
    {
        collision |= PLAYER_STEP_STOPPED;
    }
    else
    {
        SET_POSITION(&pos, actor->x.fixed, actor->y.fixed, actor->z.fixed);
        slVectorAddPolarOffset(WORLD_MAP_PROBE_RADIUS, direction, &pos);
        if (DebugMode != 0 && (PerWork.data & KEY_L))
        {
            // FAKEMATCH(dead): direction takes angle, which it already holds
            // * (set just above), the debug branch's only statement; as the
            // * branch left empty.
            direction = angle;
        }
        else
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
                        == 0)
                    {
                        angle = (Sint16)direction;
                        goto record_step;
                    }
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
        state->heldKeys = PerWork.data;
    }
    fdActorSelectAnimation(actor, SAND_ANIMATION_MOVE);

    if (collision != 0)
    {
        actor->targetX   = ACTOR_NO_TARGET;
        actor->targetY   = ACTOR_NO_TARGET;
        actor->targetZ   = ACTOR_NO_TARGET;
        actor->velocityX = 0;
        actor->velocityZ = 0;
        if ((collision & PLAYER_STEP_BLOCKED) != 0)
            fdTurnToward(actor, angle);
        actor->sandPuffTimer = 0;
        actor->footprintSide = FOOTPRINT_BOTH_FEET;
    }
    else
    {
        fdActorSetMoveTarget(actor, pos.x, pos.y, pos.z);
        speed = slSquartFX(slMulFX(actor->velocityX, actor->velocityX)
                           + slMulFX(actor->velocityZ, actor->velocityZ));
        actor->velocityX = 0;
        actor->velocityZ = 0;
        slVectorAddPolarOffset(speed, (Uint16)angle, (POS *)&actor->velocityX);
        fdStepSandPuffTimer(&actor->sandPuffTimer);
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
            playerSprite->secondLayer->priority = 1;
        else
            playerSprite->secondLayer->priority = SPRITE_LAYER_NOT_DRAWN;
    }
    if (actor->sandPuffTimer == 0 && collision == 0)
    {
        puff = fdActorCreate(SPRITE_SAND_PUFF,
                             actor->x.fixed,
                             actor->y.fixed,
                             actor->z.fixed - toFIXED(2));
        if (puff != NULL)
        {
            puff->groundHeight = actor->groundHeight;
            puffSprite         = puff->sprite;
            fdActorStartScript(puff, ActorSandPuffScript);
            puff->priorityFlags = ACTOR_PRIORITY_OWN_DEPTH;
            puff->puffDepth     = 100;
            puff->motionFlags   = 0;
            if (puffSprite != NULL)
            {
                fdSpriteStartAnimation(puffSprite, SAND_PUFF_ANIMATION_THIN);
                puffSprite->flags    = 0;
                // DEAD: overwritten by the next line; the ROM keeps its mask
                // and OR.
                puffSprite->priority = 2;
                puffSprite->priority = 1;
            }
            actor->sandPuffTimer = SAND_PUFF_INTERVAL;
        }
    }
    fdSandCheckEndKeys(actor);
    actor->scriptCursor++;
    return 1;
}

#undef SET_CLIMB_STEP
#undef CLIMB_STEP_IS_CLEAR
