#ifndef ALCHEMY_SCENE_EXITS_COLOSSEUM_H
#define ALCHEMY_SCENE_EXITS_COLOSSEUM_H

// SceneIdColosseum's doors and entrances: a door's one number names both ways.
enum
{
    COLOSSEUM_STONE_PASSAGE_STANDS_NORTH          = 1,
    COLOSSEUM_STONE_PASSAGE_STANDS_WEST           = 2,
    COLOSSEUM_COLOSSEUM_TUNNEL                    = 4,
    COLOSSEUM_STANDS_STONE_PASSAGE_WEST           = 5,
    COLOSSEUM_STANDS_STONE_PASSAGE_NORTH          = 6,
    COLOSSEUM_FAILED_TRIAL_FROM_STANDS            = 7,
    COLOSSEUM_COLOSSEUM_AZART_MATCH_WEST          = 12,
    COLOSSEUM_FROM_COLOSSEUM_AZART_MATCH_EAST     = 21,
    COLOSSEUM_FROM_COLOSSEUM_SATRAGE_MATCH_NORTH  = 31,
    COLOSSEUM_FROM_COLOSSEUM_ENTRANCE             = 64,
    COLOSSEUM_LONG_PASSAGE_FROM_WAITING_ROOM_EAST = 65,
    COLOSSEUM_FROM_COLOSSEUM_NAVAMPA_MATCH        = 66,
    COLOSSEUM_LONG_PASSAGE_FROM_WAITING_ROOM_WEST = 67,
    COLOSSEUM_FROM_COLOSSEUM_SATRAGE_MATCH_SOUTH  = 68,
    COLOSSEUM_STANDS_FROM_TRIAL_GROUNDS           = 69,
    COLOSSEUM_CLEARED_TRIAL_FROM_STANDS           = 70,
};

// SceneIdColosseum's exits that no entrance shares a number with.
enum
{
    COLOSSEUM_STONE_PASSAGE_LOCKED_DOOR_TO_STONE_PASSAGE = 3,
    COLOSSEUM_STANDS_TO_FAILED_TRIAL                     = 7,
    COLOSSEUM_TO_COLOSSEUM_SATRAGE_MATCH_WEST            = 21,
    COLOSSEUM_TO_COLOSSEUM_SATRAGE_MATCH_EAST            = 22,
    COLOSSEUM_TO_COLOSSEUM_NAVAMPA_MATCH_NORTH           = 31,
    COLOSSEUM_TO_COLOSSEUM_NAVAMPA_MATCH_SOUTH           = 32,
    COLOSSEUM_WAITING_ROOM_TO_LONG_PASSAGE_EAST          = 64,
    COLOSSEUM_TO_COLOSSEUM_AZART_MATCH                   = 65,
    COLOSSEUM_WAITING_ROOM_TO_PILLARED_PASSAGE_EAST      = 66,
    COLOSSEUM_WAITING_ROOM_TO_LONG_PASSAGE_WEST          = 67,
    COLOSSEUM_TRIAL_GROUNDS_TO_STANDS                    = 69,
    COLOSSEUM_STANDS_TO_CLEARED_TRIAL                    = 70,
};

// SceneIdColosseumTunnel's doors and entrances: a door's one number names both
// ways.
enum
{
    COLOSSEUM_TUNNEL_BABI_PALACE = 1,
    COLOSSEUM_TUNNEL_COLOSSEUM   = 2,
};

// SceneIdColosseumEntrance's doors and entrances: a door's one number names
// both ways.
enum
{
    COLOSSEUM_ENTRANCE_TOLBI = 1,
};

// SceneIdColosseumEntrance's exits that no entrance shares a number with.
enum
{
    COLOSSEUM_ENTRANCE_TO_COLOSSEUM = 2,
};

// SceneIdColosseumAzartMatch's doors and entrances: a door's one number names
// both ways.
enum
{
    COLOSSEUM_AZART_MATCH_RACE_FROM_LEND_A_HAND = 1,
    COLOSSEUM_AZART_MATCH_FROM_COLOSSEUM_WEST   = 2,
    COLOSSEUM_AZART_MATCH_FROM_COLOSSEUM        = 3,
    COLOSSEUM_AZART_MATCH_AFTER_MATCH_WON =
        4, // The return from the battle with Azart when Isaac wins.
    COLOSSEUM_AZART_MATCH_AFTER_MATCH_LOST =
        5, // The return from the battle with Azart when Isaac loses.
};

// SceneIdColosseumAzartMatch's exits that no entrance shares a number with.
enum
{
    COLOSSEUM_AZART_MATCH_TO_COLOSSEUM_EAST   = 4,
    COLOSSEUM_AZART_MATCH_TO_BABI_PALACE      = 5,
    COLOSSEUM_AZART_MATCH_LEND_A_HAND_TO_RACE = 10,
    COLOSSEUM_AZART_MATCH_TO_COLOSSEUM_WEST   = 11,
};

// SceneIdColosseumSatrageMatch's doors and entrances: a door's one number names
// both ways.
enum
{
    COLOSSEUM_SATRAGE_MATCH_RACE_FROM_LEND_A_HAND = 1,
    COLOSSEUM_SATRAGE_MATCH_FROM_COLOSSEUM_EAST   = 2,
    COLOSSEUM_SATRAGE_MATCH_FROM_COLOSSEUM_WEST   = 3,
    COLOSSEUM_SATRAGE_MATCH_AFTER_MATCH_WON =
        4, // The return from the battle with Satrage when Isaac wins.
    COLOSSEUM_SATRAGE_MATCH_AFTER_MATCH_LOST =
        5, // The return from the battle with Satrage when Isaac loses.
};

// SceneIdColosseumSatrageMatch's exits that no entrance shares a number with.
enum
{
    COLOSSEUM_SATRAGE_MATCH_TO_COLOSSEUM_NORTH  = 4,
    COLOSSEUM_SATRAGE_MATCH_TO_BABI_PALACE      = 5,
    COLOSSEUM_SATRAGE_MATCH_LEND_A_HAND_TO_RACE = 10,
    COLOSSEUM_SATRAGE_MATCH_TO_COLOSSEUM_SOUTH  = 11,
};

// SceneIdColosseumNavampaMatch's doors and entrances: a door's one number names
// both ways.
enum
{
    COLOSSEUM_NAVAMPA_MATCH_RACE_FROM_LEND_A_HAND = 1,
    COLOSSEUM_NAVAMPA_MATCH_FROM_COLOSSEUM_SOUTH  = 2,
    COLOSSEUM_NAVAMPA_MATCH_FROM_COLOSSEUM_NORTH  = 3,
    COLOSSEUM_NAVAMPA_MATCH_AFTER_MATCH_WON =
        4, // The return from the battle with Navampa when Isaac wins.
    COLOSSEUM_NAVAMPA_MATCH_AFTER_MATCH_LOST =
        5, // The return from the battle with Navampa when Isaac loses.
};

// SceneIdColosseumNavampaMatch's exits that no entrance shares a number with.
enum
{
    COLOSSEUM_NAVAMPA_MATCH_TO_BABI_PALACE      = 4,
    COLOSSEUM_NAVAMPA_MATCH_TO_BABI_PALACE_LOST = 5,
    COLOSSEUM_NAVAMPA_MATCH_LEND_A_HAND_TO_RACE = 10,
    COLOSSEUM_NAVAMPA_MATCH_TO_COLOSSEUM        = 11,
};

#endif
