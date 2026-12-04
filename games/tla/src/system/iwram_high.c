// High IWRAM definitions for The Lost Age, placed in iwram_high (NOLOAD) at
// 0x03006fc0 up to the GBA BIOS interrupt vector at 0x03007ffc.

#include "macros.h"
#include "system.h"

IWRAM_HIGH_DATA Uint8               IwramSoundMixWorkspace[2112] = {0};
IWRAM_HIGH_DATA Uint32              CartridgeResetMarker         = 0;
IWRAM_HIGH_DATA Sint32              BuildStampWork[2028 / 4]     = {0};
IWRAM_HIGH_DATA Uint8              *SoundInfoPointer             = 0;
IWRAM_HIGH_DATA UNUSED static Uint8 sBeforeIrqVector[8]          = {0};
IWRAM_HIGH_DATA void               *IrqVector                    = 0;
