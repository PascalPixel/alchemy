# Shared Code (`games/common/`)

This page is a guide to the `games/common/` folder of the Alchemy project. It
holds reconstructed flash and MusicPlayer2000 (`m4a`) routines matching the
libraries linked into both Golden Sun cartridges.

Inside [`sdk/`](sdk/README.md) sit the two reconstructed support modules shared
across both builds: the flash save routines (`flash/`) and the MusicPlayer2000
(`m4a`) sound driver (`sound/`). All of Camelot's own code stays inside each
game's directory (`games/tbs/` or `games/tla/`), even when a file happens to be
byte-for-byte identical between the two games.

Each edition compiles `games/common/` into its own object files under
`out/<edition>/obj/games/common/`, and each game's linker script places them at
that cartridge's exact ROM addresses. Because the build searches `games/common`
after `games/<game>/include`, game source files include SDK headers cleanly as
`#include "sdk/flash.h"` or `#include "sdk/sound_driver.h"`.
