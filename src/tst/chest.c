// tst: zwarm_chest, chests are round the map, on open ground, off each other. E by one opens it for its price (zwarm_chest.bmp), not
//  without the coins: it's gone, the next is dearer, and one of three items is picked (zwarm_chest_pick.bmp)
//  - run: zox_tst_game=zwarm bash bsh/tst.sh zwarm_chest
typedef struct {
    byte stage;
    double time;
    entity chest;
    int before, poor, after, skills, cards, coins;
} chest_test_state;
static chest_test_state chest_test;

static int chest_test_count(ecs* world) {
    return zox_get_children_count_by_id(world, swarm_test_swarm(world), zox_id(SwarmChest));
}

static byte zwarm_chest_ready(ecs* world) {
    chest_test_state* t = &chest_test;
    const entity player = zox_players[0], swarm = swarm_test_swarm(world);
    const entity character = zox_valid(player) ? zox_get_link(world, player, CharacterLink) : 0;
    const byte state = zox_valid(local_game) ? zox_getv(local_game, GameState) : zox_game_none;
    const double time = zox_current_time - t->time;
    zox_tst_progress(t->stage * 100 + state);
    zox_tst_waiting = "the player to play";
    if (!zox_valid(character) || !swarm || (!t->stage && zox_getv(player, PlayerState) != zox_player_state_playing)) {
        return 0;
    }
    zox_setv(swarm, TimerTime, swarm_every);    // none come
    const entity menu = t->stage > 4 ? get_pause_menu(world) : 0, coin = child_named(world, zox_get_parent(world, swarm), zox_id(Item), "coin");
    switch (t->stage) {
        case 0:
            t->before = chest_test_count(world);
            t->chest = zox_get_child_by_id(world, swarm, zox_id(SwarmChest));
            if (!t->chest) {
                return 1;
            }
            const float2 at = zox_getv(t->chest, Position2);
            zox_setv(character, Position2, ((float2) { at.x + zwarm_tile_scale, at.y }));
            give_item(world, character, coin, swarm_chest_price - 1);
            break;
        case 1:
            if (time < 0.4) {
                return 0;
            }
            zwarm_test_hold(world, zox_key_e, 1);
            break;
        case 2:
            if (time < 0.4) {
                return 0;
            }
            zwarm_test_hold(world, zox_key_e, 0);
            t->poor = chest_test_count(world);
            give_item(world, character, coin, 3);
            break;
        case 3:
            if (time < 0.4) {
                return 0;
            }
            const entity frame = zox_get_link(world, t->chest, FlowFrameLink);
            zox_tst_check(frame && zox_get_link(world, t->chest, MeshTextureLink) == frame && zox_getv(frame, TextureGPULink), "it has no picture");
            swarm_test_shot("zwarm_chest.bmp");
            break;
        case 4:
            if (zox_screenshot_request[0]) {
                return 0;
            }
            zwarm_test_hold(world, zox_key_e, 1);
            break;
        case 5:
            zox_tst_waiting = "its items to pick";
            if (!menu || state != zox_game_state_paused || time < 1.2) {
                return 0;
            }
            zwarm_test_hold(world, zox_key_e, 0);
            entity choices[swarm_choices_most];
            t->cards = get_swarm_choices(world, character, choices);
            for (int i = 0; i < t->cards; i++) {
                t->skills += zox_has(choices[i], Skill);
            }
            t->after = chest_test_count(world);
            t->coins = count_swarm_coins(world, character);
            swarm_test_shot("zwarm_chest_pick.bmp");
            break;
        case 6:
            if (zox_screenshot_request[0]) {
                return 0;
            }
            if (!menu || !zox_tst_menus_click(world, player, menu, &button_event_swarm_gift, "an item")) {
                return 1;
            }
            break;
        case 7:
            zox_tst_waiting = "the game to go on";
            return state == zox_game_state_playing && time > 0.5;
    }
    t->stage++;
    t->time = zox_current_time;
    return 0;
}

// the map in the player's corner has its land, and the chests near it
static void chest_test_map(ecs* world) {
    const entity canvas = player_own_canvas(world, zox_players[0]), map = zox_get_child_by_id(world, canvas, zox_id(Minimap));
    const entity body = zox_valid(map) ? zox_get_child_by_id(world, map, zox_id(WindowBody)) : 0;
    const entity view = zox_valid(body) ? zox_get_child_by_id(world, body, zox_id(MapView)) : 0;
    zox_tst_check(zox_valid(view), "there's no map");
    if (!zox_valid(view)) {
        return;
    }
    const TextureData* data = zox_get(view, TextureData);
    int grass = 0;
    for (int i = 0; i < data->length; i++) {
        grass += data->value[i].g > data->value[i].r && data->value[i].g > data->value[i].b;
    }
    zox_tst_check(grass > data->length / 20, "[%i] of the map's [%i] are grass", grass, data->length);
    zox_tst_check(zox_get_children_count_by_id(world, body, zox_id(SwarmChestMarker)) > 0, "no chests are on the map");
}

static void zwarm_chest_check(ecs* world) {
    chest_test_map(world);
    const chest_test_state* t = &chest_test;
    const entity character = zox_get_link(world, zox_players[0], CharacterLink);
    for (byte i = 0; i < zwarm_levels_count; i++) {
        for (int j = 0; j < 8; j++) {
            const lint seed = seed_zwarm_level(j * 977 + 5, i);
            int2 tiles[swarm_chests_most];
            int count = 0, shut = 0;
            while (count < zwarm_levels[i].chests && find_swarm_chest_tile(seed, tiles, count, &tiles[count])) {
                shut += !zwarm_tile_open(zwarm_tile_at(seed, tiles[count++]));
            }
            zox_tst_check(count >= zwarm_levels[i].chests - 2, "[%s] has places for [%i] of [%i]", zwarm_levels[i].name, count, zwarm_levels[i].chests);
            zox_tst_check(!shut, "[%i] are in water or rock", shut);
        }
    }
    zox_tst_check(t->before > 0 && t->poor == t->before, "[%i] chests of [%i], one opened without the coins", t->poor, t->before);
    zox_tst_check(t->after == t->before - 1, "[%i] chests of [%i] once one's opened", t->after, t->before);
    zox_tst_check(t->coins == 2, "[%i] coins left of [%i]", t->coins, swarm_chest_price + 2);
    zox_tst_check(t->cards == swarm_choices_most && !t->skills, "[%i] to pick from, [%i] of them skills", t->cards, t->skills);
    zox_tst_check(swarm_chest_cost(world, character) == (uint) (swarm_chest_price * swarm_chest_raise), "the next is [%u]", swarm_chest_cost(world, character));
    zox_tst_check(!get_swarm_choice(world, character), "there's more to pick");
    const uint errors = zox_log_errors_count - zox_tst_errors_start;
    zox_tst_check(!errors, "[%u] errors logged", errors);
}
