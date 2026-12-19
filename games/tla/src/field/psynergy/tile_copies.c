#include "metatile.h"
#include "../field_psynergy_internal.h"
#include "cyclone.h"
#include "macros.h"
#include "battle/battle.h"
#include "field/canvas_sprite.h"
#include "field/field_engine_script.h"
#include "field/map_grid.h"
#include "field/script.h"
#include "field/stubs.h"

// Finds what Cyclone reaches: of the 21 metatiles round the caster
// (FieldPsynergyNearbyMetatileOffsets) on its layer, those of a
// CYCLONE_METATILE_KIND within reach are listed, as metatiles, in the field
// state's points, which end with -1, -1. A metatile to blow away
// (CYCLONE_METATILE_BURST) also sets CYCLONE_STATE.kind; the last carry and
// lift metatiles are kept as the pixels of their centres, in cycloneCarryX, Z
// and cycloneLiftX, Z.
void fdPsynergyGatherNearbyMetatiles(void)
{
    FIELD_EFFECT_STATE *effect = RamHeapSlots->fieldEffectState;
    POINT_STATE        *field  = RamHeapSlots->fieldState;
    CYCLONE_STATE      *state  = RamHeapSlots->battleEffect;
    Sint16             *points = field->points;
    ACTOR              *caster = effect->caster;
    FIXED               pos[3];
    FIXED               x, z;
    Sint32              kind;
    Uint32              i;
    Sint32              count = 0;

    state->kind               = count;
    field->cycloneCarryX      = -1;
    field->cycloneCarryZ      = -1;
    field->cycloneLiftX       = -1;
    field->cycloneLiftZ       = -1;
    for (i = 0; i < FIELD_PSYNERGY_NEARBY_METATILES; i++)
    {
        x = caster->x.fixed
          + FIELD_METATILE_ORIGIN(FieldPsynergyNearbyMetatileOffsets[i * 2]);
        z = caster->z.fixed
          + FIELD_METATILE_ORIGIN(
                FieldPsynergyNearbyMetatileOffsets[i * 2 + 1]);
        kind   = fdMapGridGetCycloneMetatileKind(x, z, caster->layer);
        // pos[1] is left unset: fdMeasurePsynergyHeight reads only x and z.
        pos[0] = x;
        pos[2] = z;
        if (kind == CYCLONE_METATILE_BURST
            && fdMeasurePsynergyHeight(effect->fieldPsynergy, caster, pos)
                   != -1)
        {
            points[count * 2]     = x / toFIXED(16);
            points[count * 2 + 1] = z / toFIXED(16);
            count++;
            state->kind = kind;
        }
        if (kind == CYCLONE_METATILE_CARRY
            && fdMeasurePsynergyHeight(effect->fieldPsynergy, caster, pos)
                   != -1)
        {
            field->cycloneCarryX = FIXEDtoINT(x);
            field->cycloneCarryZ = FIXEDtoINT(z);
            field->cycloneCarryX =
                (field->cycloneCarryX & ~(MAPGRID_METATILE_PIXELS - 1))
                + MAPGRID_METATILE_PIXELS / 2;
            field->cycloneCarryZ =
                (field->cycloneCarryZ & ~(MAPGRID_METATILE_PIXELS - 1))
                + MAPGRID_METATILE_PIXELS / 2;
            points[count * 2]     = x / toFIXED(16);
            points[count * 2 + 1] = z / toFIXED(16);
            count++;
        }
        if (kind == CYCLONE_METATILE_LIFT
            && fdMeasurePsynergyHeight(effect->fieldPsynergy, caster, pos)
                   != -1)
        {
            field->cycloneLiftX = FIXEDtoINT(x);
            field->cycloneLiftZ = FIXEDtoINT(z);
            field->cycloneLiftX =
                (field->cycloneLiftX & ~(MAPGRID_METATILE_PIXELS - 1))
                + MAPGRID_METATILE_PIXELS / 2;
            field->cycloneLiftZ =
                (field->cycloneLiftZ & ~(MAPGRID_METATILE_PIXELS - 1))
                + MAPGRID_METATILE_PIXELS / 2;
            points[count * 2]     = x / toFIXED(16);
            points[count * 2 + 1] = z / toFIXED(16);
            count++;
        }
    }
    points[count * 2]     = -1;
    points[count * 2 + 1] = -1;
}

