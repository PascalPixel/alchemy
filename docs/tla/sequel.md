# How The Lost Age Evolved from The Broken Seal

Golden Sun: The Lost Age is a direct evolution of Golden Sun: The Broken Seal's
codebase.

Because both games were originally designed as one story split across two Game
Boy Advance cartridges, their reconstructed sources, read side by side, resemble
two snapshots of the same studio's source tree taken a year apart. They show
where Camelot scaled systems up for a 16 MB sequel, which unused pieces of the
first game were put to use in the second, and concrete evidence of the edition
from which the sequel was forked.

Everything on this page derives from a reading of both games' source code and is
confined to what the retail ROMs contain, without speculation.

## ROM differences at a glance

| Subsystem                     | _The Broken Seal_ (`tbs`)                   | _The Lost Age_ (`tla`)                                                                                       |
| ----------------------------- | ------------------------------------------- | ------------------------------------------------------------------------------------------------------------ |
| **ROM size**                  | 8 MB (`0x08000000–0x08800000`)              | 16 MB (`0x08000000–0x09000000`)                                                                              |
| **Compiler & ABI**            | `-O2 -mthumb -mthumb-interwork`             | `-O2`/`-Os -mthumb -mtune=gba` (no `-mthumb-interwork`; explicit ARM veneers & `bl_via`)                     |
| **IWRAM layout**              | `.iwram_resident` at `0x03000000` (5,120 B) | `iwram_slots` at `0x03000000`, `.iwram_resident` at `0x03000100` (4,096 B)                                   |
| **Main-image modules**        | 14 fixed-address modules                    | 15 modules (adds Super Lucky Dice)                                                                           |
| **Resource directory**        | 1,000 rows                                  | 2,048 rows                                                                                                   |
| **Scenes / Overlays / Areas** | 201 scenes / 96 overlays / 71 areas         | 325 scenes / 114 overlays / 97 areas                                                                         |
| **Overlay entry table**       | 6 stubs (`scInit`..`scGetExitRegions`)      | 7 stubs (adds `scPrepareMap`)                                                                                |
| **Overlay C optimisation**    | `-O2` across all game C                     | `-Os` for overlay-only C, `-O2` for main image                                                               |
| **Event table (`EventBuf`)**  | 20 slots; tick `0xC80`, VBlank `0x480`      | 24 slots; VBlank `0xC80`, tick `0x480` (IRQ early-exit)                                                      |
| **`slSynch()` stack**         | Relocates stack to fixed IWRAM address      | Runs events directly on caller's stack                                                                       |
| **Heap slot access**          | Linked `HeapSlots[64]` array + macros       | Fixed-address typed struct `RamHeapSlots->fieldState`                                                        |
| **Flash save layout**         | 3 files × 2 parts × 4 KB (10 spare sectors) | 3 files × 1 copy × 12 KB (2 spare 3-sector slots)                                                            |
| **Party & Battle**            | 4 fighters; 380 formations; 16 summons      | 8-member roster (4 front + 4 reserve); 660 formations; 29 summons (13 multi-element)                         |
| **Battle effects**            | 2D sprites/particles on 128×128 canvas      | Adds IWRAM 3D software-rasterised polygon models                                                             |
| **Field engine**              | 3 metatile grids; battle before step/push   | 4 metatile grids; `fdActorMoveWithCarriers`; step/push before battle; 12 new field Psynergies; Lemurian Ship |
| **UI & Shops**                | 12 windows (JA) / 8 (intl); 3 shop kinds    | 12 windows (all editions); adds General Stores & Sunshine's Forge                                            |
| **Audio mixer**               | 352 samples/frame; IDs `0–699`              | 528 samples/frame; adds `700+` BGM & 4-player SFX fallback                                                   |
| **Minigames**                 | Lucky Dice, Lucky Wheels (Tolbi)            | Lucky Dice, Lucky Wheels, Super Lucky Dice (Contigo)                                                         |

## It grew from the Japanese Broken Seal

