	.include "games/tbs/include/edition.inc"
	.section .sym_iwram,"aw",%nobits
.macro ram name, size=0
    .global \name
\name:
.if \size
    .space \size
.endif
.endm
	.if IWRAM_LAYOUT_SHIFT
	.space 16
	.endif
	ram OamDepthLists, 1024
	ram FrameCount, 4
	ram SavedStackSize, 12
	ram VramCacheBlockOwners, 512
	ram EventsRunning, 16
	ram EventBuf, 160
	ram ScreenFadeFramesLeft, 4
	ram DebugTextEnabled, 12
	ram BgScrollWork, 24
	ram PerData, 4
	ram ScreenFadeStartLevel, 4
	ram CpuLoadTimer, 4
	ram ScanlinePitch, 4
	ram PerPushLatch, 4
	ram PerRepeatDirected, 4
	ram PerRepeatTimer, 4
	ram PerRepeat, 12
	ram VramCacheEntries, 384
	ram DecodeFillByte, 4
	ram PerPush, 4
	ram ScreenFadeFrames, 4
	ram PlayTimeTicks, 4
	ram SleepDisabled, 4
	ram CpuLoadPeak, 4
	ram ScreenFadeTargetLevel, 8
	ram SerialExchangeActive, 4
	ram RandWork, 4
	ram ResetRequested, 4
	ram DebugTextCursor, 4
	ram CameraUnreadWordA, 4
	ram MatrixStackDepth, 4
	ram SleepRequested, 4
	ram TickFrames, 4
	ram LastTickFrames, 4
	ram ScreenFadeToWhite, 12
	ram ProjectionWork, 20
	ram PerDataLast, 4
	ram ScreenFadeLayers, 4
	ram UserFunction, 4
	ram OamMatrixCount, 4
	ram PerDirection
	.if IWRAM_GAP_AFTER_KEYS_DIRECTION
	.space 12
	.else
	.space 4
	.endif
	ram IdleSleepEnabled, 4
	ram PerDataAtVBlank, 12
	ram OamCopyEnabled, 4
	ram CameraUnreadWordB, 4
	ram DebugPaused, 4
	ram IdleTicks, 4
	ram VBlankDone, 4
	ram MatrixStackTop, 8
	ram EventsInitialized
	.if IWRAM_GAP_AFTER_KEYS_DIRECTION
	.space 4
	.else
	.space 12
	.endif
	ram OamMatrices, 256
	ram TickCount, 4
	ram TickRenderPending, 12
	.global HeapSlots
	.type HeapSlots, %object
	.size HeapSlots, 256
HeapSlots:
	.space 12
	ram SpriteAnimations, 4
	ram SpritesWork, 4
	ram ActorsWork, 4
	ram ActorSystemStateWork, 4
	ram WorldMapAffineStateWork, 4
	ram MapGridState, 4
	ram BattleStateWork, 12
	ram BattleCameraWork, 12
	ram WindowStateWork, 4
	ram PartyStatusState, 4
	ram GlyphState, 4
	ram SelectionMenuStateWork, 4
	ram SelectionStateWork, 4
	ram OptionMenuState, 8
	ram MindReadStateWork, 20
	ram FieldStateWork, 4
	ram PaletteCycleStateWork, 4
	ram WeatherStateWork, 4
	ram FieldBlendStateWork, 4
	ram ScreenTransitionStateWork, 4
	ram PaletteFadeState, 8
	ram LineScroll, 8
	ram GroundMaskStateWork, 4
	ram BattleMessageStateWork, 8
	ram BattleEffectStateWork, 12
	ram BattleEntryTimer, 8
	ram BattleBackgroundStateWork, 28
	ram BupStateWork, 12
	ram EnemyUnits, 4
	ram MenuState, 4
	ram FieldEffectStateWork, 4
	ram BattleMenuStateWork, 4
	ram IconMenuStateWork, 4
	ram ColossoState, 24
	ram DebugMode, 4
	ram CpuLoadDisplayEnabled, 4
	ram SleepComboTicks, 4
	ram ScanlineAngle, 4
	ram LinkStatusWork, 12
	ram NumberBuffer, 8
	ram NumberBufferHexEnd, 2
	ram NumberBufferDecimalEnd
	.if IWRAM_LAYOUT_SHIFT
	.space 118
	.else
	.space 134
	.endif
	ram IwramHeap
