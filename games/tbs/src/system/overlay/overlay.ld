/* One overlay of The Broken Seal, loaded at 0x2008000: ld_script.ld includes
   this file when the build defines OVERLAY and OVERLAY_NAME for the overlay
   of that name, and the block that tests the name is the overlay. Its number
   is its row in the resource directory (system/resource_directory.s), which
   names it the same. The build finds the overlays from the lines that test a
   name, and each overlay's objects from its statements.

   An overlay's .text opens with the entry table every scene and debug room
   links, src/scene/entry.s, which each resolves against its own code. Its
   import table, imports.o, follows its code: the build writes it for each
   overlay from imports.inc, a stub for each main-image function the overlay's
   code calls. The libgcc functions its code uses come next (register calls,
   and double-precision arithmetic in two scenes), then a part kept in its
   own object, where it has one. Each statement names the sections it places,
   so the objects keep their order in each. Its globals follow in .bss, in the
   order its C defines them (BSS_DATA keeps a global out of the commons). */

#define OVERLAY_BASE 0x2008000

#ifdef MODERN
#define LIBGCC_TEXT \
    *libgcc.a:*(.text .text.* .rodata .rodata.* .glue_7 .glue_7t .v4_bx)
#define LIBGCC_RODATA
#define OVERLAY_MODERN_EXTRA \
    *(.text .text.* .glue_7 .glue_7t .v4_bx) \
    . = ALIGN(4); \
    *(.rodata .rodata.*) \
    . = ALIGN(4); \
    *(.data .data.*)
#define OVERLAY_MODERN_BSS *(.bss .bss.* COMMON)
#define OVERLAY_DISCARD *(.ARM.attributes) *(.ARM.exidx* .ARM.extab*) *(.comment) *(.note*)
#else
#define LIBGCC_TEXT \
    *libgcc.a:_call_via_rX.o(.text) \
    *libgcc.a:_addsub_df.o(.text) \
    *libgcc.a:_si_to_df.o(.text) \
    *libgcc.a:_df_to_si.o(.text) \
    *libgcc.a:_lshrdi3.o(.text) \
    *libgcc.a:_pack_df.o(.text) \
    *libgcc.a:_unpack_df.o(.text) \
    *libgcc.a:_thenan_df.o(.text)
#define LIBGCC_RODATA *libgcc.a:_thenan_df.o(.rodata)
#define OVERLAY_MODERN_EXTRA
#define OVERLAY_MODERN_BSS
#define OVERLAY_DISCARD *(.ARM.attributes) *(.comment) *(.note*)
#endif

#define TEXT(part)   */games/tbs/src/part.o(.text)
#define RODATA(part) */games/tbs/src/part.o(.rodata)
#define DATA(part)   */games/tbs/src/part.o(.data)
#define BSS(part)    */games/tbs/src/part.o(.bss COMMON)

#define FIELD_EFFECT_TEXT \
    TEXT(scene/shared/field_effect_create) \
    TEXT(scene/shared/field_effect_spawn)

#define FIELD_EFFECT_DATA \
    DATA(scene/shared/field_effect_duration_scripts)

#define PUSHED_ACTOR_TEXT \
    TEXT(scene/shared/pushed_actor)

#define PUSHED_ACTOR_DATA \
    DATA(scene/shared/pushed_actor_tables)

#define GOLDEN_RING_TEXT \
    TEXT(scene/shared/field_effect_vertical) \
    TEXT(scene/shared/golden_ring)

#define COLOSSO_TAIL_TEXT \
    TEXT(scene/shared/colosso_map_state) \
    TEXT(scene/shared/actor_find_at_position) \
    TEXT(scene/shared/colosso_push)

#define OVERLAY_LAYOUT_EX(object, pre_text, post_text, pre_rodata, post_rodata, pre_data, post_data, bss_sections) \
SECTIONS \
{ \
    .text OVERLAY_BASE : \
    { \
        */games/tbs/src/scene/entry.o(.text) \
        pre_text \
        */games/tbs/src/object.o(.text) \
        post_text \
        */imports.o(.text) \
        LIBGCC_TEXT \
        pre_rodata \
        */games/tbs/src/object.o(.rodata) \
        post_rodata \
        LIBGCC_RODATA \
        pre_data \
        */games/tbs/src/object.o(.data) \
        post_data \
        OVERLAY_MODERN_EXTRA \
    } \
    .bss : \
    { \
        bss_sections \
        OVERLAY_MODERN_BSS \
    } \
    /DISCARD/ : { OVERLAY_DISCARD } \
} \
ASSERT(ADDR(.text) == OverlayArea, "Overlay does not load at OverlayArea") \
ASSERT(ADDR(.text) + SIZEOF(.text) <= MapGridMetatileBuffer, "Overlay code and data exceed OverlayArea") \
ASSERT(ADDR(.bss) + SIZEOF(.bss) <= MapGridMetatileBuffer, "Overlay .bss exceeds OverlayArea")

