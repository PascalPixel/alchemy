// The Jupiter Lighthouse rooms' palettes, which most of them keep a copy of.

#include "field/script_inline.h"
#include "flags.h"
#include "graphics/palette_cycles.h"
#include "scene/palette_cycle_places.h"
#include "scene/lighthouse_palettes.h"
#include "system.h"

extern Sint32      PaletteCycleTick;
extern Sint32      PaletteCyclePausesInScripts;
extern Uint16      PaletteCycleColors[16];
extern Uint16      PaletteCycleUnlitPalette[2];
extern Uint16      PaletteCycleUnlitColors[14];

static inline void scJupiterLighthouseSetPaletteCycleTick(Sint32 value)
{
    PaletteCycleTick = value;
}

// The BG palette after the cycle's, which holds its colours as they are while
// the lighthouse is unlit.
#define UNLIT_PALETTE (CYCLE_PALETTE + 1)

// Keeps a copy of the room's cycling palette and of UNLIT_PALETTE, then starts
// the cycle once the lighthouse is lit (FLAG_JUPITER_LIGHTHOUSE_ACTIVATED);
// else the cycle's places show the unlit colours. `mode` is enum
// LIGHTHOUSE_PALETTES.
void scJupiterLighthouseLoadPalettes(Sint32 mode)
{
    PaletteCyclePausesInScripts = 1;
    if (mode != LIGHTHOUSE_PALETTES_KEEP_COPIES)
    {
        slWordsCopyEntry(PaletteCycleColors,
                         (void *)&BG_PLTT_COLOR(CYCLE_PALETTE, 0),
                         PALETTE_BYTES);
        slWordsCopyEntry(PaletteCycleUnlitPalette,
                         (void *)&BG_PLTT_COLOR(UNLIT_PALETTE, 0),
                         PALETTE_BYTES);
    }
    if (fdScriptGetFlag(FLAG_JUPITER_LIGHTHOUSE_ACTIVATED)
        || mode == LIGHTHOUSE_PALETTES_LIT)
    {
        scJupiterLighthouseSetPaletteCycleTick(0);
        slSetEvent(fdPaletteCycleStep, EVENT_PASS_TICK);
    }
    else
    {
        slDMAXCopy(PaletteCycleUnlitColors,
                   (void *)&BG_PLTT_COLOR(CYCLE_PALETTE, CYCLE_FIRST_COLOR),
                   DMA_COPY_WORDS((CYCLE_PLACES - 1) / 2),
                   REG_DMA3);
    }
}

#undef UNLIT_PALETTE
