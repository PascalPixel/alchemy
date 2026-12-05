# <img src="https://alchemy.pascalpixel.com/icon.svg" width="32" height="32" alt="The Alchemy project"> Contributing

Contributions are welcome. Where something is wrong, poorly named, or hard to
follow, an [issue](https://github.com/PascalPixel/alchemy/issues) is the place
to record it, and a pull request is the place to propose a correction.

The repository is set up as described under [Building](#building). The work that
remains falls under the following headings:

- [Making code easier to read](#code)
- [Giving something a better name](#names)
- [Writing or correcting a comment](#layout-and-comments), or answering an `XXX`
  open question
- [Solving a fake match](#solving-a-fake-match)
- [Writing the C for code still in assembly](#assembly-or-c)
- [Improving the documentation](#documentation)
- [Correcting an image, table, or build tool](#pictures-sound-text-and-tables)

## What to work from

All of Alchemy’s information derives from the project’s own cartridge dumps and
from publicly available sources, such as Telago’s walkthroughs on GameFAQs
([Golden Sun](https://gamefaqs.gamespot.com/gba/468548-golden-sun/faqs/39216),
[The Lost Age](https://gamefaqs.gamespot.com/gba/561356-golden-sun-the-lost-age/faqs/44287)),
[GBATEK](https://problemkaputt.de/gbatek.htm) and
[Sega’s SGL manual](https://www.infochunk.com/saturn/segahtml_en/sgl/sglr/). No
ROM, original or modified, is ever to be committed, attached, or distributed,
and no leaked source code or development material is ever to be consulted.

## Background

### Subject

The games’ source code has never been published. They are two connected
role-playing games, of 201 and 325 scenes on cartridges of 8 MB and 16 MB, a
scale comparable to home-console titles of the period. Both run on a single
custom engine that achieves pseudo-3D effects on a 16.8 MHz handheld with no 3D
graphics hardware.

### Method

Routines were rewritten in C until compilers of the period reproduced the
original machine code exactly. The whole is verified by building every edition
and comparing it with its cartridge by checksum, as set out under
[Building](#building).

### Findings

1. **Lineage.** Thirty-seven routines of the games’ system library correspond to
   routines of [SGL](https://www.infochunk.com/saturn/segahtml_en/sgl/sglr/),
   Sega’s library for the [Saturn](https://en.wikipedia.org/wiki/Sega_Saturn), a
   platform for which Camelot had previously developed
   [Shining Force III](https://en.wikipedia.org/wiki/Shining_Force_III). They
   share its fixed-point format, its 65,536-unit angle, and its 12-word matrix,
   with the bookkeeping reduced to fit 32 KB of fast memory
   ([comparison](games/tbs/src/system/README.md#sgl-lineage-and-call-reference)).
2. **Compiler.** The games appear to have been compiled with a development
   snapshot of [GCC](https://en.wikipedia.org/wiki/GNU_Compiler_Collection) 2.96
   from July 2000, a line the GCC project
   [never released](https://gcc.gnu.org/gcc-2.96.html). The identification rests
   on earlier public work by Tarpman, Karathan, and Coaltergeist.
3. **Architecture.** Cutscenes, menus, and battles are written as straight-line
   C: a single blocking call advances the game by one tick, and an engine loop
   starts each mode of play from a clean state
   ([the engine guide](docs/tbs/engine.md)).
4. **The sequel.** The Lost Age is a direct evolution of the first game’s code,
   and two pieces of that code show that it was forked from the Japanese edition
   ([comparison of the two games](docs/tla/sequel.md)).
5. **Development tools.** Camelot’s debug mode and its test rooms, ten in the
   first game and twelve in the second, remain on the retail cartridges behind a
   single flag ([first game](docs/tbs/debug.md),
   [second game](docs/tla/debug.md)).

### Limitations

- A match shows that the compiled bytes agree. It does not show that the source
  reads as Camelot wrote it: identifiers, comments, and the arrangement of files
  are the project’s own, since none survive in a cartridge.
- A small part of the code remains in assembly, and some of the C is still
  shaped to satisfy the compiler. Both are marked in the source, as described
  under [Solving a fake match](#solving-a-fake-match) and
  [Assembly or C](#assembly-or-c).
- The lineage and the compiler are inferred from the code. Neither is documented
  by the games’ makers.

## Building

Building is the means by which the source is verified: each edition must be
identical to its original cartridge, as compared by SHA-1.

The reconstruction is held entirely in readable formats: C and a little assembly
for the code, PNG for images, JASC-PAL `.pal` files for standalone palettes,
gettext catalogues for dialogue, tab-separated tables for maps, and MIDI and WAV
for sound.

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
`clang-format-20` is installed, and `make modern` requires `arm-none-eabi-gcc`.
On Debian or Ubuntu:

```bash
sudo apt install gcc-arm-none-eabi clang-format-20
```

On macOS:

```bash
brew install arm-none-eabi-gcc llvm@20
```

### Installation

Alchemy and its compilers,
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

### Editions

The project covers both games in each of the six languages in which they were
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
The Broken Seal, and `tla` is The Lost Age.

## Verification before opening a pull request

Once the build is [set up](#building), a change is verified with:

```bash
make             # build all twelve editions and verify every SHA-1 against rom.sha1
make test        # run build-tool tests, clang-format-20 checks, and ags-check
```

`make` must report `OK` for all twelve ROMs, and `make test` must pass with zero
violations. CI runs `compare-editions`, `test`, `test-headers`, `test-objects`,
`modern`, and `MODERN=1 test-objects` on every push and pull request.

```bash
make compare-tla-de          # build and verify one edition: {tbs,tla}-{ja,en,de,es,fr,it}
make modern                  # build and link all twelve editions with arm-none-eabi-gcc into out/modern/
make test-headers            # check every C header compiles standalone and is guarded against double include
make test-linking            # insert dummy scene/map/resource rows to verify symbol-based linking
make test-objects            # check PIC RAM-copied kernels and IWRAM-resident relocations
make SHIFT=4 tbs-en          # shift everything after the ROM header by 4 bytes to verify shiftability
make DEBUG=1 tbs-en          # build with DWARF debug info into out/debug/ (combine with MODERN=1 for DWARF-5)
make size                    # print ROM, IWRAM, EWRAM and tightest scene overlay headroom
make compile_commands.json   # write a clangd/LSP compilation database (COMPDB_EDITION=tla-en)
make help                    # list all targets
```

Should incremental builds behave inconsistently after a change of branch or a
renamed file, deleting `out/*/deps.mk` and `out/*/objects.mk` and rebuilding
resolves it.

## Code

The game source is C89 with the GNU extensions of 2000, styled after
[SGL](https://www.infochunk.com/saturn/segahtml_en/sgl/sglr/), Sega’s Saturn
library, on which Camelot appears to have modelled its system library. Where
pret has settled a question, its answer is followed, and nothing here is
stricter than pret.

- Structured data is accessed through structs and enums, and a magic number is
  replaced with a named constant once it is understood.
- Ordinary numbers are decimal; hexadecimal is used where a programmer of the
  period would have used it (bitmasks, hardware addresses, register bits,
  flags).
- SGL’s types and macros are used: `Uint8`–`Sint32`, `Bool` (`TRUE`/`FALSE`),
  `ON`/`OFF`, `OK`/`NG`, fixed-point `toFIXED(0.3)`, angles `DEGtoANG(45)`.
  Plain pixel coordinates are plain integers.
- Behavioural differences between editions are guarded by descriptive feature
  macros in `games/<game>/include/edition.h` (for example,
  `LUCKY_DICE_HELP_AFTER_LOSS`), queried with `#if FEATURE` or
  `WHEN(FEATURE, on, off)`. Language-specific text and layout use
  `JAPANESE_OR(ja, others)`, `<LANGUAGE>_OR`, or
  `BY_LANGUAGE(ja, en, de, es, fr, it)`.
- A macro that makes more than one call is written as a comma expression, since
  `do { } while (0)` compiles differently in every edition.
- `system.h` is the system library’s one header. A module’s main header declares
  each function of its stub table once, in table order, and a stub is its
  target’s name plus `Stub`. A C file includes only what its code needs.
- A type keeps its tag (`typedef struct ACTOR { ... } ACTOR`) and is declared
  ahead as `struct ACTOR;`, since the old compilers refuse a repeated typedef.

## Names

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
Most of its files are named `sl_` and a short name (`sl_frame.c`,
`sl_vblank.c`, `sl_div.s`), and the folder’s README maps each file to its work.

- **Globals and tables:** `PascalCase` (`TickCount`, `Formations`)
- **Types (`struct`/`enum`/`typedef`):** `UPPER_SNAKE_CASE` (`ACTOR`, `UNIT`)
- **Fields and locals:** `camelCase`
- **Constants and macros:** `UPPER_SNAKE_CASE`
- **Spelling:** Words are written out in full, except the standard C
  abbreviations (`ptr`, `buf`, `src`, `dest`, `len`, `str`, `msg`, `init`,
  `min`, `max`, `num`, `tmp`, `err`, `ctx`, `args`, `info`, `pos`, `prev`,
  `addr`, `param`, `config`, and the loop counters `i`/`j`/`k`). Hardware and
  format abbreviations stay in capitals (`slIRQLock`, `slDecompressByteLZ`), and
  the BIOS calls and the development kit’s libraries keep their own names. The
  system library’s `sl_` file names keep their short forms.
- **Order:** The linker places a global with no starting value by a hash of its
  name, so renaming one can move it; a name is chosen that keeps the ROM’s
  order.
- **Terminology:** The English text of _Golden Sun_ is preferred first, then
  standard GBA terms, then plain English, with one word per concept. The
  glossaries in [`docs/tbs/glossary.md`](docs/tbs/glossary.md) and
  [`docs/tla/glossary.md`](docs/tla/glossary.md) hold the settled terms (for
  example, a **tick** is one game-loop step; a **frame** is one hardware screen
  refresh).

## Layout and comments

Formatting follows **clang-format 20** with [`.clang-format`](.clang-format):
4-space indentation, Allman braces, and aligned declarations, assignments,
macros, and trailing comments. `make test` checks it where `clang-format-20` is
installed, and CI always does.

Comments are written with `//`, wrapped to 100 columns, and state what the code
cannot: what it does for the game, what the player sees, units, and why a form
is forced. A file opens with a comment stating what it is. A comment does not
narrate what the next line plainly does, and says nothing of the ROM, the
compiler or addresses beyond the marks below. An event’s message call has the
line it shows above it, quoted from the English text
(`// "Is Jenna back yet?"`), wherever the message is certain.

| Marker                  | Meaning                                                             |
| ----------------------- | ------------------------------------------------------------------- |
| `// BUG:`, `BUGFIX`     | Preserved retail bug with an opt-in fix behind a `FIX_` flag        |
| `// UB:`, `UBFIX`       | Preserved C undefined behaviour with a clean version behind `UBFIX` |
| `// DEAD:`              | Code kept for ROM matching that cannot affect runtime output        |
| `// LEFTOVER(kind):`    | Camelot’s code that does nothing here but shapes the bytes          |
| `// FAKEMATCH(kind):`   | A form kept only so the old compiler emits the same code            |
| `Unused:`, `UNUSED`     | Code or data nothing in the game reaches                            |
| `XXX:`                  | Open question, with what would settle it                            |

An `XXX` question is a suitable first contribution; they are listed by
`grep -rn "XXX" games`.

## Solving a fake match

A fake match is C shaped awkwardly in order to make the historical compiler emit
matching machine code. Each is annotated with the plain intent:

```c
// FAKEMATCH(temporary): the bits held in a local; as *flags |= bits.
```

A fake match is identified by writing the form the plain way. If the bytes stay
the same, the plain way is the source; if they change, and no programmer would
have written the form for the program’s sake, it is a fake match. The kinds,
most serious first:

- **`signature`:** a false type, a `const` left off, or a call through the wrong
  function type.
- **`volatile`:** `volatile` on anything but hardware or memory an interrupt
  shares.
- **`asm`:** an asm with instructions, an asm label, or a register name, in
  game code.
- **`barrier`:** an empty asm, or an asm operand that does not say what the asm
  does.
- **`wrapper`:** a call layer only the compiler needs.
- **`temporary`:** a copy or a local that exists only to change how the code
  compiles.
- **`dead`:** a store, test, or block that cannot change the result and leaves
  no instruction of its own, such as `*&x = value` on a word-sized local.

Plain C needs no tag: `goto`; a default set where a local is declared
(`// Default:`); an equivalent spelling (`p[n]` for `*(p + n)`); a local that
holds a pointer across calls or names one constant where it is declared; one
variable carrying two values in turn; a range test wider than its loop;
`volatile` on hardware; a macro shared by four or more sites of one kind
whose one plain definition matches them all; and inline helpers,
the system library’s and the field’s Thumb call, whose asm and register names
are the program.

Code whose instructions are in the ROM but cannot change the result is
Camelot’s: it is written as the ROM has it and marked `// DEAD:`. Camelot’s code
that leaves no instruction of its own but still shapes the bytes is a
`LEFTOVER`: `frame` for stack the frame reserves and nothing touches (two words
or more), `template` for a shape copied from sibling routines. It names its
evidence, such as another edition or the other game; without evidence it is a
fake match.

They are listed by `grep -rn "FAKEMATCH(" games`. To solve one, the plain form
is written and tested with `make compare-tla-en` (or the relevant edition). If
it matches, the comment is removed and all twelve editions are verified with
`make`. If it does not, declaration order, local types, or inverted branches are
worth trying; a mild fake match (`dead`) is never traded for a serious one
(`signature` or `volatile`).

## Assembly or C

Source takes the form the original had. A routine is assembly when its authors
wrote it so, as its library’s own source shows (MusicPlayer2000’s routines in
pret’s `m4a_1.s`) or as no compiler of its time would emit it: registers shared
across functions, a return through `ip`, a saved register used unsaved, or an
instruction that no pattern of its compiler’s machine description can emit
(alchemy-gcc’s `gcc/config/arm/arm.md` for the game’s Thumb C,
`agbcc/gcc/thumb.md` for the sound and save libraries, and
`gcc-2.95.2/gcc/config/arm/arm.md` for ARM code). That evidence is cited in the
routine’s `Why assembly:` comment. Anything else is C still to be written, and
its comment says so, since matching C is the only proof that it was C:
`grep -rn "C still to be written" games`.

Assembly is in `.s` files, or inline in the system library function that does
the work, in the header that declares it (`slDMAXCopy`, `slUnitMatrix`,
`slMulFXArm`, `BiosStop`). Assembly in C that is
present only to steer the compiler, such as a local pinned to a register or a
statement that emits nothing, is a fake match, written out where it is used
under its `FAKEMATCH` comment.

## Documentation

Division overviews are in [`docs/`](docs), and each folder’s guide is its
`README.md` under `games/`. These are the only Markdown files besides this guide
and the root `README.md`, which `make test` checks.
[alchemy.pascalpixel.com](https://alchemy.pascalpixel.com) is built directly
from both, so the relevant page is updated in the same pull request as any
change to documented behaviour.

- **Reader:** a programmer new to this code, or one looking for where something
  is. A page gives the model of its subject, the reason it is built that way and
  the location of its files, a level above the code; field layouts and which
  routine calls which belong to the source.
- **Once:** every mechanism, value, diagram and recording has one owning page,
  and others link to it.
- **Voice:** that of a careful study, written with respect for the game and its
  makers, in plain English and short paragraphs. A page opens on what can be
  observed in the game, gives the reason directly after the definition, and
  prefers one clear example to an inventory. Every fact stays exact, and the
  plot is not retold.
- **Names and numbers:** places, people and events as the game’s text names
  them, and numbers by the name the code gives them, in the player’s units.
- **Pictures:** recordings and screenshots of the game itself, with no text
  baked in, at moments the player can reach; small Mermaid diagrams only for a
  structure or order no recording can show.
- **Links:** a folder’s README has a unique `#` heading; a glossary word is
  linked at its first use, and a heading is renamed only together with the links
  to it.

## Pictures, sound, text, and tables

- **Pictures and palettes:** Indexed PNGs carrying their real GBA palettes,
  oriented as displayed in the game, and JASC-PAL `.pal` text files for
  standalone palettes (validated by `tools/ags-check`).
- **Sound and text:** WAV samples, MIDI songs, and gettext `.po` files under
  `games/<game>/text/`.
- **Tables:** Tab-separated `.tsv` files with a lowercase header row, decimal
  numbers, one value per cell, and no blank or comment lines (enforced by
  `tools/ags-check`); no JSON. A table the code reads is a C array where it can
  be.
- **Packing patches:** The `*_patch.tsv` files hold the few bytes where a
  shipped asset differs from the one Camelot’s packer saw, each with its proof,
  and do not grow.
- **Build tools:** Small standalone C utilities under `tools/` with unit tests,
  encoding general file formats rather than game-specific knowledge. No raw
  binary blobs.

The repository is kept to what the build reads, as pret’s are: nothing a script
can produce is committed, a fact is recorded once beside the thing it concerns,
and a new file states what reads it.
