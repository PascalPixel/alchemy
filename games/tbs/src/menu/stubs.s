@ Party menus and their interactive selection screens.
	.include "games/tbs/src/system/stub.inc"
	.global StubsMenu
StubsMenu:
	export_stub mnItemMenuRun
	export_stub mnPsynergyMenuRun
	export_stub mnStatusScreenRun
	export_stub mnPartyMemberChooserOpen
	unnamed_stub mnIconCreateHandCursor
	export_stub mnCreatePartyFigures
	export_stub mnReleasePartyFigures
	export_stub mnIconShow
	export_stub mnDjinnMenuRun
	export_stub mnItemMenuDrawItemDetails
