// EWRAM layout and global definitions for The Lost Age, placed in the
// ewram (NOLOAD) section at 0x02000000 in declaration order. Interior aliases
// (fields of MainRoutineStateWork, SerialPeerPayloads, WorldMapStateWork,
// MapGridMetatileBuffer, MapScene, and CreditsGreyColors) are defined in
// ld_script.ld so each C variable keeps its real type and size.

#include "macros.h"
#include "system.h"
#include "game/character.h"
#include "field/actor.h"
#include "sdk/sound_driver_types.h"
#include "sdk/flash.h"
#include "sdk/flash_data.h"
#include "sound/sound_driver_symbols.h"

// Save image block (0x02000000..0x02002fff).
EWRAM_DATA Uint8               BupBuffer[64]                              = {0};
EWRAM_DATA Uint8               GameFlagBytes[512]                         = {0};
EWRAM_DATA MAIN_ROUTINE_STATE  MainRoutineStateWork                       = {0};
EWRAM_DATA UNIT                CharacterUnits[PARTY_UNIT_COUNT]           = {0};
EWRAM_DATA                     ALIGNED(4096) Sint8 SceneLocalState[36]    = {0};
EWRAM_DATA ACTOR               SnapshotObjects[32]                        = {0};
EWRAM_DATA UNUSED static Uint8 sPadAfterSnapshotObjects[104]              = {0};
EWRAM_DATA Uint8               RareItemStock[704]                         = {0};
EWRAM_DATA Uint8               SceneStateWork[120]                        = {0};
EWRAM_DATA Uint8               InventorySnapshot[2908]                    = {0};
EWRAM_DATA Uint8               SoundFlags[224]                            = {0};

// System, OAM, VRAM cache, link cable, and mixer PCM buffer
// (0x02003000..0x020057ff).
EWRAM_DATA Uint16              SleepActive                                = 0;
EWRAM_DATA                     ALIGNED(16) void *OamDepthLists[256]       = {0};
EWRAM_DATA Uint8               VramCacheBlockOwners[VRAM_BLOCK_COUNT]     = {0};
EWRAM_DATA EVENT               EventBuf[EVENT_COUNT]                      = {0};
EWRAM_DATA Sint16              BupSlot                                    = 0;
EWRAM_DATA                     ALIGNED(4) volatile Uint16 SerialSendSize  = 0;
EWRAM_DATA                     ALIGNED(4) Sint16 TitleBattleOptionEnabled = 0;
EWRAM_DATA
ALIGNED(16) VRAM_CACHE_ENTRY VramCacheEntries[VRAM_CACHE_ENTRY_COUNT]     = {0};
EWRAM_DATA Sint16 AnyFileCleared                                          = 0;
EWRAM_DATA        ALIGNED(16) SERIAL_TRANSFER_STATE SerialPeerPayloads[4] = {0};
EWRAM_DATA        ALIGNED(16) Sint32 SerialSendSource                     = 0;
EWRAM_DATA        ALIGNED(16) IO_WRITE_QUEUE IoWriteQueueWork             = {0};
EWRAM_DATA        ALIGNED(16) SERIAL_TRANSFER_STATE SerialTransfer        = {0};
EWRAM_DATA        ALIGNED(16) Uint8 MixerPcmBuffer[6336]                  = {0};
EWRAM_DATA Sint16 TitleUpdateOptionEnabled                                = 0;
EWRAM_DATA        ALIGNED(4) volatile Uint16 SerialReceivedSize           = 0;
EWRAM_DATA        ALIGNED(16) SERIAL_STATE SerialStateWork                = {0};
EWRAM_DATA Uint8  LinkExchangeState                                       = 0;
EWRAM_DATA        ALIGNED(4) volatile Uint8 SerialBlockNumber             = 0;
EWRAM_DATA        ALIGNED(4) Sint32 BattleRandomSeed                      = 0;
EWRAM_DATA        ALIGNED(16) OAM_MATRIX OamMatrices[32]                  = {0};
EWRAM_DATA Sint32 SerialReceiveDestination                                = 0;

