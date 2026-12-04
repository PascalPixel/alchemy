// High IWRAM definitions for The Broken Seal, placed in iwram_high (NOLOAD) at
// 0x03007800 up to the GBA BIOS interrupt vector at 0x03007ffc.

#include "macros.h"
#include "system.h"

IWRAM_HIGH_DATA Uint32 CartridgeResetMarker    = 0;
IWRAM_HIGH_DATA Sint32 BuildStampWork[508 / 4] = {0};
IWRAM_HIGH_DATA Uint8  TickWaitStackTop[1532]  = {0};
IWRAM_HIGH_DATA void  *IrqVector               = 0;
