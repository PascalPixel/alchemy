# Sound and music (`games/tbs/src/sound/`)

This page is a guide to the `games/tbs/src/sound/` folder of the Alchemy
project. It provides the high-level audio controls for Golden Sun: The Broken
Seal and ties together the music rules, custom mixer, and sound assets.

Inside [`sound.c`](sound.c), `sySoundPlay` drives every song, jingle, and sound
effect in the game, along with BGM volume ramps and post-jingle fade-backs. From
here, audio work connects to the shared `m4a` sound driver, Camelot's custom
IWRAM mixer, and the MIDI and WAV sources.

This arrangement is why town music continues to loop without interruption when
Isaac steps inside a house, and why a victory fanfare fades back into the field
theme. The sections below give the core notes and a complete file map. Sound ID
ranges, player slots, and VBlank ducking concepts are explained in
[Graphics & Sound](../../../../docs/tbs/assets.md#sound-architecture-and-musicplayer2000-m4a).

## How it works

- **ID dispatch and 8 players (`sound.c`, `../../include/sounds.h`):** IDs
  `0–79` (`MUS_*`) loop as BGM, and requesting the active track is a no-op
  across indoor doors. IDs `80–99` play as jingles, `100+` (`SE_*`) play as SFX,
  and high sentinels fade out or keep the current BGM. Each sound ID binds to
  one of 8 `SongTable` players: 1 BGM, 1 jingle, and 6 SFX.
- **Rule-driven music (`../field/music_rules.s`, `../field/battle_music.c`):**
  Priority-ordered area and flag rules pick music before a scene overlay loads,
  so Vale's 5 rules cover its whole story arc and every indoor house
  automatically. Boss fights check `battle_music.c` instead.
- **IWRAM mixer and driver split:** Reconstructed MusicPlayer2000 (`m4a`)
  routines live in [`../../../common/sdk/sound/`](../../../common/sdk/sound) and
  compile with `old_agbcc`. Camelot's 352-samples-per-frame IWRAM mixer keeps
  its inner loop [`../system/resident_mixer.s`](../system/resident_mixer.s)
  inside `system/` so it shares the `-fcall-used-r4` register contract.

## File map

| Path                                                                                                                                           | Role                                                                                                                    |
| ---------------------------------------------------------------------------------------------------------------------------------------------- | ----------------------------------------------------------------------------------------------------------------------- |
| [`sound.c`](sound.c), [`stubs.s`](stubs.s)                                                                                                     | `sySoundPlay`, BGM volume ramps, post-jingle fade-back, and stubs                                                       |
| [`../../include/sounds.h`](../../include/sounds.h), [`../../include/sound/sound_driver_symbols.h`](../../include/sound/sound_driver_symbols.h) | `MUS_*` and `SE_*` enums, 8-player assignments (`SongTable`), and reverb definitions                                    |
| [`../field/music_rules.s`](../field/music_rules.s), [`../field/battle_music.c`](../field/battle_music.c)                                       | Priority-ordered area and flag music rules and special boss battle themes                                               |
| [`../system/resident_mixer.s`](../system/resident_mixer.s), `../system/channel_update_entry.s`                                                 | Camelot's custom 352-samples-per-frame IWRAM mixer (`-fcall-used-r4`)                                                   |
| [`../../../common/sdk/sound/`](../../../common/sdk/sound)                                                                                      | Reconstructed MusicPlayer2000 (`m4a`) routines compiled with `old_agbcc` ([SDK notes](../../../common/sdk/README.md))   |
| [`../../sound/`](../../sound)                                                                                                                  | MIDI songs (`songs/*.mid`), 8-bit PCM WAV samples (`direct_sound_samples/*.pcm8.wav`), voice groups, and `song_table.s` |
