# Graphics & Sound

Every picture and sound in Golden Sun: The Broken Seal lives in an editable
format that compiles byte-for-byte into GBA hardware formats during the build.

Instead of opaque binary blobs, the repository stores indexed PNGs, `.tsv`
animation and metadata tables, MIDI sequences, and 8-bit PCM WAV samples. You
can open Isaac's sprite sheet in an image editor, tweak a song in a MIDI tool,
or inspect how a waterfall animates, and `make` converts everything straight
back into the cartridge's exact packed layouts.

This page explains the GBA hardware rules those assets obey, how Camelot reused
5-direction character sheets and shared tilesets across the cartridge, and how
MusicPlayer2000, area music rules, jingle ducking, and the custom IWRAM mixer
work together.

## GBA graphics fundamentals

![The title intro fades in: watch every color of the sky, mountain, and sun brighten from dark red as hardware palette entries step toward their targets](https://alchemy.pascalpixel.com/guides/graphics/title-fade.gif)

The GBA uses **indexed color**. Images store palette indices, while separate
hardware palettes map those indices to 15-bit RGB colors (32 levels per channel;
`tools/ags-graphics` rejects non-exact RGB values). Because colors live in
palettes rather than inside tile pixels, fades, Psynergy tints, and enemy
recolors run smoothly without ever rewriting tile data.

- **Palettes and bit depths:** The console holds 256 background colors and 256
  sprite colors. `8bpp` assets index all 256 entries directly, while `4bpp`
  assets pick one of sixteen 16-color sub-palettes using a 4-bit **palette
  number** (index `0` is always transparent).
- **Tiles and sprites:** Pixels pack into 8×8 tiles, and hardware sprites (OAM)
  range up to **64×64 pixels**.

### Character sprites and 5-direction animations

Character sheets in `sprite/` are vertical PNG strips paired with tab-separated
`.tsv` animation scripts. For example, `isaac.png` holds 210 pictures of 32×32
pixels. Here is Isaac's walk cycle (animation 2 in `sprite/isaac.tsv`):

```tsv
2	picture	55	6
2	picture	30	6
2	picture	35	6
2	picture	40	6
2	picture	45	6
2	picture	50	6
2	loop
```

Picture indices step in fives because each pose is drawn in 5 directions (S, SE,
E, NE, and N) and horizontally mirrored for the 3 west facings, so one animation
script works facing any direction. Monsters reuse the same idea with front and
back pose pairs for the orbiting battle camera, sharing 54 `8bpp` strips across
165 enemies through palette swaps.

### Tilesets and 128-color battle backgrounds

![The title intro pulled apart into its cloud, mountain, and sun background layers before closing back into the frame players see](https://alchemy.pascalpixel.com/guides/graphics/title-intro-layers-3d.gif)

- **Tilesets (`tileset/`):** Maps borrow palettes (14×16-color sets, leaving
  sub-palettes 14 and 15 free for UI windows) and 512-tile `4bpp` sheets
  independently. That sharing lets Mercury Lighthouse's walls appear across four
  different areas under nine palettes.
- **Battle backgrounds (`battle_backgrounds/`):** Raw 256×120 bitmaps capped at
  128 colors so two backdrops can occupy VRAM at the same time during ending
  credits crossfades.

Static assets link directly into their owning module, while dynamically loaded
assets register in the 1,000-row resource directory.

## Sound architecture and MusicPlayer2000 (m4a)

![Isaac opens a chest in Sol Sanctum: watch the Small Jewel rise as the treasure jingle ducks the background music](https://alchemy.pascalpixel.com/guides/front/chest.gif)

All audio routes through one entry point, `sySoundPlay` in `sound/sound.c`.
Callers pass a numeric ID from `include/sounds.h`, and its numeric range decides
how it plays:

| Range   | Kind                      | Behavior                                                                                                 |
| ------- | ------------------------- | -------------------------------------------------------------------------------------------------------- |
| `0–79`  | **Music** (`MUS_*`)       | Loops continuously; requesting the current track is a no-op so town music carries seamlessly into houses |
| `80–99` | **Jingle** (`MUS_*`)      | Plays once while ducking BGM to silence, then fades BGM back in                                          |
| `100+`  | **Sound effect** (`SE_*`) | Plays over music and jingles                                                                             |

Under `sySoundPlay` sit reconstructed **MusicPlayer2000 (`m4a`)** routines
matching the driver linked into the cartridge, exposing **8 music players**: 1
for BGM, 1 for jingles, and 6 for sound effects. Each row of `SongTable` pins a sound to a specific player, which is why
dialogue voice blips cleanly cut off the previous blip rather than overlapping.
Sequences (`songs/*.mid`) play over pitched 8-bit PCM samples
(`direct_sound_samples/*.pcm8.wav`) and the four legacy Game Boy tone channels.
Camelot's custom **352-sample/frame** IWRAM mixer renders the stream from
`system/resident_mixer.s`, where it shares the system library's `r4`-scratch ABI.

### Rule-based music selection and VBlank jingle ducking

![Isaac stays at an inn: watch how long the screen stays black while it waits for the inn fanfare to finish before town music swells back in](https://alchemy.pascalpixel.com/guides/sound/inn-fanfare.gif)

- **Area and boss music rules:** Before a scene overlay loads,
  `gmMainRoutineRun` scans `field/music_rules.s`, matching scene or area and an
  optional story flag (first match wins). That is how Vale's five story tracks
  carry automatically into every house in Vale. Special boss tracks live in
  `field/battle_music.c`.
- **VBlank jingle ducking:** A jingle does not stop the background music. It
  drops BGM volume to `0` and lets the song keep playing unheard. On every
  VBlank (~60 Hz), volume steps toward its target. When the jingle finishes, BGM
  swells back in over roughly a second, having moved on as if the band had
  played through the night. Because audio runs on VBlank frames rather than game
  ticks, music holds exact tempo even during slowdown.

## Code references

- **[Graphics assets (`games/tbs/src/graphics/`)](../../games/tbs/src/graphics/README.md):**
  Folder inventory of all ~2,100 PNGs and `.tsv` tables, monster strips, and
  `ags-graphics` build details.
- **[Audio engine & assets (`games/tbs/src/sound/`)](../../games/tbs/src/sound/README.md):**
  `sound.c`, `sounds.h`, `music_rules.s`, `battle_music.c`, the 352-sample/frame
  IWRAM mixer, shared reconstructed m4a routines, and MIDI and WAV sources.
