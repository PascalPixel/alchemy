// The shop's tables: the quantity bar's and the price digits' tile offsets, the
// Game Ticket costs, the gift items, every shop's stock, the sanctum's tunes
// and the inns' prices. The linker places them after the shop's pictures, apart
// from its code.

#include "shop_internal.h"
#include "item_ids.h"
#include "shop/sanctum.h"
#include "sounds.h"

// Where each of the quantity bar's 30 segments starts in its tile buffer: a
// byte column of a 4-bit tile, so four segments to a tile and the next tile
// TILE_SIZE_4BPP bytes on, eight tiles in all.
const Uint16 ShopQuantityBarSegmentOffsets[30] = {
    0,  1,   2,   3,   32,  33,  34,  35,  64,  65,  66,  67,  96,  97,  98,
    99, 128, 129, 130, 131, 160, 161, 162, 163, 192, 193, 194, 195, 224, 225,
};

// Where each of a price's five digits starts in its tile buffer, ones first.
const Uint16 ShopPriceDigitTileOffsets[5] = {
    192,
    144,
    128,
    80,
    64,
};

// The shop credit each Game Ticket costs, by how many have been given: five at
// each price: 300, then 500 doubling to 8000. The gift count stops at 28
// (gmPartyAdjustShopGifts), so every ticket from the 29th costs entry 28's 8000
// and entry 29 is never read.
// clang-format off
const Sint16 ShopGameTicketCreditCosts[30] = {
    300, 300, 300, 300, 300,
    500, 500, 500, 500, 500,
    1000, 1000, 1000, 1000, 1000,
    2000, 2000, 2000, 2000, 2000,
    4000, 4000, 4000, 4000, 4000,
    8000, 8000, 8000, 8000, 8000,
};

// Unused: a list of items ended by 0, which nothing reads: the Long Sword to the Muramasa, the
// Short Sword, Mint, the Demon Axe, Asura's Armor, the Cotton Shirt, the Travel Vest, Herb, Nut and
// the id after the Water of Life.
const Sint16 ShopUnusedItemIds[21] = {
    ITEM_LONG_SWORD, ITEM_BROAD_SWORD, ITEM_CLAYMORE, ITEM_GREAT_SWORD, ITEM_SHAMSHIR,
    ITEM_SILVER_BLADE, ITEM_MASAMUNE, ITEM_ARCTIC_BLADE, ITEM_GAIA_BLADE,
    ITEM_SOL_BLADE, ITEM_MURAMASA, ITEM_SHORT_SWORD, ITEM_MINT, ITEM_DEMON_AXE,
    ITEM_ASURAS_ARMOR, ITEM_COTTON_SHIRT, ITEM_TRAVEL_VEST, ITEM_HERB, ITEM_NUT,
    ITEM_WATER_OF_LIFE + 1, ITEM_NONE,
};
// clang-format on

