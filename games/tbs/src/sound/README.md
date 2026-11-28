# Audio Engine & Assets (`games/tbs/src/sound/`)

Code and asset reference for The Broken Seal's high-level audio layer
(`sySoundPlay` in [`sound.c`](sound.c)), BGM volume ramps, post-jingle
fade-back, rule tables, the 352-sample/frame IWRAM mixer, and MIDI/WAV sources.
For sound ID ranges, player allocation, and VBlank ducking concepts, see
[Graphics & Sound](../../../../docs/tbs/assets.md#sound-architecture-and-musicplayer2000-m4a).

## File map

| Path                                                                                                                                           | Role                                                                                                                             |
| ---------------------------------------------------------------------------------------------------------------------------------------------- | -------------------------------------------------------------------------------------------------------------------------------- |
| [`sound.c`](sound.c), [`stubs.s`](stubs.s)                                                                                                     | `sySoundPlay` (`0–79` BGM, `80–99` jingles, `100+` SFX, sentinel fades), BGM volume ramps, post-jingle fade-back, and stubs      |
| [`../../include/sounds.h`](../../include/sounds.h), [`../../include/sound/sound_driver_symbols.h`](../../include/sound/sound_driver_symbols.h) | `MUS_*`/`SE_*` enums, 8-player assignments (`SongTable`), and reverb definitions                                                 |
| [`../field/music_rules.s`](../field/music_rules.s), [`../field/battle_music.c`](../field/battle_music.c)                                       | Priority-ordered area/flag music rules and special boss battle themes                                                            |
| [`../system/mixer_render.s`](../system/mixer_render.s), `resident_mixer*.s`                                                                    | Camelot's custom 352-sample/frame IWRAM mixer (`-fcall-used-r4`)                                                                 |
| [`../../../common/sdk/sound/`](../../../common/sdk/sound)                                                                                      | Shared MusicPlayer2000 (`m4a`) sound driver compiled with `old_agbcc` ([SDK notes](../../../common/sdk/README.md))               |
| [`../../sound/`](../../sound)                                                                                                                  | Editable MIDI songs (`songs/*.mid`), 8-bit PCM WAV samples (`direct_sound_samples/*.pcm8.wav`), voice groups, and `song_table.s` |
