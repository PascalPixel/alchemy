@ Shops, inns and the cursors used by their screens.
	.include "games/tla/src/system/stub.inc"
	.global StubsShop
StubsShop:
	export_stub mnShopOpenDebugShop
	export_stub mnShopRun
	export_stub mnSanctumRun
	export_stub mnInnCheckIn
	export_stub mnForgeRun
	export_stub mnInnQuoteRoomPrice
	export_stub mnCursorAdvance
	export_stub mnCursorMoveTowardTarget
	export_stub mnCursorSet
	export_stub mnCursorSetPosImmediate
	export_stub mnQuantityBarFill
	export_stub mnShopSaveAndTintFieldPalette
	export_stub mnShopRestoreFieldPalette
	export_stub mnItemPickerRunToDrop
	export_stub mnItemPickerRunToShow
	export_stub mnSoundWaitForJingle
	export_stub mnInnPlaySleep
	export_stub mnVRAMBlockLoadResource
	export_stub mnForgePartyHasMaterial
	export_stub mnForgeSetItem
	export_stub mnForgeGetItem