Two pieces of code show that _The Lost Age_ was forked from the **Japanese**
build of _The Broken Seal_ rather than the later international builds:

- **The debug level and item room (`debug/level.c`):** _The Broken Seal_ ships
  two versions of **Increase item and level**. The Japanese edition has 4 tester
  NPCs, scales the level editor at `1.7×`, and binds Force on the portrait
  browser to a small motion test. TBS's international editions add an ability
  browser and 2 emote testers, change the scale to `1.6×`, and change Force's
  test. **Every** edition of _The Lost Age_ contains the Japanese TBS room
  unchanged ([TLA `level.c`](../../games/tla/src/debug/level.c),
  [TBS `level.c`](../../games/tbs/src/debug/level.c)).
- **The Lucky Spring minigame:** Japanese TLA implements Lemuria's spring
  ([`lemuria_spring.c`](../../games/tla/src/scene/lemuria_spring.c)) with the
  same single-loop structure as Japanese TBS's Tolbi spring
  ([`tolbi_games.c`](../../games/tbs/src/scene/tolbi_games.c)), whereas the
  international editions of both games rewrite the flow separately. Japanese TLA
  also deducts the coin or medal immediately on selection, so that backing out
  loses it, a bug absent in TBS and fixed in international TLA builds.

## What The Broken Seal already holds

- **All eight playable characters:** TBS's
  [`character_ids.h`](../../games/tbs/include/game/character_ids.h) already
  defines IDs and portrait slots from Isaac through Piers. Felix, Sheba, and
  Piers have empty growth and starting-gear rows in TBS's
  [`character_table.c`](../../games/tbs/src/game/character_table.c), while Jenna
  has a populated row with early stats starting at level 1 rather than TLA's
  level 5 (compare
  [TLA `character_table.c`](../../games/tla/src/game/character_table.c)).
- **Unused battle effects activated in TLA:** TBS's effect table contains an
  unreferenced leap-and-sparks handler (`btEffectRunUnusedSevereBlowLeap` in
  [`effects/thrash.c`](../../games/tbs/src/battle_effect/effects/thrash.c)),
  while TBS's Severe Blow plays a generic casting impact. In TLA, that leap _is_
  Severe Blow
  ([TLA `effects/thrash.c`](../../games/tla/src/battle_effect/effects/thrash.c)).
  Likewise, TBS's
  [`effects/casting_impact.c`](../../games/tbs/src/battle_effect/effects/casting_impact.c)
  checks for an impact kind nothing in TBS requests, which TLA abilities later
  use.

## What both games keep unused

- **Shared unused battle effect:** Neither game assigns
  `btEffectRunUnusedTriangleStrike` (Bind's animation without its Djinni,
  finishing with a charge at the first target) to any ability
  ([TLA `effects/bind.c`](../../games/tla/src/battle_effect/effects/bind.c),
  [TBS `effects/bind.c`](../../games/tbs/src/battle_effect/effects/bind.c)).
- **Identical untouched stack buffers:** Three functions allocate identical
  unused stack arrays in both ROMs: `btLinkBattleSyncTurn` (20 bytes),
  `fdLuckyDiceRun` (32 bytes), and `fdPsynergyMove` when cast with no target (12
  bytes).
- **One cleanup in TLA:** TBS's `gmUnitGet`
  ([`game_units.c`](../../games/tbs/src/game/game_units.c)) reads its caller's
  return address and discards it. When Camelot moved `gmUnitGet` and
  `slGameFlag*` into TLA's system module
  ([`sl_flags.c`](../../games/tla/src/system/sl_flags.c)), that dead read
  disappeared.

## Same architecture, different codegen

