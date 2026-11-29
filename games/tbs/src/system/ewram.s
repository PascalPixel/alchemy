	.section .sym_ewram,"aw",%nobits
.macro ram name, size=0
    .global \name
\name:
.if \size
    .space \size
.endif
.endm
	ram BupBuffer, 64
	ram GameFlagBytes, 512
	ram MainRoutineStateWork, 320
	ram RareItemStock, 252
	ram OverflowItem, 14
	ram PlayerActorId, 90
	ram BattleArenaSaveStamp, 28
	ram CharacterUnits, 2816
	ram SceneLocalState, 120
	ram InventorySnapshotWork, 140
	@ Slot ids, actor copies and their sprite state: ACTOR_SNAPSHOT.
	ram ActorSnapshotWork, 3836
	ram SleepActive, 4
	ram BupSlot, 4
	ram SerialSendSize, 4
	ram TitleBattleOptionEnabled, 4
	ram TitleSendOptionEnabled, 16
	ram SerialPeerPayloads, 96
	ram SerialSendSource, 16
	ram IoWriteQueueWork, 400
	ram SerialTransfer, 24
	ram SerialReceivedSize, 8
	ram SerialStateWork, 352
	ram LinkExchangeState, 4
	ram SerialBlockNumber, 4
	ram BattleRandomSeed, 4
	ram SerialReceiveDestination, 4
	ram SavedStack, 3152
	ram BgmRestoreDelay, 4
	ram SoundUnreadByte, 4
	ram BgmVolume, 4
	ram BgmTempoPitchStep, 4
	ram BgmVolumeStep, 4
	ram BgmFadeRequested, 12
	ram MusicPlayerLastSound, 16
	ram BgmTempoPitchTarget, 4
	ram BgmVolumeTarget, 4
	ram BgmTempoPitch, 4
	ram CurrentBgm, 4
	ram SoundCommandMaskWork, 16
	ram SoundInfoWork, 4016
	ram MPlayJumpTable, 144
	ram CgbChans, 256
	ram MPlayInfoSE5, 64
	ram MPlayInfoSE6, 64
	ram MPlayInfoJingle, 64
	ram MPlayInfoSE7, 64
	ram MPlayInfoBGM, 64
	ram MPlayInfoMenuSE, 64
	ram MPlayInfoSE4, 64
	ram MPlayMemAccArea, 16
	ram MPlayInfoActionSE, 64
	ram MPlayTrackJingle, 320
	ram MPlayTrackBGM, 800
	ram MPlayTrackMenuSE, 160
	ram MPlayTrackActionSE, 160
	ram MPlayTrackSE4, 160
	ram MPlayTrackSE5, 160
	ram MPlayTrackSE6, 160
	ram MPlayTrackSE7, 224
	.global WaitForFlashWriteWork
	.global CreditsScrollPosition
@ The credits borrow the four flash metatiles while flash is idle, each under a
@ name and type of their own.
WaitForFlashWriteWork:
CreditsScrollPosition:
	.space 4
	.global ProgramFlashSectorWork
	.global CreditsEndOfText
ProgramFlashSectorWork:
CreditsEndOfText:
	.space 4
	.global FlashWork
	.global CreditsLastLinePosition
FlashWork:
CreditsLastLinePosition:
	.space 4
	.global FlashNumRemainingBytes
	.global CreditsScrollObjects
FlashNumRemainingBytes:
CreditsScrollObjects:
	.space 4
	ram EraseFlashChipWork, 4
	ram EraseFlashSectorWork, 4
	ram FlashMaxTime, 4
	ram FlashReadRoutine, 4
	ram FlashTimerNum, 2
	ram FlashTimerCount, 2
	ram FlashTimeoutFlag, 4
	ram FlashTimerReg, 4
	ram FlashSavedIme, 13268
	ram OverlayArea, 32768
@ A layout's 64 KB of metatiles (fdTileConvertMapGrid) start here and run on
@ through ActorSpriteSlots and DecodeBuffer, so neither holds anything else
@ while a layout is loaded. Only code that loads the metatiles again afterwards
@ writes there: a battle; the Battle Arena, which leaves the partner's party in
@ ActorSpriteSlots for the link battle; the world map's still image, which
@ saves BG1's tiles to DecodeBuffer; and the debug sprite viewer. The tileset
@ animation reads only past DecodeBuffer, from MapGridAnimationTiles.
	.global MapGridMetatileBuffer
	.type MapGridMetatileBuffer, %object
	.size MapGridMetatileBuffer, 49152
MapGridMetatileBuffer:
	.space 32768
	ram ActorSpriteSlots, 16384
	.global DecodeBuffer
	.type DecodeBuffer, %object
	.size DecodeBuffer, 16384
DecodeBuffer:
	.space 16384
	.global MetatileTiles
	.type MetatileTiles, %object
	.size MetatileTiles, 32768
MetatileTiles:
	.space 32768
	.global MapGridAnimationTiles
	.type MapGridAnimationTiles, %object
	.size MapGridAnimationTiles, 16384
MapGridAnimationTiles:
	.space 16384
	.global MapGridShapes
	.type MapGridShapes, %object
	.size MapGridShapes, 16384
MapGridShapes:
	.space 16384
	ram EwramHeap, 32768
	ram BgTileBuffer
