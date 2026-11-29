@ Audio mixing, playback commands and music-player updates.
	.include "games/tla/src/system/stub.inc"
	.global StubsSound
StubsSound:
	export_stub m4aSoundMain
	export_stub sySoundInit
	export_stub sySoundPlay
	export_stub sySoundVSync
	export_stub sySoundSetBGMTempo
	export_stub sySoundSetBGMPitch
	export_stub sySoundSetBGMTempoPitchTarget
	export_stub sySoundSetBGMVolume
	export_stub sySoundSetBGMVolumeTarget
	export_stub sySoundGetBGMRestoreDelay
	export_stub sySoundTestRun
	export_stub sySoundStopAllMusicPlayers
	export_stub sySoundResumeAllMusicPlayers
	export_stub sySoundUpdateCommandMask
	export_stub sySoundGetCurrentBGM
	export_stub sySoundWaitForBGMRestore
	export_stub sySoundSuspendDirectSound
	export_stub sySoundUpdateBGMRamps
	export_stub sySoundFlagTest
	export_stub sySoundFlagSet
	export_stub sySoundFlagClear
	export_stub sySoundNoOperation