// Runs the place's Psynergy script once for each kind of metatile Cyclone
// touched (FIELD_STATE.psynergyMetatiles), lowest metatile behaviour first.
void fdPsynergyRunTouchedScripts(void)
{
    FIELD_EFFECT_STATE *effectState = RamHeapSlots->fieldEffectState;
    TOUCH_METATILE     *metatiles =
        (TOUCH_METATILE *)FieldStateWork->psynergyMetatiles;
    ACTOR *caster = effectState->caster;
    Sint32 count  = 0;
    Sint16 ids[24];
    Sint32 i, j;

    for (i = 0; metatiles[i].x != -1; i++)
    {
        Sint16 id =
            fdMapGridGetMetatileBehavior(FIELD_METATILE_ORIGIN(metatiles[i].x),
                                         FIELD_METATILE_ORIGIN(metatiles[i].z),
                                         caster->layer);

        for (j = 0; j < count; j++)
        {
            if (ids[j] == id)
                break;
        }
        if (j == count)
            ids[count++] = id;
    }
    ids[count] = -1;

    if (count > 1)
    {
        for (i = 0; i < count - 1; i++)
        {
            for (j = i + 1; j < count; j++)
            {
                if (ids[i] > ids[j])
                {
                    Sint16 swap = ids[i];

                    ids[i]      = ids[j];
                    ids[j]      = swap;
                }
            }
        }
    }

    for (i = 0; ids[i] != -1; i++)
    {
        Sint32       id    = ids[i];
        PENDING_CUE *event = fdFindPsynergyCue(
            PSYNERGY_CUE(PSYNERGY_PHASE_ACTS), effectState->fieldPsynergy, id);

        if (event != NULL)
            fdRunPsynergyScript(
                event, effectState->casterId, effectState->targetId);
    }
}

MAP_METATILE *fdMapGridGetMetatileAt(Sint32 x, Sint32 z, Sint32 layer);

// Clears what Cyclone blew away: each metatile of FIELD_STATE.psynergyMetatiles
// that falls in the width by height window at (windowX, windowZ) of layerIndex
// (counted from the layer's scroll and the leader's height) takes the metatile
// picture from the same place of the window at (srcX, srcZ), is opened on layer
// 2, and is recorded (up to 64) in TouchCopiesWork to be made again.
void          fdTileCopiesCopyTouchedMetatiles(Sint32 srcX,
                                               Sint32 srcZ,
                                               Sint32 width,
                                               Sint32 height,
                                               Sint32 windowX,
                                               Sint16 windowZ,
                                               Sint32 layerIndex)
{
    FIELD_STATE *state        = RamHeapSlots->fieldState;
    ACTOR       *leader       = fdActorGetById(fdPartyGetLeaderActor());
    Sint16      *metatile     = state->psynergyMetatiles;
    Sint32       leaderHeight = FIELD_METATILE(leader->groundHeight);
    MAP_STATE   *map          = RamHeapSlots->mapGrid;
    MAP_LAYER   *layer        = &map->layers[layerIndex];
    Sint32       i;

    for (i = 0; metatile[i * 2] != -1; i++)
    {
        Sint32 x  = metatile[i * 2] - windowX;
        Sint32 z  = metatile[i * 2 + 1] - windowZ - leaderHeight;

        x        += FIELD_METATILE(layer->offsetX);
        z        += FIELD_METATILE(layer->offsetY);

        if (x >= 0 && x < width && z >= 0 && z < height)
        {
            Sint32 n;

            fdMapGridCopyDrawnPicturesRectStub(
                srcX + x, srcZ + z, 1, 1, windowX + x, windowZ + z);
            fdMapGridGetMetatileAt(FIELD_METATILE_ORIGIN(metatile[i * 2]),
                                   FIELD_METATILE_ORIGIN(metatile[i * 2 + 1]),
                                   2)
                ->collisionCode = 0;
            n                   = TouchCopiesWork.count;
            if (n < (Sint32)ARRAY_COUNT(TouchCopiesWork.copies))
            {
                TouchCopiesWork.copies[n].toX       = srcX + x;
                TouchCopiesWork.copies[n].toZ       = srcZ + z;
                TouchCopiesWork.copies[n].fromX     = windowX + x;
                TouchCopiesWork.copies[n].fromZ     = windowZ + z;
                TouchCopiesWork.copies[n].metatileX = metatile[i * 2];
                TouchCopiesWork.copies[n].metatileZ = metatile[i * 2 + 1];
                TouchCopiesWork.count++;
            }
        }
    }
}

