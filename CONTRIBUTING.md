# <img src="https://alchemy.pascalpixel.com/icon.svg" width="32" height="32" alt="The Alchemy project"> Methodology, Standards, and Building

This document records the sources, reconstruction method, principal findings,
limitations, build and verification procedure, and source conventions of the
Alchemy project.

## Sources and clean-room boundaries

All of Alchemy’s information derives solely from the project’s own retail
cartridge dumps and from publicly available references, including Telago’s
walkthroughs on GameFAQs
([Golden Sun](https://gamefaqs.gamespot.com/gba/468548-golden-sun/faqs/39216),
[The Lost Age](https://gamefaqs.gamespot.com/gba/561356-golden-sun-the-lost-age/faqs/44287)),
[GBATEK](https://problemkaputt.de/gbatek.htm), and
[Sega’s SGL manual](https://www.infochunk.com/saturn/segahtml_en/sgl/sglr/). No
ROM, original or modified, is ever committed, attached, or distributed, and no
leaked source code or development material is ever consulted.

## Study overview

### Subject

The games’ original source code has never been published. _Golden Sun: The
Broken Seal_ (2001) and _Golden Sun: The Lost Age_ (2002) are two connected
role-playing games comprising 201 and 325 scenes on cartridges of 8 MB and
16 MB, a scale comparable to home-console titles of the period. Both run on a
single custom engine that achieves pseudo-3D effects on a 16.8 MHz handheld
with no 3D graphics hardware.

### Method

Routines were rewritten in C, with the assistance of large language models,
until historical compilers of the period reproduced the original machine code
byte for byte across all twelve retail editions. Assets were converted into
editable source formats whose encoders regenerate the shipped bytes. The
reconstruction is verified mechanically by building every edition and comparing
each output against its cartridge by SHA-1 checksum, alongside structural checks
for shiftability, symbol-based linking, relocation invariants, and compilation
with modern GCC (see [Verification](#verification)).

### Findings

1. **Lineage.** Thirty-seven routines of the games’ system library correspond to
   routines of [SGL](https://www.infochunk.com/saturn/segahtml_en/sgl/sglr/),
   Sega’s library for the [Saturn](https://en.wikipedia.org/wiki/Sega_Saturn), a
   platform for which Camelot had previously developed
   [Shining Force III](https://en.wikipedia.org/wiki/Shining_Force_III). They
   share its fixed-point format, its 65,536-unit angle, and its 12-word matrix,
   with the bookkeeping reduced to fit 32 KB of fast IWRAM
   ([comparison](games/tbs/src/system/README.md#sgl-lineage-and-call-reference)).
2. **Toolchain and ABI.** Game Thumb C appears to have been compiled with a
   development snapshot of
   [GCC](https://en.wikipedia.org/wiki/GNU_Compiler_Collection) 2.96 from July
   2000, a line the GCC project
   [never released](https://gcc.gnu.org/gcc-2.96.html), invoked with
   `-fcall-used-r4` across all game code (switching overlay-only C to `-Os` in
   the sequel). The identification rests on earlier public work by Tarpman,
   Karathan, and Coaltergeist. RAM-copied ARM C kernels compile with GCC 2.95.2,
   and the shared flash and MusicPlayer2000 sound libraries with `old_agbcc`.
3. **Architecture.** Cutscenes, menus, and battles are written as straight-line
   C: a single blocking call (`slSynch`) advances the game by one tick, and a
   cold-start engine switcher starts each mode of play from a clean state
   ([the engine guide](docs/tbs/engine.md)).
4. **The sequel.** _The Lost Age_ is a direct evolution of the first game’s
   code, and two pieces of that code show that it was forked from the Japanese
   edition ([comparison of the two games](docs/tla/sequel.md)).
5. **Development tools.** Camelot’s debug mode and its test rooms, ten in the
   first game and twelve in the second, remain on the retail cartridges behind a
   single global flag ([first game](docs/tbs/debug.md),
   [second game](docs/tla/debug.md)).

### Limitations

- **Binary equivalence is not authorship.** A byte-for-byte match establishes
  that the compiled bytes agree with the cartridge; it does not show that the
  source reads as Camelot wrote it. Identifiers, comments, documentation, and
  file boundaries are the project’s own, since none survive in a cartridge.
- **Assembly and compiler-constrained C.** Routines remaining in assembly are
  those evidenced as hand-written rather than compiled C, each citing its
  compiler-provenance proof ([Assembly provenance](#assembly-provenance)). A
  small number of C sites retain compiler-steering forms kept solely to satisfy
  the historical compiler; each is annotated inline alongside its plain intent
  ([Compiler matching and fake matches](#compiler-matching-and-fake-matches)).
- **Empirical inference.** Both the SGL lineage and the compiler identification
  are inferred from the binaries; neither is documented by the games’ makers.
- **Unresolved intent.** Questions that cannot be settled from the retail
  cartridges alone are recorded as `XXX (no evidence):` rather than filled by
  speculation.

## Building

Building is the means by which the reconstruction is verified: each edition must
reproduce its original cartridge byte for byte, as compared by SHA-1.

The source is held entirely in readable formats: C and hand-written assembly for
the code, indexed PNG for images, JASC-PAL `.pal` files for standalone palettes,
gettext `.po` catalogues for dialogue, tab-separated `.tsv` tables for maps and
lists, and MIDI and WAV for sound.

### System requirements

**Linux** (Debian or Ubuntu; the equivalent packages on other distributions):

```bash
sudo apt install build-essential binutils-arm-none-eabi git libpng-dev
```

**macOS**, with [Homebrew](https://brew.sh):

```bash
xcode-select --install
brew install arm-none-eabi-binutils libpng
```

**Windows:** WSL is installed by running `wsl --install` in PowerShell and
restarting; the Linux step is then followed inside **Ubuntu**.

Two further tools are optional. `make test` checks formatting where
`clang-format-20` is installed, and `make modern` (together with `test-headers`
and `compile_commands.json`) requires `arm-none-eabi-gcc`. On Debian or Ubuntu:

```bash
sudo apt install gcc-arm-none-eabi clang-format-20
```

On macOS:

```bash
brew install arm-none-eabi-gcc llvm@20
```

### Historical matching build

Alchemy and its historical compilers,
[alchemy-gcc](https://github.com/PascalPixel/alchemy-gcc), are cloned side by
side. The compilers are installed into Alchemy once, and the source is then
built:

```bash
git clone https://github.com/PascalPixel/alchemy
git clone https://github.com/PascalPixel/alchemy-gcc
make -C alchemy-gcc install
cd alchemy
make
```

- `make -C alchemy-gcc install` builds the compilers, the assembler, and libgcc,
  and copies them into `alchemy/tools/alchemy-gcc/`, as pret installs agbcc.
- `make` builds all twelve editions into `out/<edition>/<edition>.gba` and
  checks each ROM against `rom.sha1`.
- `make tbs-en` or `make tla-en` builds one edition (`tbs` or `tla`, followed by
  `ja`, `en`, `de`, `es`, `fr`, or `it`). `make compare-tbs-en` verifies its
  SHA-1 checksum at the same time.

### Modern GCC build

`make modern` compiles and links all twelve editions with `arm-none-eabi-gcc`
into `out/modern/<edition>/<edition>.gba` (`modern-tbs`, `modern-tla`, or
`modern-tbs-en` for subsets). It does not require `alchemy-gcc`. Modern builds
provide stricter frontend diagnostics, standalone header checks, and DWARF-5
debug output, and are not expected to match `rom.sha1`.

### Optional fixes

Modern builds always enable `UBFIX`. The original compilers cannot parse the
anonymous unions some of those fixes use. Run `make BUGFIX=1 tla-en` to enable
the additional gameplay fixes. Each build has its own output directory.

| Command | Fixes | Output |
| --- | --- | --- |
| `make tla-en` | Matching game | `out/tla-en/` |
| `make UBFIX=1 tla-en` or `make modern-tla-en` | Undefined behaviour | `out/modern/tla-en/` |
| `make BUGFIX=1 tla-en` | Undefined behaviour and gameplay | `out/modern/bugfix/tla-en/` |

`make test-fixes` links both modern configurations and checks that enabling the
gameplay switches changes each image. It defaults to both English games.
Set `FIX_EDITIONS` to a space-separated list for other languages, or run
`make test-fixes FIX_EDITIONS='$(EDITIONS)'` for all twelve editions.
The optional mGBA tests in Alchemy Devtools check representative routines
in all three builds, including definition bounds, event ordering and visible
text tiles. Its `all_edition_fixes` test runs them across all twelve editions.

### Editions

The study covers both games in each of the six languages in which they were
released:

| Edition  | Title                             | Language | Year |
| -------- | --------------------------------- | -------- | ---- |
| `tbs-ja` | 黄金の太陽 開かれし封印           | 日本語   | 2001 |
| `tbs-en` | Golden Sun                        | English  | 2001 |
| `tbs-de` | Golden Sun                        | Deutsch  | 2002 |
| `tbs-es` | Golden Sun                        | Español  | 2002 |
| `tbs-fr` | Golden Sun                        | Français | 2002 |
| `tbs-it` | Golden Sun                        | Italiano | 2002 |
| `tla-ja` | 黄金の太陽 失われし時代           | 日本語   | 2002 |
| `tla-en` | Golden Sun: The Lost Age          | English  | 2003 |
| `tla-de` | Golden Sun: Die vergessene Epoche | Deutsch  | 2003 |
| `tla-es` | Golden Sun: La Edad Perdida       | Español  | 2003 |
| `tla-fr` | Golden Sun: L’âge perdu           | Français | 2003 |
| `tla-it` | Golden Sun: L’era perduta         | Italiano | 2003 |

Outside Japan the first game carried no subtitle; `tbs` takes its Japanese one,
_The Broken Seal_, and `tla` is _The Lost Age_.

## Verification

Every change is verified against both the retail checksums and the repository’s
structural checks:

```bash
make             # build all twelve editions and verify every SHA-1 against rom.sha1
make test        # run build-tool tests, clang-format-20 checks, and ags-check
```

`make` must report `OK` for all twelve ROMs, and `make test` must pass with zero
violations. CI builds all twelve editions with both toolchains. It runs the
incremental, header, interface, dependency, object, linking, shift and optional
fix checks on the English games (and `test-interfaces` across all twelve
editions). The host tool tests include declaration and actor-script terminator
checks and the per-game counts for each remaining kind of fake match.

```bash
make compare-tla-de          # build and verify one edition: {tbs,tla}-{ja,en,de,es,fr,it}
make modern                  # build and link all twelve editions with arm-none-eabi-gcc into out/modern/
make test-headers            # check every C header compiles standalone and is guarded against double include
make test-interfaces         # verify cross-file LTO types, prototypes and zero warnings across all editions
make test-deps               # check transitive imports in scenes and battle effects
make test-fakematches        # check the marker kinds and counts in each game
make test-fixes              # link the modern and BUGFIX variants of both English games
make test-shift              # verify ROM symbol movement in both English games
make test-incremental        # recompile unchanged main and overlay sources and require no relinks
make test-linking            # insert dummy scene/map/resource rows to verify symbol-based linking
make test-objects            # check PIC RAM-copied kernels and IWRAM-resident relocations
make SHIFT=4 tbs-en          # shift everything after the ROM header by 4 bytes to verify shiftability
make DEBUG=1 tbs-en          # build with DWARF debug info into out/debug/ (combine with MODERN=1 for DWARF-5)
make size                    # print ROM, IWRAM, EWRAM and tightest scene overlay headroom
make compile_commands.json   # write a clangd/LSP compilation database (COMPDB_EDITION=tla-en)
make help                    # list all targets
```

The linker sees a data symbol's name without its C type. `ags-check` compares
simple file-scope `extern` objects with C definitions in the same game and
shared code. It checks element type, qualification, array rank and literal
bounds. A matching definition in any edition suffices. Pointers, function
signatures, macro expressions and symbols supplied by assembly or the linker
are outside this check. Use plain `const` for new ROM tables. Where GCC 2.9
requires an unqualified table, `ROM_TABLE` keeps the type consistent in each
build. `ROM_TABLE_IN_RODATA` preserves the position of a definition between
other tables.

`test-deps` reads the generated dependency lists, including shared scene
sources. It checks the debug and UI header boundaries and counts scene
dependencies on the large battle and graphics headers. `test-shift` checks
the fixed cartridge header and the four-byte displacement of global ROM
symbols. Compressed overlay sizes can change when embedded addresses move.
The check also flags literal game addresses in C outside the header definitions.

### Incremental builds

A source or header edit advances the affected C files’ `.o.stamp` timestamps.
The build replaces the object only when its bytes change, including
relocations. A comment edit can therefore finish after compilation. A second
build skips that compilation too.

Overlays link against the main image. Each overlay’s `needs` file lists
unresolved names and names from its linker script, including assertions.
The build selects those exports into `out/<edition>/overlays/<name>.symbols.elf`.
An edit to main code that leaves this file unchanged can skip the overlay
link and compression. A change to the overlay’s own objects or script still
relinks it.

If a branch switch or file rename leaves stale dependency lists, remove the
affected edition’s `deps.mk` and `objects.mk` under `out/` and rebuild.

## Source conventions

### Code

The game source is C89 with the GNU extensions of 2000, styled after
[SGL](https://www.infochunk.com/saturn/segahtml_en/sgl/sglr/), Sega’s Saturn
library, on which Camelot appears to have modelled its system library. Where
pret has settled a question, its answer is followed, and nothing here is
stricter than pret.

- Structured data is accessed through structs and enums, and magic numbers are
  replaced with named constants once understood.
- Ordinary numbers are decimal; hexadecimal is used where a programmer of the
  period would have used it (bitmasks, hardware addresses, register bits,
  flags).
- SGL’s types and macros are used: `Uint8`–`Sint32`, `Bool` (`TRUE`/`FALSE`),
  `ON`/`OFF`, `OK`/`NG`, fixed-point `toFIXED(0.3)`, and angles `DEGtoANG(45)`.
  Plain pixel coordinates are plain integers.
- Behavioural differences between editions are guarded by descriptive feature
  macros in `games/<game>/include/edition.h` (for example,
  `LUCKY_DICE_HELP_AFTER_LOSS`), queried with `#if FEATURE` or
  `WHEN(FEATURE, on, off)`. Language-specific text and layout use
  `JAPANESE_OR(ja, others)`, `<LANGUAGE>_OR`, or
  `BY_LANGUAGE(ja, en, de, es, fr, it)`.
- A macro that makes more than one call is written as a comma expression, since
  `do { } while (0)` compiles differently in every edition.
- `system.h` is the system library’s single header. A module’s main header
  declares each function of its stub table once, in table order, and a stub is
  its target’s name plus `Stub`. A C file includes only what its code needs.
- A type keeps its tag (`typedef struct ACTOR { ... } ACTOR`) and is
  forward-declared as `struct ACTOR;`, since the historical compilers refuse a
  repeated typedef.

### Where declarations live

Keep a type, constant or helper used by a single source file beside that
code. When several files in one subsystem need it, give them a private header
in their `src/` directory. For example, the Djinn menu’s tutorial and preview
share `src/menu/djinn_internal.h`. The item menu can change independently.
Keep a module’s `*_internal.h` for what the module broadly shares. Declare
interfaces used by other modules under `include/` and include the header
that owns a declaration directly.

Both games keep their own source trees. Put an identical helper or data
format in [`games/common/`](games/common/README.md) when the two games
use it in the same way. Keep different state layouts, timings and rules
with their game. For a long effect, name the phase boundaries and explain
when each resource is acquired and released. Preserve the order of work
within each tick and check every edition after a change.

### Names

A function’s name begins with a two-letter subsystem prefix, followed by
`PascalCase` words (`fdActorGetById`, `btEffectRunCastingImpact`):

| Prefix | Subsystem                                                      |
| ------ | -------------------------------------------------------------- |
| `sl`   | System library and sound (`system/`, `sound/`)                 |
| `bt`   | Battle engine and battle effects (`battle/`, `battle_effect/`) |
| `fd`   | Field engine (`field/`)                                        |
| `mn`   | Menus, windows, and shops (`window/`, `menu/`, `shop/`)        |
| `gm`   | Game data and rules (`game/`)                                  |
| `sc`   | Scene scripts (`scene/`)                                       |
| `db`   | Debug scenes (`debug/`)                                        |

The system library keeps SGL’s prefix, `sl`, and where SGL defines the same
routine, SGL’s own name (`slSetEvent`, `slSynch`, `slRotX`; see
[`games/tbs/src/system/README.md`](games/tbs/src/system/README.md#sgl-lineage-and-call-reference)).
Most of its files are named `sl_` plus a short name (`sl_frame.c`,
`sl_vblank.c`, `sl_div.s`), and the folder’s README maps each file to its role.

- **Globals and tables:** `PascalCase` (`TickCount`, `Formations`)
- **Types (`struct`/`enum`/`typedef`):** `UPPER_SNAKE_CASE` (`ACTOR`, `UNIT`)
- **Fields and locals:** `camelCase`
- **Constants and macros:** `UPPER_SNAKE_CASE`
- **Spelling:** Words are written out in full, except standard C abbreviations
  (`ptr`, `buf`, `src`, `dest`, `len`, `str`, `msg`, `init`, `min`, `max`,
  `num`, `tmp`, `err`, `ctx`, `args`, `info`, `pos`, `prev`, `addr`, `param`,
  `config`, and loop counters `i`/`j`/`k`). Hardware and format abbreviations
  stay in capitals (`slIRQLock`, `slDecompressByteLZ`), and BIOS calls and SDK
  libraries keep their own names. The system library’s `sl_` file names keep
  their short forms.
- **Order:** The linker places an uninitialised common global by a hash of its
  name, so renaming one can move it; a name is chosen that preserves the ROM’s
  order.
- **Terminology:** The English text of _Golden Sun_ is preferred first, then
  standard GBA terms, then plain English, with one word per concept. The
  glossaries in [`docs/tbs/glossary.md`](docs/tbs/glossary.md) and
  [`docs/tla/glossary.md`](docs/tla/glossary.md) hold the settled terms (for
  example, a **tick** is one game-loop step; a **frame** is one hardware screen
  refresh).

### Layout and comments

Formatting follows **clang-format 20** with [`.clang-format`](.clang-format):
4-space indentation, Allman braces, and aligned declarations, assignments,
macros, and trailing comments. `make test` checks it where `clang-format-20` is
installed, and CI always does.

Comments are written with `//`, wrapped to 100 columns, and state what the code
cannot: what it does for the game, what the player sees, units, and why a form
is forced. A file opens with a comment stating what it is. A comment does not
narrate what the next line plainly does, and says nothing of the ROM, the
compiler, or addresses beyond the structured markers below. An event’s message
call carries the English dialogue line above it (`// "Is Jenna back yet?"`)
wherever the message is certain.

| Marker                       | Meaning                                                                  |
| ---------------------------- | ------------------------------------------------------------------------ |
| `// BUG:`, `BUGFIX`          | Preserved retail bug with an opt-in fix behind a `FIX_` flag             |
| `// UB:`, `UBFIX`            | Preserved C undefined behaviour with a clean version behind `UBFIX`      |
| `// DEAD:`                   | Code kept for ROM matching that cannot affect runtime output             |
| `// FALLTHROUGH:`            | Intentional actor-script array fallthrough into the next array           |
| `// LEFTOVER(kind):`         | Camelot’s code that leaves no instruction here but shapes the bytes      |
| `// FAKEMATCH(kind):`        | A form kept only so the historical compiler emits matching code          |
| `Unused:`, `UNUSED`          | Code or data nothing in the game reaches                                 |
| `XXX:`, `XXX (no evidence):` | Open question (the latter unresolvable from the retail cartridges alone) |

Open questions are listed by `grep -rnI "XXX" games` (`-I` skips binary assets).

## Compiler matching and fake matches

A fake match is C shaped awkwardly in order to make the historical compiler emit
matching machine code. Each is annotated inline with its plain intent:

```c
// FAKEMATCH(temporary): the bits held in a local; as *flags |= bits.
```

A fake match is identified by writing the expression the plain way. If the bytes
stay the same, the plain form is the source; if they change, and no programmer
would have written the constrained form for the program’s sake, it is a fake
match. The taxonomy, ordered from most serious to mildest:

- **`signature`:** a false type, a `const` left off, or a call through the wrong
  function type.
- **`volatile`:** `volatile` on anything other than hardware or memory shared
  with an interrupt.
- **`asm`:** an inline asm with instructions, an asm label, or a register name
  in game code.
- **`barrier`:** an empty asm, or an asm operand that does not describe what the
  asm does.
- **`wrapper`:** a call layer needed only by the compiler.
- **`temporary`:** a copy or local that exists only to alter how the code
  compiles.
- **`dead`:** a store, test, or block that cannot change the result and leaves
  no instruction of its own, such as `*&x = value` on a word-sized local.

The five serious kinds (`signature` through `wrapper`) do not appear in the
repository and are never introduced; remaining sites are confined to `temporary`
and `dead` and are listed by `grep -rn "FAKEMATCH(" games`. When a site goes
away, lower the reviewed counts in the Makefile's `test-fakematches` rule.

Plain C needs no tag: `goto`; a default set where a local is declared
(`// Default:`); an equivalent spelling (`p[n]` for `*(p + n)`); a local that
holds a pointer across calls or names one constant where it is declared; one
variable carrying two values in turn; a range test wider than its loop;
`volatile` on hardware; a macro shared by four or more sites of one kind whose
one plain definition matches them all; and inline helpers (the system library’s
and the field’s Thumb call) whose asm and register names are the program.

Code whose instructions appear in the ROM yet cannot change the result is
Camelot’s: it is written as the ROM has it and marked `// DEAD:`. Camelot’s code
that leaves no instruction of its own yet still shapes the bytes is marked
`// LEFTOVER(kind):` (`frame` for unreferenced stack reserved in the frame of
two words or more, `template` for a shape copied from sibling routines). A
`LEFTOVER` marker must cite concrete evidence, such as another edition or the
other game; without evidence it is classified as a fake match.

To resolve a fake match, the plain form is tested with `make compare-tla-en` (or
the relevant edition). If it matches, the marker is removed and all twelve
editions are verified with `make`. Where the plain form diverges, declaration
order, local types, or inverted branches may be tested; a milder fake match
(`dead`) is never traded for a more serious one (`temporary`, `barrier`,
`volatile`, or `signature`).

## Assembly provenance

Source takes the form the original had. A routine remains in assembly only where
original library source shows it (MusicPlayer2000’s routines in pret’s `m4a_1.s`)
or where no compiler of its period could emit its machine code: registers shared
across functions, a return through `ip`, a callee-saved register used unsaved,
or an instruction absent from its compiler’s machine description
(`alchemy-gcc`’s `gcc/config/arm/arm.md` for Thumb game C, `agbcc/gcc/thumb.md`
for the sound and flash libraries, and `gcc-2.95.2/gcc/config/arm/arm.md` for
ARM C). Every remaining assembly routine records this proof in a `Why assembly:`
comment (`grep -rn "Why assembly:" games`).

Assembly lives in `.s` files, or inline in the system library header that
performs the operation (`slDMAXCopy`, `slUnitMatrix`, `slMulFXArm`, `BiosStop`).
Inline assembly in game C present only to steer the compiler (such as pinning a
local to a register or emitting an empty barrier) is classified as a fake match
and disallowed.

## Documentation

Division overviews live in [`docs/`](docs), and each folder’s guide is its
`README.md` under `games/`. Along with this file and the root `README.md`, these
are the only Markdown files permitted in the repository (enforced by
`make test`). [alchemy.pascalpixel.com](https://alchemy.pascalpixel.com) is
built directly from them, so documentation is kept in step with any change to
documented behaviour.

- **Reader:** a programmer new to this code, or one locating a subsystem. A page
  gives the conceptual model of its subject, the reason it is built that way,
  and the location of its files, one level above the code; field layouts and
  call graphs belong in the source.
- **Once:** every mechanism, value, diagram, and recording has one owning page,
  and other pages link to it.
- **Voice:** that of a careful study, written with respect for the game and its
  makers, in plain English and short paragraphs. A page opens on what can be
  observed in the game, gives the reason directly after the definition, and
  prefers one clear example to an inventory. Every fact stays exact, and the
  plot is not retold.
- **Names and numbers:** places, people, and events as the game’s text names
  them, and numbers by the name the code gives them, in the player’s units.
- **Pictures:** recordings and screenshots of the game itself, with no text
  baked in, at moments the player can reach; small Mermaid diagrams only for a
  structure or order no recording can show.
- **Links:** a folder’s README has a unique `#` heading; a glossary term is
  linked at its first use, and a heading is renamed only together with every
  link to it.

## Assets and build tools

- **Pictures and palettes:** Indexed PNGs carrying their real GBA palettes,
  oriented as displayed in the game, and JASC-PAL `.pal` text files for
  standalone palettes (validated by `tools/ags-check`).
- **Sound and text:** WAV samples, MIDI songs, and gettext `.po` catalogues
  under `games/<game>/text/`.
- **Tables:** Tab-separated `.tsv` files with a lowercase header row, decimal
  numbers, one value per cell, and no blank or comment lines (enforced by
  `tools/ags-check`); no JSON. A table read by code is a C array wherever
  possible.
- **Packing patches:** The `*_patch.tsv` files record the few bytes where a
  shipped compressed asset differs from the stream Camelot’s packer would
  otherwise emit, each with its proof, and do not grow.
- **Build tools:** Small standalone C utilities under `tools/` with unit tests,
  encoding general file formats rather than game-specific knowledge. No raw
  binary blobs.

The repository is kept strictly to what the build reads, following pret’s
practice: nothing a script can produce is committed, each fact is recorded once
beside the thing it concerns, and every file states what reads it.

## Corrections and errata

Alchemy is maintained primarily as a study repository. Factual corrections,
clearer names or comments, documentation fixes, and solved fake matches may be
recorded in an [issue](https://github.com/PascalPixel/alchemy/issues) or
proposed in a pull request, subject to the clean-room boundaries above and a
clean pass of `make` and `make test`.
