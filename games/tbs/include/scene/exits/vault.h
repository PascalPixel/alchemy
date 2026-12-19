#ifndef ALCHEMY_SCENE_EXITS_VAULT_H
#define ALCHEMY_SCENE_EXITS_VAULT_H

// SceneIdVault's doors and entrances: a door's one number names both ways.
enum
{
    VAULT_WORLD_MAP_SOUTH      = 1,
    VAULT_NORTH_UNUSED         = 2, // inside the north gate; no exit leads here
    VAULT_FROM_WORLD_MAP_NORTH = 3,
    VAULT_LOG_ROOMS_A_EAST_SOUTHEAST  = 5,
    VAULT_LOG_ROOMS_A_SOUTHEAST       = 6,
    VAULT_LOG_ROOMS_A_SOUTHWEST       = 7,
    VAULT_LOG_ROOMS_A_EAST            = 8,
    VAULT_LOG_ROOMS_A_NORTH_NORTHEAST = 9,
    VAULT_LOG_ROOMS_A_NORTHWEST       = 10,
    VAULT_SANCTUM                     = 11,
    VAULT_STONE_ROOMS                 = 12,
    VAULT_LOG_ROOMS_A_WEST            = 13,
};

// SceneIdVault's exits that no entrance shares a number with.
enum
{
    VAULT_TO_WORLD_MAP_NORTH = 2,
    VAULT_TO_VAULT_REVISIT   = 14,
};

// SceneIdLogRoomsA's doors and entrances: a door's one number names both ways.
enum
{
    LOG_ROOMS_A_VAULT_EAST_SOUTHEAST  = 5,
    LOG_ROOMS_A_VAULT_SOUTHEAST       = 6,
    LOG_ROOMS_A_VAULT_SOUTHWEST       = 7,
    LOG_ROOMS_A_VAULT_EAST            = 8,
    LOG_ROOMS_A_VAULT_NORTH_NORTHEAST = 9,
    LOG_ROOMS_A_VAULT_NORTHWEST       = 10,
    LOG_ROOMS_A_INN_FROM_INN_UPSTAIRS = 11,
    LOG_ROOMS_A_INN_UPSTAIRS_FROM_INN = 12,
    LOG_ROOMS_A_VAULT_WEST            = 13,
    LOG_ROOMS_A_CRATE_ROOM_FROM_LOFT  = 14,
    LOG_ROOMS_A_LOFT_FROM_CRATE_ROOM  = 15,
    LOG_ROOMS_A_LOFT_AFTER_LOSING_TO_THIEVES =
        16, // The inn's loft after the party loses the battle with the three
            // thieves (scLogRoomsALoseToThieves).
    LOG_ROOMS_A_LOFT_AFTER_THIEVES_DEFEATED =
        17, // The inn's loft after the party beats the three thieves
            // (scLogRoomsADefeatThieves).
};

// SceneIdLogRoomsA's exits that no entrance shares a number with.
enum
{
    LOG_ROOMS_A_INN_UPSTAIRS_TO_INN = 11,
    LOG_ROOMS_A_INN_TO_INN_UPSTAIRS = 12,
    LOG_ROOMS_A_LOFT_TO_CRATE_ROOM  = 14,
    LOG_ROOMS_A_CRATE_ROOM_TO_LOFT  = 15,
    LOG_ROOMS_A_TO_SANCTUM          = 16,
};

// SceneIdStoneRooms's doors and entrances: a door's one number names both ways.
enum
{
    STONE_ROOMS_VAULT              = 1,
    STONE_ROOMS_FROM_LUNPA         = 2,
    STONE_ROOMS_FROM_VAULT_REVISIT = 10,
};

// SceneIdStoneRooms's exits that no entrance shares a number with.
enum
{
    STONE_ROOMS_TO_VAULT_REVISIT = 2,
    STONE_ROOMS_TO_LUNPA         = 3,
};

// SceneIdVaultRevisit's doors and entrances: a door's one number names both
// ways.
enum
{
    VAULT_REVISIT_FROM_VAULT            = 1,
    // inside the north gate; no exit leads here
    VAULT_REVISIT_NORTH_UNUSED          = 2,
    VAULT_REVISIT_LOG_ROOMS_B_SOUTHEAST = 5,
    VAULT_REVISIT_LOG_ROOMS_B_SOUTH     = 6,
    VAULT_REVISIT_LOG_ROOMS_B_SOUTHWEST = 7,
    VAULT_REVISIT_LOG_ROOMS_B_EAST      = 8,
    VAULT_REVISIT_LOG_ROOMS_B_NORTH     = 9,
    VAULT_REVISIT_LOG_ROOMS_B_NORTHWEST = 10,
    VAULT_REVISIT_SANCTUM               = 11,
    VAULT_REVISIT_STONE_ROOMS           = 12,
    VAULT_REVISIT_VAULT_CAVE_PASSAGE    = 13,
    VAULT_REVISIT_VAULT_CAVE_MOUTH      = 14,
};

