// Whether the palette cycle stops while a script holds the field.
#include "types.h"
#include "scene/scene_effects.h"

extern Sint32 PaletteCyclePausesInScripts;

void          scPaletteCycleSetPausesInScripts(Sint32 value)
{
    PaletteCyclePausesInScripts = value;
}
