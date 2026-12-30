// tst: zwarm_summon, a summoner's wolves are out by it (zwarm_wolves.bmp), go for who comes and bite it, kills theirs are its
//  - a lightning strike comes down on as many at once as it has bolts, wherever they are round it (zwarm_strike.bmp), one more picked again
//  - pets are items, each one more out with no skill slot taken (zwarm_pets.bmp), what they kill is their item's experience
//  - a dark arrow's user has who it kills up again by it (zwarm_undead.bmp), not who its undead kill
//  - run: zox_tst_game=zwarm bash bsh/tst.sh zwarm_summon
typedef struct {
    byte stage, struck, most, skills;
    int pets, level, undead, chained;
    int wolves, kills;
    double time;
    entity foes[4];
} summon_test_state;
static summon_test_state summon_test;

static int summon_test_wolves(ecs* world) {
    return zox_get_children_count_by_id(world, swarm_test_swarm(world), zox_id(Summoned2));
}

static byte zwarm_summon_ready(ecs* world) {
    summon_test_state* t = &summon_test;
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
            zox_delete(zox_get_child_by_id(world, character, zox_id(Skill)));
            give_swarm_gift(world, character, child_named(world, realm, zox_id(Skill), "wolves"));
            break;
        case 1:
            zox_tst_waiting = "its wolves";
            t->wolves = summon_test_wolves(world);
            if (t->wolves < 2 || time < 0.8) {
                return 0;
            }
            swarm_test_shot("zwarm_wolves.bmp");
            t->foes[0] = spawn_swarm_enemy(world, swarm, terrain, &swarm_kinds[0], (float2) { at.x + 3 * tile, at.y }, 1, 0);
            break;
        case 2:
            zox_tst_waiting = "them to kill it";
            if (zox_alive(t->foes[0]) || zox_screenshot_request[0]) {
                return 0;
            }
            for (int i = 0; i < 4; i++) {      // strong enough to outlive it, all round
                t->foes[i] = spawn_swarm_enemy(world, swarm, terrain, &swarm_kinds[1], (float2) { at.x + (i & 1 ? 2.5f : -2.5f) * tile, at.y + (i & 2 ? 2.5f : -2.5f) * tile }, 200, 0);
            }
            for (entity wolf = zox_get_child_by_id(world, swarm, zox_id(Summoned2)); zox_valid(wolf); wolf = zox_get_child_by_id(world, swarm, zox_id(Summoned2))) {
                zox_delete(wolf);
            }
            zox_delete(zox_get_child_by_id(world, character, zox_id(Skill)));
            give_swarm_gift(world, character, child_named(world, realm, zox_id(Skill), "lightning strike"));
            break;
        case 3:
            zox_tst_waiting = "lightning";
            for (int i = 0; i < 4; i++) {
                t->struck += slash_test_lost(world, t->foes[i]) > 0;
            }
            if (!t->struck) {
                return 0;
            }
            swarm_test_shot("zwarm_strike.bmp");
            give_swarm_gift(world, character, child_named(world, realm, zox_id(Skill), "lightning strike"));
            break;
        case 4:
            if (zox_screenshot_request[0] || time < 0.3) {
                return 0;
            }
            t->most = zox_getv(zox_get_child_by_id(world, character, zox_id(Skill)), SkillCount);
            zox_delete(zox_get_child_by_id(world, character, zox_id(Skill)));
            for (int i = 0; i < 4; i++) {
                if (zox_alive(t->foes[i])) {
                    zox_delete(t->foes[i]);
                }
            }
            give_swarm_gift(world, character, child_named(world, realm, zox_id(Item), "cat"));
            give_swarm_gift(world, character, child_named(world, realm, zox_id(Item), "cat"));
            give_swarm_gift(world, character, child_named(world, realm, zox_id(Item), "bear"));
            break;
        case 5:
            zox_tst_waiting = "two cats and a bear";
            if (summon_test_wolves(world) < 3 || time < 1) {
                return 0;
            }
            swarm_test_shot("zwarm_pets.bmp");
            t->kills = level_test_stat(world, character, "kills");
            t->pets = summon_test_wolves(world);
            t->skills = zox_get_children_count_by_id(world, character, zox_id(Skill));
            const entity pet = zox_get_child_by_id(world, swarm, zox_id(Summoned2));
            pal2_learn(world, pet, zox_experience_max_start);
            t->level = pal2_level(world, zox_get_link(world, pet, SummonedBy));
            break;
        case 6:
            zox_tst_waiting = "the undead";
            if (zox_screenshot_request[0]) {
                return 0;
            }
            for (entity pal = zox_get_child_by_id(world, swarm, zox_id(Summoned2)); zox_valid(pal); pal = zox_get_child_by_id(world, swarm, zox_id(Summoned2))) {
                zox_delete(pal);
            }
            for (int i = 0; i < 2; i++) {
                const entity pet = child_named(world, character, zox_id(Item), i ? "bear" : "cat");
                if (zox_valid(pet)) {
                    zox_delete(pet);
                }
            }
            give_swarm_gift(world, character, child_named(world, realm, zox_id(Skill), "dark arrow"));
            for (int i = 0; i < 2; i++) {
                t->foes[i] = spawn_swarm_enemy(world, swarm, terrain, &swarm_kinds[0], (float2) { at.x + (i ? 2.5f : -2.5f) * tile, at.y }, 1, 0);
                zox_link(world, t->foes[i], AttackerLink, character);
                zox_add(t->foes[i], Dead);
            }
            break;
        case 7:
            if (time < 0.8) {
                return 0;
            }
            t->undead = summon_test_wolves(world);
            const entity undead = zox_get_child_by_id(world, swarm, zox_id(Summoned2));
            if (undead) {
                t->foes[2] = spawn_swarm_enemy(world, swarm, terrain, &swarm_kinds[0], (float2) { at.x, at.y + 3 * tile }, 1, 0);
                zox_link(world, t->foes[2], AttackerLink, undead);
                zox_add(t->foes[2], Dead);
            }
            swarm_test_shot("zwarm_undead.bmp");
            break;
        case 8:
            if (zox_screenshot_request[0] || time < 0.3) {
                return 0;
            }
            t->chained = summon_test_wolves(world);
            return 1;
    }
    t->stage++;
    t->time = zox_current_time;
    return 0;
}

static void zwarm_summon_check(ecs* world) {
    const summon_test_state* t = &summon_test;
    (void) world;
    zox_tst_check(t->wolves == 2, "[%i] wolves came", t->wolves);
    zox_tst_check(t->kills == 1, "its wolves' kill made [%i]", t->kills);
    zox_tst_check(t->struck == 2, "[%i] struck by two bolts", t->struck);
    zox_tst_check(t->most == 3, "picked again it has [%i] bolts", t->most);
    zox_tst_check(t->pets == 3, "[%i] pets are out for two cats and a bear", t->pets);
    zox_tst_check(!t->skills, "pets took [%i] skill slots", t->skills);
    zox_tst_check(t->level == 2, "a pet's item is at level [%i]", t->level);
    zox_tst_check(t->undead == 2, "[%i] undead of two killed", t->undead);
    zox_tst_check(t->chained == 2, "[%i] undead after one of them killed", t->chained);
    const uint errors = zox_log_errors_count - zox_tst_errors_start;
    zox_tst_check(!errors, "[%u] errors logged", errors);
}
