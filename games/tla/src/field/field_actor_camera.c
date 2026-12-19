// The actor camera: placing every actor's sprites on screen each tick under the
// scrolling or the fixed camera.

#include "field_internal.h"
#include "flags.h"
#include "field/facing.h"
#include "field/map_grid.h"

// A point the fixed camera looks from or at.
typedef struct ACTOR_CAMERA_POINT
{
    FIXED x; // 16.16 fixed-point pixels
    FIXED y; // 16.16 fixed-point pixels
    FIXED z; // 16.16 fixed-point pixels
} ACTOR_CAMERA_POINT;

// The start of the 3D camera's state (heap slot cameraState), as the fixed
// camera reads it: the eye and target it looks from and at, or the points that
// stand in for them.
typedef struct ACTOR_CAMERA_FIXED
{
    ACTOR_CAMERA_POINT  eye;
    ACTOR_CAMERA_POINT  target;
    ACTOR_CAMERA_POINT *followEye; // when set, used as the eye
    ACTOR_CAMERA_POINT *followPos; // when set, used as the target
} ACTOR_CAMERA_FIXED;

// The sprite priority an actor takes on the metatile under a point.
#define METATILE_PRIORITY(metatiles, x, z)                                     \
    ((metatiles)[(FIELD_METATILE(z) << 7) + FIELD_METATILE(x)].actorPriority)
// The map layer an actor takes on the metatile under a point, plus one.
#define METATILE_LAYER(metatiles, x, z)                                        \
    ((metatiles)[(FIELD_METATILE(z) << 7) + FIELD_METATILE(x)].actorLayer)