// SceneIdVaultRevisit's exits that no entrance shares a number with.
enum
{
    VAULT_REVISIT_TO_WORLD_MAP_SOUTH = 1,
    VAULT_REVISIT_TO_WORLD_MAP_NORTH = 2,
};

// SceneIdLogRoomsB's doors and entrances: a door's one number names both ways.
enum
{
    LOG_ROOMS_B_VAULT_REVISIT_SOUTHEAST = 5,
    LOG_ROOMS_B_VAULT_REVISIT_SOUTH     = 6,
    LOG_ROOMS_B_VAULT_REVISIT_SOUTHWEST = 7,
    LOG_ROOMS_B_VAULT_REVISIT_EAST      = 8,
    LOG_ROOMS_B_VAULT_REVISIT_NORTH     = 9,
    LOG_ROOMS_B_VAULT_REVISIT_NORTHWEST = 10,
    LOG_ROOMS_B_INN_FROM_INN_UPSTAIRS   = 11,
    LOG_ROOMS_B_INN_UPSTAIRS_FROM_INN   = 12,
};

// SceneIdLogRoomsB's exits that no entrance shares a number with.
enum
{
    LOG_ROOMS_B_INN_UPSTAIRS_TO_INN = 11,
    LOG_ROOMS_B_INN_TO_INN_UPSTAIRS = 12,
};

// SceneIdVaultCavePassage's doors and entrances: a door's one number names both
// ways.
enum
{
    VAULT_CAVE_PASSAGE_VAULT_CAVE_MOUTH              = 1,
    VAULT_CAVE_PASSAGE_VAULT_CAVE_VAMBRACE_NORTHWEST = 2,
    VAULT_CAVE_PASSAGE_NORTH_WATER_ROOM_WEST         = 3,
    VAULT_CAVE_PASSAGE_NORTH_WATER_ROOM_EAST         = 4,
    VAULT_CAVE_PASSAGE_WATER_ROOM_NORTH_WEST         = 5,
    VAULT_CAVE_PASSAGE_VAULT_CAVE_VAMBRACE_EAST      = 6,
    VAULT_CAVE_PASSAGE_VAULT_CAVE_VAMBRACE_SOUTHEAST = 7,
    VAULT_CAVE_PASSAGE_WATER_ROOM_CHEST              = 8,
    VAULT_CAVE_PASSAGE_CHEST_WATER_ROOM              = 9,
    VAULT_CAVE_PASSAGE_VAULT_REVISIT                 = 10,
    VAULT_CAVE_PASSAGE_LADDER_CHEST                  = 11,
    VAULT_CAVE_PASSAGE_CHEST_LADDER                  = 12,
    VAULT_CAVE_PASSAGE_WATER_ROOM_NORTH_EAST         = 13,
};

// SceneIdVaultCaveVambrace's doors and entrances: a door's one number names
// both ways.
enum
{
    VAULT_CAVE_VAMBRACE_VAULT_CAVE_PASSAGE_NORTH     = 1,
    VAULT_CAVE_VAMBRACE_VAULT_CAVE_MOUTH_NORTH       = 2,
    VAULT_CAVE_VAMBRACE_NORTH_FROST_ROOM             = 3,
    VAULT_CAVE_VAMBRACE_NORTH_WEST                   = 4,
    VAULT_CAVE_VAMBRACE_WEST_NORTH                   = 5,
    VAULT_CAVE_VAMBRACE_VAULT_CAVE_PASSAGE_SOUTHWEST = 6,
    VAULT_CAVE_VAMBRACE_VAULT_CAVE_MOUTH_SOUTH       = 7,
    VAULT_CAVE_VAMBRACE_FROST_ROOM_NORTH             = 8,
    VAULT_CAVE_VAMBRACE_FROST_ROOM_SOUTH             = 9,
    VAULT_CAVE_VAMBRACE_VAULT_CAVE_PASSAGE_SOUTH     = 10,
    VAULT_CAVE_VAMBRACE_SOUTH_FROST_ROOM             = 11,
    VAULT_CAVE_VAMBRACE_CHEST_FROM_FROST_ROOM        = 13,
    VAULT_CAVE_VAMBRACE_FROST_ROOM_FROM_CHEST        = 14,
};

// SceneIdVaultCaveVambrace's exits that no entrance shares a number with.
enum
{
    VAULT_CAVE_VAMBRACE_FROST_ROOM_TO_CHEST = 13,
    VAULT_CAVE_VAMBRACE_CHEST_TO_FROST_ROOM = 14,
};

// SceneIdVaultCaveMouth's doors and entrances: a door's one number names both
// ways.
enum
{
    VAULT_CAVE_MOUTH_VAULT_REVISIT             = 1,
    VAULT_CAVE_MOUTH_VAULT_CAVE_PASSAGE        = 2,
    VAULT_CAVE_MOUTH_VAULT_CAVE_VAMBRACE_SOUTH = 3,
    VAULT_CAVE_MOUTH_SOUTH_NORTH               = 4,
    VAULT_CAVE_MOUTH_NORTH_SOUTH               = 5,
    VAULT_CAVE_MOUTH_VAULT_CAVE_VAMBRACE_NORTH = 6,
};

#endif
