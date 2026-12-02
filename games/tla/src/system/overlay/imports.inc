@ The import table every overlay takes its stubs from: one stub for
@ each function of the main image a scene calls, under the name the scene
@ calls it by. An overlay's own table is this list cut down by the build to
@ the names its code calls and does not define, in this order, which is the
@ order Camelot's tables kept: the main image's stub tables in turn
@ (system, field, window, game, field engine, menu, shop, battle, battle
@ effect, credits, title, the Lucky games, sound), with the IWRAM functions
@ and the rest placed among them.
	.include "games/tla/src/system/stub.inc"
	stub __divsi3, slIWRAMSignedDivide
	stub __modsi3, slIWRAMSignedRemainder
	stub __udivsi3, slIWRAMUnsignedDivide
	stub __umodsi3, slIWRAMUnsignedRemainder
	stub slSynch
	stub slSetEvent
	stub slCloseEvent
	stub slSuspendEvent
	stub slResumeEvent
	stub slRandom
	stub slAtan
	stub slSin
	stub slCos
	stub slVectorAddPolarOffset
	stub slIntFunction
	stub slHeapSlotAllocateEWRAM
	stub slHeapSlotAllocate
	stub slHeapSlotRelease
	stub scMagmaRockInsideDecompressTaggedLZ, slDecompressTaggedLZStub
	stub slImportDecompressTaggedLZ, slDecompressTaggedLZStub
	stub slHeapAllocate
	stub slHeapAllocateEWRAM
	stub slHeapRelease
	stub slDecompressByteLZ
	stub slDecompressTaggedLZ
	stub slVRAMCacheReleaseVRAM
	stub slVRAMCacheFreeEntry
	stub slVRAMCacheLoad
	stub slVRAMCacheFindFreeEntry
	stub slPrintClear
	stub slOAMMatrixAllocateFromTransform
	stub slOAMAddSpriteAtDepth, slOAMAddSpriteAtDepthClampedStub
	stub slOAMAddSpriteAtDepthClamped
	stub slWindowLoadGraphics
	stub slConvert3Dto2D
	stub slResourceGetTableEntry
	stub slScreenFadeToWhite
	stub slResourceReservedNoOperation
	stub slIOWriteQueueStore16
	stub slScreenFadeFromWhite
	stub slScreenFadeToBlack
	stub slSerialInit
	stub slSerialRemoveIRQHandlers
	stub slScreenFadeWait
	stub slSoundLoadReverbCode
	stub slSerialStartSend
	stub slSerialStartReceive
	stub slSerialGetActiveTransfers
	stub slSetEventFlags
	stub gmUnitGet
	stub slGameFlagGet
	stub slGameFlagSet
	stub slGameFlagClear
	stub mnWindowSystemInitField
	stub slFindEvent
	stub fdSpriteSetAnimationTimers
	stub slImportActorSelectAnimation, fdActorSelectAnimationStub
	stub slGameFlagGetByte
	stub slImportActorStartScript, fdActorStartScriptStub
	stub slGameFlagSetByte
	stub fdSpriteAnimationClear
	stub fdSpriteStartAnimation
	stub fdSpriteAddAnimation
	stub fdActorSelectAnimation
	stub fdActorSetAnimationSpeed
	stub scTundariaTowerStartEffectScript, fdActorStartScriptStub
	stub fdActorStartScript
	stub fdActorStartMovementModeScript
	stub slImportActorCreate, fdActorCreateStub
	stub fdActorRelease
	stub fdWorldMapUpdateCurrentTileBlock
	stub fdActorSetPosAndResetMotion
	stub fdMapGridCenterOnFollowedPoint
	stub fdActorStartIdle
	stub fdActorSetMoveTarget
	stub fdActorWaitForMove
	stub fdMapGridPlayMapEdit
	stub fdMapGridCopyMetatileTilesIndicesRect
	stub fdWorldMapSetWindowMetatileTile
	stub fdTilesetAnimationResume
	stub fdTilesetAnimationPause
	stub fdBlendScriptResume
	stub fdWorldMapSetWindowMetatileTileAndDraw
	stub fdBlendScriptSuspend
	stub fdBlendScriptStart
	stub fdMapGetTerrainHeight, fdMapGridGetTerrainHeightStub
	stub fdMapGridGetMetatileBehaviorAt
	stub fdMapGridGetTerrainKindOrBumpAt
	stub fdMapCopyMetatilesRect
	stub fdMapCopyMetatileAttributeRect
	stub fdMapGridCopyDrawnPicturesRect
	stub fdMapGridCheckCollision
	stub fdMapCopyRawMetatilesRect
	stub fdActorSetSpriteFlags
	stub fdActorSetFirstSpriteAnimation
	stub fdActorSetBlendMode
	stub fdActorSystemSuspendProjectionAndShowSprites
	stub fdActorSystemResumeProjectionAndHideLayers
	stub mnWindowCreate
	stub fdMapGridSetScreenShake
	stub fdMapGridSetShownLayers
	stub fdMapGridWaitForShakeToSettle
	stub fdMapGridSetMetatileBehaviorAt
	stub fdSpriteSetAnimationColorModes
	stub fdActorSetSpriteColorMode
	stub fdWorldMapIsWalkable
	stub fdWorldMapGetBlockMetatileBehavior
	stub fdTilesetAnimationSuspendAll
	stub fdMapLoadMetatilesAndShapes
	stub fdActorSetSpritePriorityDirect
	stub fdWorldMapGetCollision
	stub fdTilesetAnimationResumeAll
	stub slImportMapGridSetMetatileHeight, fdMapGridSetMetatileHeightStub
	stub fdSpriteSetAnimationSpeed
	stub fdMapGridGetTerrainKind
	stub fdActorHasArrived
	stub slImportFieldCheckSpheresOverlap, fdCheckSpheresOverlapStub
	stub fdActorSetItemIcon
	stub mnWindowClose
	stub fdCheckSpheresOverlap
	stub mnMessageDecodeRawUnbounded
	stub mnMessageOpenWindow
	stub fdMapGridSetMetatileHeight
	stub fdMapGridGetMetatileHeight
	stub fdMapCopyPalette
	stub mnFieldMessageShow
	stub mnMessageAllTyped
	stub mnWindowSpritePrepareForRedraw
	stub mnWindowDrawDividerLine
	stub mnTextDrawNumber
	stub mnTextDrawMessage
	stub mnMessageArgumentClearAll
	stub mnTextDrawMessageAsTiles
	stub mnTextDrawStringAtOffset
	stub mnTextDrawStringInWindow
	stub mnTextDrawNumberAtOffset
	stub mnWindowSpriteCreate
	stub mnTextDrawNumberInWindow
	stub mnPortraitOpenWindow
	stub mnMessageArgumentPush
	stub mnWindowCloseMatchingId, mnPortraitCloseWindowStub
	stub mnTextGetMessageSize
	stub mnSaveWriteLinkTallies
	stub gmPartyInventoryDiscard
	stub mnMessageCloseFinishedWindows
	stub mnFileListSelectAction
	stub mnIconMenuChooseSendOption
	stub mnFieldMessageShowCentered
	stub mnWindowSpriteRedrawSavedRect
	stub mnIconDrawItem
	stub mnWindowSetTilemapEntry
	stub mnWindowSpriteClearList
	stub mnSaveToChosenFile
	stub mnSaveChooseAndLoadFile
	stub mnSaveCopyFile
	stub mnSaveEraseSelectedFile
	stub mnSaveScanFileSummaries
	stub mnNameEntryEditMemberName
	stub mnDebugBrowserIcons
	stub mnPointingHandLoadIntoSlot
	stub mnDebugBrowserPortraits
	stub mnNameCaretLoadIntoSlot
	stub mnWindowColorApply
	stub mnSummonShowLearnedMessage
	stub mnYesNoMenuRun
	stub gmPartySetLeaderJenna
	stub gmPartySetLeaderFelix
	stub mnSelectCoinsOrMedals
	stub mnAnimateSelectionToEntry
	stub mnGraphicsExpandVRAMTilesByColorTable
	stub mnGlyphDrawToTiles
	stub mnGlyphAddBlankSprite
	stub gmDjinnGetRecoveryTable
	stub gmUnitCalculate
	stub gmItemGetDefinition
	stub gmInventoryGetQuantity
	stub gmPartyInventoryFindMember
	stub gmInventoryAddItem
	stub gmPartyInventoryAdd
	stub gmPartyInventoryRemove
	stub gmMainRoutineStateInitDefaults
	stub gmInventoryEquip
	stub gmInventoryDiscard
	stub gmInventoryBreak
	stub gmUnitAddHp
	stub gmUnitAddPp
	stub gmUnitRefreshPsynergy
	stub gmInventoryCountItem
	stub gmPartyCountMembers
	stub gmPartyListMembers
	stub gmPartyAddMember
	stub gmPartyRemoveMember
	stub gmDjinnGive
	stub gmDjinnRecoveryAddStandby
	stub gmUnitGetExperienceForLevel
	stub gmDjinnSet
	stub gmDataTransferApply
	stub gmUnitLevelUpTo
	stub gmPartyAdjustCoins
	stub gmItemAdjustRareItemStock
	stub gmPartyRestoreHpPp
	stub gmPartyFindOwnerWithAction
	stub gmPartyInventoryHasSpace
	stub gmPartyAddIsaacsParty
	stub gmInventorySnapshotSave
	stub gmPartyGivePiersDjinn
	stub gmDjinnGiveToParty
	stub gmPartyDrainPp
	stub gmPartyGetAverageLevel
	stub gmPartyInventoryCountItem
	stub gmPartyInventoryCountFreeSlots
	stub gmUnitUpdateClass
	stub gmFlagRefreshLureCap
	stub gmBuildStampGetTime
	stub gmPartyGetPpRatio
	stub gmPartyInventoryFindRoom
	stub gmSummonLearn
	stub gmInventorySnapshotRestore
	stub scFieldScriptWait, fdScriptWaitStub
	stub gmInventoryClearSlot
	stub gmDataTransferGiveDefaultDjinn
	stub gmClearDataApply
	stub fdScriptWait
	stub fdScriptStart
	stub scProxEndScript, fdScriptEndStub
	stub scMagmaRockEndScript, fdScriptEndStub
	stub fdScriptEnd
	stub fdPartyInventoryGiveItem
	stub fdScriptAddPartyMember
	stub fdPartyRemoveMemberRestored
	stub fdScriptAskYesNoWithActorAnimation
	stub fdPartyLearnAbility
	stub fdScriptPickUpItem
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
	stub fdActorSetHorizontalPosWithTerrain
	stub fdActorSetHorizontalPosAndAngleWithTerrain
	stub fdActorPlaceOnActor
	stub fdActorSetAnimationById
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
	stub fdScriptSetMessageId
	stub fdMessageShowAtActor
	stub fdScriptShowMessageThenWait
	stub fdScriptShowMessageAndWait
	stub fdScriptAskYesNoAndShowResponse
	stub fdActorFaceDirectionById
	stub fdActorFaceDirectionAndRefreshById
	stub fdScriptShowTwoMessagesAndWait
	stub fdActorSetSpritePriority
	stub fdActorDisableById
	stub fdActorShowEmoteById
	stub slImportScriptSetDestination, fdScriptSetDestinationStub
	stub fdEffectSetAttached
	stub fdActorCopyGraphics
	stub fdCameraFollowActor
	stub fdCameraSetSpeedParams
	stub fdCameraMoveWithinMapBounds
	stub fdCameraWaitForArrival
	stub fdMapGridSetCameraBounds
	stub fdCameraMoveToActorById
	stub fdCameraMoveToActor
	stub fdCameraGetActor
	stub fdScriptSetExitRequest
	stub fdScriptSetDestination
	stub slImportScriptSetExitRequest, fdScriptSetExitRequestStub
	stub fdRequestBattleFromEncounterTable
	stub fdRisingParticlesStart
	stub scIzumoSetExitRequest, fdScriptSetExitRequestStub
	stub fdRequestDjinnBattle
	stub fdScriptSetAfterBattleDestination
	stub fdScriptLeaveFor
	stub slImportLeaderStopMoving, fdLeaderStopMovingStub
	stub fdScriptSetDefeatDestination
	stub fdFindNearbyTalkTarget
	stub fdFindNearbyPsynergyTarget
	stub fdTalkToActor
	stub fdTryJumpForward
	stub fdClimbDown
	stub fdLeaderStopMoving
	stub fdScreenTransitionStart
	stub fdPaletteFadeSetTarget
	stub fdPaletteFadeSetSource
	stub fdPaletteFadeStartInterpolation
	stub fdScriptStartScreenTransition
	stub fdScriptFinishScreenTransition
	stub fdScriptWaitTransitionTicks
	stub mnCreditsRun
	stub fdActorSetWideSprite
	stub fdItemDisplayShowItem
	stub fdActorReturnHome
	stub fdWorldMapFreeze
	stub fdTreasureSpotSetActorPos
	stub fdLineScrollInitWave
	stub fdItemDisplayShowPicture
	stub mnTitleShowTitleScreen
	stub fdActorLookup
	stub fdEffectStartBlankOverlay
	stub fdWorldMapReloadPendingAreaGraphics
	stub mnTitleShowPublisherLogo
	stub mnTitleShowCamelotLogo
	stub mnTitleIntroRun
	stub fdPsynergyFadeFromCastColor
	stub fdPsynergyRunHandler
	stub fdScriptEndAllLastingPsynergy
	stub fdPsynergyLoadResources
	stub slImportFieldPsynergySetupActorPair, fdPsynergySetupActorPairStub
	stub fdPsynergySetupActorPair
	stub slImportBattleEffectStopMainActor, fdBattleEffectStopMainActorStub
	stub fdBattleEffectStopMainActor
	stub fdPsynergyEnd
	stub fdPsynergyStartCast
	stub fdScriptEndLastingPsynergy
	stub fdSummonTabletPlayRunes
	stub fdSpriteShareVRAMCacheEntry
	stub fdSpeakerGetVoice
	stub fdPartyAddPp
	stub fdPartyAddHp
	stub fdYesNoAsk
	stub fdPsynergyStartMindReadWave
	stub fdEffectSpawnMoveHand
	stub fdPsynergyStopMindReadWave
	stub fdPsynergyGreyMindReadPalette
	stub fdEffectGrowHandAndWait
	stub gmPlayMusic
	stub fdChooseMusic
	stub fdPsynergyRestoreMindReadPalette
	stub fdEffectBurstHand
	stub fdDjinnJoinParty
	stub fdCameraWorldToScreen
	stub slImportHangingVinePlace, fdHangingVinePlaceStub
	stub fdPartyClearUnusableShortcuts
	stub fdActorLaunchFromLeader
	stub fdActorWalkByById
	stub fdActorWalkByAndWaitById
	stub fdActorWatchAndSetScript
	stub fdActorGetSpriteById
	stub fdWorldMapStartZoom
	stub scProxInitRockSprite, fdEffectSpriteInitStub
	stub scDehkanPlateauInitRopes, fdRopeInitStub
	stub scIdejimaCountAnswer, fdScriptCountAnswerStub
	stub fdActorTableSnapshot
	stub fdActorSpawn
	stub fdActorSetMovementType
	stub fdScriptWaitForZoomTransition
	stub fdQueueMusic
	stub fdScriptNoOperation
	stub fdWorldMapPlacesGetTable
	stub fdRopeInit
	stub fdRopeTie
	stub fdRopeCoil
	stub scGabombaStatueCoilRope, fdRopeCoilStub
	stub fdRopeLash
	stub fdTightropeInit
	stub fdTightropePlace
	stub fdRopePlace
	stub fdRopeGetState
	stub scMagmaRockPlaceTightrope, fdTightropePlaceStub
	stub fdFlagBlockPlaceAllMarkingEdges
	stub fdFlagBlockPlaceAll
	stub scGabombaStatuePlaceRope, fdRopePlaceStub
	stub scMagmaRockPlaceRope, fdRopePlaceStub
	stub fdFlagBlockApplyFlags
	stub fdActorGetMetatileIndex
	stub fdActorPlaceBlocks
	stub fdActorLiftTargetBlock
	stub fdActorPlaceMovedBlock
	stub fdMapShapeFindOrAdd
	stub fdActorFindAtMetatile
	stub scJupiterLighthouseInitSparkSprite, fdEffectSpriteInitStub
	stub fdLeaderCanPushObjectAhead
	stub scEasternAlhafraPushObjectAhead, fdLeaderPushObjectAheadStub
	stub scJupiterLighthouseDrawSparkSprite, fdEffectSpriteDrawStub
	stub fdLeaderPushObjectAhead
	stub fdLeaderFindActorAhead
	stub fdTileCopiesCopyTouchedMetatiles
	stub fdPartyGetLeaderActor
	stub fdHangingVinePlace
	stub fdActorFallOverById
	stub scMagmaRockInsideInitRockSprite, fdEffectSpriteInitStub
	stub scTaopoSwampShowMessage, fdScriptShowMessageAndOfferScoopStub
	stub scGabombaStatueChamberCountAnswer, fdScriptCountAnswerStub
	stub fdExitPrepareActorAnimation
	stub mnItemMenuDrawItemDetails
	stub fdActorAppearInSparks
	stub fdActorSetSpriteRotationById
	stub scKibomboCountAnswer, fdScriptCountAnswerStub
	stub fdActorFallOverWithAnimationById
	stub scTrialRoadCopyTouchedMetatiles, fdCycloneCopyTouchedMetatilesStub
	stub scMadraRoomsCountAnswer, fdScriptCountAnswerStub
	stub scEasternAlhafraInitRockSprite, fdEffectSpriteInitStub
	stub fdEffectSpriteInit
	stub fdExitStartStairsUp
	stub slImportEffectSpriteDraw, fdEffectSpriteDrawStub
	stub fdEffectSpriteDrawAtWorldPos
	stub fdEffectSpriteDraw
	stub fdBattleEffectStepVector3
	stub fdActorGetSpritePriority
	stub slImportMadPlantLeapAtLeader, fdMadPlantLeapAtLeaderStub
	stub mnEndingImageStart
	stub fdActorPlaySoundInView
	stub fdMapGridGetMetatileAttributesAt
	stub fdActorGetSpriteDepth
	stub fdStartColorTransition
	stub fdStartPaletteTransition
	stub mnEndingImageShow
	stub fdBattleEffectStartArcEffect
	stub fdBattleEffectEndArcEffect
	stub mnEndingImageSetTargetRow
	stub fdBattleEffectWaitForArcGroups
	stub mnEndingImageWaitForScroll
	stub mnEndingImageLowerTopStrip
	stub fdBattleEffectSetObjectUpdateMode
	stub fdMapGridGetMetatileBehavior
	stub fdActorShowItemIconById
	stub fdTeleportPlayWhirl
	stub fdTeleportPlaySparks
	stub fdWeatherStartRain
	stub fdMapGridSetMetatileBehavior
	stub fdPaletteFadePackTarget
	stub scSceneCueFindActiveRecord, fdFindCueStub
	stub scEasternAlhafraShipCountAnswer, fdScriptCountAnswerStub
	stub fdActorWatchActor
	stub fdMapGridSetMetatileAttributesAt
