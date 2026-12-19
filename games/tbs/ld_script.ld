/* The Broken Seal, all six editions: the one linker script, run through the
   C preprocessor with -DTBS_EDITION_<LANG>=1 as the C is. edition.h gives it
   LANGUAGE and the edition's features, so an edition's differences here are the
   same tests the C makes.

   The build preprocesses it once for the main image, and once for each
   overlay with OVERLAY and OVERLAY_<its name> defined; it reads each
   image's objects from the statements below, in order, and links them in
   that order.

   The main image lists its objects in the order the Game Pak holds them. In
   a module of ordinary code every object's .text comes first, then every
   object's .rodata, then its .data, as pret writes its scripts; an object
   that needs other sections names them. */
#include "edition.h"

/* The shift test (make SHIFT=n) moves everything after the header n bytes,
   so every module starts n bytes later; 0 in every other build. Under MODERN,
   code sizes differ from GCC 2.96, so banks pack on 4-byte boundaries instead
   of retail's fixed bank start addresses. */
#ifndef ROM_SHIFT
#define ROM_SHIFT 0
#endif
#if ROM_SHIFT % 4 != 0
#error "SHIFT must be a multiple of 4: words and Thumb literal pools in byte-aligned sections would misalign"
#endif
#ifdef MODERN
#define BANK_START(addr) . = ALIGN(4)
#else
#define BANK_START(addr) . = ABSOLUTE(ROM_SHIFT + (addr))
#endif

/* Where each stub call module starts, and the resource directory after them,
   in each edition. English and Italian share every address, and Spanish
   and French; Japanese shares English's first two. Most of German's fall
   on 256-byte steps, the other editions' on 2 or 4 KB ones. */
#if LANGUAGE == LANGUAGE_JAPANESE
#define FIELD_BANK_START          0x08009000
#define WINDOW_BANK_START         0x08015000
#define GAME_BANK_START           0x0806d000
#define FIELD_ENGINE_BANK_START     0x08081000
#define MENU_BANK_START           0x08098000
#define SHOP_BANK_START           0x080a7000
#define BATTLE_BANK_START         0x080ac000
#define BATTLE_EFFECT_BANK_START  0x080c0000
#define CREDITS_BANK_START        0x080e7000
#define TITLE_BANK_START          0x080e9000
#define LUCKY_DICE_BANK_START     0x080eb000
#define LUCKY_WHEELS_BANK_START   0x080ed000
#define SOUND_BANK_START          0x080f0000
#define SPRITE_BANK_START         0x0817c000
#define RESOURCE_DIRECTORY_START  0x08317000
#elif LANGUAGE == LANGUAGE_GERMAN
#define FIELD_BANK_START          0x08008800
#define WINDOW_BANK_START         0x08013d00
#define GAME_BANK_START           0x0807ae00
#define FIELD_ENGINE_BANK_START     0x0808d600
#define MENU_BANK_START           0x080a3e00
#define SHOP_BANK_START           0x080b2600
#define BATTLE_BANK_START         0x080b7600
#define BATTLE_EFFECT_BANK_START  0x080cae00
#define CREDITS_BANK_START        0x080f1600
#define TITLE_BANK_START          0x080f3600
#define LUCKY_DICE_BANK_START     0x080f5600
#define LUCKY_WHEELS_BANK_START   0x080f7600
#define SOUND_BANK_START          0x080f9e00
#define SPRITE_BANK_START         0x08185e00
#define RESOURCE_DIRECTORY_START  0x0831fe00
#elif LANGUAGE == LANGUAGE_SPANISH || LANGUAGE == LANGUAGE_FRENCH
#define FIELD_BANK_START          0x08008800
#define WINDOW_BANK_START         0x08014000
#define GAME_BANK_START           0x0807c000
#define FIELD_ENGINE_BANK_START     0x0808f000
#define MENU_BANK_START           0x080a5800
#define SHOP_BANK_START           0x080b4000
#define BATTLE_BANK_START         0x080b9000
#define BATTLE_EFFECT_BANK_START  0x080cc800
#define CREDITS_BANK_START        0x080f3000
#define TITLE_BANK_START          0x080f5000
#define LUCKY_DICE_BANK_START     0x080f7000
#define LUCKY_WHEELS_BANK_START   0x080f9000
#define SOUND_BANK_START          0x080fb800
#define SPRITE_BANK_START         0x08187800
#define RESOURCE_DIRECTORY_START  0x08321800
#else
#define FIELD_BANK_START          0x08009000
#define WINDOW_BANK_START         0x08015000
#define GAME_BANK_START           0x08077000
#define FIELD_ENGINE_BANK_START     0x0808a000
#define MENU_BANK_START           0x080a1000
#define SHOP_BANK_START           0x080b0000
#define BATTLE_BANK_START         0x080b5000
#define BATTLE_EFFECT_BANK_START  0x080c9000
#define CREDITS_BANK_START        0x080f0000
#define TITLE_BANK_START          0x080f2000
#define LUCKY_DICE_BANK_START     0x080f4000
#define LUCKY_WHEELS_BANK_START   0x080f6000
#define SOUND_BANK_START          0x080f9000
#define SPRITE_BANK_START         0x08185000
#define RESOURCE_DIRECTORY_START  0x08320000
#endif

#ifdef OVERLAY
#include "src/system/overlay/overlay.ld"
#else
OUTPUT_ARCH(arm)
ENTRY(slEntry)
DecompressMoveToFrontLzCommandsCodeSize = slResourceExecuteTransfer - slDecompressMoveToFrontLZCommands;
RenderDecodePictureCodeSize = fdTileMapDrawRows - fdRenderDecodePicture;
fdActorUpdateAllCodeSize = fdDecompressLZ - fdActorUpdateAll;
mnScanlineWindowBuildEdgesCodeSize = mnTileDecompress4bpp - mnScanlineWindowBuildEdges;
fdWorldMapUpdateAffineLinesCodeSize = fdTileConvertMapGrid - fdWorldMapUpdateAffineLines;
mnGlyphDrawCodeSize = mnScanlineWindowBuildEdges - mnGlyphDrawArm;
BitDecoderSize = btDebugParamSetLoad - btBitDecoderDecodeImage;
MaxLines = 0;

MEMORY
{
    EWRAM (rwx) : ORIGIN = 0x2000000, LENGTH = 256K
    IWRAM (rwx) : ORIGIN = 0x3000000, LENGTH = 32K
    ROM    (rx) : ORIGIN = 0x8000000, LENGTH = 32M
}

