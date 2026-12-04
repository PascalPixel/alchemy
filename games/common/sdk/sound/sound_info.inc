@ The sound driver's constants and struct field offsets for the assembly of
@ both games, matching sdk/sound_driver_types.h.
@ SOUND_INFO_PTR: the word the BIOS keeps at the end of IWRAM, which holds the
@ address of the sound work (struct SoundInfo).
@ ID_NUMBER: SoundInfo.ident and MusicPlayerInfo.ident when free; its bytes
@ spell `Smsh` in memory order.
	.include "games/common/sdk/hardware.inc"
	.equ SOUND_INFO_PTR,        0x03007ff0
	.equ ID_NUMBER,             0x68736d53
	.equ SOUND_PCM_BUFFER_SIZE, 1584

@ struct SoundInfo
	.equ SI_IDENT,                  0
	.equ SI_TRANSFER_COUNTDOWN,     4
	.equ SI_REVERB,                 5
	.equ SI_PCM_NOTE_COUNT,         6
	.equ SI_VOLUME,                 7
	.equ SI_RATE,                   8
	.equ SI_TRANSFER_PERIOD,        11
	.equ SI_LINE_LIMIT,             12
	.equ SI_PCM_SAMPLES_PER_VBLANK, 16
	.equ SI_OUTPUT_RATE,            20
	.equ SI_RATE_STEP,              24
	.equ SI_CGB_NOTES,              28
	.equ SI_MPLAY_MAIN_HEAD,        32
	.equ SI_MUSIC_PLAYER_HEAD,      36
	.equ SI_CGB_UPDATE,             40
	.equ SI_CGB_MUTE,               44
	.equ SI_CGB_FREQUENCY,          48
	.equ SI_COMMANDS,               52
	.equ SI_NOTE_ON,                56
	.equ SI_PCM_NOTES,              80
	.equ SI_BUFFERS,                848

@ struct SoundChannel / struct CgbChannel
	.equ SC_STATE,           0
	.equ SC_KIND,            1
	.equ SC_OUT_RIGHT,       2
	.equ SC_OUT_LEFT,        3
	.equ SC_ATTACK,          4
	.equ SC_DECAY,           5
	.equ SC_SUSTAIN,         6
	.equ SC_RELEASE,         7
	.equ SC_KEY,             8
	.equ SC_LEVEL,           9
	.equ SC_PEAK,            10
	.equ SC_LEVEL_LEFT,      11
	.equ SC_ECHO_LEVEL,      12
	.equ SC_ECHO_LENGTH,     13
	.equ SC_GATE,            16
	.equ SC_SONG_KEY,        17
	.equ SC_VELOCITY,        18
	.equ SC_PRIORITY,        19
	.equ SC_RHYTHM_PAN,      20
	.equ SC_SAMPLES_LEFT,    24
	.equ SC_SAMPLE_FRACTION, 28
	.equ SC_MODIFIED,        29
	.equ SC_LENGTH,          30
	.equ SC_SWEEP,           31
	.equ SC_FREQUENCY,       32
	.equ SC_SAMPLE,          36
	.equ SC_NEXT_SAMPLE,     40
	.equ SC_TRACK,           44
	.equ SC_PREVIOUS,        48
	.equ SC_NEXT,            52
	.equ SC_SIZE,            64

@ struct MusicPlayerInfo
	.equ MP_HEADER,       0
	.equ MP_STATUS,       4
	.equ MP_TRACK_COUNT,  8
	.equ MP_PRIORITY,     9
	.equ MP_LAST_COMMAND, 10
	.equ MP_CLOCK,        12
	.equ MP_WORK_BYTES,   24
	.equ MP_TEMPO,        28
	.equ MP_TEMPO_SCALE,  30
	.equ MP_TEMPO_STEP,   32
	.equ MP_TEMPO_COUNT,  34
	.equ MP_FADE_PERIOD,  36
	.equ MP_FADE_COUNTER, 38
	.equ MP_FADE_VOLUME,  40
	.equ MP_TRACKS,       44
	.equ MP_VOICES,       48
	.equ MP_IDENT,        52
	.equ MP_MAIN_NEXT,    56
	.equ MP_PLAYER_NEXT,  60

@ struct MusicPlayerTrack
	.equ MPT_FLAGS,             0
	.equ MPT_WAIT,              1
	.equ MPT_PATTERN_DEPTH,     2
	.equ MPT_REPEAT_COUNT,      3
	.equ MPT_GATE,              4
	.equ MPT_KEY,               5
	.equ MPT_VELOCITY,          6
	.equ MPT_LAST_COMMAND,      7
	.equ MPT_PITCH_HI,          8
	.equ MPT_PITCH_LO,          9
	.equ MPT_KEY_OFFSET_A,      10
	.equ MPT_TUNE,              12
	.equ MPT_BEND,              14
	.equ MPT_BEND_RANGE,        15
	.equ MPT_OUT_VOLUME_A,      16
	.equ MPT_OUT_VOLUME_B,      17
	.equ MPT_VOLUME,            18
	.equ MPT_VOLUME_SCALE,      19
	.equ MPT_PAN,               20
	.equ MPT_MOD_AMOUNT,        22
	.equ MPT_MOD_DEPTH,         23
	.equ MPT_MOD_TARGET,        24
	.equ MPT_LFO_SPEED,         25
	.equ MPT_LFO_PHASE,         26
	.equ MPT_LFO_DELAY,         27
	.equ MPT_LFO_DELAY_COUNTER, 28
	.equ MPT_PRIORITY,          29
	.equ MPT_ECHO_LEVEL,        30
	.equ MPT_ECHO_LENGTH,       31
	.equ MPT_NOTES,             32
	.equ MPT_VOICE,             36
	.equ MPT_VOICE_TARGET,      40
	.equ MPT_VOICE_ATTACK,      44
	.equ MPT_CURSOR,            64
	.equ MPT_PATTERN_RETURNS,   68
	.equ MPT_SIZE,              80

@ struct ToneData
	.equ TONE_KIND,         0
	.equ TONE_BASE_KEY,     1
	.equ TONE_LENGTH,       2
	.equ TONE_PAN_OR_SWEEP, 3
	.equ TONE_TARGET,       4
	.equ TONE_ATTACK,       8

@ struct WaveData
	.equ WAVE_STATUS,     2
	.equ WAVE_STATUS_HI,  3
	.equ WAVE_FREQ,       4
	.equ WAVE_LOOP_START, 8
	.equ WAVE_SIZE,       12
	.equ WAVE_DATA,       16
