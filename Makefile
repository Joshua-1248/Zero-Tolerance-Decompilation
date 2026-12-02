# Zero Tolerance native PC build (GCC and Clang).
# Original C translations are retained unchanged; host adaptations are generated in build/.
.DEFAULT_GOAL := all
CFLAGS = -O2 -g -std=c11 -Wall -Wextra -Werror -pedantic -Isrc/original_c -Isrc
CFLAGS += -DZT_HAVE_X11 $(shell pkg-config --cflags x11)
LDFLAGS = -lcrypto -pthread -ldl -lm -lpng $(shell pkg-config --libs x11) -lX11
PYTHON ?= python3
OBJCOPY ?= objcopy
AR ?= ar

ORIGINAL_MODULES = \
    mode_path_r61 mode_entry_r62 screen_scale_entry_r62 \
    level_loader_r4 level_post_r6 engine_boot_r7 \
    player_controls_r10 player_collision_r11 player_corner_r12 \
    player_update_r11 player_update_r12 tile_events_r13 \
    tile_events_r13_tables tile_events_r14 audio_command_r16 \
    z80_sound_queue_r17 item_inventory_r24 z80_driver_r18 \
    z80_sound_handlers_r19 raster_clip_r59 menu_graphics_r43 \
    menu_input_r43 startup_menu_r44 boot_stage2 \
    vdp_command_queue_r40 link_stream_r40 z80_handshake_r39 \
    controller_r3 audio_dispatch_r38

GAME_SRC = \
    src/audio_pump.c src/bzt/bzt_audio.c src/bzt/bzt_backported.c \
    src/bzt/bzt_engine_leaves.c src/bzt/bzt_frontend_graphics.c src/bzt/bzt_frontend_menu.c \
    src/bzt/bzt_frontend_runtime.c src/bzt/bzt_frontend_x11.c src/bzt/bzt_map.c \
    src/bzt/bzt_native.c src/bzt/bzt_render_leaves.c src/bzt/bzt_renderer_setup.c \
    src/bzt/bzt_sound_dispatch.c src/bzt/bzt_sound_init.c src/bzt/bzt_startup.c \
    src/campaign/zt_campaign_select.c src/gui_x11.c src/inventory/zt_inventory_adapter.c \
    src/inventory/zt_inventory_capture_r316.c src/inventory/zt_inventory_hooks_r312.c src/inventory/zt_inventory_hud_r304.c \
    src/inventory/zt_inventory_live_r304.c src/inventory/zt_inventory_password_r310.c src/inventory/zt_inventory_persist_r309.c \
    src/inventory/zt_inventory_restore_r317.c src/inventory/zt_inventory_scroll.c src/inventory/zt_native_transaction.c \
    src/inventory/zt_passive_route.c src/main.c src/multiplayer/zt_mp_actor_pool.c \
    src/multiplayer/zt_mp_boot.c src/multiplayer/zt_mp_combat.c src/multiplayer/zt_mp_combat_native.c \
    src/multiplayer/zt_mp_damage.c src/multiplayer/zt_mp_gameplay.c src/multiplayer/zt_mp_hud.c \
    src/multiplayer/zt_mp_lifecycle.c src/multiplayer/zt_mp_live_audio.c src/multiplayer/zt_mp_mode.c \
    src/multiplayer/zt_mp_motion.c src/multiplayer/zt_mp_pad.c src/multiplayer/zt_mp_pickups.c \
    src/multiplayer/zt_mp_shared_items.c src/multiplayer/zt_mp_spawn.c src/multiplayer/zt_mp_tile_events.c \
    src/multiplayer/zt_mp_view.c src/multiplayer/zt_mp_weapon.c src/multiplayer/zt_multiplayer.c \
    src/native_audio_r164.c src/native_campaign_postload_r152.c src/native_campaign_setup_r149.c \
    src/native_cheats_r165.c src/native_controls_r159.c src/native_crash_r321.c \
    src/native_direct_controls_r160.c src/native_enhancements_r160.c src/native_frame_stability_r161.c \
    src/native_game_r158.c src/native_highres_world_r162.c src/native_host_gamepad_r151.c \
    src/native_host_timing_r156.c src/native_hud_assets_r275.c src/native_hud_hd_r274.c \
    src/native_intro_skip_r165.c src/native_items_r367.c src/native_level_status_r153.c \
    src/native_menu_vdp.c src/native_new_game_roster_r150.c src/native_original_builder_r144.c \
    src/native_original_bulk.c src/native_original_counter_1e00e.c src/native_original_hud_d98e.c \
    src/native_original_intro_r148.c src/native_original_joypad_r146.c src/native_original_menu_anim_r147.c \
    src/native_original_menu_selection.c src/native_original_mode_r143.c src/native_original_palette_r145.c \
    src/native_original_sound_r147.c src/native_original_startup.c src/native_original_vblank.c \
    src/native_original_vdp_setup_r143.c src/native_planes_r155.c src/native_play_input.c \
    src/native_present_r158.c src/native_projection_r157.c src/native_quicksave_r320.c \
    src/native_raster_present.c src/native_raster_r59_advance.c src/native_raster_r59_column.c \
    src/native_raster_r59_copy.c src/native_raster_r59_dispatch.c src/native_raster_r59_math.c \
    src/native_raster_r59_scan.c src/native_raster_r59_slope.c src/native_raster_r59_span.c \
    src/native_raster_r65.c src/native_raster_stage_r157.c src/native_scene_dev.c \
    src/native_sound_chips_r164.c src/native_tile_decode_r149.c src/native_wall_textures_r154.c \
    src/native_window3d_r176.c src/native_window_scale_r159.c src/native_world_hd_r281.c \
    src/original_c/item_inventory_r24.c src/original_c/player_collision_r11.c src/original_c/player_controls_r10.c \
    src/original_c/player_corner_r12.c src/original_c/player_update_r11.c src/original_c/player_update_r12.c \
    src/original_c/tile_events_r13.c src/original_c/tile_events_r13_tables.c src/original_c/tile_events_r14.c \
    src/original_c/vdp_command_queue_r40.c src/port.c src/rom_discovery.c

