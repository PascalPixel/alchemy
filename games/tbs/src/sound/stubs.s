@ Audio mixing, playback commands and music-player updates.
	.include "games/tbs/src/system/stub.inc"
	.global StubsSound
StubsSound:
	export_stub m4aSoundMain
	export_stub sySoundInit
	export_stub sySoundPlay
	export_stub sySoundUpdateBGMRamps
	export_stub sySoundSetBGMTempo
	unnamed_stub sySoundSetBGMPitch
	unnamed_stub sySoundSetBGMTempoPitchTarget
	unnamed_stub sySoundSetBGMVolume
	unnamed_stub sySoundSetBGMVolumeTarget
	export_stub sySoundGetBGMRestoreDelay
	unnamed_stub sySoundTestRun
	unnamed_stub sySoundStopAllMusicPlayers
	unnamed_stub sySoundResumeAllMusicPlayers
	unnamed_stub sySoundUpdateCommandMask
	export_stub sySoundGetCurrentBGM
	export_stub sySoundWaitForBGMRestore
