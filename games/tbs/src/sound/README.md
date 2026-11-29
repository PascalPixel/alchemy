# Audio Engine & Assets (`games/tbs/src/sound/`)

Everything heard in The Broken Seal passes through one call, `sySoundPlay` in
[`sound.c`](sound.c): pass a sound ID and its numeric range decides whether it
plays as BGM, ducks music for a jingle, layers as an SFX, or runs a fade
sentinel. For sound ID ranges, player allocation, and MusicPlayer2000 (`m4a`)
concepts, see
[Graphics & Sound](../../../../docs/tbs/assets.md#sound-architecture-and-musicplayer2000-m4a).

## Sound IDs, player slots, and music rules

![Isaac opens a chest in Sol Sanctum, triggering the treasure jingle as the Small Jewel rises](https://alchemy.pascalpixel.com/guides/front/chest.gif)

- **ID ranges (`../../include/sounds.h`):** `0–79` (`MUS_*`) play continuously
  as BGM (re-requesting the current track is a no-op so town music survives
  stepping indoors), `80–99` play as jingles, `100+` (`SE_*`) play as sound
  effects, and high sentinel values fade out or keep current BGM.
- **Eight fixed players:** One player for BGM, one for jingles, and six shared
  among SFX. Every sound's ID pins it to a specific player in `SongTable`, which
  is why voice blips cleanly interrupt the previous blip on the same player.
- **Rule-driven area music (`../field/music_rules.s`):** Scenes do not start
  their own music; before loading a scene, the main loop scans priority-ordered
  area/flag rules (latest first). Vale's five rules tell its entire story arc
  from stormy silence through each flag flip, automatically covering every house
  in the area. Boss fights check a short override table in
  `../field/battle_music.c`.

## Jingle ducking and frame-based timing

![Isaac stays at an inn and the screen stays dark while the inn fanfare finishes before town music swells back](https://alchemy.pascalpixel.com/guides/sound/inn-fanfare.gif)

A jingle never stops the town's BGM — it drops BGM target volume to zero and
lets the song keep advancing silently in VBlank. When the jingle finishes,
target volume returns to full and the tune swells back over roughly a second,
having moved on as if the band had played through the night. Because all audio
timing runs in VBlank frames rather than gameplay ticks, music holds its tempo
even when heavy effects slow the screen.

Beneath `sound.c` sits Nintendo's MusicPlayer2000 (`m4a`) driver in
[`../../../common/sdk/sound/`](../../../common/sdk/sound) (compiled with
`old_agbcc`), paired with Camelot's custom 352-sample/frame IWRAM mixer. The
inner loop [`../system/mixer_render.s`](../system/mixer_render.s) lives in
`system/` specifically because it follows the system library's `-fcall-used-r4`
register contract.

## File map

| Path                                                                                                                                           | Role                                                                                                                             |
| ---------------------------------------------------------------------------------------------------------------------------------------------- | -------------------------------------------------------------------------------------------------------------------------------- |
| [`sound.c`](sound.c), [`stubs.s`](stubs.s)                                                                                                     | `sySoundPlay`, BGM volume ramps, post-jingle fade-back, and stubs                                                                |
| [`../../include/sounds.h`](../../include/sounds.h), [`../../include/sound/sound_driver_symbols.h`](../../include/sound/sound_driver_symbols.h) | `MUS_*`/`SE_*` enums, 8-player assignments (`SongTable`), and reverb definitions                                                 |
| [`../field/music_rules.s`](../field/music_rules.s), [`../field/battle_music.c`](../field/battle_music.c)                                       | Priority-ordered area/flag music rules and special boss battle themes                                                            |
| [`../system/mixer_render.s`](../system/mixer_render.s), `resident_mixer*.s`                                                                    | Camelot's custom 352-sample/frame IWRAM mixer (`-fcall-used-r4`)                                                                 |
| [`../../../common/sdk/sound/`](../../../common/sdk/sound)                                                                                      | Shared MusicPlayer2000 (`m4a`) sound driver compiled with `old_agbcc` ([SDK notes](../../../common/sdk/README.md))               |
| [`../../sound/`](../../sound)                                                                                                                  | Editable MIDI songs (`songs/*.mid`), 8-bit PCM WAV samples (`direct_sound_samples/*.pcm8.wav`), voice groups, and `song_table.s` |
