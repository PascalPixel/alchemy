# Shared Code (`games/common/`)

Only Nintendo's GBA development kit libraries live here, inside
[`sdk/`](sdk/README.md): the flash save library and the MusicPlayer2000 (`m4a`)
sound driver. All of Camelot's own code — even files that are byte-for-byte
identical between The Broken Seal and The Lost Age — stays inside each game's
own directory (`games/tbs/` or `games/tla/`).

Each edition compiles `games/common/` into its own object files under
`out/<edition>/obj/games/common/`, and each game's linker script places them at
that cartridge's exact ROM addresses. Because the build searches `games/common`
after `games/<game>/include`, game source files include SDK headers as
`#include "sdk/flash.h"` or `#include "sdk/sound_driver.h"`.
