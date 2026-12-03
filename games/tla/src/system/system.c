// The system library's object: power-up and code loading, the interrupt
// handlers and the tick, key repeat, VBlank and its register write queue,
// fades, the sprite lists and VRAM cache, events, maths, debug text, the heap,
// the 3D transform and the projection, decoding, saving, the link cable and the
// game flags.
//
// sl_local.h holds what every part shares (its includes and helpers); the code
// is in the sl_*.c files under system/, included here in the order it has in
// the ROM, cut where The Broken Seal's parts are, each named sl_ and a short
// name; README.md in this folder maps each to its work. Where to start:
// - power-up: slInit (sl_sys.c), slOverlayLoad (sl_module.c);
// - ticks: slSynch() (sl_frame.c), the VBlank handler (sl_vblank.c), events
//   (sl_event.c);
// - the screen: fades (sl_coloff.c), sprite depth slots (sl_obj.c), sprite VRAM
//   (sl_objvram.c);
// - memory: the heap (sl_mem.c);
// - 3D: slMatrixRotateTranslate (sl_matrix2.c), slPerspective (sl_projset.c)
//   and slConvert3Dto2D (sl_project.c);
// - saving: slBupWritePart and slBupReadPart (sl_bup.c);
// - the link cable: slSerialInit (sl_serial.c).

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
#include "sl_bup.c"
#include "sl_serial.c"
#include "sl_flags.c"
