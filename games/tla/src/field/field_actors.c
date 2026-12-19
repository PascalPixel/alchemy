// Actors: a sprite dissolving pixel by pixel, the actor system, creating and
// releasing actors, their animations and scripts, and placing their sprites
// each tick under the scrolling or the fixed camera.

#include "field_internal.h"
#include "field/actor_script.h"
#include "field/field_engine.h"
#include "field/field_state.h"
#include "field/map_grid.h"
#include "graphics/glyph.h"

// The ticks fdSpriteWaitForTrackEnd waits at most.
#define TRACK_END_WAIT_TICKS 90

// Waits, at most TRACK_END_WAIT_TICKS, for a sprite's animation to change or
// for its first layer's script to reach ANIMCMD_HOLD.
void fdSpriteWaitForTrackEnd(SPR *sprite)
{
    Uint8          animation = sprite->lastNo;
    SPR_ANIMATION *entry     = sprite->entries[0];
    Sint32         i;

    if (sprite != NULL)
    {
        i = 0;
        if (entry->script[entry->scriptOffset] != ANIMCMD_HOLD)
        {
            do
            {
                slSynch(1);
                i++;
                if (i > TRACK_END_WAIT_TICKS - 1)
                    break;
                if (entry->script[entry->scriptOffset] == ANIMCMD_HOLD)
                    break;
            } while (sprite->lastNo == animation);
        }
    }
}

// How much further along the pixel order each tile reads than the tile before,
// besides the step it is ahead.
#define DISSOLVE_ORDER_STRIDE 16
// Keeps a pixel pair's odd pixel, its high byte, clearing the even one.
#define PIXEL_PAIR_ODD_MASK   0xff00

// Step `step` of dissolving a sprite: clears the one pixel of each of its tiles
// that this step takes, tile after tile one step later than the tile before.
void fdSpriteDissolveStep(Uint8 *spritePtr, Uint32 step)
{
    Uint16      *tile;
    Sint32       tileCount;
    Uint32       i;
    const Uint8 *order;

    SPR         *sprite = (SPR *)spritePtr;

    tile      = (Uint16 *)(OBJ_VRAM0 + VramCacheEntries[sprite->slot].offset);
    tileCount = (sprite->width * sprite->height) / DISSOLVE_TILE_PIXELS;
    i         = 0;

    if (i < tileCount)
    {
        order = SpriteDissolvePixelOrder;
        {
            Uint32 highMask  = PIXEL_PAIR_ODD_MASK;
            Uint32 indexMask = DISSOLVE_TILE_PIXELS - 1;

            for (; i < tileCount; i++, tile += TILE_SIZE_8BPP / 2, step++)
            {
                if ((step - DISSOLVE_FIRST_STEP) <= DISSOLVE_TILE_PIXELS - 1)
                {
                    Uint8   pixel;
                    Uint16 *pixelPair;
                    Uint32  isOdd;

                    // Each tile reads the order 17 entries on from the tile
                    // before, so neighbouring tiles lose different pixels at
                    // the same step.
                    pixel =
                        order[(step + i * DISSOLVE_ORDER_STRIDE) & indexMask];
                    // The halfword holding the pixel: its offset rounded down
                    // to even.
                    pixelPair =
                        (Uint16 *)((Uint8 *)tile
                                   + (pixel & (DISSOLVE_TILE_PIXELS - 2)));
                    isOdd  = 1;
                    isOdd &= pixel;
                    if (isOdd != 0)
                        *pixelPair = *(Uint8 *)pixelPair;
                    else
                        *pixelPair &= highMask;
                }
            }
        }
    }
}

// Dissolves a sprite pixel by pixel, four steps a tick, over 32 ticks.
void fdSpriteDissolveRun(Uint8 *sprite)
{
    Uint32 step;

    step = 0;
    do
    {
        fdSpriteDissolveStep(sprite, step);
        fdSpriteDissolveStep(sprite, step + 1);
        fdSpriteDissolveStep(sprite, step + 2);
        fdSpriteDissolveStep(sprite, step + 3);
        step += 4;
        slSynch(1);
    } while (step <= DISSOLVE_STEPS - 1);
}

