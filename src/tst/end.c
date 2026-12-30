// tst: zwarm_end, a run goes on past its timer (zwarm_late.bmp), what comes stronger and stronger, till the player falls:
//  its end screen's up (zwarm_end.bmp)
//  - resumed (escape) it comes back; clicked, the main menu, the run gone and its coins banked
//  - they buy a skill slot in the shop (zwarm_shop.bmp)
//  - run: zox_tst_game=zwarm bash bsh/tst.sh zwarm_end
static byte end_test_stage, end_test_timer, end_test_back;
static byte end_test_late, end_test_gone, end_test_left;
static int end_test_banked;
static double end_test_time;

static entity end_test_menu(ecs* world, entity id) {
    const entity canvas = player_own_canvas(world, zox_players[0]), e = zox_valid(canvas) ? zox_get_child_by_id(world, canvas, id) : 0;
    return zox_valid(e) ? e : 0;
}

static byte zwarm_end_ready(ecs* world) {
    const entity player = zox_players[0], swarm = swarm_test_swarm(world);
    const byte state = zox_valid(local_game) ? zox_getv(local_game, GameState) : zox_game_none;
    const entity menu = end_test_stage ? get_pause_menu(world) : 0;
    const double time = zox_current_time - end_test_time;
    zox_tst_progress(end_test_stage * 100 + state);
    switch (end_test_stage) {
        case 0:
            zox_tst_waiting = "the player to play";
            if (!swarm || zox_getv(player, PlayerState) != zox_player_state_playing) {
                return 0;
            }
            zox_setv(swarm, ClockTime, swarm_seconds - 0.5);
            set_swarm_slots(world, 1);
            set_bank_coins(world, 0);
            zox_setv(zox_get_child_by_id(world, zox_get_link(world, player, CharacterLink), zox_id(StatKills)), StatValue, 12);
            give_item(world, zox_get_link(world, player, CharacterLink), zox_get_child_by_id(world, zox_get_parent(world, swarm), zox_id(Coin)), 3);
            end_test_time = zox_current_time;
            break;
        case 1:
            zox_tst_waiting = "its end screen";
            end_test_timer |= zox_valid(zox_get_child_by_id(world, player_own_canvas(world, player), zox_id(SwarmTimer)));
            if (!end_test_late) {
                if (time < 1.5) {
                    return 0;
                }
                end_test_late = !zox_has(swarm, SwarmOver) && state == zox_game_state_playing && zox_getv(swarm, ClockTime) > swarm_seconds ? 1 : 2;
                swarm_test_shot("zwarm_late.bmp");
                return 0;
            }
            if (!menu) {
                if (!zox_screenshot_request[0]) {
                    zox_setv(zox_get_child_by_id(world, zox_get_link(world, player, CharacterLink), zox_id(StatHealth)), StatValue, 0);
                }
                return 0;
            }
            end_test_time = zox_current_time;
            break;
        case 2:
            zox_tst_waiting = "it to pop in";
            if (time < 1) {
                return 0;
            }
            swarm_test_shot("zwarm_end.bmp");
            break;
        case 3:
            if (zox_screenshot_request[0]) {
                return 0;
            }
            toggle_game_pause(world, player);
            break;
        case 4:
            zox_tst_waiting = "it to go as the game's resumed";
            if (menu) {
                return 0;
            }
            break;
        case 5:
            zox_tst_waiting = "it to come back";
            if (!menu || state != zox_game_state_paused) {
                return 0;
            }
            end_test_back = 1;
            end_test_time = zox_current_time;
            break;
        case 6:
            if (time < 0.6) {
                return 0;
            }
            if (!zox_tst_menus_click(world, player, menu, &button_event_end_game, "leave")) {
                return 1;
            }
            break;
        case 7:
            zox_tst_waiting = "the main menu";
            if (state != zox_game_none || !end_test_menu(world, zox_id(MenuMain))) {
                return 0;
            }
            end_test_gone = !swarm && !has_save_game_directory(game_name);
            end_test_banked = get_bank_coins(world);
            set_bank_coins(world, swarm_slot_prices[1]);
            end_test_time = zox_current_time;
            break;
        case 8:
        case 12:
            zox_tst_waiting = "the main menu to pop in";
            if (time < 0.6) {
                return 0;
            }
            if (end_test_stage == 12) {
                return 1;
            }
            if (!zox_tst_menus_click(world, player, end_test_menu(world, zox_id(MenuMain)), &button_event_menu_shop, "shop")) {
                return 1;
            }
            end_test_time = zox_current_time;
            break;
        case 9:
            zox_tst_waiting = "the shop";
            if (!end_test_menu(world, zox_id(MenuShop)) || time < 1) {
                return 0;
            }
            swarm_test_shot("zwarm_shop.bmp");
            break;
        case 10:
            if (zox_screenshot_request[0]) {
                return 0;
            }
            if (!zox_tst_menus_click(world, player, end_test_menu(world, zox_id(MenuShop)), &button_event_shop_buy, "a skill slot")) {
                return 1;
            }
            end_test_time = zox_current_time;
            break;
        case 11:
            zox_tst_waiting = "it bought, and back at the main menu";
            if (get_swarm_slots(world) == 2 && time > 0.6 && end_test_menu(world, zox_id(MenuShop)) && !end_test_left) {
                end_test_left = 1;
                zox_tst_menus_click(world, player, end_test_menu(world, zox_id(MenuShop)), &button_event_shop_back, "back");
            }
            if (!end_test_left || !end_test_menu(world, zox_id(MenuMain))) {
                return 0;
            }
            end_test_time = zox_current_time;
            break;
    }
    end_test_stage++;
    return 0;
}

