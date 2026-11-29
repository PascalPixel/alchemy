@ The import table every overlay takes its stubs from: one stub for
@ each function of the main image a scene calls, under the name the scene
@ calls it by. An overlay's own table is this list cut down by the build to
@ the names its code calls and does not define, in this order: Camelot's
@ four divide functions, then the stub entries in the order of the main
@ image (each module's stubs.s, by module). NAME is the name of
@ the function TARGET reaches, so overlays call the main image's functions by
@ their own names. The exceptions are the divide functions, which overlays
@ call under the compiler's names and the Math names, and the few functions
@ whose calls in the maps differ from their prototypes
@ (games/tbs/include/field/script.h says how).
	.include "games/tbs/src/system/stub.inc"
@ divide functions in IWRAM
	stub __divsi3, syIWRAMSignedDivide
	stub __modsi3, syIWRAMSignedRemainder
	stub syMathDivideUnsigned, syIWRAMUnsignedDivide
	stub __udivsi3, syIWRAMUnsignedDivide
	stub syMathRemainderUnsigned, syIWRAMUnsignedRemainder
	stub __umodsi3, syIWRAMUnsignedRemainder
@ System library module (system/stubs.s)
	stub sySynch
	stub sySetEvent
	stub syCloseEvent
	stub syImportRandomNext, syRandomStub
	stub syAtan
	stub sySquartFX
	stub sySin
	stub syCos
	stub syVectorAddPolarOffset
	stub syIntFunction
	stub syHeapSlotAllocate
	stub syHeapSlotAllocateEWRAM
	stub syHeapSlotRelease
	stub syHeapAllocate
	stub syHeapAllocateEWRAM
	stub syHeapRelease
	stub syDecompressByteLZ
	stub syDecompressTaggedLZ
	stub syVRAMCacheFreeEntry
	stub syVRAMCacheReleaseVRAM
	stub syVRAMCacheLoad
	stub syVRAMCacheFindFreeEntry
	stub syOAMMatrixAllocateFromTransform
	stub syOAMAddSpriteAtDepth
	stub syWindowLoadGraphics
	stub syResourceGetTableEntry
	stub syResourceReservedNoOperation
	stub syScreenFadeToBlack
	stub syScreenFadeWait
	stub sySerialInit
	stub sySerialPollAndTransfer
	stub syIOWriteQueueStore16
	stub syIOWriteQueueStore32
	stub sySerialRemoveIRQHandlers
	stub sySoundLoadReverbCode
	stub sySerialStartSend
	stub sySerialStartReceive
	stub sySerialGetActiveTransfers
	stub sySetEventFlags
@ Field module (field/stubs.s)
	stub fdSpriteStartAnimation
	stub fdSpriteAddAnimation
	stub fdSpriteAnimationClear
	stub fdActorSelectAnimation
	stub fdActorSetAnimationSpeed
	stub fdActorStartScript
	stub fdActorCreate
	stub fdActorRelease
	stub fdActorStartCamera
	stub fdMapGridCenterOnFollowedPoint
	stub fdActorStartIdle
	stub fdActorWaitForScriptEnd
	stub fdActorSetMoveTarget
	stub fdActorWaitForMove
	stub fdWorldMapLoadDefaultMetatilesAndUpdateBlock
	stub fdMapGridPlayMapEdit
	stub fdMapGridCopyMetatileTilesIndicesRect
	stub fdTilesetAnimationResume
	stub fdTilesetAnimationPause
	stub fdBlendScriptResume
	stub fdBlendScriptSuspend
	stub fdMapGridGetTerrainHeight
	stub fdMapGridGetMetatileBehaviorAt
	stub fdMapGridCopyMetatileTilesMetatilesRect
	stub fdMapGridCopyMetatileAttributeRect
	stub fdMapGridCopyMetatileIndexRect
	stub fdWorldMapSetGridTile
	stub fdMapGridCheckCollision
	stub fdActorSetSpriteFlags
	stub fdActorSetBlendMode
	stub fdMapGridSetScreenShake
	stub fdMapGridWaitForShakeToSettle
	stub fdActorSystemSuspendProjectionAndShowSprites
	stub fdActorSystemResumeProjectionAndHideLayers
	stub fdActorRegisterSpriteMetadata
	stub fdWorldMapStartStillImage
	stub fdWorldMapLoadAreaGraphics
	stub fdActorSetSpriteColorMode
	stub fdSpriteSetAnimationColorModes
	stub fdMapGridSetShownLayers
	stub fdMapGridSetMetatileBehaviorAt
@ Window module (window/stubs.s)
	stub mnWindowCreate
	stub mnWindowClose
	stub mnMessageDecodeRawUnbounded
	stub mnMessageOpenWindow
	stub mnFieldMessageShow
	stub mnMessageAllTyped
	stub mnWindowSpritePrepareForRedraw
	stub mnWindowDrawDividerLine
	stub mnTextDrawMessage
	stub mnTextDrawMessageAsTiles
	stub mnTextDrawString
	stub mnTextDrawStringAtOffset
	stub mnTextDrawStringInWindow
	stub mnTextDrawNumber
	stub mnTextDrawNumberAtOffset
	stub mnTextDrawNumberInWindow
	stub mnPortraitOpenWindow
	stub mnMessageArgumentClearAll
	stub mnMessageArgumentPush
	stub mnMessageCloseFinishedWindows
	stub mnFileListSelectAction
	stub mnIconMenuChooseSendOption
	stub mnFieldMessageShowCentered
	stub mnArrowCreate
	stub mnArrowSetPos
	stub mnArrowRelease
	stub mnIconDrawItem
	stub mnWindowSpriteRedrawSavedRect
	stub mnWindowSpriteClearList
	stub mnWindowSetTilemapEntry
	stub mnSaveToChosenFile
	stub mnSaveChooseAndLoadFile
	stub mnSaveCopyFile
	stub mnSaveEraseSelectedFile
	stub mnSaveWriteLinkTallies
	stub mnSaveScanFileSummaries
	stub mnNameEntryEditMemberName
	stub mnDebugBrowserIcons
	stub mnDebugBrowserPortraits
	stub mnWindowColorApply
	stub mnYesNoMenuRun
	stub mnSelectCoinsOrMedals
	stub mnColossoMenuChoose
	stub mnPointingHandLoadIntoFreeSlot
	stub mnGraphicsExpandVRAMTilesByColorTable
	stub mnAnimateSelectionToEntry
	stub mnSaveCountFilesExcludingSent
	stub mnPageArrowsDraw
@ Game module (game/stubs.s)
	stub gmDjinnGetRecoveryTable
	stub gmUnitGet
	stub gmUnitCalculate
	stub gmItemGetDirect
	stub gmInventoryAddItem
	stub gmPartyInventoryAdd
	stub gmInventoryFind
	stub gmPartyInventoryFindMember
	stub gmPartyInventoryRemove
	stub gmInventoryEquip
	stub gmAbilityGetDirect
	stub gmMainRoutineStateInitDefaults
	stub gmFlagGet
	stub gmFlagSet
	stub syImportGameFlagSet, gmFlagSetStub
	stub gmFlagClear
	stub gmFlagGetByte
	stub gmFlagSetByte
	stub gmUnitAddHp
	stub gmUnitAddPp
	stub gmUnitRecalculateGauges
	stub gmPartyCountMembers
	stub gmPartyAddMember
	stub gmPartyListMembers
	stub gmPartyRemoveMember
	stub gmDjinnGive
	stub gmDjinnSet
	stub gmDjinnRecoveryAddStandby
	stub gmDjinnTransfer
	stub gmUnitLevelUpTo
	stub gmPartyAdjustCoins
	stub gmItemAdjustRareItemStock
	stub gmInventoryCount
	stub gmPartyInventoryHasSpace
	stub gmPartyRestoreHpPp
	stub gmPartyRestorePpInLighthouse
	stub gmPartyStartChildhood
	stub gmPartyEndChildhood
	stub gmInventoryDiscard
	stub gmPartyGetAverageLevel
	stub gmPartyInventoryCountItem
	stub gmPartyInventoryDiscard
	stub gmBuildStampGetTime
	stub gmPartyInventoryCountFreeSlots
	stub gmInventorySnapshotSave
	stub gmInventorySnapshotRestore
@ Field engine module (field/engine_stubs.s)
	stub fdScriptWait
	stub fdScriptStart
	stub fdScriptEnd
	stub fdScriptAppendActorPlacements
	stub fdAssignViewFlags
	stub fdScriptSetCues
	stub fdScriptAddPartyMember
	stub fdScriptAddPartyMemberPair
	stub fdPartyRemoveMemberRestored
	stub fdPartyInventoryGiveItem
	stub fdScriptAskYesNoWithActorAnimation
	stub fdPartyLearnAbility
	stub fdActorGetById
	stub fdActorReleaseById
	stub fdActorSetSpeedParams
	stub fdActorSetMovementTypeById
	stub fdActorWaitForScriptEndById
	stub fdActorStop
	stub fdActorSetMovementTypeAndWaitById
	stub fdActorSetDestinationById
	stub fdActorMoveToAndWaitById
	stub fdActorWalkToById
	stub fdActorWalkToAndWaitById
	stub fdActorCenterOnColumn
	stub fdActorSetDestinationOffsetById
	stub fdActorWaitForMoveById
	stub syImportActorSetPos, fdActorSetHorizontalPosWithTerrainStub
	stub syImportActorSetAnimation, fdActorSetAnimationByIdStub
	stub fdActorSetAnimationSpeedById
	stub fdActorSetAnimationAndWait
	stub fdActorWaitForAnimationChange
	stub fdActorJump
	stub fdActorStartRepeatedMotion
	stub fdActorRunRepeatedMotion
	stub fdActorJumpDownLedge
	stub fdActorFaceActorById
	stub fdActorTurnToFaceEachOther
	stub fdActorConfigureSpriteColor
	stub fdActorSetSpriteColor
	stub fdActorWatchAndStartScript
	stub fdScriptSetMessageId
	stub fdMessageShowAtActor
	stub fdScriptShowMessageAndWait
	stub fdScriptShowMessageThenWait
	stub fdScriptAskYesNoAndShowResponse
	stub fdActorFaceDirectionById
	stub syImportScriptShowTwoMessagesAndWait, fdScriptShowTwoMessagesAndWaitStub
	stub fdMessageSetVoiceFromActor
	stub fdActorSetSpritePriority
	stub fdActorShowEmoteById
	stub fdEffectSetAttached
	stub fdActorCopyGraphics
	stub fdCameraFollowActor
	stub fdCameraSetSpeedParams
	stub fdCameraMoveWithinMapBounds
	stub fdCameraWaitForArrival
	stub fdCameraMoveToActorById
	stub fdCameraGetActor
	stub fdMapGridSetCameraBounds
	stub fdScriptSetDestination
	stub syImportScriptSetExitRequest, fdScriptSetExitRequestStub
	stub fdRequestBattleFromEncounterTable
	stub fdRequestDjinnBattle
	stub fdScriptSetAfterBattleDestination
	stub fdScriptSetDefeatDestination
	stub fdScriptLeaveFor
	stub fdTryJumpForward
	stub fdClimbDown
	stub fdClimbUp
	stub fdLeaderStopMoving
	stub fdWeatherStartRain
	stub fdWeatherStartLightning
	stub fdWeatherStopLightning
	stub fdWeatherLastLightning
	stub fdWeatherResumeLightning
	stub fdWeatherStartLightningFlash
	stub fdEffectInitSparkles
	stub fdScreenTransitionStartHeldWindow
	stub fdPaletteFadeSetTarget
	stub fdPaletteFadeSetSource
	stub fdPaletteFadeStartInterpolation
	stub fdScriptStartScreenTransition
	stub fdScriptFinishScreenTransition
	stub fdScriptWaitTransitionTicks
	stub scLineScrollInitWave
	stub fdLineScrollStop
	stub fdChestOpenAndShowItem
	stub fdItemDisplayShowPicture
	stub fdItemDisplayShowItem
	stub fdTreasureSpotSetActorPos
	stub fdTreasureSpotMoveLeaderAway
	stub fdWorldMapFreeze
	stub fdWorldMapUnfreeze
	stub fdActorLookup
	stub fdEffectStartGroundMask
	stub fdPsynergyRunHandler
	stub fdPsynergyLoadResources
	stub fdPsynergySetupActorPair
	stub fdPsynergyStopCasterUpdate
	stub fdPsynergyEnd
	stub fdPsynergyStartCast
	stub fdEndBusyAndReveal
	stub fdPsynergyStartMindReadWave
	stub fdPsynergyStopMindReadWave
	stub fdPsynergyRestoreMindReadPalette
	stub fdSpriteShareVRAMCacheEntry
	stub fdPartyAddPp
	stub fdYesNoAsk
	stub gmPlayMusic
	stub fdDjinnJoinParty
	stub fdParticleHasPendingTarget
	stub fdParticleSetAnimation
	stub fdParticleSetCallback
	stub fdParticleInit
	stub fdEffectClearOwnedSlot
	stub fdCameraWorldToScreen
	stub fdPartyClearUnusableShortcuts
	stub fdEffectInitSlots
	stub fdEffectReleaseSlots
	stub fdActorLaunchFromLeader
	stub fdActorWalkByById
	stub fdActorWalkByAndWaitById
	stub fdActorWatchAndSetScript
	stub fdPsynergyHaltActor
	stub fdActorSnapshot
	stub fdActorRestore
	stub fdWorldMapStartZoom
	stub fdScriptWaitForZoomTransition
	stub fdActorSetMovementType
	stub fdQueueMusic
	stub fdPlayQueuedMusic
@ Menu module (menu/stubs.s)
	stub mnPartyMemberChooserOpen
	stub mnDjinnMenuRun
	stub mnItemMenuDrawItemDetails
@ Shop module (shop/stubs.s)
	stub mnShopOpenDebugShop
	stub mnShopRun
	stub mnSanctumRun
	stub mnInnCheckIn
	stub mnShopSaveAndTintFieldPalette
	stub mnShopRestoreFieldPalette
	stub mnItemPickerRun
	stub mnSoundWaitForJingle
	stub mnInnPlaySleep
@ Battle module (battle/stubs.s)
	stub btDjinnRecoveryCountDownTwenty
	stub btDebugParamSetLoad
@ Credits module (menu/credits_stubs.s)
	stub syImportCreditsRun, mnCreditsRunStub
@ Title module (menu/title_stubs.s)
	stub mnTitleShowTitleScreen
	stub mnTitleShowPublisherLogo
	stub syImportTitleShowCamelotLogo, mnTitleShowCamelotLogoStub
@ Sound module (sound/stubs.s)
	stub sySoundPlay
	stub sySoundSetBGMTempo
	stub sySoundGetBGMRestoreDelay
	stub sySoundWaitForBGMRestore
