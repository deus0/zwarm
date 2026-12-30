// tst: zwarm_nova, a frost nova hits all round who has it (zwarm_nova.bmp), not past its ring, and slows them for a while
//  - run: zox_tst_game=zwarm bash bsh/tst.sh zwarm_nova
#define nova_test_foes 5
typedef struct {
    byte stage;
    double time;
    entity foes[nova_test_foes];     // the last past its ring
    int slowed, after;
    float speed, lost;
} nova_test_state;
static nova_test_state nova_test;

static int nova_test_slowed(ecs* world) {
    int count = 0;
    for (int i = 0; i < nova_test_foes; i++) {
        count += zox_valid(nova_test.foes[i]) && zox_has(nova_test.foes[i], Slowed);
    }
    return count;
}

static byte zwarm_nova_ready(ecs* world) {
    nova_test_state* t = &nova_test;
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
    const double time = zox_current_time - t->time;
    switch (t->stage) {
        case 0:
            const entity health = zox_get_child_by_id(world, character, zox_id(StatHealth));
            zox_setv(health, StatValueMax, 1000);       // it's bitten till the end
            zox_setv(health, StatValue, 1000);
            zox_delete(zox_get_child_by_id(world, character, zox_id(Skill)));
            const float2 places[nova_test_foes] = { { 2, 0 }, { -2, 0 }, { 0, 2 }, { 0, -2 }, { 6, 0 } };
            for (int i = 0; i < nova_test_foes; i++) {      // strong enough to outlive it
                t->foes[i] = spawn_swarm_enemy(world, swarm, terrain, &swarm_kinds[1], (float2) { at.x + places[i].x * tile, at.y + places[i].y * tile }, 50, 0);
            }
            break;
        case 1:
            if (time < 0.2) {
                return 0;
            }
            give_swarm_gift(world, character, child_named(world, realm, zox_id(Skill), "frost nova"));
            break;
        case 2:
            zox_tst_waiting = "its nova";
            if (!nova_test_slowed(world)) {
                return 0;
            }
            t->slowed = nova_test_slowed(world);
            t->speed = character2_speed(world, t->foes[0]) / zox_getv(t->foes[0], CharacterSpeed);
            t->lost = slash_test_lost(world, t->foes[4]);
            zox_delete(zox_get_child_by_id(world, character, zox_id(Skill)));      // one's enough
            break;
        case 3:
            if (time < 0.12) {
                return 0;
            }
            swarm_test_shot("zwarm_nova.bmp");
            break;
        case 4:
            zox_tst_waiting = "it to wear off";
            if (zox_screenshot_request[0] || time < swarm_skills[swarm_skills_count - 1].slows.y + 0.3) {
                return 0;
            }
            t->after = nova_test_slowed(world);
            return 1;
    }
    t->stage++;
    t->time = zox_current_time;
    return 0;
}

static void zwarm_nova_check(ecs* world) {
    const nova_test_state* t = &nova_test;
    zox_tst_check(t->slowed == 4, "[%i] of the 4 round it are slowed", t->slowed);
    zox_tst_check(float_abs(t->speed - 0.45f) < 0.01f, "they go at [%f] of their speed", t->speed);
    for (int i = 0; i < 4; i++) {
        zox_tst_check(slash_test_lost(world, t->foes[i]) >= 7, "the one at [%i] lost [%f]", i, slash_test_lost(world, t->foes[i]));
    }
    zox_tst_check(t->lost == 0, "the one past it lost [%f]", t->lost);
    zox_tst_check(!t->after, "[%i] are slowed still", t->after);
    const uint errors = zox_log_errors_count - zox_tst_errors_start;
    zox_tst_check(!errors, "[%u] errors logged", errors);
}
