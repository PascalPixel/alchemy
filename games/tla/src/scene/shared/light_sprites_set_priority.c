// Sets the priority the lit actors' sprites are drawn at.
#include "types.h"

extern Sint16 LightSpritePriority;

void          scLightSpritesSetPriority(Sint32 value)
{
    LightSpritePriority = value;
}