// Dissolves `count` sprites together, pixel by pixel, over 32 ticks.
void fdSpriteDissolveRunMany(Uint8 **sprites, Sint32 count)
{
    Uint8 **firstSprite;
    Uint8 **spriteCursor;
    Sint32  spritesRemaining;
    Uint32  step;
    Uint32  secondDissolveStep;
    Uint32  thirdDissolveStep;
    Uint32  fourthDissolveStep;

    firstSprite = sprites;
    for (step = 0; step <= DISSOLVE_STEPS - 1U; step += 4)
    {
        if (count > 0)
        {
            secondDissolveStep = step + 1;
            thirdDissolveStep  = step + 2;
            spriteCursor       = firstSprite;
            fourthDissolveStep = step + 3;
            spritesRemaining   = count;
            do
            {
                fdSpriteDissolveStep(*spriteCursor, step);
                fdSpriteDissolveStep(*spriteCursor, secondDissolveStep);
                fdSpriteDissolveStep(*spriteCursor, thirdDissolveStep);
                spritesRemaining -= 1;
                fdSpriteDissolveStep(*spriteCursor++, fourthDissolveStep);
            } while (spritesRemaining != 0);
        }
        slSynch(1U);
    }
}

// Writes the actor's screen position, in pixels, to screenPos[0..1] and returns
// 0 when it is on or near the screen; otherwise writes 0, 0 and returns -1.
Sint32 fdMapGridGetScreenRelativePos(ACTOR *actor, Sint32 *screenPos)
{
    MAP_STATE *map = RamHeapSlots->mapGrid;
    Sint32     viewX;
    Sint32     viewZ;
    FIXED      x;
    FIXED      y;

    viewX = fdMapStateView(map)[0] & FIELD_PIXEL_MASK;
    viewZ = fdMapStateView(map)[1] & FIELD_PIXEL_MASK;
    x     = actor->x.fixed - viewX;
    y     = actor->z.fixed - viewZ;
    // Across, from 32 pixels left of the screen to 32 past its 240; down, below
    // the view's top and above 224.
    if ((x >= -(toFIXED(32) - 1) && x <= toFIXED(272) - 1) && y > 0
        && y < toFIXED(224))
    {
        *screenPos++ = FIXEDtoINT(x);
        *screenPos   = FIXEDtoINT(y);
        return 0;
    }
    *screenPos++ = 0;
    *screenPos   = 0;
    return -1;
}

// The colour fdGridDrawOutlineArm draws an outlined sprite's edge in: the basic
// sprite palette's white, which SPRITE_COLOR_WHITE paints with too.
#define OUTLINE_EDGE_COLOR 15

// Sets up the actor system: allocates and zeroes the 64 actors and the system's
// state, sets the outline's colours and registers the per-tick updates (mode is
// an ACTOR_SYSTEM_MODE). A battle moves its actors with fdActorUpdateAllMotion;
// the World Map and a battle place their sprites with the fixed camera.
void fdActorSystemInit(Sint32 mode)
{
    ACTOR_SYSTEM_STATE *system;
    ACTOR              *pool;
    // The fill word DMA_FILL32_CELL reads its zero from, one for both fills.
    volatile Uint32     zero;

    system = slHeapSlotAllocateEWRAM(HEAP_SLOT_ACTOR_SYSTEM, sizeof(*system));
    pool =
        slHeapSlotAllocateEWRAM(HEAP_SLOT_ACTORS, ACTOR_COUNT * sizeof(*pool));
    fdActorSystemConfigure(mode);
    DMA_FILL32_CELL(zero, 0, pool, ACTOR_COUNT * sizeof(*pool));
    DMA_FILL32_CELL(zero, 0, system, sizeof(*system));
    // The higher rank runs first each tick: the actors move, then ride their
    // carriers, and their sprites are placed last.
    if (mode == ACTOR_SYSTEM_BATTLE)
    {
        slSetEvent(fdActorUpdateAllMotion, EVENT_PASS_TICK + 10);
    }
    else
    {
        slSetEvent(fdActorUpdateAllOnField, EVENT_PASS_TICK + 11);
        slSetEvent(fdActorMoveWithCarriers, EVENT_PASS_TICK + 10);
    }
    if (mode == ACTOR_SYSTEM_WORLD_MAP || mode == ACTOR_SYSTEM_BATTLE)
        slSetEvent(fdActorSystemProjectSprites, EVENT_PASS_TICK);
    else
        slSetEvent(fdActorSystemPlaceSprites, EVENT_PASS_TICK);
    system->edge = OUTLINE_EDGE_COLOR;
    system->fill = 0;
}

