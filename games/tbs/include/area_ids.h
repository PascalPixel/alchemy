#ifndef ALCHEMY_AREA_IDS_H
#define ALCHEMY_AREA_IDS_H

// The areas: groups of scenes that share their music and the name shown on arriving from another
// area. Each scene's row of ScenesWork (field/scenes.s) gives its area, and the music and area name
// rules match by it (field/music_rules.s, field/area_name_rules.s). Each is named after the area
// name its rule shows (MsgDebugAreaName); where two areas show one name, or an area's rule shows
// none, it is named after the scenes it holds.

typedef enum AREA_ID
{
    AREA_TITLE_SCREEN,
    AREA_CLEAR_DATA,
    AREA_WORLD_MAP,
    AREA_VALE,
    AREA_SOL_SANCTUM,
    AREA_VAULT,
    AREA_GOMA_CAVE_ENTRANCE,
    AREA_GOMA_CAVE,
    AREA_BILIBIN,
    AREA_MCCOYS_PALACE,
    AREA_BILIBIN_BARRICADE,
    AREA_KOLIMA,
    AREA_KOLIMA_BRIDGE,
    AREA_KOLIMA_FOREST,
    AREA_TRET_TREE,
    AREA_BILIBIN_CAVE,
    // Shows no name of its own.
    AREA_BILIBIN_CAVE_ENTRANCE,
    AREA_IMIL,
    AREA_IMIL_FALLS_CAVE,
    AREA_MERCURY_LIGHTHOUSE,
    AREA_FUCHIN_TEMPLE,
    AREA_FUCHIN_FALLS_CAVE,
    AREA_MOGALL_FOREST,
    AREA_XIAN,
    AREA_ALPINE_CROSSING,
    AREA_ALTIN,
    AREA_ALTIN_PEAK,
    AREA_LAMA_TEMPLE,
    AREA_LAMAKAN_DESERT,
    // Shows "Vale".
    AREA_VALE_CAVE_MOUTH,
    AREA_VALE_CAVE,
    AREA_VAULT_CAVE,
    AREA_KALAY,
    AREA_HAMMET_PALACE,
    AREA_LUNPA,
    AREA_WEST_LUNPA_CAVE,
    AREA_KALAY_DOCKS,
    AREA_TOLBI_BOUND_SHIP,
    AREA_TOLBI_DOCKS,
    AREA_CROSSBONE_ISLE_CAVE,
    AREA_TOLBI,
    // Shows no name of its own.
    AREA_BABI_PALACE,
    // Shows no name of its own.
    AREA_COLOSSEUM,
    AREA_ALTMILLER_CAVE,
    AREA_GONDOWAN_PASSAGE,
    AREA_KALAY_TUNNEL_ENTRANCE,
    AREA_KALAY_TUNNEL,
    AREA_GONDOWAN_CAVE,
    AREA_LUNPA_FORTRESS_GATES,
    AREA_LUNPA_FORTRESS,
    AREA_SUHALLA_DESERT,
    AREA_SUHALLA,
    AREA_SUHALLA_GATE,
    AREA_TUNNEL_RUINS,
    AREA_BABI_LIGHTHOUSE,
    AREA_LALIVERO,
    AREA_VENUS_LIGHTHOUSE_ENTRY,
    AREA_VENUS_LIGHTHOUSE,
    AREA_LEMURIAN_SHIP,
    AREA_TOLBI_SPRING,
    // Shows no name of its own.
    AREA_BATTLE_ARENA,
    AREA_TEST_0,
    AREA_TEST_1,
    AREA_TEST_2,
    AREA_TEST_3,
    AREA_TEST_4,
    AREA_TEST_5,
    AREA_TEST_6,
    AREA_TEST_7,
    AREA_INCREASE_ITEM_AND_LEVEL,
    AREA_MENU_TEST,
} AREA_ID;

#endif
