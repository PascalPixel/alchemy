# Audio Engine & Assets (`games/tbs/src/sound/`)

This folder implements The Broken Seal's high-level audio API (`sySoundPlay` in
[`sound.c`](sound.c)), BGM volume ramps, post-jingle fade-back, and links to the
shared `m4a` driver and MIDI/WAV sources. For sound ID ranges, player slots, and
VBlank ducking concepts, see
[Graphics & Sound](../../../../docs/tbs/assets.md#sound-architecture-and-musicplayer2000-m4a).

## Engine notes

- **ID dispatch & 8 players (`sound.c`, `../../include/sounds.h`):** `0–79`
  (`MUS_*`) loop as BGM (repeating the active track is a no-op across indoor
  doors), `80–99` play as jingles, `100+` (`SE_*`) play as SFX, and high
  sentinels fade out or keep current BGM. Each sound ID binds to one of 8
  `SongTable` players (1 BGM, 1 jingle, 6 SFX).
- **Rule-driven music (`../field/music_rules.s`, `../field/battle_music.c`):**
  Priority-ordered area/flag rules pick music before a scene overlay loads
  (Vale's 5 rules cover its whole story arc and every indoor house
  automatically); boss fights check `battle_music.c`.
- **IWRAM mixer & SDK split:** Nintendo's MusicPlayer2000 (`m4a`) driver lives
  in [`../../../common/sdk/sound/`](../../../common/sdk/sound) (compiled with
  `old_agbcc`). Camelot's 352-sample/frame IWRAM mixer keeps its inner loop
  [`../system/mixer_render.s`](../system/mixer_render.s) inside `system/` so it
  shares the `-fcall-used-r4` register contract.

## File map

| Path                                                                                                                                           | Role                                                                                                                             |
| ---------------------------------------------------------------------------------------------------------------------------------------------- | -------------------------------------------------------------------------------------------------------------------------------- |
| [`sound.c`](sound.c), [`stubs.s`](stubs.s)                                                                                                     | `sySoundPlay`, BGM volume ramps, post-jingle fade-back, and stubs                                                                |
| [`../../include/sounds.h`](../../include/sounds.h), [`../../include/sound/sound_driver_symbols.h`](../../include/sound/sound_driver_symbols.h) | `MUS_*`/`SE_*` enums, 8-player assignments (`SongTable`), and reverb definitions                                                 |
| [`../field/music_rules.s`](../field/music_rules.s), [`../field/battle_music.c`](../field/battle_music.c)                                       | Priority-ordered area/flag music rules and special boss battle themes                                                            |
| [`../system/mixer_render.s`](../system/mixer_render.s), `resident_mixer*.s`                                                                    | Camelot's custom 352-sample/frame IWRAM mixer (`-fcall-used-r4`)                                                                 |
| [`../../../common/sdk/sound/`](../../../common/sdk/sound)                                                                                      | Shared MusicPlayer2000 (`m4a`) sound driver compiled with `old_agbcc` ([SDK notes](../../../common/sdk/README.md))               |
| [`../../sound/`](../../sound)                                                                                                                  | Editable MIDI songs (`songs/*.mid`), 8-bit PCM WAV samples (`direct_sound_samples/*.pcm8.wav`), voice groups, and `song_table.s` |