// Unused: an empty function beside the actor system's, in both games.
UNUSED void fdActorSystemReservedNoOperationA(void)
{
}

// Unused: a second empty function.
UNUSED void fdActorSystemReservedNoOperationB(void)
{
}

// Creating and releasing actors, and what they show.

// Returns an unused actor (one without a script) from the 64 slots, or 0 if
// none is free.
void *fdActorFindFree(void)
{
    ACTOR *actor      = ((ACTOR *)RamHeapSlots->actors);
    void  *freeActor  = 0;
    Sint32 actorIndex = 0;

    while (actorIndex <= ACTOR_COUNT - 1)
    {
        if (actor->script == 0)
        {
            freeActor = actor;
            break;
        }
        actorIndex++;
        actor++;
    }
    return freeActor;
}

// Releases an actor's sprites and zeroes it, releasing its slot. Clearing the
// script lets fdActorFindFree hand the actor out again.
void fdActorRelease(ACTOR *actor)
{
    Sint32 i;
    void **sprites;

    if (actor)
    {
        switch (actor->spriteStorageKind & ACTOR_SPRITE_KIND_MASK)
        {
            case ACTOR_SPRITE_ONE: fdSpriteDestroy(actor->sprite); break;
            case ACTOR_SPRITE_GROUP:
                sprites = (void **)actor->sprite;
                for (i = 0; i < 4; i++)
                {
                    SPR *sprite = *sprites++;
                    if (sprite)
                        fdSpriteDestroy(sprite);
                }
                break;
        }
        DMA_FILL32(0, actor, sizeof(ACTOR));
    }
}

