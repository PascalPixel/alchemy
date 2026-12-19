// The cartridge's first instruction, where the BIOS starts the game: ahead of
// the cartridge header (sl_header.s), it goes on to the game's start-up.

#include "system/rom_header.h"

// The power-on entry (crt0.s).
void slEntry(void);

void RomStart(void)
{
    slEntry();
}