@ A second row for mnCreditsRunStub: the staff credits overlay's table keeps
@ its stub at this place, after the field's.
	stub scStaffCreditRunCredits, mnCreditsRunStub
	stub mnDjinnMenuRun
	stub fdActorTakeLeaderLayer
	stub fdActorDescendInWhirlwind
	stub fdActorAppearInWhirlwind
	stub fdTightropeRelease
	stub fdMapGridSetMetatileAttributeBitsAt
	stub fdMapGridClearAttributeBBitsAt
	stub fdTeleportPlaySparksAndFade
	stub scAlhafraManorCountAnswer, fdScriptCountAnswerStub
	stub fdFadeOverlayFillTiles
	stub fdCycloneCopyTouchedMetatiles
	stub slImportDebugMadPlantLeap, fdMadPlantLeapAtLeaderStub
	stub fdTightropeSettle
	stub fdEffectSpriteInitWithFadeOverlay
	stub fdEffectSpriteDrawAtWorldXYZ
	stub fdActorResetTargetsAndVelocity
	stub mnShopRun
	stub fdActorCycleSpriteColors
	stub fdEffectSpriteInitWithFadeOverlayBlended
	stub mnSanctumRun
	stub fdWorldMapSetReturnLeavingScene
	stub fdMadPlantLeapAtLeader
	stub mnStatusScreenRun
	stub mnCursorAdvance
	stub mnInnCheckIn
	stub mnForgeRun
	stub btDjinnRecoverAll
	stub btDebugParamSetLoad
	stub mnCursorSet
	stub mnSoundWaitForJingle
	stub mnItemPickerRunToDrop
	stub mnInnQuoteRoomPrice
	stub mnItemPickerRunToShow
	stub mnForgeSetItem
	stub mnForgeGetItem
	stub mnCursorSetPosImmediate
	stub mnInnPlaySleep
	stub slSoundPlay
	stub slSoundWaitForBGMRestore
	stub slSoundFlagTest