// Makes again each copy fdTileCopiesCopyTouchedMetatiles recorded: copies the
// metatile picture back and opens the metatile on layer 2.
void fdTileCopiesRestore(void)
{
    TOUCH_COPIES *base = &TouchCopiesWork;
    Sint32        i;

    for (i = 0; i < TouchCopiesWork.count; i++)
    {
        TOUCH_COPY *entry = &base->copies[i];

        fdMapGridCopyDrawnPicturesRectStub(
            entry->toX, entry->toZ, 1, 1, entry->fromX, entry->fromZ);
        fdMapGridGetMetatileAt(FIELD_METATILE_ORIGIN(entry->metatileX),
                               FIELD_METATILE_ORIGIN(entry->metatileZ),
                               2)
            ->collisionCode = 0;
    }
}

// The ticks of a Mad Plant's leap at the leader.
#define MAD_PLANT_LEAP_TICKS   20
// The pixels of one of the Cyclone's arcs, and the angle from one to the next,
// about two degrees.
#define CYCLONE_ARC_PIXELS     30
#define CYCLONE_ARC_PIXEL_STEP 368

// Clears the weeds the Cyclone blew away: for each metatile it touched (the
// field state's list from fdPsynergyGatherNearbyMetatiles) inside the width by
// height rectangle at (x, z) of the layer, copies the matching metatile tiles
// from the rectangle at (toX, toZ) over it, opens it on layer 2 and records the
// copy in TouchCopiesWork, up to 64. Gaia Rock calls it after a Cyclone.
void fdCycloneCopyTouchedMetatiles(Sint32 x,
                                   Sint32 z,
                                   Sint16 layerIndex,
                                   Sint16 width,
                                   Sint16 height,
                                   Sint32 toX,
                                   Sint32 toZ)
{
    FIELD_STATE *state    = RamHeapSlots->fieldState;
    ACTOR       *owner    = fdActorGetById(fdPartyGetLeaderActor());
    MAP_LAYER   *layer    = ((MAP_STATE *)RamHeapSlots->mapGrid)->layers;
    Sint16      *metatile = state->psynergyMetatiles;
    Sint32       lift;
    Sint32       scrollX = FIELD_METATILE(layer->offsetX);
    Sint32       scrollZ = FIELD_METATILE(layer->offsetY);
    Sint32       layerX, layerZ;
    Sint32       left, top, i;

    if (layerIndex <= 2)
        layer += layerIndex;
    layerX = FIELD_METATILE(layer->offsetX);
    layerZ = FIELD_METATILE(layer->offsetY);
    left   = x - layerX;
    top    = z - layerZ;
    lift   = -(FIELD_METATILE(owner->groundHeight));

    for (i = 0; metatile[i * 2] != -1; i++)
    {
        Sint32 cz, cx, metatileX, metatileZ;

        cx        = metatile[i * 2];
        metatileX = cx - scrollX;
        cz        = metatile[i * 2 + 1];
        metatileZ = cz + lift - scrollZ;

        if (metatileX >= left && metatileX < left + width && metatileZ >= top
            && metatileZ < top + height)
        {
            Sint32 dx = metatileX - left;
            Sint32 dz = metatileZ - top;
            Sint32 n;

            fdMapGridCopyDrawnPicturesRectStub(
                toX + dx, toZ + dz, 1, 1, x + dx, z + dz);
            fdMapGridGetMetatileAt(
                FIELD_METATILE_ORIGIN(cx), FIELD_METATILE_ORIGIN(cz), 2)
                ->collisionCode = 0;
            n                   = TouchCopiesWork.count;
            if (n < (Sint32)ARRAY_COUNT(TouchCopiesWork.copies))
            {
                TouchCopiesWork.copies[n].toX       = toX + dx;
                TouchCopiesWork.copies[n].toZ       = toZ + dz;
                TouchCopiesWork.copies[n].fromX     = x + dx;
                TouchCopiesWork.copies[n].fromZ     = z + dz;
                TouchCopiesWork.copies[n].metatileX = metatile[i * 2];
                TouchCopiesWork.copies[n].metatileZ = metatile[i * 2 + 1];
                TouchCopiesWork.count++;
            }
        }
    }
}

