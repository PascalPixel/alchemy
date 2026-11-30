// The cartridge's first instruction, where the BIOS starts the game: ahead of the cartridge header
// (rom_header.s), it goes on to the game's start-up.

// The power-on entry (entry.s).
void syEntry(void);

void RomStart(void)
{
    syEntry();
}
