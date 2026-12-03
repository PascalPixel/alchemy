// The system library's object: what every other part of the game stands on.
// Power-up and code loading, the interrupt handlers and the tick, key repeat,
// VBlank and its register write queue, fades, the sprite lists and VRAM cache,
// events, maths, debug text, the heap, the 3D transform and the projection,
// decoding, canvas fades, saving and the link cable.
//
// sl_local.h holds what every part shares (its includes); the code is in the
// sl_*.c files under system/, included here in link order, one group of
// functions to a part, each named as SGL4GBA names the file that does the same
// work. README.md in this folder gives the words and prefixes the parts use.
// Where to start:
//
// - power-up: slInit (sl_sys.c), slOverlayLoad (sl_module.c);
// - ticks: slSynch() and slIntFunction (sl_frame.c), slVBlankHandler
//   (sl_vblank.c), slSetEvent (sl_event.c);
// - the screen: slScreenFadeStart (sl_coloff.c), slOAMBuildBuffer (sl_obj.c),
//   slVRAMCacheLoad (sl_objvram.c);
// - memory: slHeapSlotAllocate and slHeapAllocate (sl_mem.c);
// - 3D: slMatrixRotateTranslate (sl_matrix2.c), slPerspective (sl_projset.c)
//   and slConvert3Dto2D (sl_project.c);
// - saving: slBupWritePart and slBupReadPart (sl_bup.c);
// - the link cable: slSerialInit and slSerialExchangePayloads (sl_serial.c).

#include "sl_local.h"

// The parts, in ROM order (src/README.md, "Objects and parts").
#include "sl_sys.c"
#include "sl_module.c"
#include "sl_frame.c"
#include "sl_per.c"
#include "sl_vblank.c"
#include "sl_bgsync.c"
#include "sl_coloff.c"
#include "sl_obj.c"
#include "sl_objvram.c"
#include "sl_event.c"
#include "sl_math.c"
#include "sl_text.c"
#include "sl_mem.c"
#include "sl_matrix2.c"
#include "sl_projset.c"
#include "sl_project.c"
#include "sl_expand.c"
#include "sl_palette.c"
#include "sl_bup.c"
#include "sl_serial.c"