// A Mad Plant (sprite) springs out of the bushes cleared at the metatile (x,
// z): it grows, turns to the leader, hops twice and leaps at the leader in an
// arc before the battle. The Gabomba Catacombs, Taopo Swamp and Gaia Rock each
// hide one.
void fdMadPlantLeapAtLeader(Sint32 sprite, Sint32 x, Sint32 z)
{
    Sint32 ownerId = fdPartyGetLeaderActor();
    ACTOR *owner   = fdActorGetById(ownerId);
    ACTOR *actor   = fdActorCreateStub(sprite, toFIXED(x), 0, toFIXED(z));
    FIXED  from[3];
    FIXED  to[3];
    Sint32 i;
    Sint32 steps;

    if (actor == NULL)
        return;
    fdActorSetSpriteFlagsStub(actor, 0);
    actor->gravity   = toFIXED(7) / 20;
    actor->velocityY = toFIXED(5);
    actor->scaleY = actor->scaleX = toFIXED(2) / 5;
    do
    {
        slSynch(1);
        actor->scaleY = actor->scaleX  = actor->scaleX + toFIXED(3) / 200;
        actor->facing                 += FACING_STEP;
    } while (actor->scaleX < toFIXED(1));
    actor->scaleY = actor->scaleX = toFIXED(1);
    fdActorSelectAnimationStub(owner, 1);
    fdActorTurnPairToFaceEachOther(actor, owner);
    owner->timer = owner->facing;
    fdScriptWait(10);
    fdActorStartRepeatedMotion(ownerId, 3);
    fdEffectSetAttached(ownerId,
                        ATTACHED_EFFECT_IN_FRONT | ATTACHED_EFFECT_ONCE);
    fdScriptWait(32);
    actor->gravity   = toFIXED(1);
    actor->velocityY = toFIXED(6);
    slSoundPlayStub(SE_JUMP);
    fdScriptWait(15);
    actor->velocityY = toFIXED(6);
    slSoundPlayStub(SE_JUMP);
    fdScriptWait(23);
    slSoundPlayStub(SE_ENEMY_CRY);

    from[0] = actor->x.fixed;
    from[1] = actor->y.fixed;
    from[2] = actor->z.fixed;
    to[0]   = owner->x.fixed;
    to[1]   = owner->y.fixed;
    to[2]   = owner->z.fixed;
    // A straight line, lifted by half a sine wave 40 pixels high.
    steps   = MAD_PLANT_LEAP_TICKS;
    for (i = 0; i < steps; i++)
    {
        actor->x.fixed = from[0] + i * (to[0] - from[0]) / MAD_PLANT_LEAP_TICKS;
        actor->y.fixed = from[1] + i * (to[1] - from[1]) / MAD_PLANT_LEAP_TICKS
                       + slSin(i * (TRIG_TURN / 2) / MAD_PLANT_LEAP_TICKS) * 40;
        actor->z.fixed = from[2] + i * (to[2] - from[2]) / MAD_PLANT_LEAP_TICKS;
        slSynch(1);
    }
}

