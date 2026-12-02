#ifndef ALCHEMY_SYSTEM_CALL_H
#define ALCHEMY_SYSTEM_CALL_H

// The system call layer: an inline for each of the thirteen main-image
// functions below that the scene, menu and debug overlays import, which every
// overlay call of them goes through.
//
// An overlay writes `slSetTickEvent(callback, EVENT_PASS_TICK)`, and the inline
// calls slSetEvent through the overlay's import stub. Main-image code calls the
// functions by their own names, except in scene/shared/lemurian_ship_ripple.c,
// which field/script_commands_line_scroll.c includes as lemurian_ship.c does.
// script_inline.h includes this layer; a room without the script commands
// includes it itself.

#include "types.h"
#include "field/script_commands.h"
#include "game/game.h"
#include "scene/import.h"
#include "system.h"
#include "window/window.h"

struct ACTOR;
struct FIELD_POS;
struct MENU_SPR;

// Adds `callback` as an event of priority `priority` (EVENT_PASS_TICK runs it
// once a tick), or gives the event already running it that priority.
static inline Sint32 slSetTickEvent(EVENT_FUNC callback, Sint32 priority)
{
    return slSetEvent(callback, priority);
}

// The overlays' names for the functions they import, each the function itself.
static inline void scFieldMenuArrowCreate(MENU_SPR *cursor, Sint32 *slot)
{
    mnArrowCreate(cursor, slot);
}

static inline void scFieldMenuArrowSetPos(MENU_SPR *cursor, Sint32 x, Sint32 y)
{
    mnArrowSetPos(cursor, x, y);
}

static inline void mnFieldMessageDecodeRawUnbounded(Sint32 msg, Uint16 *buf)
{
    mnMessageDecodeRawUnbounded(msg, buf);
}

static inline void
fdSetCameraBounds(Sint32 minX, Sint32 minY, Sint32 maxX, Sint32 maxY)
{
    fdMapGridSetCameraBounds(minX, minY, maxX, maxY);
}

static inline void
scFieldActorJumpDownLedge(Sint32 actorId, Sint32 mode, Sint32 action)
{
    fdActorJumpDownLedge(actorId, mode, action);
}

static inline Sint32 scFieldActorCheckMovementCollision(ACTOR     *actor,
                                                        FIELD_POS *pos)
{
    return fdMapGridCheckCollision(actor, pos);
}

static inline Sint32 scFieldGameFlagGetByte(Sint32 flag)
{
    return gmFlagGetByte(flag);
}

static inline void scFieldGameFlagSetByte(Sint32 flag, Sint32 value)
{
    gmFlagSetByte(flag, value);
}

static inline Sint32 scFieldPartyListMembers(Sint16 *owners)
{
    return gmPartyListMembers(owners);
}

static inline Sint32 scFieldUnitAddHp(Sint32 owner, Sint32 delta)
{
    return gmUnitAddHp(owner, delta);
}

// Decodes a tagged LZ stream (a first byte of 0 or 1) from `src` into `dest`.
static inline Sint32 scFieldDecompressTaggedLZ(const void *src, void *dest)
{
    return slDecompressTaggedLZ(src, dest);
}

static inline void fdLineScrollStartWave(Sint32 mode,
                                         Sint32 frequencyX,
                                         Sint32 stepX,
                                         Sint32 ampX,
                                         Sint32 frequencyY,
                                         Sint32 stepY,
                                         Sint32 ampY)
{
    scLineScrollInitWave(
        mode, frequencyX, stepX, ampX, frequencyY, stepY, ampY);
}

#endif
