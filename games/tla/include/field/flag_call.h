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
    return !slGameFlagGet(flag);
}

static inline Sint32 fdFlagIsSet(Sint32 flag)
{
    return slGameFlagGet(flag);
}

// Sets a game flag. Its callers here take no result, though it returns the
// flag's old state.
#if FIX_FUNCTION_SIGNATURES
Sint32 slGameFlagSet(Sint32 flag);
#else
void               slGameFlagSet(Sint32 flag);
#endif

static inline void fdFlagSet(Sint32 flag)
{
    slGameFlagSet(flag);
}

static inline void fdFlagClear(Sint32 flag)
{
    slGameFlagClear(flag);
}

#endif