// Creates an actor at (x, y, z), in 16.16 pixels, or returns NULL when every
// slot is in use. encodedSprite / 4096 is what it is made with (ACTOR_CREATE)
// and its low 12 bits the sprite id.
ACTOR *fdActorCreate(Sint32 encodedSprite, FIXED x, FIXED y, FIXED z)
{
    ACTOR          *actor;
    void           *sprite;
    Sint32          createKind;
    void          **spriteSlots;
    volatile Uint32 zero;

    createKind     = encodedSprite / (ACTOR_CREATE_SPRITE_MASK + 1);
    encodedSprite &= ACTOR_CREATE_SPRITE_MASK;
    actor          = fdActorFindFree();
    if (actor != NULL)
    {
        actor->radius = 16;
        switch (createKind)
        {
            case ACTOR_CREATE_ONE_SPRITE:
                sprite = fdSpriteCreate(encodedSprite);
                if (sprite != NULL)
                {
                    actor->spriteStorageKind = ACTOR_SPRITE_ONE;
                    actor->sprite            = sprite;
                    actor->radius =
                        fdResourceGetMetadataRecordStub(encodedSprite)
                            ->footprint
                        >> 1;
                }
                else
                {
                    actor->spriteStorageKind = ACTOR_SPRITE_NONE;
                }
                break;
            case ACTOR_CREATE_GROUP:
                // Take the actor system's next sprite group table, cleared, and
                // fill it with the sprites of id and id + 1.
                spriteSlots = (void **)RamHeapSlots->actorSystem->spriteGroups
                            + RamHeapSlots->actorSystem->count++;
                actor->spriteStorageKind = createKind;
                actor->sprite            = spriteSlots;
                zero                     = 0;
                slDMAXCopy(&zero, spriteSlots, DMA_FILL_WORDS(4), REG_DMA3);
                sprite = fdSpriteCreate(encodedSprite);
                if (sprite != NULL)
                {
                    actor->radius =
                        fdResourceGetMetadataRecordStub(encodedSprite)
                            ->footprint
                        >> 1;
                    *spriteSlots = sprite;
                    spriteSlots++;
                }
                sprite = fdSpriteCreate(encodedSprite + 1);
                if (sprite != NULL)
                    *spriteSlots = sprite;
                break;
        }
    }
    if (actor != NULL)
    {
        fdActorSetPosAndResetMotion(actor, x, y, z);
        actor->script         = (Sint32 *)ActorScriptEndScript;
        actor->speedLimit     = toFIXED(2);
        actor->scriptCursor   = 0;
        actor->scaleX         = toFIXED(1);
        actor->scaleY         = toFIXED(1);
        actor->acceleration   = toFIXED(1);
        actor->motionFlags    = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
        actor->gravity        = toFIXED(1);
        actor->bounce         = toFIXED(1) / 4;
        actor->collisionFlags = 0;
        actor->steeringFlags  = ACTOR_FACES_MOTION;
        actor->facing         = DEGtoANG(90);
        actor->sceneWord      = 0;
        actor->homeX          = x / toFIXED(1);
        actor->homeZ          = z / toFIXED(1);
        actor->carrier        = NULL;
        actor->stepX          = 0;
        actor->stepY          = 0;
        actor->stepZ          = 0;
    }
    return actor;
}

// Gives an actor a script and starts it from the top. Sets the script and
// clears the cursor, the pause, the loop count and the last flag test.
void fdActorStartScript(void *rawActor, const Sint32 *script)
{
    ACTOR *actor = rawActor;
    if (actor != 0)
    {
        actor->scriptCursor    = 0;
        actor->script          = script;
        actor->paused          = 0;
        actor->repeatCount     = 0;
        actor->conditionResult = 0;
    }
}

// Starts an animation on an actor's sprite, or on each of the four sprites of a
// group.
void fdActorSelectAnimation(void *rawActor, Sint32 animation)
{
    ACTOR *actor = rawActor;
    SPR  **sprites;
    SPR   *sprite;
    Sint32 i;

    if (actor != 0)
    {
        switch (actor->spriteStorageKind & ACTOR_SPRITE_KIND_MASK)
        {
            case ACTOR_SPRITE_ONE:
                fdSpriteStartAnimation(((SPR *)actor->sprite), animation);
                break;
            case ACTOR_SPRITE_GROUP:
                sprites = ((SPR **)actor->sprite);
                for (i = 0; i < 4; i++)
                {
                    sprite = *sprites++;
                    if (sprite != 0)
                        fdSpriteStartAnimation(sprite, animation);
                }
                break;
        }
    }
}

// Sets the animation speed, the timer step, of an actor's sprite, or of each
// sprite of a group (SPRITE_ANIMATION_NORMAL_STEP is normal speed).
void fdActorSetAnimationSpeed(ACTOR *actor, Sint32 step)
{
    Sint32 i;
    SPR   *sprite;
    SPR  **sprites;

    if (actor != 0)
    {
        switch (actor->spriteStorageKind & ACTOR_SPRITE_KIND_MASK)
        {
            case ACTOR_SPRITE_ONE:
                fdSpriteSetAnimationSpeed(((SPR *)actor->sprite), step);
                return;
            case ACTOR_SPRITE_GROUP:
                sprites = ((SPR **)actor->sprite);
                for (i = 0; i < 4; i++)
                {
                    sprite = *sprites++;
                    if (sprite != 0)
                        fdSpriteSetAnimationSpeed(sprite, step);
                }
                break;
        }
    }
}