// Each tick, with the scrolling camera: places every actor's sprite on the
// screen.
void fdActorSystemPlaceSprites(void)
{
    // Unused, as in The Broken Seal.
    UNUSED ACTOR_CAMERA_POINT unusedPoints[3];
    SPR_PLACEMENT             point;
    SPR_SCALE                 scale;
    Sint32                    i;
    MAP_STATE                *map;
    Sint32                    viewX;
    Sint32                    viewZ;
    ACTOR_SYSTEM_STATE       *system;
    ACTOR                    *actor;
    Uint32                    kind;
    FIXED                     dx;
    FIXED                     dz;
    Sint32                    originY;
    SPR                      *sprite;
    FIXED                     screenTop;
    Uint8                    *priorityFlags;
    Sint32                    layer;
    Uint8                    *standingLayer;
    MAP_METATILE             *metatiles;
    FIXED                     feetZ;
    Sint32                    feetHeight;
    FIXED                     probeX;
    Sint32                    priority;
    Sint32                    leftPriority;
    Sint32                    rightPriority;
    Sint32                    middlePriority;
    Sint32                    height;
    Sint32                    rise;
    Uint32                    layerPlusOne;
    Sint8                    *basePriority;

    map     = RamHeapSlots->mapGrid;
    viewX   = fdMapStateView(map)[0] & FIELD_PIXEL_MASK;
    viewZ   = fdMapStateView(map)[1] & FIELD_PIXEL_MASK;
    system  = RamHeapSlots->actorSystem;
    originY = map->origin[1];
    RENDER_LOAD_DECODER();
    system->used = 0;
    actor        = RamHeapSlots->actors;
    for (i = 0; i < ACTOR_COUNT; i++, actor++)
    {
        if (actor->script == NULL)
            continue;
        if (actor->x.fixed != 0 || actor->z.fixed != 0)
        {
            kind = actor->spriteStorageKind & ACTOR_SPRITE_KIND_MASK;
            if (kind == ACTOR_SPRITE_NONE)
                continue;
            if (kind != ACTOR_SPRITE_ONE)
                continue;
            if (system->suspended != 0
                && !(actor->retainSpriteCache & ACTOR_KEEP_SPRITE_VRAM))
            {
                SPR *frozen = actor->sprite;

                slVRAMCacheReleaseVRAM(frozen->slot);
                frozen->dirty = kind;
                continue;
            }
            sprite    = actor->sprite;
            dx        = actor->x.fixed - viewX;
            dz        = actor->z.fixed - viewZ;
            screenTop = dz - actor->y.fixed;
            // The ROM keeps &actor->priorityFlags in a stack slot of its own,
            // ordered among the declared locals' slots and above the slot the
            // loop body's first statements create. Reload orders slots by
            // pseudo number, so the source declared a local holding this
            // address; its type, name and spelling here are not known.
            if (dx > -toFIXED(32) && dx < toFIXED(272)
                && screenTop > -toFIXED(32) && screenTop < toFIXED(224) &&

                (priorityFlags = &actor->priorityFlags,
                 !(*priorityFlags & ACTOR_PRIORITY_NOT_DRAWN)))
            {
                // &actor->layer in a declared local, by the same stack-slot
                // evidence as priorityFlags above; its type and name are not
                // known.
                standingLayer = &actor->layer;
                layer         = *standingLayer & 3;
                metatiles     = map->layers[layer].metatiles;
                // The sprite takes the priority of the metatiles under its
                // feet: 7 pixels left of its middle and 6 right where the
                // ground is level with its own, and its middle. With none, it
                // takes the map's base priority, or one further back where the
                // ground a metatile in front, or two metatiles in front less a
                // metatile's height, rises above its own; with
                // ACTOR_PRIORITY_IGNORES_RISES, it keeps its own.
                if (*priorityFlags & ACTOR_PRIORITY_AUTOMATIC)
                {
                    probeX        = actor->x.fixed - toFIXED(7);
                    feetZ         = actor->z.fixed + toFIXED(2);
                    feetHeight    = FIXEDtoINT(actor->groundHeight);
                    priority      = 0;
                    leftPriority  = 0;
                    rightPriority = 0;
                    if (!(*priorityFlags & ACTOR_PRIORITY_IGNORES_RISES))
                    {
                        basePriority = &map->basePriority;
                        priority     = *basePriority;
                        if (fdMapGridGetTerrainHeight(layer, probeX, feetZ)
                            == actor->groundHeight)
                        {
                            leftPriority =
                                METATILE_PRIORITY(metatiles, probeX, feetZ);
                            height = FIXEDtoINT(fdMapGridGetTerrainHeight(
                                layer,
                                probeX,
                                feetZ + toFIXED(MAPGRID_METATILE_PIXELS)));
                            rise =
                                FIXEDtoINT(fdMapGridGetTerrainHeight(
                                    layer,
                                    probeX,
                                    feetZ
                                        + toFIXED(2 * MAPGRID_METATILE_PIXELS)))
                                - MAPGRID_METATILE_PIXELS;
                            if (rise > height)
                                height = rise;
                            if (height > feetHeight)
                                priority = map->basePriority + 1;
                        }
                        probeX += toFIXED(13);
                        if (fdMapGridGetTerrainHeight(layer, probeX, feetZ)
                            == actor->groundHeight)
                        {
                            rightPriority =
                                METATILE_PRIORITY(metatiles, probeX, feetZ);
                            height = FIXEDtoINT(fdMapGridGetTerrainHeight(
                                layer,
                                probeX,
                                feetZ + toFIXED(MAPGRID_METATILE_PIXELS)));
                            rise =
                                FIXEDtoINT(fdMapGridGetTerrainHeight(
                                    layer,
                                    probeX,
                                    feetZ
                                        + toFIXED(2 * MAPGRID_METATILE_PIXELS)))
                                - MAPGRID_METATILE_PIXELS;
                            if (rise > height)
                                height = rise;
                            if (height > feetHeight)
                                priority = map->basePriority + 1;
                        }
                        probeX -= toFIXED(6);
                        middlePriority =
                            METATILE_PRIORITY(metatiles, probeX, feetZ);
                        height = FIXEDtoINT(fdMapGridGetTerrainHeight(
                            layer,
                            probeX,
                            feetZ + toFIXED(MAPGRID_METATILE_PIXELS)));
                        rise =
                            FIXEDtoINT(fdMapGridGetTerrainHeight(
                                layer,
                                probeX,
                                feetZ + toFIXED(2 * MAPGRID_METATILE_PIXELS)))
                            - MAPGRID_METATILE_PIXELS;
                        if (rise > height)
                            height = rise;
                        if (height > feetHeight)
                            priority = map->basePriority + 1;
                    }
                    else
                    {
                        if (actor->groundHeight
                            == fdMapGridGetTerrainHeight(layer, probeX, feetZ))
                            leftPriority =
                                METATILE_PRIORITY(metatiles, probeX, feetZ);
                        probeX += toFIXED(13);
                        if (actor->groundHeight
                            == fdMapGridGetTerrainHeight(layer, probeX, feetZ))
                            rightPriority =
                                METATILE_PRIORITY(metatiles, probeX, feetZ);
                        probeX -= toFIXED(6);
                        middlePriority =
                            METATILE_PRIORITY(metatiles, probeX, feetZ);
                    }
                    // An odd priority is preferred: the left's, the right's,
                    // the middle's.
                    if (leftPriority != 0 || rightPriority != 0
                        || middlePriority != 0)
                    {
                        priority = leftPriority;
                        if (!(priority & 1))
                        {
                            if (rightPriority != 0)
                                priority = rightPriority;
                            if (!(priority & 1) && middlePriority != 0)
                                priority = middlePriority;
                        }
                    }
                    if (priority != 0
                        && actor->spriteStorageKind == ACTOR_SPRITE_ONE)
                    {
                        SPR *placed = actor->sprite;

                        if ((Uint32)priority > 3)
                            priority = 3;
                        placed->image.priority  = priority;
                        placed->shadow.priority = priority;
                    }
                }
                layerPlusOne =
                    METATILE_LAYER(metatiles, actor->x.fixed, actor->z.fixed);
                if (layerPlusOne != 0)
                    *standingLayer = layerPlusOne - 1;
                scale.x            = slMulFX(actor->scaleX, sprite->scale);
                scale.y            = slMulFX(actor->scaleY, sprite->scale);
                point.x            = dx;
                point.height       = actor->y.fixed - originY;
                point.y            = dz - originY;
                point.groundHeight = actor->groundHeight - originY;
                if (*priorityFlags & ACTOR_PRIORITY_UNDERFOOT)
                {
                    point.height       -= toFIXED(320);
                    point.y            -= toFIXED(320);
                    point.groundHeight -= toFIXED(320);
                }
                if (*priorityFlags & ACTOR_PRIORITY_OVERHEAD)
                {
                    point.height       += toFIXED(320);
                    point.y            += toFIXED(320);
                    point.groundHeight += toFIXED(320);
                }
                if (*priorityFlags & ACTOR_PRIORITY_OWN_DEPTH)
                    fdRenderApplyProjectedPlacementAtDepth(
                        sprite,
                        slSpritePlacementValues(&point),
                        scale.values,
                        actor->facing,
                        actor->sceneByte);
                else
                    fdRenderApplyProjectedPlacement(
                        sprite,
                        slSpritePlacementValues(&point),
                        scale.values,
                        actor->facing);
                continue;
            }
            if (actor->retainSpriteCache & ACTOR_COMPOSE_OFF_SCREEN)
            {
                fdSpriteComposePicture(sprite, actor->facing);
            }
            else if (!(actor->retainSpriteCache & ACTOR_KEEP_SPRITE_VRAM)
                     && !sprite->retainCacheEntry)
            {
                slVRAMCacheReleaseVRAM(sprite->slot);
                sprite->dirty = 1;
            }
        }
        else
        {
            // At (0, 0): not placed; only the sprite's VRAM is given up.
            kind = actor->spriteStorageKind & ACTOR_SPRITE_KIND_MASK;
            if (kind == ACTOR_SPRITE_ONE)
            {
                SPR *frozen = actor->sprite;

                if (actor->retainSpriteCache == 0 && !frozen->retainCacheEntry)
                {
                    slVRAMCacheReleaseVRAM(frozen->slot);
                    frozen->dirty = kind;
                }
            }
        }
    }
    slHeapSlotRelease(HEAP_SLOT_TICK_SCRATCH);
}