// clang-format off
// Every shop's stock, a row by stock row: its items, artifacts and type.
const Sint16 ShopStockTable[SHOP_STOCK_ROWS][SHOP_STOCK_COLUMNS] = {
    // SHOP_STOCK_ROW_EMPTY: sells nothing
    {0},
    // Vale's weapon shop
    {
        [SHOP_STOCK_ITEMS] = ITEM_LONG_SWORD, ITEM_SHORT_SWORD, ITEM_MACE, ITEM_WOODEN_STICK,
        [SHOP_STOCK_TYPE] = SHOP_TYPE_WEAPONS,
    },
    // Vale's armor shop
    {
        [SHOP_STOCK_ITEMS] = ITEM_COTTON_SHIRT, ITEM_TRAVEL_VEST, ITEM_ONE_PIECE_DRESS,
                             ITEM_WOODEN_SHIELD, ITEM_PADDED_GLOVES, ITEM_LEATHER_CAP,
        [SHOP_STOCK_TYPE] = SHOP_TYPE_ARMOR,
    },
    // Vale's item shop
    {
        [SHOP_STOCK_ITEMS] = ITEM_HERB, ITEM_ANTIDOTE,
    },
    // Vault's weapon shop
    {
        [SHOP_STOCK_ITEMS] = ITEM_LONG_SWORD, ITEM_SHORT_SWORD, ITEM_BATTLE_AXE, ITEM_MACE,
        [SHOP_STOCK_ARTIFACTS] = ITEM_MAGIC_ROD,
        [SHOP_STOCK_TYPE] = SHOP_TYPE_WEAPONS,
    },
    // Vault's armor shop
    {
        [SHOP_STOCK_ITEMS] = ITEM_TRAVEL_VEST, ITEM_WOODEN_SHIELD, ITEM_PADDED_GLOVES,
                             ITEM_LEATHER_ARMLET, ITEM_LEATHER_CAP, ITEM_CIRCLET,
        [SHOP_STOCK_TYPE] = SHOP_TYPE_ARMOR,
    },
    // Vault's item shop
    {
        [SHOP_STOCK_ITEMS] = ITEM_HERB, ITEM_ANTIDOTE,
    },
    // Bilibin's weapon shop
    {
        [SHOP_STOCK_ITEMS] = ITEM_LONG_SWORD, ITEM_BROAD_SWORD, ITEM_HUNTERS_SWORD, ITEM_BATTLE_AXE,
                             ITEM_HEAVY_MACE,
        [SHOP_STOCK_ARTIFACTS] = ITEM_WITCHS_WAND,
        [SHOP_STOCK_TYPE] = SHOP_TYPE_WEAPONS,
    },
    // Bilibin's armor shop
    {
        [SHOP_STOCK_ITEMS] = ITEM_LEATHER_ARMOR, ITEM_TRAVEL_VEST, ITEM_TRAVEL_ROBE,
                             ITEM_BRONZE_SHIELD, ITEM_LEATHER_GLOVES, ITEM_LEATHER_ARMLET,
                             ITEM_OPEN_HELM, ITEM_WOODEN_CAP, ITEM_CIRCLET,
        [SHOP_STOCK_TYPE] = SHOP_TYPE_ARMOR,
    },
    // Bilibin's item shop
    {
        [SHOP_STOCK_ITEMS] = ITEM_HERB, ITEM_ANTIDOTE, ITEM_ELIXIR, ITEM_SACRED_FEATHER,
    },
    // Imil's weapon shop
    {
        [SHOP_STOCK_ITEMS] = ITEM_BROAD_SWORD, ITEM_HUNTERS_SWORD, ITEM_BATTLE_AXE, ITEM_HEAVY_MACE,
        [SHOP_STOCK_ARTIFACTS] = ITEM_BLESSED_ANKH,
        [SHOP_STOCK_TYPE] = SHOP_TYPE_WEAPONS,
    },
    // Imil's armor shop
    {
        [SHOP_STOCK_ITEMS] = ITEM_LEATHER_ARMOR, ITEM_ADEPTS_CLOTHES, ITEM_BRONZE_SHIELD,
                             ITEM_LEATHER_GLOVES, ITEM_LEATHER_ARMLET, ITEM_OPEN_HELM,
                             ITEM_WOODEN_CAP, ITEM_CIRCLET,
        [SHOP_STOCK_TYPE] = SHOP_TYPE_ARMOR,
    },
    // Imil's item shop
    {
        [SHOP_STOCK_ITEMS] = ITEM_HERB, ITEM_ANTIDOTE, ITEM_ELIXIR, ITEM_SACRED_FEATHER,
    },
    // Kolima's weapon shop
    {
        [SHOP_STOCK_ITEMS] = ITEM_BROAD_SWORD, ITEM_HUNTERS_SWORD, ITEM_BROAD_AXE, ITEM_HEAVY_MACE,
        [SHOP_STOCK_TYPE] = SHOP_TYPE_WEAPONS,
    },
    // Kolima's armor shop
    {
        [SHOP_STOCK_ITEMS] = ITEM_LEATHER_ARMOR, ITEM_ADEPTS_CLOTHES, ITEM_BRONZE_SHIELD,
                             ITEM_LEATHER_GLOVES, ITEM_ARMLET, ITEM_BRONZE_HELM, ITEM_WOODEN_CAP,
        [SHOP_STOCK_TYPE] = SHOP_TYPE_ARMOR,
    },
    // Kolima's item shop
    {
        [SHOP_STOCK_ITEMS] = ITEM_HERB, ITEM_ANTIDOTE, ITEM_ELIXIR, ITEM_SACRED_FEATHER,
    },
    // Xian's weapon shop
    {
        [SHOP_STOCK_ITEMS] = ITEM_BROAD_SWORD, ITEM_BATTLE_RAPIER, ITEM_BROAD_AXE, ITEM_BATTLE_MACE,
        [SHOP_STOCK_TYPE] = SHOP_TYPE_WEAPONS,
    },
    // Xian's armor shop
    {
        [SHOP_STOCK_ITEMS] = ITEM_ADEPTS_CLOTHES, ITEM_SILK_ROBE, ITEM_IRON_SHIELD, ITEM_ARMLET,
                             ITEM_BRONZE_HELM, ITEM_WOODEN_CAP, ITEM_SILVER_CIRCLET,
        [SHOP_STOCK_ARTIFACTS] = ITEM_CHINA_DRESS,
        [SHOP_STOCK_TYPE] = SHOP_TYPE_ARMOR,
    },
    // Xian's item shop
    {
        [SHOP_STOCK_ITEMS] = ITEM_HERB, ITEM_ANTIDOTE, ITEM_ELIXIR, ITEM_SACRED_FEATHER,
    },
    // Altin's weapon shop
    {
        [SHOP_STOCK_ITEMS] = ITEM_CLAYMORE, ITEM_BATTLE_RAPIER, ITEM_BROAD_AXE, ITEM_BATTLE_MACE,
        [SHOP_STOCK_ARTIFACTS] = ITEM_PSYNERGY_ROD,
        [SHOP_STOCK_TYPE] = SHOP_TYPE_WEAPONS,
    },
    // Altin's armor shop
    {
        [SHOP_STOCK_ITEMS] = ITEM_CHAIN_MAIL, ITEM_ADEPTS_CLOTHES, ITEM_SILK_ROBE, ITEM_IRON_SHIELD,
                             ITEM_GAUNTLETS, ITEM_ARMLET, ITEM_IRON_HELM, ITEM_SILVER_CIRCLET,
        [SHOP_STOCK_TYPE] = SHOP_TYPE_ARMOR,
    },
    // Altin's item shop
    {
        [SHOP_STOCK_ITEMS] = ITEM_HERB, ITEM_NUT, ITEM_ANTIDOTE, ITEM_ELIXIR, ITEM_SACRED_FEATHER,
    },
    // Kalay's weapon shop
    {
        [SHOP_STOCK_ITEMS] = ITEM_CLAYMORE, ITEM_BATTLE_RAPIER, ITEM_GREAT_AXE, ITEM_BATTLE_MACE,
        [SHOP_STOCK_ARTIFACTS] = ITEM_FROST_WAND,
        [SHOP_STOCK_TYPE] = SHOP_TYPE_WEAPONS,
    },
    // Kalay's armor shop
    {
        [SHOP_STOCK_ITEMS] = ITEM_CHAIN_MAIL, ITEM_JERKIN, ITEM_IRON_SHIELD, ITEM_GAUNTLETS,
                             ITEM_HEAVY_ARMLET, ITEM_IRON_HELM, ITEM_MAIL_CAP, ITEM_SILVER_CIRCLET,
        [SHOP_STOCK_TYPE] = SHOP_TYPE_ARMOR,
    },
    // Kalay's item shop
    {
        [SHOP_STOCK_ITEMS] = ITEM_HERB, ITEM_NUT, ITEM_ANTIDOTE, ITEM_ELIXIR, ITEM_SACRED_FEATHER,
    },
    // Lunpa's item shop
    {
        [SHOP_STOCK_ITEMS] = ITEM_HERB, ITEM_ANTIDOTE, ITEM_ELIXIR, ITEM_SACRED_FEATHER,
    },
    // Tolbi's weapon shop
    {
        [SHOP_STOCK_ITEMS] = ITEM_GREAT_SWORD, ITEM_MASTER_RAPIER, ITEM_GREAT_AXE, ITEM_WAR_MACE,
        [SHOP_STOCK_ARTIFACTS] = ITEM_ANGELIC_ANKH,
        [SHOP_STOCK_TYPE] = SHOP_TYPE_WEAPONS,
    },
    // Tolbi's armor shop
    {
        [SHOP_STOCK_ITEMS] = ITEM_ARMORED_SHELL, ITEM_SILVER_VEST, ITEM_JERKIN, ITEM_KNIGHTS_SHIELD,
                             ITEM_GAUNTLETS, ITEM_HEAVY_ARMLET, ITEM_STEEL_HELM, ITEM_MAIL_CAP,
                             ITEM_GUARDIAN_CIRCLET,
        [SHOP_STOCK_TYPE] = SHOP_TYPE_ARMOR,
    },
    // Tolbi's item shop
    {
        [SHOP_STOCK_ITEMS] = ITEM_HERB, ITEM_NUT, ITEM_ANTIDOTE, ITEM_ELIXIR, ITEM_SACRED_FEATHER,
        [SHOP_STOCK_ARTIFACTS] = ITEM_VIAL, ITEM_WATER_OF_LIFE,
    },
    // Lunpa's weapon shop
    {
        [SHOP_STOCK_ITEMS] = ITEM_GREAT_SWORD, ITEM_MASTER_RAPIER, ITEM_GREAT_AXE, ITEM_WAR_MACE,
        [SHOP_STOCK_ARTIFACTS] = ITEM_SHAMSHIR, ITEM_NINJA_BLADE, ITEM_DRAGON_AXE,
                                 ITEM_DEMONIC_STAFF,
        [SHOP_STOCK_TYPE] = SHOP_TYPE_WEAPONS,
    },
    // Lunpa's armor shop
    {
        [SHOP_STOCK_ITEMS] = ITEM_PLATE_MAIL, ITEM_SILVER_ARMLET, ITEM_SILVER_HELM,
                             ITEM_PLATINUM_CIRCLET,
        [SHOP_STOCK_ARTIFACTS] = ITEM_BLESSED_ROBE, ITEM_WAR_GLOVES,
        [SHOP_STOCK_TYPE] = SHOP_TYPE_ARMOR,
    },
    // Suhalla's shop
    {
        [SHOP_STOCK_ITEMS] = ITEM_HERB, ITEM_NUT, ITEM_ANTIDOTE, ITEM_ELIXIR, ITEM_SACRED_FEATHER,
        [SHOP_STOCK_ARTIFACTS] = ITEM_VIAL, ITEM_POTION, ITEM_WATER_OF_LIFE, ITEM_PSY_CRYSTAL,
    },
    // Lalivero's weapon shop
    {
        [SHOP_STOCK_ITEMS] = ITEM_GREAT_SWORD, ITEM_MASTER_RAPIER, ITEM_GREAT_AXE, ITEM_WAR_MACE,
        [SHOP_STOCK_ARTIFACTS] = ITEM_SILVER_BLADE, ITEM_SWIFT_SWORD, ITEM_RIGHTEOUS_MACE,
                                 ITEM_CRYSTAL_ROD,
        [SHOP_STOCK_TYPE] = SHOP_TYPE_WEAPONS,
    },
    // Lalivero's armor shop
    {
        [SHOP_STOCK_ITEMS] = ITEM_STEEL_ARMOR, ITEM_KNIGHTS_HELM, ITEM_PLATINUM_CIRCLET,
        [SHOP_STOCK_ARTIFACTS] = ITEM_MAGICAL_CASSOCK, ITEM_MIRRORED_SHIELD, ITEM_SPIRIT_ARMLET,
                                 ITEM_JEWELED_CROWN,
        [SHOP_STOCK_TYPE] = SHOP_TYPE_ARMOR,
    },
    // Lalivero's item shop
    {
        [SHOP_STOCK_ITEMS] = ITEM_HERB, ITEM_NUT, ITEM_ANTIDOTE, ITEM_ELIXIR, ITEM_SACRED_FEATHER,
        [SHOP_STOCK_ARTIFACTS] = ITEM_VIAL, ITEM_POTION, ITEM_WATER_OF_LIFE, ITEM_PSY_CRYSTAL,
    },
};
// clang-format on

// The tune each service's burst plays.
const Sint8 SanctumServiceTunes[4] = {
    [SANCTUM_SERVICE_REVIVE]       = MUS_RECOVERING_AFTER_COMBAT,
    [SANCTUM_SERVICE_CURE_POISON]  = MUS_POISON_CURED,
    [SANCTUM_SERVICE_REPEL_EVIL]   = MUS_EXORCISED,
    [SANCTUM_SERVICE_REMOVE_CURSE] = MUS_CURSE_LIFTED,
};

// The coins a night costs each living guest, by inn: Vale, Vault, Bilibin,
// Kolima, Imil, Xian, Altin, Kalay, Lunpa, Tolbi, Suhalla, Lalivero, in the
// order of their area names. Unused: Tolbi's row, 9, costs nothing and no
// script opens it, since Tolbi's inns are always full
// (MsgTolbiInteriorsIsaacCheckedTheSignInnFull).
const Sint8 InnPricesPerGuest[12] = {
    2,
    4,
    7,
    8,
    8,
    10,
    12,
    15,
    20,
    0,
    18,
    25,
};