SECTIONS
{
    ewram (NOLOAD) :
    {
        "*/games/tbs/src/system/ewram.o"(.ewram)
    } > EWRAM
    RareItemStock = MainRoutineStateWork + 320;
    OverflowItem = MainRoutineStateWork + 572;
    PlayerActorId = MainRoutineStateWork + 586;
    BattleArenaSaveStamp = MainRoutineStateWork + 676;
    CreditsScrollPosition = WaitForFlashWriteWork;
    CreditsEndOfText = ProgramFlashSectorWork;
    CreditsLastLinePosition = FlashWork;
    CreditsScrollObjects = FlashNumRemainingBytes;
    .rom_start :
    {
        "*/games/common/engine/rom_start.o"(.text)
        "*/games/tbs/src/system/sl_header.o"(.rodata)
        "*/games/tbs/src/system/stubs.o"(.text)
        "*/games/tbs/src/system/crt0.o"(.text)
        "*/games/tbs/src/system/channel_update_entry.o"(.text)
    } > ROM
    .iwram_resident :
    {
        "*/games/tbs/src/system/sl_irq.o"(.text)
        "*/games/tbs/src/system/irq_table.o"(.data)
        "*/games/tbs/src/system/sl_mul.o"(.text)
        "*/games/tbs/src/system/sl_arith.o"(.text.divide_fx)
        "*/games/tbs/src/system/sl_word.o"(.text.fill)
        "*/games/tbs/src/system/sl_arith.o"(.text.square_root)
        "*/games/tbs/src/system/sl_small.o"(.text)
        "*/games/tbs/src/system/sl_mtx.o"(.text)
        "*/games/tbs/src/system/sl_div.o"(.text)
        "*/games/tbs/src/system/decompress_sprite_lz.o"(.text)
        "*/games/tbs/src/system/resident_mixer.o"(.text)
        "*/games/tbs/src/system/sl_word.o"(.text.copy)
    } > IWRAM AT>ROM
    iwram (NOLOAD) :
    {
        "*/games/tbs/src/system/iwram.o"(.iwram)
#ifdef MODERN
        . = ALIGN(4);
        *(.bss .bss.* COMMON)
        . = ALIGN(16);
        "*/games/tbs/src/system/iwram.o"(.iwram_heap)
#endif
    } > IWRAM
    NumberBufferHexEnd = NumberBuffer + 8;
    NumberBufferDecimalEnd = NumberBuffer + 10;
    .rom_main :
    {
        "*/games/tbs/src/system/decompress_byte_lz.o"(.text)
        "*/games/tbs/src/system/sl_objsort.o"(.text)
        "*/games/tbs/src/system/sl_palcode.o"(.text)
        "*/games/tbs/src/system/decompress_halfword_lz.o"(.text)
        "*/games/tbs/src/system/sl_div.o"(.text.rom)
        "*/games/tbs/src/system/trig.o"(.text)
        "*/games/tbs/src/system/decompress_tagged_lz.o"(.text)
        "*/games/tbs/src/system/sl_memfast.o"(.text)
        "*/games/tbs/src/system/sl_irq.o"(.text.gamepak_stop)
        "*/games/tbs/src/system/sl_sys.o"(.text)
        "*/games/tbs/src/system/sl_module.o"(.text)
        "*/games/tbs/src/system/sl_frame.o"(.text)
        "*/games/tbs/src/system/sl_per.o"(.text)
        "*/games/tbs/src/system/sl_vblank.o"(.text)
        "*/games/tbs/src/system/sl_bgsync.o"(.text)
        "*/games/tbs/src/system/sl_coloff.o"(.text)
        "*/games/tbs/src/system/sl_obj.o"(.text)
        "*/games/tbs/src/system/sl_objvram.o"(.text)
        "*/games/tbs/src/system/sl_event.o"(.text)
        "*/games/tbs/src/system/sl_math.o"(.text)
        "*/games/tbs/src/system/sl_text.o"(.text)
        "*/games/tbs/src/system/sl_mem.o"(.text)
        "*/games/tbs/src/system/sl_matrix2.o"(.text)
        "*/games/tbs/src/system/sl_projset.o"(.text)
        "*/games/tbs/src/system/sl_project.o"(.text)
        "*/games/tbs/src/system/sl_expand.o"(.text)
        "*/games/tbs/src/system/sl_palette.o"(.text)
        "*/games/tbs/src/system/sl_bup.o"(.text)
        "*/games/tbs/src/system/sl_serial.o"(.text)
        "*/games/tbs/src/system/bios.o"(.text)
        "*/games/common/sdk/flash/flash.o"(.text)
        "*/games/common/sdk/flash/sst.o"(.text)
        "*/games/common/sdk/flash/program_flash_sector.o"(.text)
        "*/games/common/sdk/flash/atmel.o"(.text)
        "*libgcc.a:_call_via_rX.o"(.text)
        "*/games/tbs/src/system/irq_table.o"(.rodata)
        "*/games/tbs/src/system/math_table.o"(.rodata)
        "*/games/tbs/src/graphics/palettes/palettes.list.o"(.rodata)
        "*/games/tbs/src/system/number_text.o"(.rodata)
        "*/games/tbs/src/system/sl_mtx.o"(.text.rom)
        "*/games/tbs/src/system/sl_bup.o"(.rodata)
        "*/games/tbs/src/system/sl_serial.o"(.rodata)
        "*/games/common/sdk/flash/flashtab.o"(.rodata)
        "*/games/common/sdk/flash/flash.o"(.rodata)
        "*/games/common/sdk/flash/flashsst.o"(.rodata)
        "*/games/common/sdk/flash/sst.o"(.rodata)
        "*/games/common/sdk/flash/flashmx.o"(.rodata)
        "*/games/common/sdk/flash/program_flash_sector.o"(.rodata)
        "*/games/common/sdk/flash/flashat.o"(.rodata)
        "*/games/common/sdk/flash/atmel.o"(.rodata)
        BANK_START(FIELD_BANK_START);
        "*/games/tbs/src/field/stubs.o"(.text)
        "*/games/tbs/src/field/sprite_color_tables.o"(.rodata)
        "*/games/tbs/src/field/picture_decode.o"(.text .text.draw_map)
        "*/games/tbs/src/field/world_map_lines.o"(.text)
        "*/games/tbs/src/field/map_grid_convert.o"(.text)
        "*/games/tbs/src/field/actor_update_arm.o"(.text)
        "*/games/tbs/src/field/actor_update_far.o"(.text)
        "*/games/tbs/src/field/field_decompress.o"(.text)
        "*/games/tbs/src/field/field_sprite_draw.o"(.text)
        "*/games/tbs/src/field/field_sprite_animation.o"(.text)
        "*/games/tbs/src/field/field_actors.o"(.text)
        "*/games/tbs/src/field/field_actor_camera.o"(.text)
        "*/games/tbs/src/field/field_actor_motion.o"(.text)
        "*/games/tbs/src/field/field_script_commands.o"(.text)
        "*/games/tbs/src/field/field_player_control.o"(.text)
        "*/games/tbs/src/field/field_map_grid.o"(.text)
        "*/games/tbs/src/field/field_world_map.o"(.text)
        "*/games/tbs/src/field/field_tile_animation.o"(.text)
        "*/games/tbs/src/field/field_terrain.o"(.text)
        "*/games/tbs/src/field/field_view.o"(.text)
        "*/games/tbs/src/field/field_sprite_viewer.o"(.text)
        "*/games/tbs/src/field/actor_shadow.list.o"(.rodata)
        "*/games/tbs/src/field/sprite_sources.o"(.rodata)
        "*/games/tbs/src/field/facing.o"(.rodata)
        "*/games/tbs/src/field/world_map_resources.o"(.data)
        "*/games/tbs/src/field/terrain_tables.o"(.rodata)
        "*/games/tbs/src/field/map_grid_data.o"(.rodata)
        "*/games/tbs/src/field/sprite_viewer_scale.o"(.rodata)
        "*/games/tbs/src/field/actor_script.o"(.rodata)
        "*/games/tbs/src/field/actor_script_operands.o"(.rodata)
        "*/games/tbs/src/map/resources.o"(.rodata)
        BANK_START(WINDOW_BANK_START);
        "*/games/tbs/src/window/stubs.o"(.text)
        "*/games/tbs/src/window/message_decode.o"(.text)
        "*/games/tbs/src/window/glyph_arm.o"(.text)
        "*/games/tbs/src/window/window_spans.o"(.text)
        "*/games/tbs/src/window/decompress_4bpp.o"(.text)
        "*/games/tbs/src/window/expand_masked.o"(.text)
        "*/games/tbs/src/window/expand_opaque.o"(.text)
        "*/games/tbs/src/window/window_windows.o"(.text)
        "*/games/tbs/src/window/window_typing.o"(.text)
        "*/games/tbs/src/window/window_borders.o"(.text)
        "*/games/tbs/src/window/window_glyphs.o"(.text)
        "*/games/tbs/src/window/window_decode.o"(.text)
        "*/games/tbs/src/window/window_measure.o"(.text)
        "*/games/tbs/src/window/window_sprites.o"(.text)
        "*/games/tbs/src/window/window_messages.o"(.text)
        "*/games/tbs/src/window/window_icons.o"(.text)
        "*/games/tbs/src/window/window_selection.o"(.text)
        "*/games/tbs/src/window/window_shortcuts.o"(.text)
        "*/games/tbs/src/window/window_settings_menu.o"(.text)
        "*/games/tbs/src/window/window_text_tiles.o"(.text)
        "*/games/tbs/src/window/screens/window_sprites.o"(.text)
        "*/games/tbs/src/window/screens/party_status.o"(.text)
        "*/games/tbs/src/window/screens/save.o"(.text)
        "*/games/tbs/src/window/screens/name_entry.o"(.text)
        "*/games/tbs/src/window/screens/joined.o"(.text)
        "*/games/tbs/src/window/screens/menu_titles.o"(.text)
        "*/games/tbs/src/window/screens/battle_command_row.o"(.text)
        "*/games/tbs/src/window/screens/battle_djinn_preview.o"(.text)
        "*/games/tbs/src/window/screens/battle_status.o"(.text)
        "*/games/tbs/src/window/screens/battle_djinn_menu.o"(.text)
        "*/games/tbs/src/window/screens/battle_summon_menu.o"(.text)
        "*/games/tbs/src/window/screens/battle_item_menu.o"(.text)
        "*/games/tbs/src/window/screens/battle_psynergy_menu.o"(.text)
        "*/games/tbs/src/window/screens/battle_targets.o"(.text)
        "*/games/tbs/src/window/screens/link_timer.o"(.text)
        "*/games/tbs/src/window/screens/battle_party_commands.o"(.text)
        "*/games/tbs/src/window/screens/icon_menu.o"(.text)
        "*/games/tbs/src/window/screens/debug.o"(.text)
        "*/games/tbs/src/graphics/ui/slider.list.o"(.rodata)
        "*/games/tbs/src/graphics/ui/marks.o"(.rodata)
        "*/games/tbs/src/graphics/ui/menu_icons/list.o"(.rodata)
        "*/games/tbs/src/graphics/ui/pointing_hand.list.o"(.rodata)
        "*/games/tbs/src/graphics/ui/menu_titles.o"(.rodata)
        "*/games/tbs/src/graphics/font/text.o"(.rodata)
        "*/games/tbs/src/window/articles.o"(.data)
        "*/games/tbs/src/window/articles.o"(.rodata)
        "*/games/tbs/src/graphics/ui/sprite_cursors.list.o"(.rodata)
        "*/games/tbs/src/window/scales.o"(.rodata)
        "*/games/tbs/src/graphics/ui/page_arrow.list.o"(.rodata)
        "*/games/tbs/src/window/text_tables.o"(.rodata)
        "*/games/tbs/src/window/screen_tables.o"(.rodata)
        "*/games/tbs/src/window/shift_prompt.list.o"(.rodata)
        "*/games/tbs/src/window/expand_nibble_table.o"(.rodata)
        "*/games/tbs/src/window/djinn_blink.list.o"(.rodata)
        "*/games/tbs/src/window/status_tables.o"(.rodata)
        "*/games/tbs/src/window/icon_menu_tables.o"(.data)
        "*/games/tbs/src/window/debug_labels.o"(.rodata)
        "*/games/tbs/text/messages.o"(.rodata)
        /* Only German and Italian link the item genders, each its own table. */
#if LANGUAGE == LANGUAGE_GERMAN || LANGUAGE == LANGUAGE_ITALIAN
        "*/games/tbs/src/window/item_genders.o"(.rodata)
#endif
        "*/games/tbs/src/window/message_speed.o"(.rodata)
        /* Only German links the counted nouns. */
#if LANGUAGE == LANGUAGE_GERMAN
        "*/games/tbs/src/window/counted_nouns.o"(.rodata)
#endif
        "*/games/tbs/src/graphics/ui/slider_palette.list.o"(.rodata)
        "*/games/tbs/src/window/file_list_sprites.o"(.rodata)
        "*/games/tbs/src/window/keyboard.list.o"(.rodata)
        "*/games/tbs/src/window/fixed_tile_blocks.o"(.data)
        BANK_START(GAME_BANK_START);
        "*/games/tbs/src/game/stubs.o"(.text)
        "*/games/tbs/src/game/game_units.o"(.text)
        "*/games/tbs/src/game/game_inventory.o"(.text)
        "*/games/tbs/src/game/game_levels.o"(.text)
        "*/games/tbs/src/game/game_flags.o"(.text)
        "*/games/tbs/src/game/game_party.o"(.text)
        "*/games/tbs/src/game/game_classes.o"(.text)
        "*/games/tbs/src/game/game_battle_arithmetic.o"(.text)
        "*/games/tbs/src/game/game_djinn.o"(.text)
        "*/games/tbs/src/game/game_snapshot.o"(.text)
        "*/games/tbs/src/game/experience_table.o"(.rodata)
        "*/games/tbs/src/game/rare_item_stock.o"(.rodata)
        "*/games/tbs/src/game/starting_equipment.o"(.rodata)
        "*/games/tbs/src/game/item_table.o"(.rodata)
        "*/games/tbs/src/game/ability_table.o"(.rodata)
        "*/games/tbs/src/game/enemy_table.o"(.rodata)
        "*/games/tbs/src/game/character_table.o"(.rodata)
        "*/games/tbs/src/game/summon_table.o"(.rodata)
        "*/games/tbs/src/game/class_table.o"(.rodata)
        "*/games/tbs/src/game/element_table.o"(.rodata)
        "*/games/tbs/src/game/djinn_table.o"(.rodata)
        BANK_START(FIELD_ENGINE_BANK_START);
        "*/games/tbs/src/field/engine_stubs.o"(.text)
        "*/games/tbs/src/game/main_routine.o"(.text)
        "*/games/tbs/src/field/field_engine_encounter.o"(.text)
        "*/games/tbs/src/field/field_engine_actors.o"(.text)
        "*/games/tbs/src/field/field_engine_walking.o"(.text)
        "*/games/tbs/src/field/field_engine_run.o"(.text)
        "*/games/tbs/src/field/field_engine_palette_editor.o"(.text)
        "*/games/tbs/src/field/field_engine_cues.o"(.text)
        "*/games/tbs/src/field/field_engine_targets.o"(.text)
        "*/games/tbs/src/field/field_engine_items.o"(.text)
        "*/games/tbs/src/field/field_engine_psynergy.o"(.text)
        "*/games/tbs/src/field/field_engine_treasure_spots.o"(.text)
        "*/games/tbs/src/field/field_engine_item_display.o"(.text)
        "*/games/tbs/src/field/field_engine_screen_transition.o"(.text)
        "*/games/tbs/src/field/field_engine_palette_fade.o"(.text)
        "*/games/tbs/src/field/field_engine_ground_mask.o"(.text)
        "*/games/tbs/src/field/field_engine_speakers.o"(.text)
        "*/games/tbs/src/field/script_commands/scripts.o"(.text)
        "*/games/tbs/src/field/script_commands/requests.o"(.text)
        "*/games/tbs/src/field/script_commands/actor_commands.o"(.text)
        "*/games/tbs/src/field/script_commands/messages.o"(.text)
        "*/games/tbs/src/field/script_commands/camera.o"(.text)
        "*/games/tbs/src/field/script_commands/view.o"(.text)
        "*/games/tbs/src/field/script_commands/movement_types.o"(.text)
        "*/games/tbs/src/field/script_commands/climbing.o"(.text)
        "*/games/tbs/src/field/script_commands/exit_animations.o"(.text)
        "*/games/tbs/src/field/script_commands/line_scroll.o"(.text)
        "*/games/tbs/src/field/script_commands/weather.o"(.text)
        "*/games/tbs/src/field/script_commands/ground_particles.o"(.text)
        "*/games/tbs/src/field/script_commands/motes.o"(.text)
        "*/games/tbs/src/field/script_commands/djinni.o"(.text)
        "*/games/tbs/src/field/script_commands/jupiter.o"(.text)
        "*/games/tbs/src/field/script_commands/mars.o"(.text)
        "*/games/tbs/src/field/script_commands/venus.o"(.text)
        "*/games/tbs/src/field/script_commands/mercury.o"(.text)
        "*/games/tbs/src/field/script_commands/field_psynergy.o"(.text)
        "*/games/tbs/src/field/script_commands/arcs.o"(.text)
        "*/games/tbs/src/field/script_commands/field_psynergy_state.o"(.text)
        "*/games/tbs/src/field/script_commands/mind_read.o"(.text)
        "*/games/tbs/src/field/script_commands/move.o"(.text)
        "*/games/tbs/src/field/script_commands/reveal.o"(.text)
        "*/games/tbs/src/field/script_commands/growth.o"(.text)
        "*/games/tbs/src/field/script_commands/lift.o"(.text)
        "*/games/tbs/src/field/script_commands/force.o"(.text)
        "*/games/tbs/src/field/script_commands/frost.o"(.text)
        "*/games/tbs/src/field/script_commands/ply.o"(.text)
        "*/games/tbs/src/field/script_commands/cloak.o"(.text)
        "*/games/tbs/src/field/script_commands/douse.o"(.text)
        "*/games/tbs/src/field/script_commands/carry.o"(.text)
        "*/games/tbs/src/field/script_commands/whirlwind.o"(.text)
        "*/games/tbs/src/field/script_commands/halt.o"(.text)
        "*/games/tbs/src/field/script_commands/catch.o"(.text)
        "*/games/tbs/src/field/script_commands/retreat.o"(.text)
        "*/games/tbs/src/field/script_commands/avoid.o"(.text)
        "*/games/tbs/src/field/script_commands/field_particles.o"(.text)
        "*/games/tbs/src/field/script_commands/map_screen.o"(.text)
        "*/games/tbs/src/graphics/field_effects/field_effects.list.o"(.rodata)
        "*/games/tbs/src/field/encounter_zones.o"(.rodata)
        "*/games/tbs/src/field/encounter_rules.o"(.rodata)
        "*/games/tbs/src/field/world_map_encounter_rules.o"(.rodata)
        "*/games/tbs/src/field/music_rules.o"(.rodata)
        "*/games/tbs/src/field/area_name_rules.o"(.rodata)
        "*/games/tbs/src/field/return_rules.o"(.rodata)
        "*/games/tbs/src/field/battle_background_rules.o"(.data)
        "*/games/tbs/src/field/battle_music.o"(.rodata)
        "*/games/tbs/src/graphics/palette_editor/swatch.list.o"(.rodata)
        "*/games/tbs/src/field/field_engine_tables.o"(.rodata)
        "*/games/tbs/src/field/scenes.o"(.rodata)
        "*/games/tbs/src/field/actor_placement.o"(.rodata)
        "*/games/tbs/src/field/screen_transition_shapes.o"(.data)
        "*/games/tbs/src/field/actor_scripts.o"(.rodata)
        "*/games/tbs/src/field/field_effect_particles.list.o"(.rodata)
        "*/games/tbs/src/field/field_effect_tables.o"(.rodata)
        "*/games/tbs/src/field/map_screen_markers.o"(.rodata)
        BANK_START(MENU_BANK_START);
        "*/games/tbs/src/menu/stubs.o"(.text)
        "*/games/tbs/src/menu/menu_shared.o"(.text)
        "*/games/tbs/src/menu/menu_item.o"(.text)
        "*/games/tbs/src/menu/menu_psynergy.o"(.text)
        "*/games/tbs/src/menu/menu_status.o"(.text)
        "*/games/tbs/src/menu/menu_use.o"(.text)
        "*/games/tbs/src/menu/menu_djinn.o"(.text)
        "*/games/tbs/src/menu/menu_djinn_figures.o"(.text)
        "*/games/tbs/src/menu/menu_djinn_preview.o"(.text)
        "*/games/tbs/src/menu/menu_icons.o"(.text)
        "*/games/tbs/src/graphics/ui/menu_sprites.list.o"(.rodata)
        "*/games/tbs/src/menu/status_panel_strings.o"(.rodata)
        "*/games/tbs/src/menu/menu_strings.o"(.rodata)
        "*/games/tbs/src/menu/menu_pattern_masks.o"(.rodata)
        "*/games/tbs/src/menu/menu_tiles.list.o"(.rodata)
        "*/games/tbs/src/menu/djinn_menu_strings.o"(.rodata)
        "*/games/tbs/src/menu/menu_tables.o"(.data)
        BANK_START(SHOP_BANK_START);
        "*/games/tbs/src/shop/stubs.o"(.text)
        "*/games/tbs/src/shop/shop_run.o"(.text)
        "*/games/tbs/src/shop/shop_cursor.o"(.text)
        "*/games/tbs/src/shop/shop_buy.o"(.text)
        "*/games/tbs/src/shop/shop_sell.o"(.text)
        "*/games/tbs/src/shop/shop_repair.o"(.text)
        "*/games/tbs/src/shop/shop_stock.o"(.text)
        "*/games/tbs/src/shop/shop_sanctum.o"(.text)
        "*/games/tbs/src/shop/shop_inn.o"(.text)
        "*/games/tbs/src/shop/shop_item_picker.o"(.text)
        "*/games/tbs/src/graphics/ui/shop_sprites.list.o"(.rodata)
        "*/games/tbs/src/shop/shop_tables.o"(.rodata)
        BANK_START(BATTLE_BANK_START);
        "*/games/tbs/src/battle/stubs.o"(.text)
        "*/games/tbs/src/battle/background_decode.o"(.text)
        "*/games/tbs/src/battle/battle_debug.o"(.text)
        "*/games/tbs/src/battle/battle_setup.o"(.text)
        "*/games/tbs/src/battle/battle_link.o"(.text)
        "*/games/tbs/src/battle/battle_run.o"(.text)
        "*/games/tbs/src/battle/battle_sprite_slots.o"(.text)
        "*/games/tbs/src/battle/battle_placement.o"(.text)
        "*/games/tbs/src/battle/battle_objects.o"(.text)
        "*/games/tbs/src/battle/battle_motion.o"(.text)
        "*/games/tbs/src/battle/battle_auto_battle.o"(.text)
        "*/games/tbs/src/battle/battle_turn.o"(.text)
        "*/games/tbs/src/battle/battle_staging.o"(.text)
        "*/games/tbs/src/battle/battle_targeting.o"(.text)
        "*/games/tbs/src/battle/battle_playback_queue.o"(.text)
        "*/games/tbs/src/battle/battle_ability.o"(.text)
        "*/games/tbs/src/battle/battle_enemy_ai.o"(.text)
        "*/games/tbs/src/battle/battle_playback.o"(.text)
        "*/games/tbs/src/battle/battle_action.o"(.text)
        "*/games/tbs/src/battle/battle_turn_end.o"(.text)
        "*/games/tbs/src/battle/battle_transition.o"(.text)
        "*/games/tbs/src/battle/battle_background.o"(.text)
        "*/games/tbs/src/battle/battle_element_glow.o"(.text)
        "*/games/tbs/src/battle/battle_formation.o"(.text)
        "*/games/tbs/src/battle/battle_sprite.o"(.text)
        "*/games/tbs/src/battle/battle_spoils.o"(.text)
        "*/games/tbs/src/battle/battle_tables.o"(.rodata)
        "*/games/tbs/src/battle/action_weights.o"(.rodata)
        "*/games/tbs/src/battle/ability_staging.o"(.rodata)
        "*/games/tbs/src/battle/turn_end_tables.o"(.rodata)
        "*/games/tbs/src/battle/element_glow_tables.o"(.data)
        "*/games/tbs/src/battle/unused_portrait_pairs.o"(.rodata)
        "*/games/tbs/src/graphics/ui/battle_message_arrow.list.o"(.rodata)
        "*/games/tbs/src/battle/debug_parameter_sets.o"(.data)
        "*/games/tbs/src/battle/battle_unit_tables.o"(.rodata)
        "*/games/tbs/src/battle/knockback_tables.o"(.data)
        "*/games/tbs/src/battle/transition/curtain.list.o"(.rodata)
        "*/games/tbs/src/battle/highlight_tables.o"(.data)
        "*/games/tbs/src/battle/formations.o"(.data)
        "*/games/tbs/src/battle/battle_sprites.o"(.rodata)
        BANK_START(BATTLE_EFFECT_BANK_START);
        "*/games/tbs/src/battle_effect/stubs.o"(.text)
        "*/games/tbs/src/battle_effect/battle_effect_display.o"(.text)
        "*/games/tbs/src/battle_effect/effects/falling.o"(.text)
        "*/games/tbs/src/battle_effect/effects/streaks.o"(.text)
        "*/games/tbs/src/battle_effect/effects/target_strike.o"(.text)
        "*/games/tbs/src/battle_effect/effects/death_plunge.o"(.text)
        "*/games/tbs/src/battle_effect/effects/element_pillar.o"(.text)
        "*/games/tbs/src/battle_effect/effects/spider_web.o"(.text)
        "*/games/tbs/src/battle_effect/battle_effect_canvas_wipe.o"(.text)
        "*/games/tbs/src/battle_effect/battle_effect_canvas.o"(.text)
        "*/games/tbs/src/battle_effect/effects/planet_diver.o"(.text)
        "*/games/tbs/src/battle_effect/effects/haunt.o"(.text)
        "*/games/tbs/src/battle_effect/effects/gathering_lights.o"(.text)
        "*/games/tbs/src/battle_effect/effects/mirrored_wall.o"(.text)
        "*/games/tbs/src/battle_effect/effects/djinn_beams.o"(.text)
        "*/games/tbs/src/battle_effect/effects/lobbed_shells.o"(.text)
        "*/games/tbs/src/battle_effect/effects/condemn.o"(.text)
        "*/games/tbs/src/battle_effect/effects/bind.o"(.text)
        "*/games/tbs/src/battle_effect/effects/stars.o"(.text)
        "*/games/tbs/src/battle_effect/effects/procne.o"(.text)
        "*/games/tbs/src/battle_effect/effects/tiamat.o"(.text)
        "*/games/tbs/src/battle_effect/effects/nereid.o"(.text)
        "*/games/tbs/src/battle_effect/effects/vortices.o"(.text)
        "*/games/tbs/src/battle_effect/effects/prism.o"(.text)
        "*/games/tbs/src/battle_effect/effects/plasma.o"(.text)
        "*/games/tbs/src/battle_effect/effects/volcano.o"(.text)
        "*/games/tbs/src/battle_effect/effects/target_motes.o"(.text)
        "*/games/tbs/src/battle_effect/effects/djinn_heal.o"(.text)
        "*/games/tbs/src/battle_effect/battle_effect_dispatch.o"(.text)
        "*/games/tbs/src/battle_effect/effects/cybele.o"(.text)
        "*/games/tbs/src/battle_effect/effects/boreas.o"(.text)
        "*/games/tbs/src/battle_effect/effects/drain.o"(.text)
        "*/games/tbs/src/battle_effect/effects/healing.o"(.text)
        "*/games/tbs/src/battle_effect/effects/stat_change.o"(.text)
        "*/games/tbs/src/battle_effect/effects/flare.o"(.text)
        "*/games/tbs/src/battle_effect/effects/quake.o"(.text)
        "*/games/tbs/src/battle_effect/effects/fire.o"(.text)
        "*/games/tbs/src/battle_effect/effects/frost.o"(.text)
        "*/games/tbs/src/battle_effect/effects/ray.o"(.text)
        "*/games/tbs/src/battle_effect/effects/eruption.o"(.text)
        "*/games/tbs/src/battle_effect/effects/burst_shower.o"(.text)
        "*/games/tbs/src/battle_effect/effects/orbiting.o"(.text)
        "*/games/tbs/src/battle_effect/effects/atalanta.o"(.text)
        "*/games/tbs/src/battle_effect/effects/growth.o"(.text)
        "*/games/tbs/src/battle_effect/effects/bolt.o"(.text)
        "*/games/tbs/src/battle_effect/effects/projectiles.o"(.text)
        "*/games/tbs/src/battle_effect/effects/rushing_strike.o"(.text)
        "*/games/tbs/src/battle_effect/effects/djinn_attacks.o"(.text)
        "*/games/tbs/src/battle_effect/effects/hail.o"(.text)
        "*/games/tbs/src/battle_effect/effects/thor.o"(.text)
        "*/games/tbs/src/battle_effect/effects/spire.o"(.text)
        "*/games/tbs/src/battle_effect/effects/flurry.o"(.text)
        "*/games/tbs/src/battle_effect/effects/gaia.o"(.text)
        "*/games/tbs/src/battle_effect/battle_effect_positions.o"(.text)
        "*/games/tbs/src/battle_effect/effects/beams.o"(.text)
        "*/games/tbs/src/battle_effect/effects/casting_impact.o"(.text)
        "*/games/tbs/src/battle_effect/effects/torch.o"(.text)
        "*/games/tbs/src/battle_effect/effects/helm_splitter.o"(.text)
        "*/games/tbs/src/battle_effect/effects/starfield_fall.o"(.text)
        "*/games/tbs/src/battle_effect/effects/ramses.o"(.text)
        "*/games/tbs/src/battle_effect/effects/dragon_cloud.o"(.text)
        "*/games/tbs/src/battle_effect/effects/annihilation.o"(.text)
        "*/games/tbs/src/battle_effect/effects/ragnarok.o"(.text)
        "*/games/tbs/src/battle_effect/effects/titan_blade.o"(.text)
        "*/games/tbs/src/battle_effect/effects/judgment.o"(.text)
        "*/games/tbs/src/battle_effect/effects/kirin.o"(.text)
        "*/games/tbs/src/battle_effect/effects/neptune.o"(.text)
        "*/games/tbs/src/battle_effect/effects/thrash.o"(.text)
        "*/games/tbs/src/battle_effect/effects/undead_sword.o"(.text)
        "*/games/tbs/src/battle_effect/battle_effect_blitter.o"(.text)
        "*/games/tbs/src/battle_effect/effects/procne.o"(.data)
        "*/games/tbs/src/battle_effect/effects/boreas.o"(.data)
        "*/games/tbs/src/battle_effect/effects/quake.o"(.data)
        "*/games/tbs/src/battle_effect/effects/thor.o"(.data)
        "*/games/tbs/src/battle_effect/effects/gaia.o"(.data)
        "*/games/tbs/src/battle_effect/effects/starfield_fall.o"(.data)
        "*/games/tbs/src/battle_effect/effects/ramses.o"(.data)
        "*/games/tbs/src/battle_effect/effects/judgment.o"(.data)
        "*/games/tbs/src/battle_effect/effects/kirin.o"(.data)
        "*/games/tbs/src/battle_effect/effects/neptune.o"(.data)
        "*/games/tbs/src/battle_effect/blitter_fragments.o"(.text)
        "*/games/tbs/src/battle_effect/blitter_template.o"(.text)
        "*/games/tbs/src/battle_effect/battle_effect_table.o"(.data)
        "*/games/common/engine/blitter_color_fragments.o"(.text)
        "*/games/tbs/src/battle_effect/blitter_operands.o"(.data)
        BANK_START(CREDITS_BANK_START);
        "*/games/tbs/src/menu/credits_stubs.o"(.text)
        "*/games/tbs/src/menu/credits_background_decode.o"(.text)
        "*/games/tbs/src/menu/credits.o"(.text)
        "*/games/tbs/src/menu/credits.o"(.rodata)
        "*/games/tbs/src/menu/credits.o"(.data)
        "*/games/tbs/src/graphics/credits/font.list.o"(.rodata)
        BANK_START(TITLE_BANK_START);
        "*/games/tbs/src/menu/title_stubs.o"(.text)
        "*/games/tbs/src/menu/title_intro.o"(.text)
        "*/games/tbs/src/graphics/title/prompt.list.o"(.rodata)
        "*/games/tbs/src/menu/title_intro.o"(.rodata)
        "*/games/tbs/src/menu/title_intro.o"(.data)
        BANK_START(LUCKY_DICE_BANK_START);
        "*/games/tbs/src/field/lucky_dice_stubs.o"(.text)
        "*/games/tbs/src/field/lucky_dice.o"(.text)
        "*/games/tbs/src/field/lucky_dice.o"(.rodata)
        BANK_START(LUCKY_WHEELS_BANK_START);
        "*/games/tbs/src/field/lucky_wheels_stubs.o"(.text)
        "*/games/tbs/src/field/lucky_wheels.o"(.text)
        "*/games/tbs/src/field/lucky_wheels.o"(.rodata)
        BANK_START(SOUND_BANK_START);
        "*/games/tbs/src/sound/stubs.o"(.text)
        "*/games/tbs/src/sound/sound.o"(.text)
        "*/games/common/sdk/sound/umul_high.o"(.text .padding)
    } > ROM
    .iwram_mixer 0x3007000 :
    {
        "*/games/common/sdk/sound/mixer.o"(.text .rodata .data .padding)
    } > IWRAM AT>ROM
    iwram_high 0x3007800 (NOLOAD) :
    {
        "*/games/tbs/src/system/iwram_high.o"(.iwram_high)
    } > IWRAM
    .rom_tail :
    {
        "*/games/common/sdk/sound/clear_buffer.o"(.text)
        "*/games/common/sdk/sound/sound.o"(.text)
        "*/games/common/sdk/sound/sound_get_jump_list.o"(.text)
        "*/games/common/sdk/sound/driver.o"(.text)
        "*/games/common/sdk/sound/empty_callback.o"(.text)
#ifdef MODERN
        *libgcc.a:*(.text .text.* .rodata .rodata.* .glue_7 .glue_7t .v4_bx)
        *(.text.* .glue_7 .glue_7t .v4_bx)
#endif
        "*/games/tbs/src/sound/sound.o"(.rodata)
        "*/games/common/sdk/sound/tables.o"(.rodata)
        "*/games/tbs/sound/voice_groups.o"(.rodata)
        "*/games/tbs/sound/programmable_wave_samples.o"(.rodata)
        "*/games/tbs/sound/music_player_table.o"(.rodata)
        /* The music player count: MPlayTable's rows, 12 bytes each. */
        NumMusicPlayers = ABSOLUTE((. - MPlayTable) / 12);
        "*/games/tbs/sound/song_table.o"(.rodata)
        "*/games/tbs/sound/direct_sound_samples.o"(.rodata)
        "*/games/tbs/sound/songs/mus_village_theme.o"(.rodata)
        "*/games/tbs/sound/songs/mus_town_theme.o"(.rodata)
        "*/games/tbs/sound/songs/mus_an_unsettling_feeling.o"(.rodata)
        "*/games/tbs/sound/songs/mus_palace_theme.o"(.rodata)
        "*/games/tbs/sound/songs/mus_sinking_into_sorrow.o"(.rodata)
        "*/games/tbs/sound/songs/mus_temple_theme.o"(.rodata)
        "*/games/tbs/sound/songs/mus_port_town_theme.o"(.rodata)
        "*/games/tbs/sound/songs/mus_trial_road.o"(.rodata)
        "*/games/tbs/sound/songs/mus_colosseum.o"(.rodata)
        "*/games/tbs/sound/songs/mus_try_your_luck.o"(.rodata)
        "*/games/tbs/sound/songs/mus_tolbi.o"(.rodata)
        "*/games/tbs/sound/songs/mus_silence.o"(.rodata)
        "*/games/tbs/sound/songs/mus_sol_sanctum.o"(.rodata)
        "*/games/tbs/sound/songs/mus_forest_theme.o"(.rodata)
        "*/games/tbs/sound/songs/mus_elemental_stars.o"(.rodata)
        "*/games/tbs/sound/songs/mus_dungeon_theme.o"(.rodata)
        "*/games/tbs/sound/songs/mus_cave_theme.o"(.rodata)
        "*/games/tbs/sound/songs/mus_desert_theme.o"(.rodata)
        "*/games/tbs/sound/songs/mus_remote_village.o"(.rodata)
        "*/games/tbs/sound/songs/mus_mercury_lighthouse.o"(.rodata)
        "*/games/tbs/sound/songs/mus_dungeon.o"(.rodata)
        "*/games/tbs/sound/songs/mus_the_sleeping_treasure_of_altmiller_cave.o"(.rodata)
        "*/games/tbs/sound/songs/mus_babis_theme.o"(.rodata)
        "*/games/tbs/sound/songs/mus_unused.o"(.rodata)
        "*/games/tbs/sound/songs/mus_set_sail_on_the_karagol_sea.o"(.rodata)
        "*/games/tbs/sound/songs/mus_a_long_journey.o"(.rodata)
        "*/games/tbs/sound/songs/mus_venus_lighthouse.o"(.rodata)
        "*/games/tbs/sound/songs/mus_battle.o"(.rodata)
        "*/games/tbs/sound/songs/mus_sworn_enemies_stand_in_your_way.o"(.rodata)
        "*/games/tbs/sound/songs/mus_battling_a_powerful_foe.o"(.rodata)
        "*/games/tbs/sound/songs/mus_battle_with_saturos_and_menardi.o"(.rodata)
        "*/games/tbs/sound/songs/mus_battle_with_the_fusion_dragon.o"(.rodata)
        "*/games/tbs/sound/songs/mus_test_your_skills.o"(.rodata)
        "*/games/tbs/sound/songs/mus_victory.o"(.rodata)
        "*/games/tbs/sound/songs/mus_defeated.o"(.rodata)
        "*/games/tbs/sound/songs/mus_wind_adepts.o"(.rodata)
        "*/games/tbs/sound/songs/mus_chance_meeting_with_sworn_enemies.o"(.rodata)
        "*/games/tbs/sound/songs/mus_sheba_hangs_on.o"(.rodata)
        "*/games/tbs/sound/songs/mus_mount_aleph_erupts.o"(.rodata)
        "*/games/tbs/sound/songs/mus_the_passage_of_time.o"(.rodata)
        "*/games/tbs/sound/songs/mus_the_broken_seal_ending.o"(.rodata)
        "*/games/tbs/sound/songs/mus_main_theme_title.o"(.rodata)
        "*/games/tbs/sound/songs/mus_felixs_resolve.o"(.rodata)
        "*/games/tbs/sound/songs/mus_setting_off.o"(.rodata)
        "*/games/tbs/sound/songs/mus_to_be_continued.o"(.rodata)
        "*/games/tbs/sound/songs/mus_colosseum_finals.o"(.rodata)
        "*/games/tbs/sound/songs/mus_puzzle_solved.o"(.rodata)
        "*/games/tbs/sound/songs/mus_a_new_ally.o"(.rodata)
        "*/games/tbs/sound/songs/mus_recovering_after_combat.o"(.rodata)
        "*/games/tbs/sound/songs/mus_treasure_found.o"(.rodata)
        "*/games/tbs/sound/songs/mus_poison_cured.o"(.rodata)
        "*/games/tbs/sound/songs/mus_saved.o"(.rodata)
        "*/games/tbs/sound/songs/mus_overnight_at_the_inn.o"(.rodata)
        "*/games/tbs/sound/songs/mus_curse_lifted.o"(.rodata)
        "*/games/tbs/sound/songs/mus_exorcised.o"(.rodata)
        "*/games/tbs/sound/songs/mus_level_up.o"(.rodata)
        "*/games/tbs/sound/songs/mus_lucky.o"(.rodata)
        "*/games/tbs/sound/songs/mus_very_lucky.o"(.rodata)
        "*/games/tbs/sound/songs/mus_super_lucky.o"(.rodata)
        "*/games/tbs/sound/songs/mus_unused_silence_jingle.o"(.rodata)
        "*/games/tbs/sound/songs/se_bell.o"(.rodata)
        "*/games/tbs/sound/songs/se_shop_purchase.o"(.rodata)
        "*/games/tbs/sound/songs/se_shop_sell.o"(.rodata)
        "*/games/tbs/sound/songs/se_curse.o"(.rodata)
        "*/games/tbs/sound/songs/se_launch.o"(.rodata)
        "*/games/tbs/sound/songs/se_coin_payout.o"(.rodata)
        "*/games/tbs/sound/songs/se_drip.o"(.rodata)
        "*/games/tbs/sound/songs/se_tremor.o"(.rodata)
        "*/games/tbs/sound/songs/se_triple_tone_low.o"(.rodata)
        "*/games/tbs/sound/songs/se_triple_tone_high.o"(.rodata)
        "*/games/tbs/sound/songs/se_chime.o"(.rodata)
        "*/games/tbs/sound/songs/se_menu_cursor_move.o"(.rodata)
        "*/games/tbs/sound/songs/se_menu_confirm.o"(.rodata)
        "*/games/tbs/sound/songs/se_menu_cancel.o"(.rodata)
        "*/games/tbs/sound/songs/se_menu_error.o"(.rodata)
        "*/games/tbs/sound/songs/se_ice.o"(.rodata)
        "*/games/tbs/sound/songs/se_tolbi_spring_toss_prompt.o"(.rodata)
        "*/games/tbs/sound/songs/se_item_remove.o"(.rodata)
        "*/games/tbs/sound/songs/se_footstep.o"(.rodata)
        "*/games/tbs/sound/songs/se_unused_footstep_low.o"(.rodata)
        "*/games/tbs/sound/songs/se_unused_static_crackle.o"(.rodata)
        "*/games/tbs/sound/songs/se_scuffle.o"(.rodata)
        "*/games/tbs/sound/songs/se_djinni_flees.o"(.rodata)
        "*/games/tbs/sound/songs/se_map_exit.o"(.rodata)
        "*/games/tbs/sound/songs/se_chest_open.o"(.rodata)
        "*/games/tbs/sound/songs/se_chest_close.o"(.rodata)
        "*/games/tbs/sound/songs/se_recovery.o"(.rodata)
        "*/games/tbs/sound/songs/se_landing_thud.o"(.rodata)
        "*/games/tbs/sound/songs/se_stairs_up.o"(.rodata)
        "*/games/tbs/sound/songs/se_stairs_down.o"(.rodata)
        "*/games/tbs/sound/songs/se_psynergy_start.o"(.rodata)
        "*/games/tbs/sound/songs/se_psynergy_sparkle.o"(.rodata)
        "*/games/tbs/sound/songs/se_water.o"(.rodata)
        "*/games/tbs/sound/songs/se_impact.o"(.rodata)
        "*/games/tbs/sound/songs/se_heavy_impact.o"(.rodata)
        "*/games/tbs/sound/songs/se_click.o"(.rodata)
        "*/games/tbs/sound/songs/se_whoosh.o"(.rodata)
        "*/games/tbs/sound/songs/se_kirin.o"(.rodata)
        "*/games/tbs/sound/songs/se_item_break.o"(.rodata)
        "*/games/tbs/sound/songs/se_djinni_set.o"(.rodata)
        "*/games/tbs/sound/songs/se_spin.o"(.rodata)
        "*/games/tbs/sound/songs/se_rumble.o"(.rodata)
        "*/games/tbs/sound/songs/se_swirl.o"(.rodata)
        "*/games/tbs/sound/songs/se_crack.o"(.rodata)
        "*/games/tbs/sound/songs/se_clatter.o"(.rodata)
        "*/games/tbs/sound/songs/se_crash.o"(.rodata)
        "*/games/tbs/sound/songs/se_enemy_cry.o"(.rodata)
        "*/games/tbs/sound/songs/se_beast_cry.o"(.rodata)
        "*/games/tbs/sound/songs/se_boss_roar.o"(.rodata)
        "*/games/tbs/sound/songs/se_monster_roar.o"(.rodata)
        "*/games/tbs/sound/songs/se_unused_defeat_cry.o"(.rodata)
        "*/games/tbs/sound/songs/se_light_appear.o"(.rodata)
        "*/games/tbs/sound/songs/se_jump.o"(.rodata)
        "*/games/tbs/sound/songs/se_high_jump.o"(.rodata)
        "*/games/tbs/sound/songs/se_cast.o"(.rodata)
        "*/games/tbs/sound/songs/se_switch.o"(.rodata)
        "*/games/tbs/sound/songs/se_switch_mechanism.o"(.rodata)
        "*/games/tbs/sound/songs/se_gate_move.o"(.rodata)
        "*/games/tbs/sound/songs/se_door_open.o"(.rodata)
        "*/games/tbs/sound/songs/se_door_close.o"(.rodata)
        "*/games/tbs/sound/songs/se_unused_noise_swell.o"(.rodata)
        "*/games/tbs/sound/songs/se_rattle.o"(.rodata)
        "*/games/tbs/sound/songs/se_wave.o"(.rodata)
        "*/games/tbs/sound/songs/se_rush.o"(.rodata)
        "*/games/tbs/sound/songs/se_scatter.o"(.rodata)
        "*/games/tbs/sound/songs/se_bird_wings.o"(.rodata)
        "*/games/tbs/sound/songs/se_unused_ambient_wind_low.o"(.rodata)
        "*/games/tbs/sound/songs/se_map_transition.o"(.rodata)
        "*/games/tbs/sound/songs/se_unlock.o"(.rodata)
        "*/games/tbs/sound/songs/se_ambient_wind.o"(.rodata)
        "*/games/tbs/sound/songs/se_ambient_water.o"(.rodata)
        "*/games/tbs/sound/songs/se_thunder.o"(.rodata)
        "*/games/tbs/sound/songs/se_thunder_loud.o"(.rodata)
        "*/games/tbs/sound/songs/se_note_low.o"(.rodata)
        "*/games/tbs/sound/songs/se_note_mid.o"(.rodata)
        "*/games/tbs/sound/songs/se_note_high.o"(.rodata)
        "*/games/tbs/sound/songs/se_kolima_bridge_hop.o"(.rodata)
        "*/games/tbs/sound/songs/se_thunder_card.o"(.rodata)
        "*/games/tbs/sound/songs/se_gathering_power.o"(.rodata)
        "*/games/tbs/sound/songs/se_wind_funnel.o"(.rodata)
        "*/games/tbs/sound/songs/se_settle.o"(.rodata)
        "*/games/tbs/sound/songs/se_boom.o"(.rodata)
        "*/games/tbs/sound/songs/se_gem_set.o"(.rodata)
        "*/games/tbs/sound/songs/se_stone_rumble.o"(.rodata)
        "*/games/tbs/sound/songs/se_cart_turn.o"(.rodata)
        "*/games/tbs/sound/songs/se_push.o"(.rodata)
        "*/games/tbs/sound/songs/se_sol_sanctum_light_up.o"(.rodata)
        "*/games/tbs/sound/songs/se_falling_light.o"(.rodata)
        "*/games/tbs/sound/songs/se_thump.o"(.rodata)
        "*/games/tbs/sound/songs/se_stone_grind.o"(.rodata)
        "*/games/tbs/sound/songs/se_warp.o"(.rodata)
        "*/games/tbs/sound/songs/se_tablet_rise_high.o"(.rodata)
        "*/games/tbs/sound/songs/se_shriek.o"(.rodata)
        "*/games/tbs/sound/songs/se_doll_placed.o"(.rodata)
        "*/games/tbs/sound/songs/se_tablet_rise.o"(.rodata)
        "*/games/tbs/sound/songs/se_sparks.o"(.rodata)
        "*/games/tbs/sound/songs/se_wise_one_quest.o"(.rodata)
        "*/games/tbs/sound/songs/se_gabomba_voice.o"(.rodata)
        "*/games/tbs/sound/songs/se_kolima_bridge_post.o"(.rodata)
        "*/games/tbs/sound/songs/se_water_column.o"(.rodata)
        "*/games/tbs/sound/songs/se_sparkle_fall.o"(.rodata)
        "*/games/tbs/sound/songs/se_ascend.o"(.rodata)
        "*/games/tbs/sound/songs/se_flame_flare.o"(.rodata)
        "*/games/tbs/sound/songs/se_unused_noise_puff.o"(.rodata)
        "*/games/tbs/sound/songs/se_dust_puff.o"(.rodata)
        "*/games/tbs/sound/songs/se_unused_ambient_stream_high.o"(.rodata)
        "*/games/tbs/sound/songs/se_curse_fall.o"(.rodata)
        "*/games/tbs/sound/songs/se_bane_escape.o"(.rodata)
        "*/games/tbs/sound/songs/se_mercury_lighthouse_door_open.o"(.rodata)
        "*/games/tbs/sound/songs/se_hidden_passage_open.o"(.rodata)
        "*/games/tbs/sound/songs/se_mercury_lighthouse_mechanism.o"(.rodata)
        "*/games/tbs/sound/songs/se_power_up.o"(.rodata)
        "*/games/tbs/sound/songs/se_heavy_stop.o"(.rodata)
        "*/games/tbs/sound/songs/se_rising_chimes.o"(.rodata)
        "*/games/tbs/sound/songs/se_splash_small.o"(.rodata)
        "*/games/tbs/sound/songs/se_burst.o"(.rodata)
        "*/games/tbs/sound/songs/se_floor_switch.o"(.rodata)
        "*/games/tbs/sound/songs/se_unused_static_burst.o"(.rodata)
        "*/games/tbs/sound/songs/se_gush.o"(.rodata)
        "*/games/tbs/sound/songs/se_shimmer.o"(.rodata)
        "*/games/tbs/sound/songs/se_rise_with_sparks.o"(.rodata)
        "*/games/tbs/sound/songs/se_whirlwind.o"(.rodata)
        "*/games/tbs/sound/songs/se_lift.o"(.rodata)
        "*/games/tbs/sound/songs/se_unused_warble_tone.o"(.rodata)
        "*/games/tbs/sound/songs/se_cloud_billows.o"(.rodata)
        "*/games/tbs/sound/songs/se_log_push.o"(.rodata)
        "*/games/tbs/sound/songs/se_topple.o"(.rodata)
        "*/games/tbs/sound/songs/se_sparkling_passage.o"(.rodata)
        "*/games/tbs/sound/songs/se_splash.o"(.rodata)
        "*/games/tbs/sound/songs/se_water_drain.o"(.rodata)
        "*/games/tbs/sound/songs/se_water_level.o"(.rodata)
        "*/games/tbs/sound/songs/se_crunch.o"(.rodata)
        "*/games/tbs/sound/songs/se_cart_roll.o"(.rodata)
        "*/games/tbs/sound/songs/se_run_back.o"(.rodata)
        "*/games/tbs/sound/songs/se_gust.o"(.rodata)
        "*/games/tbs/sound/songs/se_colosso_countdown.o"(.rodata)
        "*/games/tbs/sound/songs/se_colosso_go.o"(.rodata)
        "*/games/tbs/sound/songs/se_push_step.o"(.rodata)
        "*/games/tbs/sound/songs/se_heavy_move.o"(.rodata)
        "*/games/tbs/sound/songs/se_log_fall.o"(.rodata)
        "*/games/tbs/sound/songs/se_water_move.o"(.rodata)
        "*/games/tbs/sound/songs/se_unused_curse_rumble.o"(.rodata)
        "*/games/tbs/sound/songs/se_lemurian_ship_lift.o"(.rodata)
        "*/games/tbs/sound/songs/se_sandstorm.o"(.rodata)
        "*/games/tbs/sound/songs/se_ambient_stream.o"(.rodata)
        "*/games/tbs/sound/songs/se_glitter.o"(.rodata)
        "*/games/tbs/sound/songs/se_colosso_lettering.o"(.rodata)
        "*/games/tbs/sound/songs/se_gabomba_statue_arrow.o"(.rodata)
        "*/games/tbs/sound/songs/se_unused_falling_hiss.o"(.rodata)
        "*/games/tbs/sound/songs/se_unused_black_crystal_set_low.o"(.rodata)
        "*/games/tbs/sound/songs/se_black_crystal_set.o"(.rodata)
        "*/games/tbs/sound/songs/se_colosso_warrior_appear.o"(.rodata)
        "*/games/tbs/sound/songs/se_unused_colosso_warrior_roar.o"(.rodata)
        "*/games/tbs/sound/songs/se_voice_animal_a.o"(.rodata)
        "*/games/tbs/sound/songs/se_voice_animal_b.o"(.rodata)
        "*/games/tbs/sound/songs/se_voice_animal_c.o"(.rodata)
        "*/games/tbs/sound/songs/se_voice_animal_d.o"(.rodata)
        "*/games/tbs/sound/songs/se_voice_girl_a.o"(.rodata)
        "*/games/tbs/sound/songs/se_voice_girl_b.o"(.rodata)
        "*/games/tbs/sound/songs/se_voice_girl_c.o"(.rodata)
        "*/games/tbs/sound/songs/se_voice_girl_d.o"(.rodata)
        "*/games/tbs/sound/songs/se_voice_boy_a.o"(.rodata)
        "*/games/tbs/sound/songs/se_voice_boy_b.o"(.rodata)
        "*/games/tbs/sound/songs/se_voice_boy_c.o"(.rodata)
        "*/games/tbs/sound/songs/se_voice_boy_d.o"(.rodata)
        "*/games/tbs/sound/songs/se_voice_young_woman_a.o"(.rodata)
        "*/games/tbs/sound/songs/se_voice_young_woman_b.o"(.rodata)
        "*/games/tbs/sound/songs/se_voice_young_woman_c.o"(.rodata)
        "*/games/tbs/sound/songs/se_voice_young_woman_d.o"(.rodata)
        "*/games/tbs/sound/songs/se_voice_young_man_a.o"(.rodata)
        "*/games/tbs/sound/songs/se_voice_young_man_b.o"(.rodata)
        "*/games/tbs/sound/songs/se_voice_young_man_c.o"(.rodata)
        "*/games/tbs/sound/songs/se_voice_young_man_d.o"(.rodata)
        "*/games/tbs/sound/songs/se_voice_woman_a.o"(.rodata)
        "*/games/tbs/sound/songs/se_voice_woman_b.o"(.rodata)
        "*/games/tbs/sound/songs/se_voice_woman_c.o"(.rodata)
        "*/games/tbs/sound/songs/se_voice_woman_d.o"(.rodata)
        "*/games/tbs/sound/songs/se_voice_old_man_a.o"(.rodata)
        "*/games/tbs/sound/songs/se_voice_old_man_b.o"(.rodata)
        "*/games/tbs/sound/songs/se_voice_old_man_c.o"(.rodata)
        "*/games/tbs/sound/songs/se_voice_old_man_d.o"(.rodata)
        "*/games/tbs/sound/songs/se_voice_man_a.o"(.rodata)
        "*/games/tbs/sound/songs/se_voice_man_b.o"(.rodata)
        "*/games/tbs/sound/songs/se_voice_man_c.o"(.rodata)
        "*/games/tbs/sound/songs/se_voice_man_d.o"(.rodata)
        "*/games/tbs/sound/songs/se_stop_action_se.o"(.rodata)
        "*/games/tbs/sound/songs/sound_fade_out_action_se.o"(.rodata)
        "*/games/tbs/sound/songs/se_unused_take_flight_high.o"(.rodata)
        "*/games/tbs/sound/songs/se_take_flight.o"(.rodata)
        "*/games/tbs/sound/songs/se_eruption_columns.o"(.rodata)
        "*/games/tbs/sound/songs/se_unused_eruption_columns_low.o"(.rodata)
        "*/games/tbs/sound/songs/se_stop_exit_se.o"(.rodata)
        "*/games/tbs/sound/songs/se_tolbi_spring_toss.o"(.rodata)
        "*/games/tbs/sound/songs/se_tolbi_spring_obstacle_hit.o"(.rodata)
        "*/games/tbs/sound/songs/se_lucky_dice_throw.o"(.rodata)
        "*/games/tbs/sound/songs/se_lucky_dice_number.o"(.rodata)
        "*/games/tbs/sound/songs/se_lucky_wheels_spin.o"(.rodata)
        "*/games/tbs/sound/songs/se_lucky_wheels_hold.o"(.rodata)
        "*/games/tbs/sound/songs/se_lucky_wheels_stop_prompt.o"(.rodata)
        "*/games/tbs/sound/songs/se_lucky_wheels_stop.o"(.rodata)
        "*/games/tbs/sound/songs/se_materialize.o"(.rodata)
        "*/games/tbs/sound/songs/se_star_bounce.o"(.rodata)
        "*/games/tbs/sound/songs/se_fall.o"(.rodata)
        "*/games/tbs/sound/songs/se_unused_sparkling_lettering.o"(.rodata)
        BANK_START(SPRITE_BANK_START);
        "*/games/tbs/src/system/sprite_stubs.o"(.text)
        "*/games/tbs/src/system/sprite_metadata.o"(.text)
        "*/games/tbs/src/graphics/sprite/sprites.o"(.rodata)
        "*/games/tbs/src/graphics/sprite/self_pointers_after_first_block.o"(.rodata)
        "*/games/tbs/src/graphics/sprite/sprites.o"(.rodata.a)
        "*/games/tbs/src/graphics/sprite/self_pointers_after_second_block.o"(.rodata)
        "*/games/tbs/src/graphics/sprite/sprites.o"(.rodata.b)
        BANK_START(RESOURCE_DIRECTORY_START);
        "*/games/tbs/src/system/resource_directory.o"(.rodata)
        "*/games/tbs/src/graphics/ui/ui.list.o"(.rodata)
        "*/games/tbs/src/graphics/title/title.list.o"(.rodata)
        "*/games/tbs/src/graphics/battle_backgrounds/battle_backgrounds.list.o"(.rodata)
        "*/games/tbs/src/graphics/lucky_wheels/lucky_wheels.list.o"(.rodata)
        "*/games/tbs/src/graphics/lucky_dice/lucky_dice.list.o"(.rodata)
        "*/games/tbs/src/graphics/battle_effects/battle_effects.list.o"(.rodata)
        "*/games/tbs/src/graphics/battle_effects/paths.o"(.rodata)
        "*/games/tbs/src/map/world/blocks.list.o"(.rodata)
        "*/games/tbs/src/map/default/default.list.o"(.rodata)
        "*/games/tbs/src/graphics/world_map/world_map.list.o"(.rodata)
        "*/games/tbs/src/map/colosso/colosso.list.o"(.rodata)
        "*/games/tbs/src/graphics/ui/menu_cursor.list.o"(.rodata)
        "*/games/tbs/src/graphics/ui/icons.list.o"(.rodata)
        "*/games/tbs/src/graphics/monster/monster.list.o"(.rodata)
        "*/games/tbs/src/map/maps.o"(.rodata)
        "*/games/tbs/src/system/overlay/overlays.list.o"(.rodata)
#ifdef MODERN
        . = ALIGN(4);
        *(.rodata .rodata.*)
        . = ALIGN(4);
        *(.data .data.*)
#endif
    } > ROM
    IwramResidentRom = LOADADDR(.iwram_resident);
    slSoundMainRAMRom = LOADADDR(.iwram_mixer) + 1;
    MixerCallViaR3Rom = LOADADDR(.iwram_mixer) + (MixerCallViaR3 - ADDR(.iwram_mixer));
#ifdef MODERN
    /DISCARD/ : { *(.ARM.attributes) *(.ARM.exidx* .ARM.extab*) *(.comment) *(.note*) }
#else
    /DISCARD/ : { *(.ARM.attributes) *(.comment) *(.note*) }
#endif
}
ASSERT(StubsSystem - RomStart == 0xc0 + ROM_SHIFT, "Cartridge header (rom_start + sl_header) is not 0xc0 bytes")
ASSERT(IwramResidentRom == slEntry + 0x24 + 908, "crt0.s PC-relative offset (+908) does not point to IwramResidentRom")
ASSERT(OverlayArea == 0x02008000, "OverlayArea is not at 0x02008000 (OVERLAY_BASE)")
ASSERT(MapGridMetatileBuffer - OverlayArea == 0x8000, "OverlayArea is not 32 KB (MapGridMetatileBuffer - OverlayArea)")
ASSERT(ADDR(ewram) + SIZEOF(ewram) <= 0x02040000, "EWRAM sections exceed 256 KB")
ASSERT((LOADADDR(.iwram_resident) & 3) == 0 && (SIZEOF(.iwram_resident) & 3) == 0, ".iwram_resident is not word-aligned")
ASSERT(ADDR(.iwram_resident) == 0x03000000, ".iwram_resident is not at 0x03000000")
ASSERT(SIZEOF(.iwram_resident) <= 5120, ".iwram_resident exceeds slInit's 5120-byte DMA copy")
ASSERT(ADDR(iwram) + SIZEOF(iwram) <= ADDR(.iwram_mixer), "IWRAM resident code and variables overlap .iwram_mixer")
ASSERT(SIZEOF(.iwram_mixer) <= 1024, ".iwram_mixer exceeds SOUND_MIXER_CODE_SIZE (1024 bytes)")
ASSERT(ADDR(.iwram_mixer) + SIZEOF(.iwram_mixer) <= ADDR(iwram_high), ".iwram_mixer overlaps iwram_high")
ASSERT(ADDR(.iwram_mixer) + SIZEOF(.iwram_mixer) <= 0x03007f00, ".iwram_mixer reaches the GBA stack area")
ASSERT(IrqVector == 0x03007ffc, "IrqVector is not at the GBA BIOS IRQ vector 0x03007ffc")
ASSERT(ADDR(.rom_tail) + SIZEOF(.rom_tail) <= (ROM_SHIFT ? 0x0a000000 : 0x08800000), "ROM image exceeds Game Pak size")
#endif
