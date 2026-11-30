	.section .sym_iwram_slots,"aw",%nobits
.macro ram name, size=0
    .global \name
\name:
.if \size
    .space \size
.endif
.endm
	ram HeapSlotsWork, 112
	.section .sym_iwram,"aw",%nobits
	.space 96
	ram FrameCount, 8
	ram EventsRunning, 4
	ram ScreenFadeFramesLeft, 4
	ram DebugTextEnabled, 16
	ram BgScrollWork, 24
	ram SoundVBlankStateWork, 4
	ram ScreenFadeStartLevel, 4
	ram CpuLoadTimer, 4
	ram ScanlinePitch, 12
	ram PerWork, 36
	ram DecodeFillByte, 4
	ram ScreenFadeFrames, 4
	ram PlayTimeTicks, 4
	ram SleepDisabled, 4
	ram CpuLoadPeak, 12
	ram OamDepthMasks, 32
	ram ScreenFadeTargetLevel, 8
	ram SerialExchangeActive, 4
	ram RandWork, 4
	ram ResetRequested, 4
	ram DebugTextCursor, 8
	ram MatrixStackDepth, 4
	ram SleepRequested, 4
	ram TickFrames, 4
	ram LastTickFrames, 4
	ram ScreenFadeToWhite, 4
	ram ProjectionWork, 16
	ram Data030011f0, 4
	ram ScreenFadeLayers, 4
	ram UserFunction, 4
	ram OamMatrixCount, 4
	ram IdleSleepEnabled, 12
	ram OamCopyEnabled, 8
	ram DebugPaused, 4
	ram IdleTicks, 4
	ram VBlankDone, 4
	ram MatrixStackTop, 8
	ram EventsInitialized, 4
	ram TickCount, 4
	ram TickRenderPending, 8
	ram DebugMode, 4
	ram CpuLoadDisplayEnabled, 8
	ram ScanlineAngle, 4
	ram OamUsageWork, 4
	ram LinkStatusWork, 4
	ram NumberTextBuffer, 8
	ram NumberTextHexEnd, 2
	ram NumberTextDecimalEnd, 166
	ram IwramHeap
