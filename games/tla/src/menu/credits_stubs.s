@ The credits' entry point.
	.include "games/tla/src/system/stub.inc"
	.global StubsCredits
StubsCredits:
	export_stub mnCreditsRun
	export_stub mnEndingImageStart
	export_stub mnEndingImageShow
	export_stub mnEndingImageSetTargetRow
	export_stub mnEndingImageWaitForScroll
	export_stub mnEndingImageLowerTopStrip
