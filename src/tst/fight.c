// tst: zwarm_fight, a player's fireball goes at the nearest enemy by itself till it's dead
//  - its number shows over the one hit (zwarm_fight.bmp), the dead are gone, the player's soul and health bars are up
//  - each leaves its shard, that and a coin fly to who walks to them: experience, and an item (zwarm_loot.bmp)
//  - one shot at a time (its cooldown is longer than its life), each dead one of its kills
//  - A walks it left, its picture's top turned there
//  - run: zox_tst_game=zwarm bash bsh/tst.sh zwarm_fight
typedef struct {
    byte stage, numbers;
    double time;
    float2 start;
    float turned, walked, taken;       // taken: experience of those that died beside it
    int hurt, most, shots, shards;
    entity coin;
} fight_test_state;
static fight_test_state fight_test;

static byte zwarm_fight_ready(ecs* world) {
    fight_test_state* t = &fight_test;
    const entity player = zox_players[0], swarm = swarm_test_swarm(world);
    const entity character = zox_valid(player) ? zox_get_link(world, player, CharacterLink) : 0;
    zox_tst_waiting = "the player to play";
    if (!zox_valid(character) || !swarm || zox_getv(player, PlayerState) != zox_player_state_playing) {
        return 0;
    }
    entity enemies[swarm_test_most];
    const int count = swarm_test_enemies(world, enemies);
    zox_tst_progress(t->stage * 1000 + count);
    int shots = 0;
    zox_each_linked(world, ProjectileUser, character, e) {
        shots += zox_alive(e);
    }
    t->shots = int_max(t->shots, shots);
    if (t->stage) {
        zox_setv(swarm, TimerTime, swarm_every);    // the first wave alone
    }
    switch (t->stage) {
        case 0:
            zox_setv(swarm, TimerTime, swarm_test_now);
            zox_setv(zox_get_child_by_id(world, character, zox_id(StatHealth)), StatValueMax, swarm_test_health);     // enough to last
            zox_setv(zox_get_child_by_id(world, character, zox_id(StatHealth)), StatValue, swarm_test_health);
            t->start = zox_getv(character, Position2);
            t->time = zox_current_time;
            t->stage++;
            return 0;
        case 1:
            zox_tst_waiting = "it to walk left";
            zwarm_test_hold(world, zox_key_a, 1);
            if (zox_current_time - t->time < 0.5) {
                return 0;
            }
            zwarm_test_hold(world, zox_key_a, 0);
            t->walked = zox_getv(character, Position2).x - t->start.x;
            t->turned = zox_getv(character, Rotation2);
            t->stage++;
            return 0;
        case 2:
            zox_tst_waiting = "one to be hit";
            t->most = int_max(t->most, count);
            for (int i = 0; i < count; i++) {
                const entity health = zox_get_child_by_id(world, enemies[i], zox_id(StatHealth));
                t->hurt += zox_getv(health, StatValue) < zox_getv(health, StatValueMax);
            }
            if (t->hurt && !t->numbers) {
                iter it = zox_each_id(world, zox_id(Canvas3));
                while (zox_each_next(it)) {
                    t->numbers += it.count;
                }
                t->time = zox_current_time;
            }
            if (t->numbers && zox_current_time - t->time > 0.2) {    // the number is up
                swarm_test_shot("zwarm_fight.bmp");
                t->stage++;
            }
            return 0;
        case 3:
            zox_tst_waiting = "all of the first wave to die";
            if (zox_screenshot_request[0] || !t->most || count) {
                t->time = zox_current_time;
                return 0;
            }
            if (zox_current_time - t->time < 0.2) {     // the last one's shard is there
                return 0;
            }
            // what they left, and a coin, put round it just out of its reach
            iter it = zox_children(world, swarm);
            while (zox_children_next(it)) {
                for (int i = 0; i < it.count; i++) {
                    if (zox_has(it.entities[i], Pickup) && zox_has(it.entities[i], ExperienceValue)) {
                        const float2 at = zox_getv(character, Position2);
                        zox_setv(it.entities[i], Position2, ((float2) { at.x + (++t->shards - (swarm_first + 1) * 0.5f) * zwarm_tile_scale, at.y + 2.5f * zwarm_tile_scale }));
                    }
                }
            }
            t->taken = zox_getv(zox_get_child_by_id(world, character, zox_id(StatSoul)), ExperienceValue);
            t->start = zox_getv(character, Position2);
            t->coin = spawn_swarm_coin(world, swarm, (float2) { t->start.x, t->start.y - 2.5f * zwarm_tile_scale }, 1);
            t->time = zox_current_time;
            t->stage++;
            return 0;
        case 4:
            zox_tst_waiting = "a look at what they left";
            if (zox_current_time - t->time < 0.2) {
                return 0;
            }
            swarm_test_shot("zwarm_loot.bmp");
            t->stage++;
            return 0;
        case 5:
            zox_tst_waiting = "the shards and the coin to be picked up";
            if (zox_screenshot_request[0] || zox_current_time - t->time < pickup_delay) {
                return 0;
            }
            zox_setv(character, SphereRadius, 4 * zwarm_tile_scale);
            return !zox_alive(t->coin) && zox_current_time - t->time > pickup_delay + 1;
    }
    return 0;
}

static void zwarm_fight_check(ecs* world) {
    const fight_test_state* t = &fight_test;
    const entity player = zox_players[0], character = zox_get_link(world, player, CharacterLink);
    zox_tst_check(t->most == swarm_first, "[%i] came", t->most);
    zox_tst_check(t->walked < -zwarm_tile_scale, "A walked it [%f]", t->walked);
    zox_tst_check(cosf(t->turned) < -0.8f, "A turned it to [%f]", t->turned);
    zox_tst_check(t->numbers, "no number over the one hit");
    const entity bars = zox_get_child_by_id(world, zox_get_link(world, player, CanvasLink), zox_id(StatBars));
    const entity body = bars ? zox_get_child_by_id(world, bars, zox_id(WindowBody)) : 0;
    zox_tst_check(body && zox_get_children_count_by_id(world, body, zox_id(Statbar)) == 2, "the soul and health bars aren't up");
    int hidden = 0;
    zox_each_child(world, body, zox_id(Statbar), bar) {
        hidden += zox_has(bar, ListHidden) || zox_has(bar, AutoHide);
    }
    zox_tst_check(!hidden, "[%i] of them hide", hidden);
    zox_tst_check(t->shots == 1, "[%i] shots at once", t->shots);
    const float kills = zox_getv(zox_get_child_by_id(world, character, zox_id(StatKills)), StatValue);
    zox_tst_check(t->shards + (int) t->taken == t->most, "[%i] shards and [%f] taken of [%i]", t->shards, t->taken, t->most);
    zox_tst_check(zox_getv(zox_get_child_by_id(world, character, zox_id(StatSoul)), ExperienceValue) >= t->most, "its soul got [%f]",
        zox_getv(zox_get_child_by_id(world, character, zox_id(StatSoul)), ExperienceValue));
    zox_tst_check(count_swarm_coins(world, character) >= 10, "a silver coin made it [%i]", count_swarm_coins(world, character));
    zox_tst_check(kills == t->most, "[%f] kills of [%i]", kills, t->most);
    zox_tst_check(zox_valid(zox_get_child_by_id(world, character, zox_id(StatSoul))), "it has no soul");
    const uint errors = zox_log_errors_count - zox_tst_errors_start;
    zox_tst_check(!errors, "[%u] errors logged", errors);
}
