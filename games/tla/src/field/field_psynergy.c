// The field_psynergy object: the field Psynergy that spread effects around
// their target, then in ROM order the tile copies, the field Psynergy The Lost
// Age adds, from Cyclone to Hover (each part named for the Psynergy it runs,
// its kind in fdPsynergyRun), the summon tablets, the actors' metatiles, the
// canvas, sparks and field particles, and the world and map screen and its
// image. field_psynergy_internal.h holds the includes every part shares; the
// parts beside it, field_psynergy_<part>.c, are included here in ROM order. The
// ROM shows one object; the parts are ours.

// Two parts declare their own forms of fdMapGridGetMetatileBehavior and
// fdMapGridIsClimbableMetatile.
#define OWN_fdMapGridGetMetatileBehavior
#define OWN_fdMapGridIsClimbableMetatile

#include "field_psynergy_internal.h"

// The parts, in ROM order.
#include "psynergy/whirlwind.c"
#include "psynergy/halt.c"
#include "psynergy/catch.c"
#include "psynergy/lash.c"
#include "psynergy/retreat.c"
#include "psynergy/avoid.c"
#include "psynergy/arcs.c"
#include "psynergy/arrow.c"

#undef fdActorCreateStub
#undef fdEffectSpriteDrawAtWorldPos

#include "psynergy/tile_copies.c"

#include "psynergy/cyclone.c"
#include "psynergy/blaze.c"
#include "psynergy/sand.c"
#include "psynergy/burst.c"
#include "psynergy/pound.c"
#include "psynergy/growing_sprite.c"
#include "psynergy/scoop.c"
#include "psynergy/teleport.c"
#include "psynergy/parch.c"
#include "psynergy/ring.c"
#include "psynergy/tremor.c"
#include "psynergy/grind.c"
#include "psynergy/hover.c"
#include "psynergy/summon_tablet.c"
#include "psynergy/shape_entries.c"

#undef fdEffectSpriteDrawAtWorldPos
#include "psynergy/actor_metatiles.c"
#include "psynergy/canvas.c"

#undef BG_VRAM

#include "psynergy/map_screen.c"
#include "psynergy/map_screen_image.c"
