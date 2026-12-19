// Looks up the metatile Burst is cast at in an (actor, metatile, value) table
// ended by ACTOR_LIST_END: on a match, makes the row's statue the target and
// returns its value.
static Sint32 scStatueFindUnderBurst(Uint16 *table)
{
    FIELD_EFFECT_STATE *watch  = RamHeapSlots->fieldEffectState;
    Sint32              result = 0;
    Sint32 metatile = scMapMetatileGetAttributes(MAPGRID_LAYER_GROUND,
                                                 FIELD_METATILE(watch->x),
                                                 FIELD_METATILE(watch->z))
                   >> 8;
    Uint32 id;

    for (; *table != ACTOR_LIST_END; result = *table++)
    {
        id = *table++;
        if (metatile == *table++)
        {
            watch->target = fdActorGet(id);
            result        = *table;
            break;
        }
    }
    return result;
}
