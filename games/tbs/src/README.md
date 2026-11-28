# The Broken Seal's source

Use this page to locate anything inside `games/tbs/`: `src/` holds the C,
assembly, maps, and PNGs; `include/` holds headers and ID enums; `text/` holds
the `.po` message catalogs; and `sound/` holds MIDI songs and WAV samples.

## Finding the code for something in the game

The fastest way into the codebase is **starting from in-game text**: every
dialogue line, menu option, and battle message has a unique symbol name.

1. Search [`text/en.po`](../text/en.po) for a few words of the line to find its
   ID (e.g. `MsgValeYouGuysAreSoLuckyGaret`).
2. Grep `games/tbs/src/` for that symbol — it points straight to the cue table
   or C function that uses it:

   ```c
   { CUE_TALK, ACTOR_GARETS_SISTER, CONDITION_ALWAYS, MSGNO(MsgValeYouGuysAreSoLuckyGaret) },
   ```

For non-text lookups:

| Looking for                                          | Open                                                                                                                                    |
| ---------------------------------------------------- | --------------------------------------------------------------------------------------------------------------------------------------- |
| Program entry point                                  | `syInit` in [`system/system_start_up.c`](system/system_start_up.c) → `gmMainRoutineRun` in [`game/main_routine.c`](game/main_routine.c) |
| A town or dungeon's people, cues, and scripts        | Its overlay under `src/scene/`, e.g. [`vale.c`](scene/vale.c)                                                                           |
| A building interior                                  | Follow the town's exit row to its rooms map overlay (e.g. `CottageRoomsA`)                                                              |
| Item, ability, enemy, class, Djinni, or summon stats | `src/game/*_table.c`                                                                                                                    |
| What a shop sells                                    | [`src/shop/shop_stock.c`](shop/shop_stock.c)                                                                                            |
| An ability's battle animation                        | `src/battle_effect/battle_effect_*.c` (each file's opening comment lists the abilities it draws)                                        |
| A map's tiles, collision shapes, and behaviors       | `src/map/<place>/` ([Maps](map/README.md))                                                                                              |
| A sprite, tileset, backdrop, or UI image             | Indexed PNG under `src/graphics/` ([Graphics](graphics/README.md))                                                                      |
| A music track or sound effect                        | MIDI file under [`sound/songs`](../sound/songs)                                                                                         |
| IDs for flags, sounds, scenes, items, or sprites     | `include/{flags,sounds,scene_ids,item_ids,sprite_ids}.h`                                                                                |

## What each folder holds

- **System & media** ([The system library](../../../docs/tbs/system.md))
  - `system/` — Boot, `sySynch()`, event scheduler, bump heaps, OAM/VRAM,
    overlays, flash saving, link cable, ROM header, and resource directory
    ([System library code](system/README.md)).
  - `sound/` — `sySoundPlay`, BGM ramps, and jingle fade-back over the shared
    SDK driver in [`games/common/sdk`](../../common/sdk/README.md)
    ([Sound](sound/README.md)).
  - `graphics/` — Indexed PNGs and `.tsv` tables for sprites, monsters,
    tilesets, battle backgrounds, effects, fonts, and UI
    ([Graphics](graphics/README.md)).
  - `debug/` — Developer test overlays ([Debug scenes](debug/README.md)).
- **Field engine** ([Field](../../../docs/tbs/field.md))
  - `field/` — `fdModeRun`, actors and `SC_*` scripts, movement/collision, field
    Psynergy, World Map, random encounters, Lucky Dice, and Lucky Wheels
    ([Field code](field/README.md)).
  - `scene/` — Per-place scene overlays and `shared/` helpers
    ([Scenes](scene/README.md)).
  - `map/` — Per-map `.tsv` grids, shapes, treasure spots, tile animations, and
    blend scripts ([Maps](map/README.md)).
- **Battle & game logic** ([Battle](../../../docs/tbs/battle.md))
  - `battle/` — `btRun`, 380 formations, turns, enemy AI, staging/resolution,
    playback queue, and spoils ([Battles](battle/README.md)).
  - `battle_effect/` — Battle animation handlers, canvas transfer, and assembly
    blitters ([Battle effects](battle_effect/README.md)).
  - `game/` — `gmMainRoutineRun`, RPG data tables, `UNIT` stat recalculation,
    classes/Djinn, game flags, and battle arithmetic
    ([The game logic](game/README.md)).
- **Menu engine** ([The menu engine](../../../docs/tbs/interface.md))
  - `window/` — Window animation/typing event, Huffman decoder, Pause menu,
    saving UI, and shared battle/debug screens ([Windows](window/README.md)).
  - `menu/` — Field menu (Psynergy, Djinn, Item, Status), title intro, and
    ending credits ([Menus](menu/README.md)).
  - `shop/` — Shops, sanctums, inns, and the full-pack item picker
    ([Shops](shop/README.md)).

## How files map to the ROM

- **14 resident modules:** Fixed-address code sections in `ld_script.ld`. Large
  modules have their own folder; small modules sit beside related code (e.g.,
  `title_intro.c` and `credits.c` in `menu/`; `lucky_dice.c` and
  `lucky_wheels.c` in `field/`).
- **Split translation units ("parts"):** To preserve exact ROM function order
  without massive single files (the battle engine runs ~13,000 lines), large
  objects are split into sibling `.c` parts `#include`d in order by one parent
  `.c` file (e.g., `battle/battle.c` lists and includes `battle_run.c`,
  `battle_turn.c`, etc.). Open the parent file first for its table of contents.
- **Overlays:** Each `.c` file in `scene/` or `debug/` builds into a compressed
  [overlay](../../../docs/tbs/glossary.md#overlay) linking `scene/entry.s` (6
  entry stubs) and a build-generated import table trimmed from
  `system/overlay/imports.inc`.
- **Headers:** Public
  [module headers](../../../docs/tbs/glossary.md#module-header) mirror `src/`
  under `include/`. The entire system library is included through one umbrella
  header, [`include/system.h`](../include/system.h) (matching SGL's `sgl.h`).
- **C and assembly:** Nearly all game logic is C. `.s` files hold ROM data
  placement tables, stub tables, interrupt handlers, IWRAM math/decompression
  kernels, blitters, and the audio mixer.
