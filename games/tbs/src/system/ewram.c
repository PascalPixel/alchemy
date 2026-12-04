// EWRAM layout and global definitions for The Broken Seal, placed in the
// ewram (NOLOAD) section at 0x02000000 in declaration order. Interior aliases
// (fields of MainRoutineStateWork and the credits/flash overlays) are defined
// in ld_script.ld so each C variable keeps its real type and size.

#include "macros.h"
#include "system.h"
#include "game/main_routine_state.h"
#include "game/character.h"
#include "field/actor.h"
#include "field/scene_tables.h"
#include "sdk/sound_driver_types.h"
#include "sdk/flash.h"
#include "sdk/flash_data.h"
#include "sound/sound_driver_symbols.h"

// Save image block (0x02000000..0x02001fff).
EWRAM_DATA Uint8              BupBuffer[64]                              = {0};
EWRAM_DATA Uint8              GameFlagBytes[512]                         = {0};
EWRAM_DATA MAIN_ROUTINE_STATE MainRoutineStateWork                       = {0};
EWRAM_DATA UNIT               CharacterUnits[8]                          = {0};
EWRAM_DATA                    ALIGNED(4096) Uint8 SceneLocalState[120]   = {0};
EWRAM_DATA Uint16             InventorySnapshotWork[70]                  = {0};
EWRAM_DATA ACTOR_SNAPSHOT     ActorSnapshotWork                          = {0};

// System, link cable, and saved-stack state (0x02002000..0x02002fff).
EWRAM_DATA                    ALIGNED(4096) Uint16 SleepActive           = 0;
EWRAM_DATA                    ALIGNED(4) Sint16 BupSlot                  = 0;
EWRAM_DATA                    ALIGNED(4) volatile Uint16 SerialSendSize  = 0;
EWRAM_DATA                    ALIGNED(4) Sint16 TitleBattleOptionEnabled = 0;
EWRAM_DATA                    ALIGNED(4) Sint16 TitleSendOptionEnabled   = 0;
EWRAM_DATA       ALIGNED(16) SERIAL_TRANSFER_STATE SerialPeerPayloads[4] = {0};
EWRAM_DATA       ALIGNED(16) Sint32 SerialSendSource                     = 0;
EWRAM_DATA       ALIGNED(16) IO_WRITE_QUEUE IoWriteQueueWork             = {0};
EWRAM_DATA       ALIGNED(16) SERIAL_TRANSFER_STATE SerialTransfer        = {0};
EWRAM_DATA       ALIGNED(4) volatile Uint16 SerialReceivedSize           = 0;
EWRAM_DATA       ALIGNED(16) SERIAL_STATE SerialStateWork                = {0};
EWRAM_DATA       ALIGNED(4) Uint8 LinkExchangeState                      = 0;
EWRAM_DATA       ALIGNED(4) volatile Uint8 SerialBlockNumber             = 0;
EWRAM_DATA       ALIGNED(4) Sint32 BattleRandomSeed                      = 0;
EWRAM_DATA       ALIGNED(4) Sint32 SerialReceiveDestination              = 0;
EWRAM_DATA Uint8 SavedStack[3152]                                        = {0};

