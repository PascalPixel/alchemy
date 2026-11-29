@ The title, the introduction and the publisher's and Camelot's logos.
	.include "games/tla/src/system/stub.inc"
	.global StubsTitle
StubsTitle:
	export_stub mnTitleShowTitleScreen
	export_stub mnTitleAfterIntroNoOperation
	export_stub mnTitleBeforeLogosNoOperation
	export_stub mnTitleShowPublisherLogo
	export_stub mnTitleShowCamelotLogo
	export_stub mnTitleIntroRun
