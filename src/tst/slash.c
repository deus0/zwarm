// tst: zwarm_slash, a player's slash cuts all before it by itself, every so often, and none behind it (zwarm_slash.bmp)
//  - its picture shows as it does, and is gone after
//  - run: zox_tst_game=zwarm bash bsh/tst.sh zwarm_slash
typedef struct {
    byte stage, swung;
    double time;
    entity before[2], behind;
} slash_test_state;
static slash_test_state slash_test;

static float slash_test_lost(ecs* world, entity e) {
    const entity health = zox_valid(e) ? zox_get_child_by_id(world, e, zox_id(StatHealth)) : 0;
    return zox_valid(health) ? zox_getv(health, StatValueMax) - zox_getv(health, StatValue) : -1;
}

static int slash_test_swings(ecs* world) {
    int count = 0;
    iter it = zox_each_id(world, zox_id(DestroyInTime));
    while (zox_each_next(it)) {
        for (int i = 0; i < it.count; i++) {
            count += zox_get_prefab(world, it.entities[i]) == prefab_swing2;
        }
    }
    return count;
}

static byte zwarm_slash_ready(ecs* world) {
    slash_test_state* t = &slash_test;
    const entity player = zox_players[0], swarm = swarm_test_swarm(world);
    const entity character = zox_valid(player) ? zox_get_link(world, player, CharacterLink) : 0;
    zox_tst_waiting = "the player to play";
    if (!zox_valid(character) || !swarm || zox_getv(player, PlayerState) != zox_player_state_playing) {
        return 0;
    }
    zox_tst_progress(t->stage);
    zox_setv(swarm, TimerTime, swarm_every);    // none come
    const entity realm = zox_get_parent(world, swarm), terrain = zox_get_link(world, character, TerrainLink);
    const float2 at = zox_getv(character, Position2);
    const float tile = zwarm_tile_scale;
    switch (t->stage) {
        case 0:
            zox_delete(zox_get_child_by_id(world, character, zox_id(Skill)));
            zwarm_test_hold(world, zox_key_w, 1);       // up is before it
            t->time = zox_current_time;
            t->stage++;
            return 0;
        case 1:
            if (zox_current_time - t->time < 0.2) {
                return 0;
            }
            zwarm_test_hold(world, zox_key_w, 0);
            // strong enough to outlive it
            t->before[0] = spawn_swarm_enemy(world, swarm, terrain, &swarm_kinds[0], (float2) { at.x - 0.7f * tile, at.y + 1.5f * tile }, 50, 0);
            t->before[1] = spawn_swarm_enemy(world, swarm, terrain, &swarm_kinds[0], (float2) { at.x + 0.9f * tile, at.y + 1.4f * tile }, 50, 0);
            t->behind = spawn_swarm_enemy(world, swarm, terrain, &swarm_kinds[0], (float2) { at.x, at.y - 1.7f * tile }, 50, 0);
            give_swarm_gift(world, character, child_named(world, realm, zox_id(Skill), "slash"));
            t->time = zox_current_time;
            t->stage++;
            return 0;
        case 2:
            zox_tst_waiting = "it to cut";
            if (slash_test_swings(world) && slash_test_lost(world, t->before[0]) > 0) {
                t->swung = 1;
                t->time = zox_current_time;
                t->stage++;
            }
            return 0;
        case 3:
            if (zox_current_time - t->time < 0.1) {     // halfway through
                return 0;
            }
            swarm_test_shot("zwarm_slash.bmp");
            t->stage++;
            return 0;
        case 4:
            zox_tst_waiting = "its picture to go";
            return !zox_screenshot_request[0] && zox_current_time - t->time > 0.4;
    }
    return 0;
}

static void zwarm_slash_check(ecs* world) {
    const slash_test_state* t = &slash_test;
    zox_tst_check(t->swung, "it didn't cut");
    zox_tst_check(slash_test_lost(world, t->before[0]) >= 9 && slash_test_lost(world, t->before[1]) >= 9, "those before it lost [%f] and [%f]",
        slash_test_lost(world, t->before[0]), slash_test_lost(world, t->before[1]));
    zox_tst_check(slash_test_lost(world, t->behind) == 0, "the one behind it lost [%f]", slash_test_lost(world, t->behind));
    zox_tst_check(!slash_test_swings(world), "[%i] pictures left", slash_test_swings(world));
    const uint errors = zox_log_errors_count - zox_tst_errors_start;
    zox_tst_check(!errors, "[%u] errors logged", errors);
}