// Sound driver state (0x02003000..0x02004bff).
EWRAM_DATA       ALIGNED(4096) Uint8 BgmRestoreDelay                     = 0;
EWRAM_DATA       ALIGNED(4) Uint8 SoundUnreadByte                        = 0;
EWRAM_DATA       ALIGNED(4) Uint16 BgmVolume                             = 0;
EWRAM_DATA       ALIGNED(4) Uint16 BgmTempoPitchStep                     = 0;
EWRAM_DATA       ALIGNED(4) Uint16 BgmVolumeStep                         = 0;
EWRAM_DATA       ALIGNED(4) Uint8 BgmFadeRequested                       = 0;
EWRAM_DATA       ALIGNED(16) Uint16 MusicPlayerLastSound[8]              = {0};
EWRAM_DATA       ALIGNED(16) Uint16 BgmTempoPitchTarget                  = 0;
EWRAM_DATA       ALIGNED(4) Uint16 BgmVolumeTarget                       = 0;
EWRAM_DATA       ALIGNED(4) Uint16 BgmTempoPitch                         = 0;
EWRAM_DATA       ALIGNED(4) Uint8 CurrentBgm                             = 0;
EWRAM_DATA       ALIGNED(4) Uint8 SoundCommandMaskWork                   = 0;
EWRAM_DATA       ALIGNED(16) struct SoundInfo SoundInfoWork              = {0};
EWRAM_DATA       ALIGNED(4096) MPlayFunc MPlayJumpTable[36]              = {0};
EWRAM_DATA struct CgbChannel       CgbChans[4]                           = {0};
EWRAM_DATA struct MusicPlayerInfo  MPlayInfoSE5                          = {0};
EWRAM_DATA struct MusicPlayerInfo  MPlayInfoSE6                          = {0};
EWRAM_DATA struct MusicPlayerInfo  MPlayInfoJingle                       = {0};
EWRAM_DATA struct MusicPlayerInfo  MPlayInfoSE7                          = {0};
EWRAM_DATA struct MusicPlayerInfo  MPlayInfoBGM                          = {0};
EWRAM_DATA struct MusicPlayerInfo  MPlayInfoMenuSE                       = {0};
EWRAM_DATA struct MusicPlayerInfo  MPlayInfoSE4                          = {0};
EWRAM_DATA u8                      MPlayMemAccArea[16]                   = {0};
EWRAM_DATA struct MusicPlayerInfo  MPlayInfoActionSE                     = {0};
EWRAM_DATA struct MusicPlayerTrack MPlayTrackJingle[4]                   = {0};
EWRAM_DATA struct MusicPlayerTrack MPlayTrackBGM[10]                     = {0};
EWRAM_DATA struct MusicPlayerTrack MPlayTrackMenuSE[2]                   = {0};
EWRAM_DATA struct MusicPlayerTrack MPlayTrackActionSE[2]                 = {0};
EWRAM_DATA struct MusicPlayerTrack MPlayTrackSE4[2]                      = {0};
EWRAM_DATA struct MusicPlayerTrack MPlayTrackSE5[2]                      = {0};
EWRAM_DATA struct MusicPlayerTrack MPlayTrackSE6[2]                      = {0};
EWRAM_DATA struct MusicPlayerTrack MPlayTrackSE7[2]                      = {0};

// Flash library state (0x02004c00..0x02004c2d); the credits borrow the first
// four cells while flash is idle (aliased in ld_script.ld).
EWRAM_DATA     ALIGNED(256) FlashWaitProc WaitForFlashWriteWork          = 0;
EWRAM_DATA u16 (*ProgramFlashSectorWork)(u16 sector, u8 *source)         = 0;
EWRAM_DATA const struct FlashType *FlashWork                             = 0;
EWRAM_DATA                         ALIGNED(4) u16 FlashNumRemainingBytes = 0;
EWRAM_DATA ALIGNED(4) u16 (*EraseFlashChipWork)(void)                    = 0;
EWRAM_DATA u16            (*EraseFlashSectorWork)(u16 sector)            = 0;
EWRAM_DATA u16           *FlashMaxTime                                   = 0;
EWRAM_DATA u8             (*FlashReadRoutine)(u8 *source)                = 0;
EWRAM_DATA u8             FlashTimerNum                                  = 0;
EWRAM_DATA                ALIGNED(2) volatile u16 FlashTimerCount        = 0;
EWRAM_DATA                ALIGNED(4) u8 FlashTimeoutFlag                 = 0;
EWRAM_DATA                ALIGNED(4) u16 *FlashTimerReg                  = 0;
EWRAM_DATA u16            FlashSavedIme                                  = 0;

// Fixed-address EWRAM buffers (0x02008000..0x0203ffff).
// OverlayArea holds the active scene overlay (32 KB, up to
// MapGridMetatileBuffer); MapGridMetatileBuffer's 64 KB run on through
// ActorSpriteSlots (16 KB) and DecodeBuffer (16 KB).
EWRAM_DATA                ALIGNED(32768) SCENE_ENTRY_POINTS OverlayArea  = {0};
EWRAM_DATA        ALIGNED(32768) Uint32 MapGridMetatileBuffer[32768 / 4] = {0};
EWRAM_DATA Uint8  ActorSpriteSlots[16384]                                = {0};
EWRAM_DATA Uint8  DecodeBuffer[16384]                                    = {0};
EWRAM_DATA Uint32 MetatileTiles[32768 / 4]                               = {0};
EWRAM_DATA Uint8  MapGridAnimationTiles[16384]                           = {0};
EWRAM_DATA Uint8  MapGridShapes[16384]                                   = {0};
EWRAM_DATA Uint8  EwramHeap[32768]                                       = {0};
EWRAM_DATA Uint8  BgTileBuffer[32768]                                    = {0};