// Both of the above: starts an animation on all of an actor's sprites at the
// speed `step`.
void fdActorSetAnimationAndSpeed(ACTOR *actor, Sint32 animation, Sint32 step)
{
    void **sprites;
    void  *sprite;
    Sint32 i;

    if (actor != 0)
    {
        switch (actor->spriteStorageKind & ACTOR_SPRITE_KIND_MASK)
        {
            case ACTOR_SPRITE_ONE:
                fdSpriteStartAnimation(actor->sprite, animation);
                fdSpriteSetAnimationSpeed(actor->sprite, step);
                break;
            case ACTOR_SPRITE_GROUP:
                sprites = (void **)actor->sprite;
                for (i = 0; i < 4; i++)
                {
                    sprite = *sprites++;
                    if (sprite != 0)
                    {
                        fdSpriteStartAnimation(sprite, animation);
                        fdSpriteSetAnimationSpeed(sprite, step);
                    }
                }
                break;
        }
    }
}

// Sets the rotation of an actor's sprite, when it has just one.
void fdActorSetSpriteRotation(ACTOR *actor, Uint32 value)
{
    if (actor != 0
        && (actor->spriteStorageKind & ACTOR_SPRITE_KIND_MASK)
               == ACTOR_SPRITE_ONE)
        ((SPR *)actor->sprite)->rotation = value;
}

// Changes the animation id of a one-sprite actor's first sprite animation, and
// restarts its animations; a negative id leaves them as they are.
void fdActorSetFirstSpriteAnimation(ACTOR *actor, Sint32 animationId)
{
    SPR *sprite;

    if (actor != NULL
        && (actor->spriteStorageKind & ACTOR_SPRITE_KIND_MASK)
               == ACTOR_SPRITE_ONE)
    {
        sprite = ((SPR *)actor->sprite);
        if (animationId >= 0)
        {
            sprite->entries[0]->animationId = animationId;
            fdSpriteResetAnimations(sprite);
        }
    }
}

// Adds a sprite animation, by its id, to a one-sprite actor's sprite; a
// negative id adds none.
void fdActorAddSpriteAnimation(ACTOR *actor, Sint32 animationId)
{
    if (actor != 0
        && (actor->spriteStorageKind & ACTOR_SPRITE_KIND_MASK)
               == ACTOR_SPRITE_ONE)
    {
        SPR *sprite = actor->sprite;
        if (animationId >= 0)
            fdSpriteAddAnimation(sprite, animationId);
    }
}

// Starts an actor on the script that approaches its watched actor
// (SC_APPROACH_WATCHED), watching watchedActorHandle.
void fdActorStartApproachWatched(ACTOR *actor, Sint32 watchedActorHandle)
{
    fdActorStartScript(actor, ActorApproachWatchedScript);
    actor->watchedActor = (union FIELD_OBJECT *)watchedActorHandle;
}

