@ The title, the introduction and the publisher's and Camelot's logos.
	.include "games/tbs/src/system/stub.inc"
	.global StubsTitle
StubsTitle:
	export_stub mnTitleShowTitleScreen
	unnamed_stub mnTitleAfterIntroNoOperation
	unnamed_stub mnTitleBeforeLogosNoOperation
	export_stub mnTitleShowPublisherLogo
	export_stub mnTitleShowCamelotLogo
