// Ends the falling rocks: removes their event and frees their picture and
// state.
#include "field/script_inline.h"
#include "scene/falling_rocks.h"
#include "scene/scene_effects.h"
#include "system.h"

void scRockEndFalling(void)
{
    ROCK_STATE *state = RamHeapSlots->menuState;

    scFieldCloseEvent(scParticleUpdateFalling);
    slVRAMCacheFreeEntry(state->resource);
    slHeapSlotRelease(HEAP_SLOT_MENU);
}
