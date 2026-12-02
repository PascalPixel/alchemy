#ifndef ALCHEMY_FLAG_CALL_H
#define ALCHEMY_FLAG_CALL_H

// The game flag tests and changes that Izumo's stone and its guards and the
// World Map's placed actors (scWorldMapUpdatePlacedActors) make through small
// inlines of their own; the other scenes call script.h's fdScriptGetFlag,
// fdScriptSetFlag and fdScriptClearFlag.

#include "types.h"
#include "system.h"

// Whether a game flag is clear or set, and setting or clearing it.
static inline Sint32 fdFlagIsClear(Sint32 flag)
{
    return !syGameFlagGet(flag);
}

static inline Sint32 fdFlagIsSet(Sint32 flag)
{
    return syGameFlagGet(flag);
}

// Sets a game flag. Its callers here take no result, though it returns the
// flag's old state.
void               syGameFlagSet(Sint32 flag);

static inline void fdFlagSet(Sint32 flag)
{
    syGameFlagSet(flag);
}

static inline void fdFlagClear(Sint32 flag)
{
    syGameFlagClear(flag);
}

#endif
