// IWRAM global definitions for The Lost Age: HeapSlotsWork at 0x03000000
// (.iwram_slots) and the system variables in iwram (NOLOAD) after
// .iwram_resident. NumberTextHexEnd and NumberTextDecimalEnd are interior
// aliases defined in ld_script.ld.

#include "macros.h"
#include "system.h"
#include "sound/sound_driver_symbols.h"

IWRAM_SLOTS_DATA HEAP_SLOTS    HeapSlotsWork                     = {0};

IWRAM_DATA UNUSED static Uint8 sIwramLeadPad[96]                 = {0};
IWRAM_DATA Uint32              FrameCount                        = 0;
IWRAM_DATA UNUSED static Uint8 sPadAfterFrameCount[4]            = {0};
IWRAM_DATA volatile Uint8      EventsRunning                     = 0;
IWRAM_DATA ALIGNED(4) volatile Uint8 ScreenFadeFramesLeft        = 0;
IWRAM_DATA ALIGNED(4) Uint8 DebugTextEnabled                     = 0;
IWRAM_DATA ALIGNED(16) BG_SCROLL BgScrollWork[4]                 = {0};
IWRAM_DATA UNUSED static Uint8              sPadAfterBgScroll[8] = {0};
IWRAM_DATA volatile struct SoundVBlankState SoundVBlankStateWork = {0};
IWRAM_DATA Uint8                            ScreenFadeStartLevel = 0;
IWRAM_DATA                                  ALIGNED(4) Uint32 CpuLoadTimer = 0;
IWRAM_DATA Uint32                           ScanlinePitch                  = 0;
IWRAM_DATA                     ALIGNED(16) INPUT_STATE PerWork            = {0};
IWRAM_DATA Uint8               DecodeFillByte                             = 0;
IWRAM_DATA                     ALIGNED(4) volatile Uint8 ScreenFadeFrames = 0;
IWRAM_DATA                     ALIGNED(4) Uint32 PlayTimeTicks            = 0;
IWRAM_DATA volatile Uint8      SleepDisabled                              = 0;
IWRAM_DATA                     ALIGNED(4) Uint32 CpuLoadPeak              = 0;
IWRAM_DATA                     ALIGNED(16) Uint8 OamDepthMasks[32]        = {0};
IWRAM_DATA volatile Uint8      ScreenFadeTargetLevel                      = 0;
IWRAM_DATA                     ALIGNED(8) Uint16 SerialExchangeActive     = 0;
IWRAM_DATA                     ALIGNED(4) Uint32 RandWork                 = 0;
IWRAM_DATA Uint8               ResetRequested                             = 0;
IWRAM_DATA                     ALIGNED(4) Uint16 *DebugTextCursor         = 0;
IWRAM_DATA UNUSED static Uint8 sPadAfterDebugTextCursor[4]                = {0};
IWRAM_DATA Sint32              MatrixStackDepth                           = 0;
IWRAM_DATA volatile Uint8      SleepRequested                             = 0;
IWRAM_DATA                     ALIGNED(4) Uint16 TickFrames               = 0;
IWRAM_DATA                     ALIGNED(4) Uint16 LastTickFrames           = 0;
IWRAM_DATA                     ALIGNED(4) Uint8 ScreenFadeToWhite         = 0;
IWRAM_DATA                     ALIGNED(16) PROJECTION ProjectionWork      = {0};
IWRAM_DATA Uint16              ScreenFadeLayers                           = 0;
IWRAM_DATA ALIGNED(4) void     (*UserFunction)(void)                      = 0;
IWRAM_DATA Uint8               OamMatrixCount                             = 0;
IWRAM_DATA                     ALIGNED(4) volatile Uint8 IdleSleepEnabled = 0;
IWRAM_DATA UNUSED static Uint8 sPadAfterIdleSleep[8]                      = {0};
IWRAM_DATA                     ALIGNED(4) Uint8 OamCopyEnabled            = 0;
IWRAM_DATA UNUSED static Uint8 sPadAfterOamCopy[4]                        = {0};
IWRAM_DATA                     ALIGNED(4) Uint8 DebugPaused               = 0;
IWRAM_DATA                     ALIGNED(4) volatile Uint16 IdleTicks       = 0;
IWRAM_DATA                     ALIGNED(4) volatile Uint16 VBlankDone      = 0;
IWRAM_DATA                     ALIGNED(4) Uint8 *MatrixStackTop           = 0;
IWRAM_DATA UNUSED static Uint8 sPadAfterMatrixStackTop[4]                 = {0};
IWRAM_DATA Uint8               EventsInitialized                          = 0;
IWRAM_DATA                     ALIGNED(4) Uint32 TickCount                = 0;
IWRAM_DATA Uint8               TickRenderPending                          = 0;
IWRAM_DATA                     ALIGNED(8) Uint8 DebugMode                 = 0;
IWRAM_DATA                     ALIGNED(4) Uint8 CpuLoadDisplayEnabled     = 0;
IWRAM_DATA UNUSED static Uint8 sPadAfterCpuLoadDisplay[4]                 = {0};
IWRAM_DATA                     ALIGNED(4) Uint32 ScanlineAngle            = 0;
IWRAM_DATA OAM_USAGE           OamUsageWork                               = {0};
IWRAM_DATA volatile Uint16     LinkStatusWork                             = 0;
IWRAM_DATA                     ALIGNED(16) Uint8 NumberTextBuffer[12]     = {0};
IWRAM_DATA UNUSED static Uint8 sBeforeIwramHeap[164]                      = {0};
#ifdef MODERN
__attribute__((section(".iwram_heap"))) Uint8 IwramHeap[4] = {0};
#else
IWRAM_DATA Uint8 IwramHeap[4] = {0};
#endif
