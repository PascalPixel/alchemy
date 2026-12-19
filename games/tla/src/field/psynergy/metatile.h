#ifndef ALCHEMY_FIELD_PSYNERGY_METATILE_H
#define ALCHEMY_FIELD_PSYNERGY_METATILE_H

#include "fixes.h"
#if !FIX_FUNCTION_SIGNATURES
// UB: Parch, Scoop and Cyclone read the result as a word. The engine defines
// the function with a Uint8 result.
#    define OWN_fdMapGridGetMetatileBehavior
#endif
#include "field/field_engine_functions.h"

#if !FIX_FUNCTION_SIGNATURES
Sint32 fdMapGridGetMetatileBehavior(Sint32 x, Sint32 z, Sint32 layer);
#endif

#endif
