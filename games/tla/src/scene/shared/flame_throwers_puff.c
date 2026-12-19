// The Mars Lighthouse flame throwers' puffs, which four of its rooms keep a
// copy of.

// The high nibble selects the sender. Each sender takes the reach decoded
// from the low nibble as its second parameter.
#define SEND_FLAME(send)                                                       \
    do                                                                         \
    {                                                                          \
        parameter = entry->reach;                                              \
        send((void *)&entry->actor->x, parameter, offScreen);                  \
    } while (0)

// The flame throwers' tick event: every ninth tick each flame thrower in view
// puffs its flame (forward, back, east or west) or its spark, as its flags say.
// They pause while a menu is open, and while a Psynergy is used unless
// scFlameThrowersSetMode keeps them running. The first tick a flame meets a
// blocked slot's actor runs the room's onBlocked callback.
static void scFlameThrowersPuff(void)
{
    FIXED            height;
    FIELD_STATE     *field;
    FLAME_HIT_STATE *state;
    FLAME_THROWER   *entry;
    MAP_STATE       *map;
    Sint32           cameraX, cameraZ;
    Sint32           i;

    state    = FLAME_THROWERS_STATE;
    map      = RamHeapSlots->mapGrid;
    entry    = state->entries;
    cameraX  = fdMapStateView(map)[0];
    cameraX &= FIELD_PIXEL_MASK;
    cameraZ  = fdMapStateView(map)[1] & FIELD_PIXEL_MASK;
    height   = map->origin[1];
    field    = RamHeapSlots->fieldState;
    if (state->blocked != 0 && state->wasBlocked == 0 && state->onBlocked != 0)
        state->onBlocked();
    state->wasBlocked = state->blocked;
    state->blocked    = 0;
    for (i = 0; i < 4; i++, entry++)
    {
        ACTOR *actor;
        Sint32 paused, x, y, offScreen, next;
        FIXED  dx, dy, dz;
        Uint8 *pausedMark;
        Sint32 rowOrTimer;

        if (entry->active == 0)
            continue;
        actor = entry->actor;
        if (actor == 0)
            continue;
        paused = slGameFlagGet(FLAG_MENU_OPEN);
        if (field->psynergy != 0)
            paused |= 1;
        pausedMark  = &actor->paused;
        *pausedMark = paused;
        if (state->runsDuringPsynergy != 0)
            *pausedMark = slGameFlagGet(FLAG_MENU_OPEN);
        dx         = actor->x.fixed - cameraX;
        dy         = actor->y.fixed - height;
        dz         = actor->z.fixed - cameraZ - height;
        rowOrTimer = dz - dy;
        offScreen  = entry->offScreen;
        x          = FIXEDtoINT(dx);
        y          = FIXEDtoINT(rowOrTimer) - 8;
        // Unless it puffs off screen, only one in view: x from -7 to 327, y
        // from -47 to 239.
        if (offScreen == 0)
        {
            if ((Uint32)(x + 7) > 334)
                continue;
            if (y <= -48)
                continue;
            if (y > 239)
                continue;
        }
        rowOrTimer = (Uint16)entry->timer;
        if (entry->timer <= 0)
        {
            Sint32 parameter = entry->flags & FLAME_THROWER_FLAG_BITS;

            switch (parameter)
            {
                case FLAME_SPARK: SEND_FLAME(scFlameThrowerSendSpark); break;
                case FLAME_BACKWARD:
                    SEND_FLAME(scFlameThrowerSendBackward);
                    break;
                case FLAME_WEST: SEND_FLAME(scFlameThrowerSendWest); break;
                case FLAME_EAST: SEND_FLAME(scFlameThrowerSendEast); break;
                case FLAME_FORWARD:
                    SEND_FLAME(scFlameThrowerSendForward);
                    break;
            }
            next = 8; // the next in nine ticks
        }
        else
        {
            next = rowOrTimer - 1;
        }
        entry->timer = next;
    }
}

#undef SEND_FLAME