// Starts the leader's control script for the way the party moves now
// (MainRoutineStateWork.movementMode), waiting a tick first for Sand on the
// World Map.
void fdActorStartMovementModeScript(ACTOR *actor)
{
    const Sint32       *script;
    MAIN_ROUTINE_STATE *party = &MainRoutineStateWork;

    switch (party->movementMode)
    {
        case LEADER_MOVEMENT_WALK       : script = ActorPlayerScript; break;
        case LEADER_MOVEMENT_WORLD_MAP  : script = ActorWorldMapScript; break;
        case LEADER_MOVEMENT_KEYS       : script = ActorKeysScript; break;
        case LEADER_MOVEMENT_ROPE       : script = ActorRopeScript; break;
        case LEADER_MOVEMENT_TIGHTROPE  : script = ActorTightropeScript; break;
        case LEADER_MOVEMENT_SAND       : script = ActorSandScript; break;
        case LEADER_MOVEMENT_SHIP_ON_MAP: script = ActorSailOnMapScript; break;
        case LEADER_MOVEMENT_SHIP       : script = ActorSailScript; break;
        case LEADER_MOVEMENT_FLYING_SHIP: script = ActorFlyScript; break;
        case LEADER_MOVEMENT_WORLD_SAND:
            slSynch(1);
            script = ActorSandOnWorldMapScript;
            break;
        case LEADER_MOVEMENT_HOVER  : script = ActorHoverScript; break;
        case LEADER_MOVEMENT_WALKING: script = ActorWalkingScript; break;
        case LEADER_MOVEMENT_NONE   : script = ActorScriptEndScript; break;
        default                     : script = ActorKeyCheckScript; break;
    }
    fdActorStartScript(actor, script);
}

// Starts an actor on the idle script (a lone SC_END).
void fdActorStartIdle(ACTOR *actor)
{
    fdActorStartScript(actor, ActorScriptEndScript);
}

// Starts an actor on the camera script (SC_CAMERA). With a leader to follow, it
// also gets a speed limit of 4 pixels a tick and an acceleration of 0.5.
void fdActorStartCamera(ACTOR *actor, Sint32 watchedActorHandle)
{
    fdActorStartScript(actor, ActorCameraScript);
    if (watchedActorHandle != 0)
    {
        actor->acceleration = toFIXED(1) / 2;
        actor->speedLimit   = toFIXED(4);
        actor->watchedActor = (union FIELD_OBJECT *)watchedActorHandle;
        actor->timer        = 0;
    }
}

// Waits until the actor's script reaches SC_END, at most ACTOR_WAIT_TICKS_MAX
// ticks; it returns as soon as the script idles, and after the limit whether or
// not it has.
void fdActorWaitForScriptEnd(ACTOR *actor)
{
    Sint32 waitedTicks = 0;

    if (actor->script != 0
        && ((const Sint32 *)actor->script)[actor->scriptCursor] != SC_END)
    {
        do
        {
            slSynch(1);
            waitedTicks++;
            if (waitedTicks >= ACTOR_WAIT_TICKS_MAX)
                break;
        } while (actor->script != 0
                 && ((const Sint32 *)actor->script)[actor->scriptCursor]
                        != SC_END);
    }
}

// Sets the flags of a one-sprite actor's sprite (SPR_FLAG).
void fdActorSetSpriteFlags(void *rawActor, Uint32 value)
{
    ACTOR *actor = rawActor;
    if (actor != NULL
        && (actor->spriteStorageKind & ACTOR_SPRITE_KIND_MASK)
               == ACTOR_SPRITE_ONE)
        ((SPR *)actor->sprite)->flags = value;
}

// Sets the OAM blend mode of a one-sprite actor's sprite.
void fdActorSetBlendMode(ACTOR *actor, Uint32 mode)
{
    if (actor != 0 && actor->spriteStorageKind == ACTOR_SPRITE_ONE)
    {
        SPR *sprite              = actor->sprite;
        sprite->image.objectMode = mode;
    }
}

// Sets a one-sprite actor's sprite's own-scale bit: drawn at its own scale, not
// scaled by distance.
void fdActorSetOwnScale(ACTOR *actor, Uint32 value)
{
    if (actor != NULL && actor->spriteStorageKind == ACTOR_SPRITE_ONE)
        ((SPR *)actor->sprite)->useOwnScale = value;
}

// Sets the colour mode (SPR_COL_MODE) of a one-sprite actor's sprite
// animations, except those drawn hidden.
void fdActorSetSpriteColorMode(ACTOR *actor, Uint32 value)
{
    if (actor != NULL && actor->spriteStorageKind == ACTOR_SPRITE_ONE)
        fdSpriteSetAnimationColorModes(((SPR *)actor->sprite), value);
}

