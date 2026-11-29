// The six row masks mnBuildPatternTiles XORs into the Psynergy range icons' tile pairs: colour 5
// growing one pixel at a time from the centre outward.

#include "graphics/graphics.h"

const TILE_MASK MenuPatternRowMasks[6] = {
    {0x00055000, 0x00000000},
    {0x05055050, 0x00000000},
    {0x05055050, 0x00000005},
    {0x05055050, 0x00000505},
    {0x05055050, 0x00050505},
    {0x05055050, 0x05050505},
};
