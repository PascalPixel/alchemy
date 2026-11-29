@ Shops, inns and the cursors used by their screens.
	.include "games/tbs/src/system/stub.inc"
	.global StubsShop
StubsShop:
	export_stub mnShopOpenDebugShop
	export_stub mnShopRun
	export_stub mnSanctumRun
	export_stub mnInnCheckIn
	export_stub mnCursorAdvance
	export_stub mnCursorMoveTowardTarget
	export_stub mnCursorSet
	export_stub mnCursorSetPosImmediate
	export_stub mnQuantityBarFill
	export_stub mnShopSaveAndTintFieldPalette
	export_stub mnShopRestoreFieldPalette
	export_stub mnItemPickerRun
	export_stub mnSoundWaitForJingle
	export_stub mnInnPlaySleep
