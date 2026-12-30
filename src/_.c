// Game Directory
// zwarm: a topdown 2D game, its ground tiles seen from above (doc/design/games.md)
#include "blocks/_.c"
#include "eve/levels.c"
#include "eve/realm.c"
#include "swarm/_.c"
#include "eve/stats.c"
#include "eve/_.c"
#ifdef zox_tests
#include "tst/_.c"
#endif

static void game_sky_screen_ready_event(iter* it) {
    if (!zox_is_players) {
        return;
    }
    zox_sys_world();
    const SkyPalette menu = { { 74, 38, 110 }, { 74, 38, 110 } };
    const SkyPalette playing = { { 34, 28, 52 }, { 34, 28, 52 } };
    for (int i = 0; i < it->count; i++) {
        const entity game = zox_get_child_by_id(world, it->entities[i], zox_id(Game));
        if (game && !zox_get_link(world, game, Skybox)) {
            const entity sky = spawn_skybox2(world, game, 0);
            initialize_game_sky(world, game, sky, menu, playing);
        }
    }
}

void import_zoxgame(ecs* world) {
    zox_module(zoxgame);
    game_name = "zwarm";
    zox_game_type = zox_game_mode_2D;
    zox_game_camera_mode = zox_camera_state_2D;
    statbars_window = 0;
    statbars_hide_time = 0;
    spawn_pause_menu = &spawn_menu_swarm;
    spawn_summoned2 = &spawn_swarm_pal;
    find_character2_graph = &find_swarm_class_graph;
    spawn_main_menu = &spawn_menu_swarm_main;
    game_log_lines_shown = 0;       // its numbers say it
    zox_on_add(game_ui_players_ready_event, [none] players.PlayersReady);
    zox_on_add(game_sky_screen_ready_event, [none] apps.ScreenReady);
    zox_components_swarm(world);
    spawn_swarm_style_picks(world);
    spawn_prefabs_swarm(world);
    spawn_swarm_actions(world);
    set_swarm_map(world);
    add_player_inventory(world, prefab_game2_player);
    zox_systems_swarm(world);
    zox_events_swarm(world);
    zox_events_zwarm(world);
#ifdef zox_tests
    zox_tsts_zwarm();
#endif
}