// Sound driver state (0x02005800..0x020073ff).
EWRAM_DATA        ALIGNED(2048) Uint8 BgmRestoreDelay                     = 0;
EWRAM_DATA        ALIGNED(4) Uint8 SoundUnreadByte                        = 0;
EWRAM_DATA        ALIGNED(4) Uint16 BgmVolume                             = 0;
EWRAM_DATA        ALIGNED(4) Uint16 BgmTempoPitchStep                     = 0;
EWRAM_DATA        ALIGNED(4) Uint16 BgmVolumeStep                         = 0;
EWRAM_DATA        ALIGNED(4) Uint8 BgmFadeRequested                       = 0;
EWRAM_DATA        ALIGNED(16) Uint16 MusicPlayerLastSound[8]              = {0};
EWRAM_DATA Uint16 CurrentBgm                                              = 0;
EWRAM_DATA        ALIGNED(4) Uint16 BgmTempoPitchTarget                   = 0;
EWRAM_DATA        ALIGNED(4) Uint16 BgmVolumeTarget                       = 0;
EWRAM_DATA        ALIGNED(4) Uint16 BgmTempoPitch                         = 0;
EWRAM_DATA        ALIGNED(4) Uint8 SoundCommandMask                       = 0;
EWRAM_DATA        ALIGNED(16) struct SoundInfo SoundInfoWork              = {0};
EWRAM_DATA        ALIGNED(2048) MPlayFunc MPlayJumpTable[36]              = {0};
EWRAM_DATA struct CgbChannel       CgbChans[4]                            = {0};
EWRAM_DATA struct MusicPlayerInfo  MPlayInfoSE5                           = {0};
EWRAM_DATA struct MusicPlayerInfo  MPlayInfoSE6                           = {0};
EWRAM_DATA struct MusicPlayerInfo  MPlayInfoJingle                        = {0};
EWRAM_DATA struct MusicPlayerInfo  MPlayInfoSE7                           = {0};
EWRAM_DATA struct MusicPlayerInfo  MPlayInfoBGM                           = {0};
EWRAM_DATA struct MusicPlayerInfo  MPlayInfoMenuSE                        = {0};
EWRAM_DATA struct MusicPlayerInfo  MPlayInfoSE4                           = {0};
EWRAM_DATA u8                      MPlayMemAccArea[16]                    = {0};
EWRAM_DATA struct MusicPlayerInfo  MPlayInfoActionSE                      = {0};
EWRAM_DATA struct MusicPlayerTrack SoundTracks0[4]                        = {0};
EWRAM_DATA struct MusicPlayerTrack SoundTracks1[10]                       = {0};
EWRAM_DATA struct MusicPlayerTrack SoundTracks2[2]                        = {0};
EWRAM_DATA struct MusicPlayerTrack SoundTracks3[2]                        = {0};
EWRAM_DATA struct MusicPlayerTrack SoundTracks4[2]                        = {0};
EWRAM_DATA struct MusicPlayerTrack SoundTracks5[2]                        = {0};
EWRAM_DATA struct MusicPlayerTrack SoundTracks6[2]                        = {0};
EWRAM_DATA struct MusicPlayerTrack SoundTracks7[2]                        = {0};