// Fixes the priority of a one-sprite actor's sprite and its shadow, which then
// no longer follow the metatiles under it (ACTOR_PRIORITY_AUTOMATIC).
void fdActorSetSpritePriorityDirect(ACTOR *actor, Sint32 priority)
{
    SPR *sprite;

    if (actor == NULL || actor->spriteStorageKind != ACTOR_SPRITE_ONE)
    {
        return;
    }
    sprite                   = actor->sprite;
    sprite->image.priority   = priority;
    sprite->shadow.priority  = priority;
    actor->priorityFlags    &= ~ACTOR_PRIORITY_AUTOMATIC;
}

// Shows item id's icon on its owner's sprite, 16 pixels square at scale 1.0 in
// 16-colour palette 0.
void fdActorSetItemIcon(ACTOR *owner, Sint32 id)
{
    SPR           *sprite;
    ICON_TRANSFER *transfer;
    Sint32         tile;

    if (owner == 0)
        return;
    owner->retainSpriteCache = ACTOR_KEEP_SPRITE_VRAM;
    owner->iconItem          = id;
    sprite                   = owner->sprite;
    if (sprite == 0)
        return;
    transfer =
        slHeapSlotAllocate(HEAP_SLOT_ICON_TRANSFER, sizeof(ICON_TRANSFER));
    mnIconDrawItemStub(id);
    tile = slVRAMCacheLoad(sprite->slot, ICON_TILE_BYTES, transfer->tiles);
    slHeapSlotRelease(HEAP_SLOT_ICON_TRANSFER);
    sprite->count           = 0;
    sprite->dirty           = 0;
    sprite->width           = 16;
    sprite->height          = 16;
    sprite->offsetX         = 0;
    sprite->offsetY         = 4;
    sprite->scale           = toFIXED(1);
    sprite->image.tile      = tile;
    sprite->image.fullColor = 0;
    sprite->image.palette   = 0;
}

// The sprite id (SPRITE_*) an actor shows: its first sprite animation's id, or
// 0 for none.
Sint32 fdActorGetSpriteId(ACTOR *actor)
{
    SPR *sprite = actor->sprite;

#ifdef MODERN
    if (actor != NULL && sprite != NULL)
#else
    if (actor != NULL && sprite != NULL && sprite->entries != NULL)
#endif
        return sprite->entries[0]->animationId;
    return 0;
}

// fdSpriteWaitForTrackEnd on an actor's sprite.
void fdActorWaitForTrackEnd(ACTOR *actor)
{
    if (actor != NULL)
        fdSpriteWaitForTrackEnd(actor->sprite);
}

// Stops placing the actors' sprites, starts the palette fading back to normal
// and, a tick later, shows the sprites alone with BG1-3 hidden, leaving BG0 as
// it is.
void fdActorSystemSuspendProjectionAndShowSprites(void)
{
    Uint16 dispcnt;

    slSuspendEvent(fdActorSystemPlaceSprites);
    slSuspendEvent(fdActorSystemProjectSprites);
    fdPaletteFadeSetTargetStub(toFIXED(1), 1);
    fdPaletteFadeStartInterpolationStub(1);
    slSynch(1);
    dispcnt = REG_DISPCNT;
    REG_DISPCNT =
        (dispcnt & (Uint16)~(DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_BG3_ON))
        | DISPCNT_OBJ_ON;
}

// Places the actors' sprites again, and hides BG1-3 and the sprites.
void fdActorSystemResumeProjectionAndHideLayers(void)
{
    slResumeEvent(fdActorSystemPlaceSprites);
    slResumeEvent(fdActorSystemProjectSprites);
    REG_DISPCNT &=
        ~(DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_BG3_ON | DISPCNT_OBJ_ON);
}

// Unused: returns 1.
UNUSED Sint32 fdActorReturnTrue(void)
{
    return 1;
}