static void zwarm_end_check(ecs* world) {
    zox_tst_check(end_test_timer, "its time left isn't on screen");
    zox_tst_check(end_test_late == 1, "it didn't go on past its timer");
    zox_tst_check(swarm_strength(0) == 1 && swarm_strength(swarm_seconds) == swarm_grown, "strength [%f] to [%f]", swarm_strength(0), swarm_strength(swarm_seconds));
    zox_tst_check(swarm_level(1) == 1 && swarm_level(5) == 1, "levels [%i] and [%i] are asked of a player as it starts", swarm_level(1), swarm_level(5));
    zox_tst_check(swarm_level(20) >= 3 && swarm_level(20) <= 5 && swarm_level(200) > swarm_level(60), "a minute in it's level [%i], then [%i] to [%i]", swarm_level(20), swarm_level(60), swarm_level(200));
    for (int i = 1; i < 10; i++) {
        const float times = swarm_strength(swarm_seconds + i * swarm_doubles) / swarm_strength(swarm_seconds + (i - 1) * swarm_doubles);
        zox_tst_check(float_abs(times - 2) < 0.01f, "minute [%i] past it is [%f] times the one before", i, times);
    }
    zox_tst_check(end_test_back, "its end screen didn't come back");
    zox_tst_check(end_test_gone, "its run or its save is still there in the main menu");
    zox_tst_check(has_swarm_achievement(world, 0) && has_swarm_achievement(world, 4) && !has_swarm_achievement(world, 1), "12 kills in 10 minutes did [%i %i %i]",
        has_swarm_achievement(world, 0), has_swarm_achievement(world, 4), has_swarm_achievement(world, 1));
    zox_tst_check(end_test_banked == 3, "[%i] coins banked of 3", end_test_banked);
    zox_tst_check(get_swarm_slots(world) == 2 && !get_bank_coins(world), "[%i] slots and [%i] coins after buying one",
        get_swarm_slots(world), get_bank_coins(world));
    const uint errors = zox_log_errors_count - zox_tst_errors_start;
    zox_tst_check(!errors, "[%u] errors logged", errors);
}
