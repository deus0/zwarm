// tst: zwarm_class, a new run set up on its screen (zwarm_class.bmp): a warrior in the pit picked is who's played and where, with a slash,
//  its health and its own picture (zwarm_warrior.bmp). A run keeps its class whatever's picked since
//  - run: zox_tst_game=zwarm bash bsh/tst.sh zwarm_class
static byte class_test_stage;
static double class_test_time;

// its second card
static void class_test_pick(ecs* world, entity player, entity run, entity id) {
    zox_each_child(world, zox_get_child_by_id(world, run, zox_id(WindowBody)), id, card) {
        if (zox_getv(card, ChildIndex) == 1) {
            zox_tst_click(world, player, card);
        }
    }
}

static byte zwarm_class_ready(ecs* world) {
    const entity player = zox_players[0];
    const double time = zox_current_time - class_test_time;
    zox_tst_progress(class_test_stage);
    if (!zox_valid(player)) {
        return 0;
    }
    const entity character = zox_get_link(world, player, CharacterLink), menu = end_test_menu(world, zox_id(MenuMain)),
        run = end_test_menu(world, zox_id(MenuRun));
    switch (class_test_stage) {
        case 0:
            zox_tst_waiting = "the player to play";
            if (!zox_valid(character) || zox_getv(player, PlayerState) != zox_player_state_playing) {
                return 0;
            }
            button_event_end_game(world, (ClickEventData) { .clicker = player });
            break;
        case 1:
            zox_tst_waiting = "the main menu";
            if (!menu || zox_getv(local_game, GameState) != zox_game_none || time < 4) {
                return 0;
            }
            swarm_test_shot("zwarm_main.bmp");
            break;
        case 2:
            if (zox_screenshot_request[0]) {
                return 0;
            }
            set_swarm_byte(world, zox_id(SettingSwarmClass), 0);
            set_swarm_byte(world, zox_id(SettingSwarmLevel), 0);
            if (!zox_tst_menus_click(world, player, menu, &button_event_menu_run, "new run")) {
                return 1;
            }
            break;
        case 3:
            zox_tst_waiting = "the run's screen";
            if (!run || time < 1) {
                return 0;
            }
            class_test_pick(world, player, run, zox_id(SwarmClassCard));
            class_test_pick(world, player, run, zox_id(SwarmLevelCard));
            break;
        case 4:
            zox_tst_waiting = "its picks";
            if (time < 0.5) {
                return 0;
            }
            zox_tst_check(get_swarm_byte(world, zox_id(SettingSwarmClass), 0) == 1 && get_swarm_byte(world, zox_id(SettingSwarmLevel), 0) == 1, "its cards didn't pick");
            swarm_test_shot("zwarm_class.bmp");
            break;
        case 5:
            if (zox_screenshot_request[0]) {
                return 0;
            }
            if (!zox_tst_menus_click(world, player, run, &button_event_run_start, "start")) {
                return 1;
            }
            break;
        case 6:
            zox_tst_waiting = "the warrior to play";
            if (!zox_valid(character) || zox_getv(player, PlayerState) != zox_player_state_playing) {
                class_test_time = zox_current_time;
                return 0;
            }
            if (time < 0.5) {
                return 0;
            }
            swarm_test_shot("zwarm_warrior.bmp");
            break;
        case 7:
            return !zox_screenshot_request[0];
    }
    class_test_stage++;
    class_test_time = zox_current_time;
    return 0;
}

static void zwarm_class_check(ecs* world) {
    const entity character = zox_get_link(world, zox_players[0], CharacterLink), realm = zox_get_link(world, local_game, RealmLink);
    zox_tst_check(zox_valid(character) && zox_getv(character, SwarmClass) == 1, "it isn't a warrior");
    zox_tst_check(find_swarm_skill(world, character, child_named(world, realm, zox_id(Skill), "slash")), "it has no slash");
    zox_tst_check(zox_getv(zox_get_child_by_id(world, character, zox_id(StatHealth)), StatValueMax) == swarm_classes[1].health, "it hasn't a warrior's health");
    const entity health = zox_get_child_by_id(world, character, zox_id(StatHealth)), swarm = swarm_test_swarm(world);
    const float before = zox_getv(health, StatValue);
    const entity enemy = spawn_swarm_enemy(world, swarm, zox_get_link(world, character, TerrainLink), &swarm_kinds[0], zox_getv(character, Position2), 1, 0);
    damage_character(world, enemy, character, zox_get_child_by_id(world, enemy, zox_id(Skill)), 5, float3_zero);
    zox_tst_check(float_abs(before - zox_getv(health, StatValue) - (5 - swarm_classes[1].armor)) < 0.01f, "a hit of 5 took [%f]", before - zox_getv(health, StatValue));
    zox_delete(enemy);
    const lint seed = zox_getv(realm, Seed);
    const entity terrain = zox_get_link(world, character, TerrainLink);
    const int half = zwarm_levels[1].half;
    zox_tst_check(find_zwarm_level(seed) == &zwarm_levels[1], "it isn't in the pit");
    int gaps = 0;
    for (int i = -half - 1; i <= half; i++) {
        gaps += chunk2_read_world_tile(world, terrain, (int2) { i, half }) != zwarm_stone;
        gaps += chunk2_read_world_tile(world, terrain, (int2) { i, -half - 1 }) != zwarm_stone;
        gaps += chunk2_read_world_tile(world, terrain, (int2) { half, i }) != zwarm_stone;
        gaps += chunk2_read_world_tile(world, terrain, (int2) { -half - 1, i }) != zwarm_stone;
    }
    zox_tst_check(!gaps, "[%i] gaps in the pit's walls", gaps);
    zox_tst_check(zox_get_children_count_by_id(world, character, zox_id(Skill)) == 1, "it has more than its class's skill");
    const entity group = zox_get_link(world, character, FlowGroupLink);
    zox_tst_check(group && zox_get_link(world, group, NodeGraphLink) == find_texture_graph(world, "warrior"), "it doesn't look like one");
    set_swarm_byte(world, zox_id(SettingSwarmClass), 0);
    set_swarm_byte(world, zox_id(SettingSwarmLevel), 0);
    zox_tst_check(!strcmp(get_swarm_class(world, character)->name, "warrior"), "its run's class went with the menu's");
    const uint errors = zox_log_errors_count - zox_tst_errors_start;
    zox_tst_check(!errors, "[%u] errors logged", errors);
}
