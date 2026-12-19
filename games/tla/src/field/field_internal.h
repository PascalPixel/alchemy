#ifndef ALCHEMY_FIELD_INTERNAL_H
#define ALCHEMY_FIELD_INTERNAL_H

#include "field/field.h"

// The number of actors fdActorListRunning can search.
#define RUNNING_LIST_SLOTS       14
#define ACTOR_WAIT_TICKS_MAX     600

// Where a layout's tileset animation script is decoded, in the map collision
// buffer after the collision, as The Broken Seal's; its blend script follows at
// MAPGRID_BLEND_SCRIPT (field/map_grid.h).
#define MAPGRID_ANIMATION_SCRIPT (RamMapCollision + 4096)

// Layered-map viewport distances in 16.16 pixels. The followed point is below
// the vertical centre; scroll bounds and camera following share this origin.
enum
{
    FIELD_VIEW_FOCUS_X = toFIXED(120), // followed point from the left edge
    FIELD_VIEW_FOCUS_Y = toFIXED(96),  // followed point from the top edge
    FIELD_VIEW_WIDTH   = toFIXED(240), // the screen's width
    FIELD_VIEW_HEIGHT  = toFIXED(160)  // the screen's height
};

// Copies fdRenderDecodePicture into the tick scratch slot, the block sized for
// the function and the colour tables it keeps after its code; the copy stops at
// the tables, which the decoder fills itself. As RAM_CODE_LOAD_SLOT, a
// statement.
#define RENDER_LOAD_DECODER()                                                  \
    do                                                                         \
    {                                                                          \
        slDMAXCopy(fdRenderDecodePictureCode,                                  \
                   slHeapSlotAllocate(HEAP_SLOT_TICK_SCRATCH,                  \
                                      (Sint32)RenderDecodePictureBlockSize),   \
                   DMA_COPY_WORDS((Uint32)(fdRenderDecodePictureCopyEnd        \
                                           - fdRenderDecodePictureCode)        \
                                  >> 2),                                       \
                   REG_DMA3);                                                  \
    } while (0)

void   fdActorListRunning(ACTOR *actor, ACTOR **out);
Sint32 fdSpriteComposePicture(SPR *sprite, Uint32 direction);
Sint32 fdWorldMapIsFlyable(ACTOR *mover, void *pos);

// Tests the ground the hovering leader cannot float over.
Sint32 fdMapGridCheckCollisionAbove(ACTOR *actor, POS *pos);

#endif