/* A scene: src/scene/NAME.c, its globals in its own .bss. */
#define SCENE(name) \
    OVERLAY_LAYOUT_EX(scene/name, , , , , , , \
        */games/tbs/src/scene/name.o(.bss COMMON))
/* A scene with shared objects placed before or after its own sections. */
#define OVERLAY_SCENE(name, pre_text, post_text, pre_rodata, pre_data, post_data) \
    OVERLAY_LAYOUT_EX(scene/name, pre_text, post_text, pre_rodata, , pre_data, post_data, \
        */games/tbs/src/scene/name.o(.bss COMMON))
/* A scene with a part in an object of its own, linked after its code. */
#define SCENE_AND(name, part) \
    OVERLAY_LAYOUT_EX(scene/name, , , , , \
        */games/tbs/src/part.o(.rodata), , \
        */games/tbs/src/scene/name.o(.bss COMMON))
/* A debug room: src/debug/NAME.c. */
#define DEBUG_ROOM(name) \
    OVERLAY_LAYOUT_EX(debug/name, , , , , , , \
        */games/tbs/src/debug/name.o(.bss COMMON))

#if defined(OVERLAY_Title)
OVERLAY_SCENE(title, , , , DATA(scene/shared/scene_entrances_mapless), )
#elif defined(OVERLAY_FileScreen)
OVERLAY_SCENE(file_screen, , , , RODATA(scene/file_screen_keyboard.list) DATA(scene/shared/scene_entrances_mapless), )
#elif defined(OVERLAY_WorldMap)
OVERLAY_SCENE(world_map, , GOLDEN_RING_TEXT, , RODATA(graphics/world_map/lighthouse_transition.list), )
#elif defined(OVERLAY_ValePrologue)
SCENE(vale_prologue)
#elif defined(OVERLAY_Vale)
OVERLAY_SCENE(vale, PUSHED_ACTOR_TEXT, GOLDEN_RING_TEXT, , PUSHED_ACTOR_DATA, )
#elif defined(OVERLAY_ValePlaza)
OVERLAY_SCENE(vale_plaza, TEXT(scene/shared/actor_facing), , , , )
#elif defined(OVERLAY_ValeKradensCottage)
OVERLAY_SCENE(vale_kradens_cottage, TEXT(scene/shared/actor_facing), , , , )
#elif defined(OVERLAY_CottageRoomsA)
OVERLAY_SCENE(cottage_rooms_a, TEXT(scene/shared/actor_facing), , , , )
#elif defined(OVERLAY_CottageRoomsB)
OVERLAY_SCENE(cottage_rooms_b, TEXT(scene/shared/actor_facing), , , , )
#elif defined(OVERLAY_Sanctum)
SCENE(sanctum)
#elif defined(OVERLAY_ValeEruption)
SCENE(vale_eruption)
#elif defined(OVERLAY_SolSanctumLunaSolRooms)
SCENE(sol_sanctum_luna_sol_rooms)
#elif defined(OVERLAY_SolSanctumStatue)
SCENE_AND(sol_sanctum_statue, graphics/sol_sanctum_statue/rows.list)
#elif defined(OVERLAY_SolSanctumPsynergyStone)
SCENE(sol_sanctum_psynergy_stone)
#elif defined(OVERLAY_SolSanctumMaze)
OVERLAY_SCENE(sol_sanctum_maze, , TEXT(scene/shared/sol_sanctum_rumble), , , )
#elif defined(OVERLAY_SolSanctumCorridor)
OVERLAY_SCENE(sol_sanctum_corridor, , TEXT(scene/shared/sol_sanctum_rumble), , , )
#elif defined(OVERLAY_SolSanctumEntrance)
OVERLAY_SCENE(sol_sanctum_entrance, , , , , DATA(scene/shared/pushed_actor_direction_steps))
#elif defined(OVERLAY_SolSanctumElementalStarRoom)
OVERLAY_SCENE(sol_sanctum_elemental_star_room, FIELD_EFFECT_TEXT TEXT(scene/shared/actor_facing), TEXT(scene/shared/sol_sanctum_elemental_star_lights), , FIELD_EFFECT_DATA, DATA(scene/shared/sol_sanctum_elemental_star_light_tables))
#elif defined(OVERLAY_SolSanctumEruption)
OVERLAY_SCENE(sol_sanctum_eruption, , TEXT(scene/shared/sol_sanctum_elemental_star_lights), , , DATA(scene/shared/sol_sanctum_elemental_star_light_tables))
#elif defined(OVERLAY_Vault)
OVERLAY_SCENE(vault, FIELD_EFFECT_TEXT, , , FIELD_EFFECT_DATA, )
#elif defined(OVERLAY_LogRoomsA)
SCENE(log_rooms_a)
#elif defined(OVERLAY_StoneRooms)
SCENE(stone_rooms)
#elif defined(OVERLAY_VaultRevisit)
OVERLAY_SCENE(vault_revisit, FIELD_EFFECT_TEXT, , , FIELD_EFFECT_DATA, )
#elif defined(OVERLAY_LogRoomsB)
SCENE(log_rooms_b)
#elif defined(OVERLAY_GomaCaveEntrance)
OVERLAY_SCENE(goma_cave_entrance, FIELD_EFFECT_TEXT, , , FIELD_EFFECT_DATA, )
#elif defined(OVERLAY_GomaCavePond)
SCENE(goma_cave_pond)
#elif defined(OVERLAY_GomaCavePillar)
OVERLAY_SCENE(goma_cave_pillar, PUSHED_ACTOR_TEXT, , , PUSHED_ACTOR_DATA, )
#elif defined(OVERLAY_GomaCaveStream)
OVERLAY_SCENE(goma_cave_stream, FIELD_EFFECT_TEXT, , , FIELD_EFFECT_DATA, )
#elif defined(OVERLAY_Bilibin)
OVERLAY_SCENE(bilibin, TEXT(scene/shared/actor_facing), , , , )
#elif defined(OVERLAY_CottageRoomsC)
SCENE(cottage_rooms_c)
#elif defined(OVERLAY_McCoyPalace)
OVERLAY_SCENE(mccoy_palace, TEXT(scene/shared/actor_facing), , , , )
#elif defined(OVERLAY_McCoyPalaceGrounds)
OVERLAY_SCENE(mccoy_palace_grounds, TEXT(scene/shared/actor_facing), TEXT(scene/shared/floating_nut), , , )
#elif defined(OVERLAY_Kolima)
SCENE(kolima)
#elif defined(OVERLAY_LogRoomsC)
SCENE(log_rooms_c)
#elif defined(OVERLAY_KolimaForestEntrance)
OVERLAY_SCENE(kolima_forest_entrance, PUSHED_ACTOR_TEXT, , , PUSHED_ACTOR_DATA, )
#elif defined(OVERLAY_KolimaForestGlade)
OVERLAY_SCENE(kolima_forest_glade, PUSHED_ACTOR_TEXT, TEXT(scene/shared/kolima_palette) TEXT(scene/shared/floating_nut), , PUSHED_ACTOR_DATA, )
#elif defined(OVERLAY_KolimaForestCliff)
OVERLAY_SCENE(kolima_forest_cliff, PUSHED_ACTOR_TEXT, TEXT(scene/shared/kolima_palette), , PUSHED_ACTOR_DATA, )
#elif defined(OVERLAY_KolimaForestFloodgate)
OVERLAY_SCENE(kolima_forest_floodgate, , TEXT(scene/shared/kolima_palette), , , )
#elif defined(OVERLAY_KolimaForestTree)
OVERLAY_SCENE(kolima_forest_tree, , TEXT(scene/shared/kolima_palette), , , )
#elif defined(OVERLAY_TreeRooms)
OVERLAY_SCENE(tree_rooms, FIELD_EFFECT_TEXT, , , FIELD_EFFECT_DATA, )
#elif defined(OVERLAY_TretTreeBranch)
SCENE(tret_tree_branch)
#elif defined(OVERLAY_BilibinCave)
OVERLAY_SCENE(bilibin_cave, , , , , DATA(scene/shared/pushed_actor_direction_steps))
#elif defined(OVERLAY_Imil)
OVERLAY_SCENE(imil, , , , DATA(scene/shared/ice_key_headings), )
#elif defined(OVERLAY_ImilFuchinFalls)
OVERLAY_SCENE(imil_fuchin_falls, , , , DATA(scene/shared/ice_key_headings), )
#elif defined(OVERLAY_MercuryLighthouseEntrance)
OVERLAY_SCENE(mercury_lighthouse_entrance, FIELD_EFFECT_TEXT PUSHED_ACTOR_TEXT, TEXT(scene/shared/mercury_lighthouse_column), , FIELD_EFFECT_DATA PUSHED_ACTOR_DATA, )
#elif defined(OVERLAY_MercuryLighthouse)
OVERLAY_SCENE(mercury_lighthouse, FIELD_EFFECT_TEXT PUSHED_ACTOR_TEXT, TEXT(scene/shared/mercury_lighthouse_column), , FIELD_EFFECT_DATA PUSHED_ACTOR_DATA, )
#elif defined(OVERLAY_MercuryLighthouseAerie)
OVERLAY_SCENE(mercury_lighthouse_aerie, FIELD_EFFECT_TEXT, , , FIELD_EFFECT_DATA, DATA(scene/shared/beacon_spark_script))
#elif defined(OVERLAY_FuchinTemple)
OVERLAY_SCENE(fuchin_temple, FIELD_EFFECT_TEXT, , , FIELD_EFFECT_DATA, )
#elif defined(OVERLAY_MogallForest)
OVERLAY_SCENE(mogall_forest, PUSHED_ACTOR_TEXT FIELD_EFFECT_TEXT, TEXT(scene/shared/floating_nut), , PUSHED_ACTOR_DATA FIELD_EFFECT_DATA, )
#elif defined(OVERLAY_Xian)
OVERLAY_SCENE(xian, FIELD_EFFECT_TEXT, , , FIELD_EFFECT_DATA, )
#elif defined(OVERLAY_LacquerRoomsB)
OVERLAY_SCENE(lacquer_rooms_b, FIELD_EFFECT_TEXT, , , FIELD_EFFECT_DATA, )
#elif defined(OVERLAY_AlpineCrossingLamaTemple)
SCENE(alpine_crossing_lama_temple)
#elif defined(OVERLAY_Altin)
SCENE(altin)
#elif defined(OVERLAY_AltinPeak)
SCENE(altin_peak)
#elif defined(OVERLAY_LamakanDesert)
OVERLAY_SCENE(lamakan_desert, FIELD_EFFECT_TEXT, , FIELD_EFFECT_DATA, RODATA(graphics/lamakan_desert/heat_gauge.list), )
#elif defined(OVERLAY_ValeCave)
OVERLAY_SCENE(vale_cave, FIELD_EFFECT_TEXT PUSHED_ACTOR_TEXT, , , FIELD_EFFECT_DATA PUSHED_ACTOR_DATA, )
#elif defined(OVERLAY_VaultCave)
OVERLAY_SCENE(vault_cave, , , DATA(scene/shared/pushed_actor_direction_steps), DATA(scene/shared/scene_entrances_default), )
#elif defined(OVERLAY_Kalay)
OVERLAY_SCENE(kalay, , TEXT(scene/shared/floating_nut), , DATA(scene/shared/pushed_actor_direction_steps), )
#elif defined(OVERLAY_StuccoRoomsA)
SCENE(stucco_rooms_a)
#elif defined(OVERLAY_HammetPalace)
SCENE(hammet_palace)
#elif defined(OVERLAY_Lunpa)
OVERLAY_SCENE(lunpa, FIELD_EFFECT_TEXT, TEXT(scene/shared/floating_nut), , FIELD_EFFECT_DATA, )
#elif defined(OVERLAY_RockRooms)
SCENE(rock_rooms)
#elif defined(OVERLAY_WestLunpaCave)
SCENE(west_lunpa_cave)
#elif defined(OVERLAY_KalayTolbiDocks)
SCENE(kalay_tolbi_docks)
#elif defined(OVERLAY_TolbiShipDeck)
SCENE(tolbi_ship_deck)
#elif defined(OVERLAY_TolbiShipMast)
SCENE(tolbi_ship_mast)
#elif defined(OVERLAY_ShipRooms)
SCENE(ship_rooms)
#elif defined(OVERLAY_CrossboneIsle)
OVERLAY_SCENE(crossbone_isle, PUSHED_ACTOR_TEXT FIELD_EFFECT_TEXT, TEXT(scene/shared/floating_nut), , PUSHED_ACTOR_DATA FIELD_EFFECT_DATA, )
#elif defined(OVERLAY_CrossboneIsleSteppingStones)
OVERLAY_SCENE(crossbone_isle_stepping_stones, FIELD_EFFECT_TEXT PUSHED_ACTOR_TEXT, , , FIELD_EFFECT_DATA PUSHED_ACTOR_DATA, )
#elif defined(OVERLAY_CrossboneIsleKeys)
OVERLAY_SCENE(crossbone_isle_keys, PUSHED_ACTOR_TEXT, , , PUSHED_ACTOR_DATA, )
#elif defined(OVERLAY_Tolbi)
SCENE(tolbi)
#elif defined(OVERLAY_StuccoRoomsB)
SCENE(stucco_rooms_b)
#elif defined(OVERLAY_TolbiGames)
SCENE(tolbi_games)
#elif defined(OVERLAY_BabiPalace)
SCENE(babi_palace)
#elif defined(OVERLAY_ColosseumEntrance)
SCENE(colosseum_entrance)
#elif defined(OVERLAY_ColosseumAzartMatch)
OVERLAY_LAYOUT_EX(scene/colosseum_azart_match, , COLOSSO_TAIL_TEXT, RODATA(scene/shared/colosso_lettering_tables), , RODATA(graphics/colosso/gauge.list), DATA(scene/shared/colosso_finish_scripts), BSS(scene/shared/colosso_state) BSS(scene/colosseum_azart_match))
#elif defined(OVERLAY_ColosseumSatrageMatch)
OVERLAY_LAYOUT_EX(scene/colosseum_satrage_match, , COLOSSO_TAIL_TEXT, , RODATA(scene/shared/colosso_lettering_tables), RODATA(graphics/colosso/gauge.list), DATA(scene/shared/colosso_finish_scripts), BSS(scene/shared/colosso_state) BSS(scene/colosseum_satrage_match))
#elif defined(OVERLAY_ColosseumNavampaMatch)
OVERLAY_LAYOUT_EX(scene/colosseum_navampa_match, , COLOSSO_TAIL_TEXT, , RODATA(scene/shared/colosso_lettering_tables), RODATA(graphics/colosso/gauge.list), DATA(scene/shared/colosso_finish_scripts), BSS(scene/colosseum_navampa_match) BSS(scene/shared/colosso_state))
#elif defined(OVERLAY_AltmillerCave)
OVERLAY_SCENE(altmiller_cave, PUSHED_ACTOR_TEXT, , , PUSHED_ACTOR_DATA, )
#elif defined(OVERLAY_GondowanCave)
OVERLAY_SCENE(gondowan_cave, FIELD_EFFECT_TEXT PUSHED_ACTOR_TEXT, , , FIELD_EFFECT_DATA PUSHED_ACTOR_DATA, )
#elif defined(OVERLAY_LunpaFortress)
OVERLAY_SCENE(lunpa_fortress, PUSHED_ACTOR_TEXT, , PUSHED_ACTOR_DATA, , )
#elif defined(OVERLAY_SuhallaDesert)
OVERLAY_SCENE(suhalla_desert, FIELD_EFFECT_TEXT, , , FIELD_EFFECT_DATA, )
#elif defined(OVERLAY_Suhalla)
SCENE(suhalla)
#elif defined(OVERLAY_TimberRoomsA)
SCENE(timber_rooms_a)
#elif defined(OVERLAY_SuhallaGate)
SCENE(suhalla_gate)
#elif defined(OVERLAY_TunnelRuins)
OVERLAY_SCENE(tunnel_ruins, PUSHED_ACTOR_TEXT FIELD_EFFECT_TEXT, , , PUSHED_ACTOR_DATA FIELD_EFFECT_DATA, )
#elif defined(OVERLAY_BabiLighthouse)
OVERLAY_SCENE(babi_lighthouse, PUSHED_ACTOR_TEXT FIELD_EFFECT_TEXT, , , PUSHED_ACTOR_DATA FIELD_EFFECT_DATA, )
#elif defined(OVERLAY_Lalivero)
SCENE(lalivero)
#elif defined(OVERLAY_TimberRoomsBc)
SCENE(timber_rooms_bc)
#elif defined(OVERLAY_VenusLighthouse)
OVERLAY_SCENE(venus_lighthouse, , , , FIELD_EFFECT_DATA DATA(scene/shared/pushed_actor_direction_steps), )
#elif defined(OVERLAY_VenusLighthouseAerie)
OVERLAY_SCENE(venus_lighthouse_aerie, FIELD_EFFECT_TEXT, , , FIELD_EFFECT_DATA, DATA(scene/shared/beacon_spark_script))
#elif defined(OVERLAY_LemurianShip)
SCENE(lemurian_ship)
#elif defined(OVERLAY_BattleArena)
SCENE(battle_arena)
#elif defined(OVERLAY_TestScenes)
DEBUG_ROOM(test_scenes)
#elif defined(OVERLAY_IncreaseItemAndLevel)
DEBUG_ROOM(level)
#elif defined(OVERLAY_MenuTest)
DEBUG_ROOM(test)
#else
#error "unknown overlay"
#endif
