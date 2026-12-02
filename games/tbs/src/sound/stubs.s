@ Audio mixing, playback commands and music-player updates.
	.include "games/tbs/src/system/stub.inc"
	.global StubsSound
StubsSound:
	export_stub m4aSoundMain
	export_stub slSoundInit
	export_stub slSoundPlay
	export_stub slSoundUpdateBGMRamps
	export_stub slSoundSetBGMTempo
	unnamed_stub slSoundSetBGMPitch
	unnamed_stub slSoundSetBGMTempoPitchTarget
	unnamed_stub slSoundSetBGMVolume
	unnamed_stub slSoundSetBGMVolumeTarget
	export_stub slSoundGetBGMRestoreDelay
	unnamed_stub slSoundTestRun
	unnamed_stub slSoundStopAllMusicPlayers
	unnamed_stub slSoundResumeAllMusicPlayers
	unnamed_stub slSoundUpdateCommandMask
	export_stub slSoundGetCurrentBGM
	export_stub slSoundWaitForBGMRestore
