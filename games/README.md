# Welcome

Welcome, fellow Adept!

Alchemy is a
[matching decompilation](../docs/tbs/glossary.md#matching-decompilation) of both
Game Boy Advance _Golden Sun_ games — _Golden Sun: The Broken Seal_ (`tbs`) and
_Golden Sun: The Lost Age_ (`tla`) — across all six retail languages (Japanese,
English, German, Spanish, French, and Italian). Every C file, assembly routine,
indexed PNG, WAV sample, MIDI song, `.po` message catalog, and `.tsv` table
compiles and links back into the twelve original ROMs, byte for byte.

These guides explain how both engines work, from power-on and the blocking tick
loop through field scenes, battles, menus, graphics, sound, and even Lucky
Wheels. 🎰

## Where to start

Start with **[The Broken Seal](tbs/README.md)** — its front page highlights the
two core architectural patterns (the top-level mode loop and the blocking
`sySynch()` tick loop) that unlock everything else in the codebase.

From there, explore whichever subsystem interests you:

- **[System](../docs/tbs/system.md)** — Boot, mode loop, `sySynch()` and
  per-tick events, bump heaps, overlays, and atomic flash saving.
- **[Field](../docs/tbs/field.md)** — Towns, dungeons, cues, scripts, actors,
  height-based maps, field Psynergy, and the perspective World Map.
- **[Battle](../docs/tbs/battle.md)** — Formations, turns, enemy AI, the
  build/stage/resolve pipeline, concurrent battle effects, and spoils.
- **[Interface](../docs/tbs/interface.md)** — Animated windows,
  Huffman-compressed messages, call-stack menus, shops, sanctums, and inns.

Each division page links into folder-level guides mapping the actual files and
symbols, and **[Source](tbs/src/README.md)** shows how to locate anything in the
tree starting from a line of in-game text.

**[The Lost Age](tla/README.md)** follows the exact same layout and highlights
everything the sequel adds: an 8-character party with reserves, the Lemurian
Ship, 3D software-rasterized summon models, 12 new field Psynergies, Sunshine's
forge, and Super Lucky Dice.
**[How the two games relate](../docs/tla/sequel.md)** compares both codebases
side by side.

You can also browse [Places](https://alchemy.pascalpixel.com/tbs/places) (every
town and dungeon in story order with maps and script recordings),
[Unused](https://alchemy.pascalpixel.com/tbs/unused) (cut content left on the
cartridge), and the [Glossary](../docs/tbs/glossary.md).

## Shared SDK code

Nintendo's GBA SDK flash library and MusicPlayer2000 (`m4a`) sound driver live
in [`common/`](common/README.md); all of Camelot's own code lives inside `tbs/`
and `tla/`.

## Build it yourself

Three commands build and SHA-1-verify all twelve ROMs from source:

```bash
git clone --recurse-submodules https://github.com/PascalPixel/alchemy
cd alchemy
make
```

See the root [`README.md`](../README.md#build) for prerequisites on macOS,
Linux, and Windows.