// The fixed camera, on the World Map and in battle: each tick it places every
// actor's sprites, facing them by the angle from the eye to the target.

// Unused: returns 1.
UNUSED Sint32 fdActorCameraReturnTrue(void)
{
    return 1;
}

// Places an actor's sprite (unless ACTOR_PRIORITY_NOT_DRAWN hides it) or each
// of its group's four sprites, turned by angle. While battle commands are
// chosen (FLAG_CHOOSING_COMMANDS) the sprites are drawn at 1.0 scale.
void fdActorPlaceSprites(ACTOR *actor, Sint32 angle)
{
    const Sint32 *scale = &actor->scaleX;
    Sint32       *point;
    void         *sprite;
    void        **sprites;
    Sint32        remaining;

    if (slGameFlagGet(FLAG_CHOOSING_COMMANDS))
        scale = ActorSpriteFullScale;
    switch (actor->spriteStorageKind & ACTOR_SPRITE_KIND_MASK)
    {
        case ACTOR_SPRITE_ONE:
            point  = &actor->x.fixed;
            sprite = actor->sprite;
            if (!(actor->priorityFlags & ACTOR_PRIORITY_NOT_DRAWN))
                fdRenderPlaceProjectedSprite(
                    sprite, point, scale, actor->facing + angle, actor->layer);
            break;
        case ACTOR_SPRITE_GROUP:
            sprites = (void **)actor->sprite;
            for (remaining = 0; remaining < 4; remaining++)
            {
                sprite = *sprites++;
                if (sprite != NULL)
                    fdRenderPlaceProjectedSprite(sprite,
                                                 &actor->x.fixed,
                                                 scale,
                                                 actor->facing + angle,
                                                 actor->layer);
            }
            break;
        case ACTOR_SPRITE_NONE: break;
    }
}