// Plots an arc of CYCLONE_ARC_PIXELS pixels at radius (at most 31) from the
// middle of the canvas, from angle on, shading through the canvas palette's
// colours 1 to 15; offsets maps each point to its byte. The Cyclone draws its
// swirl with it.
void fdCyclonePlotArc(Sint32  radius,
                      Sint32  angle,
                      Uint16 *offsets,
                      Uint8  *pixels)
{
    Sint32 i;

    if (radius > CANVAS_WIDTH / 2 - 1)
        radius = CANVAS_WIDTH / 2 - 1;
    for (i = 0; i < CYCLONE_ARC_PIXELS; i++)
    {
        Sint32 x     = FIXEDtoINT(radius * slCos(angle)) + CANVAS_WIDTH / 2;
        Sint32 y     = FIXEDtoINT(radius * slSin(angle)) + CANVAS_WIDTH / 2;
        Sint32 value = i / 2 + CANVAS_PALETTE * PALETTE_COLORS + 1;

        pixels[offsets[y * CANVAS_WIDTH + x]]  = value;
        angle                                 += CYCLONE_ARC_PIXEL_STEP;
    }
}

// Starts Cyclone's 96 leaves, scattered round the caster and spinning, to blow
// toward the first metatile of FIELD_STATE.psynergyMetatiles
// (fdParticleBurstUpdate moves them).
void fdParticleBurstStart(void)
{
    PARTICLE_BURST_STATE *state =
        (PARTICLE_BURST_STATE *)RamHeapSlots->battleEffect;
    FIELD_EFFECT_STATE *effect   = RamHeapSlots->fieldEffectState;
    FIELD_STATE        *field    = RamHeapSlots->fieldState;
    ACTOR              *owner    = effect->caster;
    BURST_METATILE     *metatile = (BURST_METATILE *)field->psynergyMetatiles;
    FIXED dx = FIELD_METATILE_ORIGIN(metatile->x) - owner->x.fixed + toFIXED(8);
    FIXED dz = FIELD_METATILE_ORIGIN(metatile->z) - owner->z.fixed + toFIXED(8);
    Sint32          heading = (Uint16)slAtan(dz, dx);
    EFFECT_SPR     *sprite;
    BURST_PARTICLE *particle;
    Sint32          resource;
    Sint32          vram;
    Sint32          i;

    state->frame  = 0;
    state->active = 1;
    slDecompressTaggedLZ(slResourceGetTableEntry(RESOURCE_LEAVES), state);
    resource          = slVRAMCacheFindFreeEntry();
    vram              = slVRAMCacheLoad(resource, 384, state);
    state->cacheEntry = resource;
    state->tile       = vram;

    for (i = 0, particle = state->particles; i < PARTICLE_BURST_COUNT;
         i++, particle++)
    {
        sprite = &state->sprites[i];
        fdEffectSpriteInit(sprite, 4, 4, 0, vram);
        sprite->depth         = EFFECT_SPRITE_FRONT_DEPTH;
        sprite->oam.priority  = 0;
        sprite->oam.fullColor = 1;
        sprite->oam.palette   = 0;
        SET_POSITION(particle, owner->x.fixed, owner->y.fixed, owner->z.fixed);
        slVectorAddPolarOffset(
            slRandom() * 8 + toFIXED(8), slRandom(), &particle->x);
        particle->heading = heading;
        particle->speed   = slRandom() + toFIXED(1);
        particle->spin    = (slRandom() >> 6) + 384;
        if (i & 1)
            particle->spin = -particle->spin;
        particle->delay = -i / 2;
    }
    slSoundPlayStub(SE_SHIMMER);
    slSetEvent(fdParticleBurstUpdate, EVENT_PASS_TICK);
}