GAME_FLAGS = -DZT_R505_CAMPAIGNS $(CFLAGS) -DZT_R311_CANDIDATE -Isrc/inventory -DZT_R312_CANDIDATE -DZT_R367_ITEMS -DZT_R313_RELEASE -DZT_R317_CONTINUATION -DZT_R321_CRASH -DZT_R355_WORKER_CRASH -DZT_R324_QUICKSAVE -DZT_R325_GLOBAL_LOAD -DZT_R393_LAUNCH -DZT_R400_INTEGRATED -DZT_R401_IN_PROCESS

# Conservative header dependencies also cover included generated tables.
HEADERS := $(shell find src -type f \( -name '*.h' -o -name '*.inc' \) | sort)
GCC_ORIG_OBJS = $(addprefix build/gcc_,$(addsuffix .o,$(ORIGINAL_MODULES)))
CLANG_ORIG_OBJS = $(addprefix build/clang_,$(addsuffix .o,$(ORIGINAL_MODULES)))

.PHONY: all gcc clang clean
all: gcc clang
gcc: build/zt_pc
clang: build/zt_pc_clang

build:
	mkdir -p $@

build/gcc_%.o: src/original_c/%.c $(HEADERS) Makefile | build
	gcc $(CFLAGS) -c $< -o $@
build/clang_%.o: src/original_c/%.c $(HEADERS) Makefile | build
	clang $(CFLAGS) -c $< -o $@

build/libzt_recovered_gcc.a: $(GCC_ORIG_OBJS)
	$(AR) rcs $@ $^
build/libzt_recovered_clang.a: $(CLANG_ORIG_OBJS)
	$(AR) rcs $@ $^

# Generate the adapted game translation from the original C and the build-time hooks.
build/native_game_r208_adapted.c: src/native_game_r158_gen.c tools/r208_adapt_game.py Makefile src/native_shared_wall_callbacks_r521.inc | build
	$(PYTHON) tools/r208_adapt_game.py $< $@
build/native_game_r308_hooks.c: build/native_game_r208_adapted.c tools/r308_inventory_hooks.py Makefile | build
	$(PYTHON) tools/r308_inventory_hooks.py $< $@
build/native_game_r312_hooks.c: build/native_game_r308_hooks.c tools/r312_inventory_hooks.py Makefile | build
	$(PYTHON) tools/r312_inventory_hooks.py $< $@
build/native_game_r316_hooks.c: build/native_game_r312_hooks.c tools/r316_password_capture.py Makefile | build
	$(PYTHON) tools/r316_password_capture.py $< $@
build/native_game_r317_hooks.c: build/native_game_r316_hooks.c tools/r317_password_restore.py Makefile | build
	$(PYTHON) tools/r317_password_restore.py $< $@
build/native_game_r319_hooks.c: build/native_game_r317_hooks.c tools/r319_pain_preferences.py Makefile | build
	$(PYTHON) tools/r319_pain_preferences.py $< $@
build/native_game_r354_hooks.c: build/native_game_r319_hooks.c tools/r354_bounded_loop.py Makefile | build
	$(PYTHON) tools/r354_bounded_loop.py $< $@
