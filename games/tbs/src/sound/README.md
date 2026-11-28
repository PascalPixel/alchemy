# Sound

All audio in The Broken Seal goes through a single entry point, `sySoundPlay`
(`sound.c`): callers pass a numeric sound ID from
[`include/sounds.h`](../../include/sounds.h), and the ID's range determines
whether it plays as background music, a jingle, a sound effect, or a control
command.

## Sound ID ranges and the eight music players

![Isaac opens a chest in Sol Sanctum, playing the treasure jingle over the background music](https://alchemy.pascalpixel.com/guides/front/chest.gif)

| Range   | Kind                      | Behavior                                                                                                         |
| ------- | ------------------------- | ---------------------------------------------------------------------------------------------------------------- |
| `0–79`  | **Music** (`MUS_*`)       | Loops continuously; requesting the track already playing is a no-op so town music carries seamlessly into houses |
| `80–99` | **Jingle** (`MUS_*`)      | Plays once while ducking BGM to silence, then fades BGM back in automatically                                    |
| `100+`  | **Sound effect** (`SE_*`) | Plays over music and jingles                                                                                     |

Special sentinel IDs fade BGM out or preserve whatever is playing. Under the
hood, the driver exposes **8 music players**: 1 for BGM, 1 for jingles, and 6
shared by sound effects. Each row of `SongTable` pins a sound to a player —
which is why dialogue voice blips cleanly cut off the previous blip rather than
overlapping.

## Rule-based music selection and jingle fade-back

![Isaac stays at an inn: the screen closes to black, waits for the inn jingle to finish, and opens as town music fades back in](https://alchemy.pascalpixel.com/guides/sound/inn-fanfare.gif)

- **Area & battle rules:** Before a scene overlay even loads, `gmMainRoutineRun`
  scans [`../field/music_rules.s`](../field/music_rules.s) (matching
  scene/area + optional game flag; first match wins) to pick area music — so
  Vale's five story tracks are five rules automatically inherited by all of
  Vale's houses. Special boss fights use
  [`../field/battle_music.c`](../field/battle_music.c).
- **VBlank jingle ducking:** Playing a jingle sets the BGM volume target to `0`
  while letting the music continue running silently. Every VBlank (~60 Hz),
  volume steps toward its target; when the jingle finishes, BGM swells back in
  over ~1 second. Because all audio timing runs on VBlank frames rather than
  game ticks, music keeps exact tempo during slowdown.

## MusicPlayer2000 (m4a) and file map

Under `sound.c` sits Nintendo's GBA SDK driver, **MusicPlayer2000** (`m4a`),
playing multi-track MIDI sequences (`songs/*.mid`) over pitched 8-bit PCM
samples (`direct_sound_samples/*.pcm8.wav`) and the four legacy Game Boy tone
channels, mixed by Camelot's custom **352-sample/frame** IWRAM mixer.

| Path                                                                                                                                           | Role                                                                                                              |
| ---------------------------------------------------------------------------------------------------------------------------------------------- | ----------------------------------------------------------------------------------------------------------------- |
| [`sound.c`](sound.c), [`stubs.s`](stubs.s)                                                                                                     | `sySoundPlay`, BGM volume ramps, post-jingle fade-back, and stubs                                                 |
| [`../../include/sounds.h`](../../include/sounds.h), [`../../include/sound/sound_driver_symbols.h`](../../include/sound/sound_driver_symbols.h) | `MUS_*`/`SE_*` enums, player assignments, and reverb definitions                                                  |
| [`../system/mixer_render.s`](../system/mixer_render.s), `resident_mixer*.s`                                                                    | Camelot's custom 352-sample/frame IWRAM mixer (`-fcall-used-r4`)                                                  |
| [`../../../common/sdk/sound/`](../../../common/sdk/sound)                                                                                      | Shared m4a sound driver compiled with `old_agbcc` ([`games/common/sdk/README.md`](../../../common/sdk/README.md)) |
| [`../../sound/`](../../sound)                                                                                                                  | Editable MIDI songs, WAV samples, voice groups, and `song_table.s`                                                |
