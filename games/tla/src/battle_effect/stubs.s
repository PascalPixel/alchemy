@ Battle effect dispatch, drawing and presentation setup.
	.include "games/tla/src/system/stub.inc"
	.global StubsBattleEffect
StubsBattleEffect:
	export_stub btEffectBuildBlitter
	export_stub btEffectRunByIdRange
	export_stub btEffectRunSummon
	export_stub btEffectRunFromTable
	export_stub btEffectRunElementPillar
	export_stub btEffectRunShatteringOpening
	export_stub btEffectRunElementBurst
	export_stub btEffectStartElementStreaks
	export_stub btEffectEndElementStreaks
	export_stub btEffectLoadBlitter
	export_stub btEffectRunFormChange
