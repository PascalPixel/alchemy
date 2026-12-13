#ifndef ALCHEMY_BATTLE_ARENA_LINK_H
#define ALCHEMY_BATTLE_ARENA_LINK_H

// The arena saves the console's multiplayer id in an area flag. The parent
// (0) sends its party first and the child (1) receives first.
#define FLAG_BATTLE_ARENA_LINK_CHILD FLAG_AREA_TEMP(0x02)

#define ARENA_READ_PLAYER_ID(playerId)                                         \
    do                                                                         \
    {                                                                          \
        (playerId) = fdScriptGetFlag(FLAG_BATTLE_ARENA_LINK_CHILD);            \
    } while (0)

#endif