// Flash library state (0x02007400..0x0200742d); CreditsGreyColors aliases
// WaitForFlashWriteWork in ld_script.ld.
EWRAM_DATA     ALIGNED(256) FlashWaitProc WaitForFlashWriteWork           = 0;
EWRAM_DATA u16 (*ProgramFlashSectorWork)(u16 sector, u8 *source)          = 0;
EWRAM_DATA const struct FlashType *FlashWork                              = 0;
EWRAM_DATA                         ALIGNED(4) u16 FlashNumRemainingBytes  = 0;
EWRAM_DATA ALIGNED(4) u16 (*EraseFlashChipWork)(void)                     = 0;
EWRAM_DATA u16            (*EraseFlashSectorWork)(u16 sector)             = 0;
EWRAM_DATA u16           *FlashMaxTime                                    = 0;
EWRAM_DATA u8             (*FlashReadRoutine)(u8 *source)                 = 0;
EWRAM_DATA u8             FlashTimerNum                                   = 0;
EWRAM_DATA                ALIGNED(2) volatile u16 FlashTimerCount         = 0;
EWRAM_DATA                ALIGNED(4) u8 FlashTimeoutFlag                  = 0;
EWRAM_DATA                ALIGNED(4) u16 *FlashTimerReg                   = 0;
EWRAM_DATA u16            FlashSavedIme                                   = 0;

// Credits and ending image scroll state (0x02007500..0x02007fff).
EWRAM_DATA                ALIGNED(256) Sint16 CreditsPendingSlides        = 0;
EWRAM_DATA                ALIGNED(4) Uint16 DisplayScrollPosition         = 0;
EWRAM_DATA                ALIGNED(4) Sint16 DisplayScrollBusy             = 0;
EWRAM_DATA                ALIGNED(4) Sint16 DisplayScrollLastPosition     = 0;
EWRAM_DATA ALIGNED(4) struct DISPLAY_SCROLL_OBJECT *DisplayScrollObjects  = 0;
EWRAM_DATA Sint16          EndingImageBlock                               = 0;
EWRAM_DATA Sint16          EndingImageFadeFrames                          = 0;
EWRAM_DATA Uint32          EndingImageMapScroll                           = 0;
EWRAM_DATA volatile Sint32 EndingImageScroll                              = 0;
EWRAM_DATA Sint16          EndingImageRow                                 = 0;
EWRAM_DATA Sint16          EndingImageTargetRow                           = 0;
EWRAM_DATA Sint16          EndingImageSpeed                               = 0;
EWRAM_DATA                 ALIGNED(4) Uint8 *EndingImageMap               = 0;
EWRAM_DATA void           *EndingImageStrips                              = 0;

// Fixed-address EWRAM buffers (0x02008000..0x0203dfff).
// OverlayArea holds the active scene overlay (32,600 bytes, up to
// ScriptedBattleSnapshot). MapGridMetatileBuffer, WorldMapStateWork, and
// MapScene expose interior scratch/field aliases in ld_script.ld.
EWRAM_DATA                 ALIGNED(32768) void *OverlayArea[32600 / 4]    = {0};
EWRAM_DATA Uint8           ScriptedBattleSnapshot[168]                    = {0};
EWRAM_DATA Uint8           MapGridMetatileBuffer[32768]                   = {0};
EWRAM_DATA Uint8           ActorSpriteSlots[16384]                        = {0};
EWRAM_DATA Uint8           DecodeBuffer[16384]                            = {0};
EWRAM_DATA Uint32          MetatileTiles[16384 / 4]                       = {0};
EWRAM_DATA Uint8           MapShapeGrid[10240]                            = {0};
EWRAM_DATA Uint8           TitleIntroLogoTileBuffer[6144]                 = {0};
EWRAM_DATA Uint8           MapGridAnimationTiles[8192]                    = {0};
EWRAM_DATA WORLD_MAP_STATE WorldMapStateWork                              = {0};
EWRAM_DATA Sint32          MapScreenCursorStartX                          = 0;
EWRAM_DATA Sint32          MapScreenCursorStartY                          = 0;
EWRAM_DATA Sint16          MapScreenNameRedrawPending[2]                  = {0};
EWRAM_DATA                 ALIGNED(8192) Uint8 MapGridShapes[8192]        = {0};
EWRAM_DATA Uint8           MapScene[8192]                                 = {0};
EWRAM_DATA Uint8           EwramHeap[32768]                               = {0};
EWRAM_DATA Uint8           BgTileBuffer[24576]                            = {0};