- **Heap slot indirection:** Both games cache subsystem states in 62
  [heap slots](glossary.md#iwram-ewram-and-heap-slots). TBS looks them up
  through a linked array, `HeapSlots`, wrapped in macros such as
  `FieldStateWork`. TLA places them at a fixed address cast to `RamHeapSlots`
  (such as `RamHeapSlots->fieldState`, used across nearly 400 files). Logically
  identical functions therefore often compile to quite different instructions
  across the two games.
- **Tick and event refinements:** Comparing
  [TLA `sl_frame.c`](../../games/tla/src/system/sl_frame.c) and
  [`sl_vblank.c`](../../games/tla/src/system/sl_vblank.c) beside
  [TBS `sl_frame.c`](../../games/tbs/src/system/sl_frame.c) and
  [`sl_vblank.c`](../../games/tbs/src/system/sl_vblank.c) shows several
  cleanups. TLA expands `EventBuf` from 20 to 24 slots, drops `slSynch()`'s
  IWRAM stack relocation, swaps `EVENT_PASS_VBLANK` (`0xC80`) ahead of
  `EVENT_PASS_TICK` (`0x480`) so that the VBlank IRQ handler stops at the first
  tick-pass entry, adds `fdActorMoveWithCarriers` at rank `+10` (bumping
  `fdActorUpdateAllOnField` to `+11`), and services field step and push requests
  before random battles.
- **Dropping `-mthumb-interwork` and dual-mode ARM veneers:** TBS compiles all
  game C with `-mthumb-interwork`, paying a `bx` epilogue or linker veneer on
  cross-mode calls. TLA drops `-mthumb-interwork` (`-mtune=gba`) and instead
  bridges Thumb and ARM explicitly via macros in
  [`stub.inc`](../../games/tla/src/system/stub.inc): `arm_entry` (`bx pc` +
  padding), `arm_entry_fallthrough` (the dual-mode word `0x02004778`, decoded as
  Thumb `bx pc` from Thumb callers and harmless `andeq r4, r0, #120, 14` when
  ARM falls through), `bl_via` (inline 4-byte indirect `mov lr, rN` + `0xf800`),
  and `dma_stack_call` (DMA3-copying a PIC kernel onto the stack before
  calling it). This also lets Thumb routines such as `slMatrixBuildLookAt` hold
  the addresses of multiply, divide, and dot product in high registers `r11`,
  `r9`, and `r10`.
- **IWRAM reorganisation for fixed `RamHeapSlots`:** TBS places
  `.iwram_resident` directly at `0x03000000` (5,120 bytes copied in
  [`sl_frame.c`](../../games/tbs/src/system/sl_frame.c)) and keeps `HeapSlots`
  as a linked array in `iwram`. TLA reserves the first 256 bytes of IWRAM
  (`iwram_slots` at `0x03000000–0x030000ff`) for `RamHeapSlots` and shifts
  `.iwram_resident` up to `0x03000100` (4,096 bytes copied in
  [`sl_frame.c`](../../games/tla/src/system/sl_frame.c)), turning every
  subsystem pointer lookup into a fixed-base struct dereference.
- **Software 3D renderer and expanded data tables:** For TLA's 13 multi-element
  summons and new battle effects, Camelot added an IWRAM-backed 3D polygon
  rasteriser ([`render_kernels.s`](../../games/tla/src/battle_effect/render_kernels.s),
  [`render_fill_mesh_kernels.s`](../../games/tla/src/battle_effect/render_fill_mesh_kernels.s)).
  On the field side, TLA adds a fourth metatile plane (`grid_shape.tsv`),
  splits scene treasure definitions into
  [`scene_items.s`](../../games/tla/src/field/scene_items.s) anchored to map
  `points.tsv`, standardises 12 windows across all editions, and expands the
  international text decoder for grammatical articles and plurals.
- **What stayed 100% shared (`games/common/`):** Outside the GBA SDK Flash and
  MusicPlayer2000 libraries (`games/common/sdk/`), only a handful of low-level
  primitives stayed byte-for-byte identical across both cartridges and live in
  [`games/common/`](../../games/common/README.md) (`stddef.h`, `features.h`,
  `static_assert.h`, `engine/rom_start.c`, `engine/move_to_front.inc`,
  `engine/background_decode.inc`, and `engine/blitter_color_fragments.s`). All
  diverging Camelot game code remains in separate `games/tbs/` and `games/tla/`
  trees with no `#ifdef GAME_TBS` merging.
