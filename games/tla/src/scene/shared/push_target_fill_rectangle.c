// Makes the metatiles under a pushable actor solid, by its rectangle: its
// sprite picks one of the rectangles in PushRectangles, and the metatiles' own
// behaviors are kept in the map's spare area for when it moves. Returns 1, or 0
// for a sprite that cannot be pushed.
static Bool scPushTargetFillRectangle(Sint32 id)
{
    MAP_STATE *map   = RamHeapSlots->mapGrid;
    ACTOR     *actor = fdActorGet(id);
    Sint16     shape = ((SPR *)actor->sprite)->entries[0]->animationId;
    Uint16     i;
    Sint32     width;
    Sint32     height;
    Sint32     x;
    Sint32     z;
    Sint32     mapX;
    Sint32     mapZ;
    Sint32     toX;
    Sint32     toZ;

    for (i = 0; i < PUSH_KINDS; i++)
    {
        if ((Uint16)shape == PushKinds[i])
            break;
    }
    if (i == PUSH_KINDS)
        return FALSE;
    width  = (ABS(PushRectangles[i][0]) + ABS(PushRectangles[i][2])) >> 4;
    height = (ABS(PushRectangles[i][1]) + ABS(PushRectangles[i][3])) >> 4;
    x      = FIELD_METATILE(actor->x.fixed + toFIXED(PushRectangles[i][0]));
    z      = FIELD_METATILE(actor->z.fixed + toFIXED(PushRectangles[i][1]));
    mapX   = FIELD_METATILE(map->layers[MAPGRID_LAYER_MIDDLE].offsetX);
    i      = mapX;
    mapZ   = FIELD_METATILE(map->layers[MAPGRID_LAYER_MIDDLE].offsetY);
    toX    = x + i;
    toZ    = z + (Uint16)mapZ;
    fdMapGridCopyMetatileAttributes(x, z, width, height, toX, toZ);
    scMapGridFillCollisionRectangle(
        MAPGRID_LAYER_GROUND, x, z, width, height, METATILE_BEHAVIOR_WALL);
    scMapGridFillCollisionRectangle(
        MAPGRID_LAYER_OVERHEAD, x, z, width, height, METATILE_BEHAVIOR_WALL);
    return TRUE;
}
