// IWRAM global definitions for The Broken Seal, placed in iwram (NOLOAD) right
// after .iwram_resident (at 0x03001400). NumberBufferHexEnd and
// NumberBufferDecimalEnd are interior aliases defined in ld_script.ld.

#include "macros.h"
#include "system.h"
#include "battle/battle_camera.h"

#if IWRAM_LAYOUT_SHIFT
IWRAM_DATA UNUSED static Uint8 sIwramLayoutShiftPad[16] = {0};
#endif
IWRAM_DATA void  *OamDepthLists[256]                                 = {0};
IWRAM_DATA Uint32 FrameCount                                         = 0;
IWRAM_DATA Uint32 SavedStackSize                                     = 0;
IWRAM_DATA ALIGNED(16) Uint8 VramCacheBlockOwners[VRAM_BLOCK_COUNT]  = {0};
IWRAM_DATA ALIGNED(16) volatile Uint8 EventsRunning                  = 0;
IWRAM_DATA ALIGNED(16) EVENT EventBuf[EVENT_COUNT]                   = {0};
IWRAM_DATA volatile Uint8      ScreenFadeFramesLeft                  = 0;
IWRAM_DATA                     ALIGNED(4) Uint8 DebugTextEnabled     = 0;
IWRAM_DATA                     ALIGNED(16) BG_SCROLL BgScrollWork[4] = {0};
IWRAM_DATA UNUSED static Uint8 sPadAfterBgScroll[8]                  = {0};
IWRAM_DATA volatile Uint32     PerData                               = 0;
IWRAM_DATA                     ALIGNED(4) Uint8 ScreenFadeStartLevel = 0;
IWRAM_DATA                     ALIGNED(4) Uint32 CpuLoadTimer        = 0;
IWRAM_DATA Uint32              ScanlinePitch                         = 0;
IWRAM_DATA Uint32              PerPushLatch                          = 0;
IWRAM_DATA volatile Uint32     PerRepeatDirected                     = 0;
IWRAM_DATA Sint32              PerRepeatTimer                        = 0;
IWRAM_DATA volatile Uint32     PerRepeat                             = 0;
IWRAM_DATA
ALIGNED(16) VRAM_CACHE_ENTRY VramCacheEntries[VRAM_CACHE_ENTRY_COUNT] = {0};
IWRAM_DATA        ALIGNED(4) Uint8 DecodeFillByte                     = 0;
IWRAM_DATA        ALIGNED(4) volatile Uint32 PerPush                  = 0;
IWRAM_DATA        ALIGNED(4) volatile Uint8 ScreenFadeFrames          = 0;
IWRAM_DATA        ALIGNED(4) Uint32 PlayTimeTicks                     = 0;
IWRAM_DATA        ALIGNED(4) volatile Uint8 SleepDisabled             = 0;
IWRAM_DATA        ALIGNED(4) Uint32 CpuLoadPeak                       = 0;
IWRAM_DATA        ALIGNED(4) volatile Uint8 ScreenFadeTargetLevel     = 0;
IWRAM_DATA        ALIGNED(16) Uint16 SerialExchangeActive             = 0;
IWRAM_DATA        ALIGNED(4) Uint32 RandWork                          = 0;
IWRAM_DATA        ALIGNED(4) Uint8 ResetRequested                     = 0;
IWRAM_DATA        ALIGNED(4) Uint16 *DebugTextCursor                  = 0;
IWRAM_DATA Sint32 CameraUnreadWordA                                   = 0;
IWRAM_DATA Sint32 MatrixStackDepth                                    = 0;
IWRAM_DATA        ALIGNED(4) volatile Uint8 SleepRequested            = 0;
IWRAM_DATA        ALIGNED(4) Uint16 TickFrames                        = 0;
IWRAM_DATA        ALIGNED(4) volatile Uint16 LastTickFrames           = 0;
IWRAM_DATA        ALIGNED(4) Uint8 ScreenFadeToWhite                  = 0;
IWRAM_DATA        ALIGNED(16) PROJECTION ProjectionWork               = {0};
IWRAM_DATA Uint32 PerDataLast                                         = 0;
IWRAM_DATA        ALIGNED(4) Uint16 ScreenFadeLayers                  = 0;
IWRAM_DATA ALIGNED(4) void (*UserFunction)(void)                      = 0;
IWRAM_DATA                 ALIGNED(4) Uint8 OamMatrixCount            = 0;
IWRAM_DATA                 ALIGNED(4) volatile Uint32 PerDirection    = 0;
#if IWRAM_GAP_AFTER_KEYS_DIRECTION
IWRAM_DATA UNUSED static Uint8 sPerDirectionGap[8] = {0};
#endif
IWRAM_DATA                     ALIGNED(4) volatile Uint8 IdleSleepEnabled = 0;
IWRAM_DATA                     ALIGNED(4) Uint32 PerDataAtVBlank          = 0;
IWRAM_DATA UNUSED static Uint8 sPadAfterPerDataAtVBlank[8]                = {0};
IWRAM_DATA Uint8               OamCopyEnabled                             = 0;
IWRAM_DATA                     ALIGNED(4) Sint32 CameraUnreadWordB        = 0;
IWRAM_DATA                     ALIGNED(4) Uint8 DebugPaused               = 0;
IWRAM_DATA                     ALIGNED(4) volatile Uint16 IdleTicks       = 0;
IWRAM_DATA                     ALIGNED(4) volatile Uint16 VBlankDone      = 0;
IWRAM_DATA                     ALIGNED(4) Uint8 *MatrixStackTop           = 0;
IWRAM_DATA ALIGNED(4) UNUSED static Uint8 sBeforeEventsInit[4]            = {0};
IWRAM_DATA ALIGNED(4) Uint8 EventsInitialized                             = 0;
IWRAM_DATA ALIGNED(16) OAM_MATRIX OamMatrices[32]                         = {0};
IWRAM_DATA ALIGNED(16) volatile Uint32 TickCount                          = 0;
IWRAM_DATA ALIGNED(4) Uint8 TickRenderPending                             = 0;
IWRAM_DATA ALIGNED(16) void *HeapSlots[64]                                = {0};
IWRAM_DATA UNUSED static Uint8 sPadAfterHeapSlots[4]                      = {0};
IWRAM_DATA                     ALIGNED(4) volatile Uint8 DebugMode        = 0;
IWRAM_DATA ALIGNED(4) volatile Uint8 CpuLoadDisplayEnabled                = 0;
IWRAM_DATA ALIGNED(4) volatile Uint16 SleepComboTicks                     = 0;
IWRAM_DATA ALIGNED(4) Uint32 ScanlineAngle                                = 0;
IWRAM_DATA ALIGNED(4) volatile Uint16 LinkStatusWork                      = 0;
IWRAM_DATA ALIGNED(16) Uint8 NumberBuffer[12]                             = {0};
#if IWRAM_LAYOUT_SHIFT
IWRAM_DATA UNUSED static Uint8 sBeforeIwramHeap[116] = {0};
#else
IWRAM_DATA UNUSED static Uint8 sBeforeIwramHeap[132] = {0};
#endif
#ifdef MODERN
__attribute__((section(".iwram_heap"))) Uint8 IwramHeap[4] = {0};
#else
IWRAM_DATA Uint8 IwramHeap[4] = {0};
#endif