build/native_game_r356_hooks.c: build/native_game_r354_hooks.c tools/r356_frontend_tail.py Makefile | build
	$(PYTHON) tools/r356_frontend_tail.py $< $@
build/native_game_r357_hooks.c: build/native_game_r356_hooks.c tools/r357_tail_groups.py Makefile | build
	$(PYTHON) tools/r357_tail_groups.py $< $@
build/native_game_r358_hooks.c: build/native_game_r357_hooks.c tools/r358_tail_groups.py Makefile | build
	$(PYTHON) tools/r358_tail_groups.py $< $@
build/native_game_r359_hooks.c: build/native_game_r358_hooks.c tools/r359_tail_groups.py Makefile | build
	$(PYTHON) tools/r359_tail_groups.py $< $@
build/native_game_r362_hooks.c: build/native_game_r359_hooks.c tools/r362_dispatch_guard.py Makefile | build
	$(PYTHON) tools/r362_dispatch_guard.py $< $@
build/native_game_r367_hooks.c: build/native_game_r362_hooks.c tools/r367_item_hooks.py Makefile | build
	$(PYTHON) tools/r367_item_hooks.py $< $@

# Preserve the original compiler profile and symbol visibility adjustments.
build/r367_cpu_%.o: build/native_game_r367_hooks.c $(HEADERS) Makefile | build
	$* -O0 -g0 -Isrc -fno-inline -ffunction-sections -fdata-sections -c $< -o $@
	$(OBJCOPY) --globalize-symbol=f_000976 $@
build/r375_distance_cpu_%.o: build/r367_cpu_%.o
	$(OBJCOPY) --globalize-symbol=f_00D7C0 --globalize-symbol=f_0186B8 --globalize-symbol=f_00D800 --globalize-symbol=f_00D7DC $< $@
build/r376_pool_cpu_%.o: build/r375_distance_cpu_%.o
	$(OBJCOPY) --globalize-symbol=f_013466 --globalize-symbol=f_013526 --globalize-symbol=f_01C8F4 --globalize-symbol=f_01C8A2 --globalize-symbol=f_01C902 --globalize-symbol=f_016B02 $< $@
build/r378_actor_cpu_%.o: build/r376_pool_cpu_%.o
	$(OBJCOPY) --globalize-symbol=f_0131E8 $< $@
build/r385_sight_cpu_%.o: build/r378_actor_cpu_%.o
	$(OBJCOPY) --globalize-symbol=f_0166A0 $< $@
build/r388_gameplay_cpu_%.o: build/r385_sight_cpu_%.o
	$(OBJCOPY) --globalize-symbol=f_00DAB8 $< $@
build/r389_weapon_cpu_%.o: build/r388_gameplay_cpu_%.o
	$(OBJCOPY) --globalize-symbol=f_011C2C $< $@
build/r391_audio_cpu_%.o: build/r389_weapon_cpu_%.o
	$(OBJCOPY) --globalize-symbol=f_0C615A $< $@
build/r392_hud_cpu_%.o: build/r391_audio_cpu_%.o
	$(OBJCOPY) --globalize-symbol=f_00D98E --globalize-symbol=f_0108D6 $< $@
build/r399_native_cpu_%.o: build/r392_hud_cpu_%.o
	$(OBJCOPY) --globalize-symbol=module_dispatch --globalize-symbol=f_009226 --globalize-symbol=zt_r292_kick $< $@

build/%_native_view_r158_gen.o: src/native_view_r158_gen.c $(HEADERS) Makefile | build
	$* -std=c11 -Wall -Wextra -Werror -pedantic -Isrc -O1 -c $< -o $@
build/%_native_z80_r164_gen.o: src/native_z80_r164_gen.c $(HEADERS) Makefile | build
	$* -O1 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc -c $< -o $@

build/zt_pc: $(GAME_SRC) build/r399_native_cpu_gcc.o build/gcc_native_view_r158_gen.o build/gcc_native_z80_r164_gen.o build/libzt_recovered_gcc.a $(HEADERS) Makefile
	gcc $(GAME_FLAGS) $(filter %.c %.o %.a,$^) -o $@ $(LDFLAGS)
build/zt_pc_clang: $(GAME_SRC) build/r399_native_cpu_clang.o build/clang_native_view_r158_gen.o build/clang_native_z80_r164_gen.o build/libzt_recovered_clang.a $(HEADERS) Makefile
	clang $(GAME_FLAGS) $(filter %.c %.o %.a,$^) -o $@ $(LDFLAGS)

clean:
	rm -rf build
