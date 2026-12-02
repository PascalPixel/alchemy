#ifndef ALCHEMY_SYSTEM_CALL_H
#define ALCHEMY_SYSTEM_CALL_H

// The names the scene and debug overlays call these main-image functions by:
// one typed inline each, which calls the function through the overlay's import
// stub. An overlay writes `slSetTickEvent(callback, EVENT_PASS_TICK)` where the
// main image writes slSetEvent. script_inline.h includes it.

#include "field/script.h"
#include "field/sprite.h"
#include "game/game_functions.h"
#include "window/window.h"

// Adds `callback` as an event of priority `priority` (EVENT_PASS_TICK runs it
// once a tick), or gives the event already running it that priority. Returns
// the slot it wrote, or -1 when all 24 event slots are taken. slSetEvent under
// the name overlays import it by.
static inline Sint32 slSetTickEvent(EVENT_FUNC callback, Sint32 priority)
{
    return slSetEvent(callback, priority);
}

// slSetTickEvent, for a caller that leaves the slot unread.
static inline void scFieldSetTickEvent(EVENT_FUNC callback, Sint32 priority)
{
    slSetEvent(callback, priority);
}

// Decodes a tagged LZ stream (a first byte of 0 or 1) from `src` into `dest`.
static inline Sint32 scFieldDecompressTaggedLZ(const void *src, void *dest)
{
    return slDecompressTaggedLZ(src, dest);
}

static inline void fdMessageDecodeRawUnbounded(Sint32 msg, Uint16 *buf)
{
    mnMessageDecodeRawUnbounded(msg, buf);
}

static inline void
fdSetCameraBounds(Sint32 minX, Sint32 minY, Sint32 maxX, Sint32 maxY)
{
    fdMapGridSetCameraBounds(minX, minY, maxX, maxY);
}

static inline Sint32 scFieldGameFlagGetByte(Sint32 flag)
{
    return slGameFlagGetByte(flag);
}

static inline Sint32 scFieldPartyListMembers(Sint16 *owners)
{
    return gmPartyListMembers(owners);
}

static inline Sint32 scFieldUnitAddHp(Sint32 owner, Sint32 delta)
{
    return gmUnitAddHp(owner, delta);
}

// slCloseEvent, from an overlay.
static inline void scFieldCloseEvent(EVENT_FUNC callback)
{
    slCloseEvent(callback);
}

#endif
