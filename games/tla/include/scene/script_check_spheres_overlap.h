#ifndef ALCHEMY_SCENE_SCRIPT_CHECK_SPHERES_OVERLAP_H
#define ALCHEMY_SCENE_SCRIPT_CHECK_SPHERES_OVERLAP_H

// Whether two spheres overlap (fdCheckSpheresOverlap), from a script.

#include "types.h"
#include "field/field_functions.h"

static inline Sint32 scScriptCheckSpheresOverlap(Sint32 *a,
                                                 Sint32  radiusA,
                                                 Sint32 *b,
                                                 Sint32  radiusB)
{
    return fdCheckSpheresOverlap(a, radiusA, b, radiusB);
}

#endif
