// Pairs of 4bpp rows of dots in colour 5, each reaching further right than the last, that
// mnBuildPatternTiles XORs into its tile pairs.

#include "types.h"

const Uint32 MenuPatternRowMasks[6][2] = {
    {0x00055000, 0x00000000},
    {0x05055050, 0x00000000},
    {0x05055050, 0x00000005},
    {0x05055050, 0x00000505},
    {0x05055050, 0x00050505},
    {0x05055050, 0x05050505},
};