// Each tick, with the fixed camera: places every actor in use, from the 64th
// down. While battle commands are chosen (FLAG_CHOOSING_COMMANDS) it uses the
// fixed view matrix and turns the actors by an eighth of a turn less.
void fdActorSystemProjectSprites(void)
{
    ACTOR_CAMERA_FIXED       *camera = RamHeapSlots->cameraState;
    ACTOR_SYSTEM_STATE       *system = RamHeapSlots->actorSystem;
    ACTOR_CAMERA_POINT       *eye;
    ACTOR_CAMERA_POINT       *target;
    ACTOR                    *actor;
    Sint32                    angle;
    Sint32                    i;
    // LEFTOVER(frame): an unused local the ROM's frame reserves and never
    // touches.
    UNUSED ACTOR_CAMERA_POINT unused;

    RENDER_LOAD_DECODER();
    eye    = &camera->eye;
    target = &camera->target;
    if (camera->followEye != NULL)
        eye = camera->followEye;
    if (camera->followPos != NULL)
        target = camera->followPos;
    angle        = (Sint16)slAtan(FIXEDtoINT(eye->x - target->x),
                           FIXEDtoINT(eye->z - target->z));
    system->used = 0;
    if (slGameFlagGet(FLAG_CHOOSING_COMMANDS))
    {
        slInitMatrix();
        angle -= DEGtoANG(45);
        slMultiMatrixEntry(CameraFixedViewMatrix);
        slLookAt((Sint32 *)eye, (Sint32 *)target);
    }
    else
    {
        slMatrixRewindStack();
        slLookAtLoad((Sint32 *)eye, (Sint32 *)target);
    }
    actor  = RamHeapSlots->actors;
    actor += ACTOR_COUNT - 1;
    for (i = ACTOR_COUNT - 1; i >= 0; i--, actor--)
    {
        // The upper half of a script's address in ROM is never zero.
        if (((Uint16 *)&actor->script)[1] != 0)
            fdActorPlaceSprites(actor, angle);
    }
    slHeapSlotRelease(HEAP_SLOT_TICK_SCRATCH);
}
