// tst: zwarm_swarm_spots, a walker comes with its whole body on open ground, wherever its player is
// tst: zwarm_swarm, waves come on their timer round a player that stands still, each enemy a character2 driven by its npc2
//  - all kinds, from the ring, each on ground it can be on and in a puff of dust, slowly at first
//  - they close in, no two in one place, and take the player's health; screenshots (zwarm_swarm.bmp, zwarm_swarm_close.bmp)
//  - one that loses its npc2 stops, an npc2 goes with its body, a paused player stops the timer
//  - the player out of health ends it
//  - run: zox_tst_game=zwarm bash bsh/tst.sh zwarm_swarm
#define swarm_test_most 256
#define swarm_test_health 1000
#define swarm_test_now 0.0001    // a wave's timer as it ends
typedef struct {
    byte stage, kinds;
    double time;
    float first, slow, quick, health, red;
    int waves, bodies, puffs, ghouls;
    entity brainless;
} swarm_test_state;
static swarm_test_state swarm_test;

static entity swarm_test_swarm(ecs* world) {
    const entity realm = zox_get_link(world, local_game, RealmLink);
    return zox_valid(realm) ? zox_get_child_by_id(world, realm, zox_id(Swarm)) : 0;
}

static int swarm_test_enemies(ecs* world, entity* enemies) {
    const entity swarm = swarm_test_swarm(world);
    return swarm ? zox_get_children_by_id(world, swarm, enemies, swarm_test_most, zox_id(SwarmEnemy)) : 0;
}

static float swarm_test_distance(float2 a, float2 b) {
    return float2_distance(a, b) / zwarm_tile_scale;
}

// they go this much of their own speeds, on the middle: two come at one place push each other
static float swarm_test_pace(ecs* world, const entity* enemies, int count) {
    float pace = 0;
    for (int i = 0; i < count; i++) {
        const float speed = swarm_test_distance(float2_zero, zox_getv(enemies[i], Velocity2D));
        pace += speed / (walk_tiles2 * zox_getv(enemies[i], CharacterSpeed));
    }
    return count ? pace / count : 0;
}

static void swarm_test_shot(const char* name) {
    snprintf(zox_screenshot_request, sizeof(zox_screenshot_request), "%s", zox_tst_path(name));
}

static byte swarm_test_next(void) {
    swarm_test.stage++;
    return 0;
}

static byte zwarm_swarm_ready(ecs* world) {
    swarm_test_state* t = &swarm_test;
    const entity player = zox_players[0], swarm = swarm_test_swarm(world);
    const entity character = zox_valid(player) ? zox_get_link(world, player, CharacterLink) : 0;
    zox_tst_waiting = "the player to play";
    if (!zox_valid(character) || !swarm || zox_getv(player, PlayerState) != zox_player_state_playing) {
        return 0;
    }
    const float2 at = zox_getv(character, Position2);
    const entity health = zox_get_child_by_id(world, character, zox_id(StatHealth));
    entity enemies[swarm_test_most];
    const int count = swarm_test_enemies(world, enemies);
    const double time = zox_current_time - t->time;
    zox_tst_progress(t->stage * 1000 + count);
    const entity hurt = zox_get_child_by_id(world, zox_get_link(world, player, CanvasLink), zox_id(SwarmHurt));
    const float red = zox_valid(hurt) ? zox_getv(hurt, Alpha) : -1;
    t->red = float_max(t->red, red);
    switch (t->stage) {
        case 0:
            zox_setv(health, StatValueMax, swarm_test_health);     // enough to last
            zox_setv(health, StatValue, swarm_test_health);
            zox_setv(swarm, Count, swarm_kinds[swarm_kinds_count - 1].from);     // a later wave's next, every kind in it
            zox_setv(swarm, TimerTime, swarm_test_now);
            zox_delete(zox_get_child_by_id(world, character, zox_id(Skill)));      // it only stands there
            return swarm_test_next();
        case 1:
            zox_tst_waiting = "the first wave";
            if (!count) {
                return 0;
            }
            zox_tst_check(!red, "it's red [%f] before a hit", red);
            t->first = FLT_MAX;
            for (int i = 0; i < count; i++) {
                t->first = float_min(t->first, swarm_test_distance(at, zox_getv(enemies[i], Position2)));
                t->ghouls += name_is(zox_get(enemies[i], ZoxName)->value, "ghoul");
            }
            t->time = zox_current_time;
            return swarm_test_next();
        case 2:
            zox_tst_waiting = "them to set off";
            if (time < 0.3) {
                return 0;
            }
            for (int i = 0; i < count; i++) {
                const entity puff = zox_get_child_by_id(world, enemies[i], zox_id(Particle2DEmitter));
                t->puffs += puff && zox_get_children_count(world, puff) == swarm_puffs;
                t->bodies += zox_has(enemies[i], Character2D) && zox_get_children_count_by_id(world, enemies[i], zox_id(Npc2)) == 1;
            }
            t->puffs -= count;
            t->bodies -= count;
            t->slow = swarm_test_pace(world, enemies, count);
            zox_setv(swarm, TimerTime, swarm_test_now);
            return swarm_test_next();
        case 3:
            zox_tst_waiting = "them to be at their speed";
            if (time < 2.2) {
                return 0;
            }
            t->quick = swarm_test_pace(world, enemies, count);
            zox_setv(swarm, TimerTime, swarm_test_now);
            swarm_test_shot("zwarm_swarm.bmp");
            return swarm_test_next();
        case 4:
            zox_tst_waiting = "them to close in";
            if (zox_screenshot_request[0] || time < 5.5 || (red < 0.9f && time < 9)) {      // a hit, to be seen
                return 0;
            }
            t->waves = zox_getv(swarm, Count) - swarm_kinds[swarm_kinds_count - 1].from;
            t->health = zox_getv(health, StatValue);
            swarm_test_shot("zwarm_swarm_close.bmp");
            t->brainless = enemies[count - 1];
            zox_delete(zox_get_child_by_id(world, t->brainless, zox_id(Npc2)));
            return swarm_test_next();
        case 5:
            zox_tst_waiting = "one without its npc2 to stop";
            return !zox_screenshot_request[0] && time > 6;
    }
    return 0;
}

static byte swarm_spots_ready(ecs* world) {
    zox_tst_waiting = "the swarm's ground";
    const entity swarm = swarm_test_swarm(world);
    const entity terrain = swarm ? zox_get_child_by_id(world, zox_get_parent(world, swarm), zox_id(Chunk2Parent)) : 0;
    return terrain && chunk2_read_world_tile(world, terrain, int2_zero) != 0;
}

static void swarm_spots_check(ecs* world) {
    const entity terrain = zox_get_child_by_id(world, zox_get_parent(world, swarm_test_swarm(world)), zox_id(Chunk2Parent));
    const float land = (find_zwarm_level(zox_getv(zox_get_parent(world, terrain), Seed))->half - swarm_far) * zwarm_tile_scale;
    float half = 0;
    for (int k = 0; k < swarm_kinds_count; k++) {
        half = swarm_kinds[k].flies ? half : float_max(half, swarm_kinds[k].size * zwarm_tile_scale * 0.25f);
    }
    int found = 0, over = 0;
    for (int i = 0; i < 2000; i++) {
        float2 spot;
        if (!find_swarm_spot(world, terrain, (float2) { randf_range(-land, land), randf_range(-land, land) }, 0, &spot)) {
            continue;
        }
        found++;
        byte open = 1;
        for (int c = 0; c < 4; c++) {
            const int2 tile = { (int) floorf((spot.x + (c & 1 ? half : -half)) / zwarm_tile_scale),
                (int) floorf((spot.y + (c & 2 ? half : -half)) / zwarm_tile_scale) };
            open &= zwarm_tile_open(chunk2_read_world_tile(world, terrain, tile));
        }
        over += !open;
    }
    zox_tst_check(found > 1000, "only [%i] spots of 2000", found);
    zox_tst_check(!over, "[%i] of [%i] are over water or rock", over, found);
}

static void swarm_test_places(ecs* world, const entity* enemies, int count, float2 at, entity terrain) {
    float nearest = FLT_MAX, closest = FLT_MAX;
    int still = 0, buried = 0;
    for (int i = 0; i < count; i++) {
        const entity e = enemies[i];
        const float2 place = zox_getv(e, Position2);
        nearest = float_min(nearest, swarm_test_distance(at, place));
        for (int j = i + 1; j < count; j++) {
            closest = float_min(closest, swarm_test_distance(place, zox_getv(enemies[j], Position2)));
        }
        const entity frame = zox_get_link(world, e, FlowFrameLink);
        still += !frame || zox_get_link(world, e, MeshTextureLink) != frame || !zox_getv(frame, TextureGPULink);
        const int2 tile = tile_at_position(place, zwarm_tile_scale);
        buried += !zox_has(e, NoClip) && !zwarm_tile_open(chunk2_read_world_tile(world, terrain, tile));
        for (int k = 0; k < swarm_kinds_count; k++) {
            swarm_test.kinds |= name_is(zox_get(e, ZoxName)->value, swarm_kinds[k].name) << k;
        }
    }
    zox_log("[tst] swarm: [%i] enemies, the nearest [%.2f] tiles off, two [%.2f] apart, pace [%.2f] then [%.2f], health [%.1f]",
        count, nearest, closest, swarm_test.slow, swarm_test.quick, swarm_test.health);
    zox_tst_check(nearest > 0.6f && nearest < 2, "the nearest is [%f] tiles away", nearest);
    zox_tst_check(closest > 0.25f, "two are [%f] tiles apart", closest);
    zox_tst_check(!still, "[%i] have no picture that moves", still);
    zox_tst_check(!buried, "[%i] are in water or rock", buried);
    zox_tst_check(swarm_test.kinds == (1 << swarm_kinds_count) - 1, "the kinds seen are [%i]", swarm_test.kinds);
}

static void zwarm_swarm_check(ecs* world) {
    const swarm_test_state* t = &swarm_test;
    const entity player = zox_players[0], swarm = swarm_test_swarm(world);
    const entity character = zox_get_link(world, player, CharacterLink);
    const entity health = zox_get_child_by_id(world, character, zox_id(StatHealth));
    entity enemies[swarm_test_most];
    const int count = swarm_test_enemies(world, enemies);
    zox_tst_check(t->red > 0.9f, "its view's edges are [%f] red as it's hit", t->red);
    zox_tst_check(t->ghouls <= 1, "[%i] ghouls in their first wave", t->ghouls);
    zox_tst_check(t->waves == 3 || t->waves == 4, "[%i] waves came", t->waves);
    zox_tst_check(count >= t->waves * swarm_first && count <= swarm_most, "[%i] enemies", count);
    zox_tst_check(t->first > swarm_near - 1, "the first came [%f] tiles away", t->first);
    zox_tst_check(!t->bodies, "[%i] aren't a character2 with one npc2", -t->bodies);
    zox_tst_check(!t->puffs, "[%i] came with no dust", -t->puffs);
    zox_tst_check(t->slow < 0.5f && t->quick > 0.8f, "they set off at [%f] of their speed, then [%f]", t->slow, t->quick);
    zox_tst_check(t->health > 0 && t->health < swarm_test_health - 1, "the player's health is [%f]", t->health);
    swarm_test_places(world, enemies, count, zox_getv(character, Position2), zox_get_link(world, character, TerrainLink));
    zox_tst_check(!zox_get_child_by_id(world, t->brainless, zox_id(Npc2)) &&
        float2_equals(zox_getv(t->brainless, Movement2), float2_zero), "one without its npc2 is still asked to move");
    const entity npc2 = zox_get_child_by_id(world, enemies[0], zox_id(Npc2));
    zox_tst_check(zox_getv(npc2, Target) == character, "an npc2 doesn't go for the player");
    zox_delete(enemies[0]);
    zox_tst_check(!zox_alive(npc2), "an npc2 is still there without its body");
    zox_tst_check(zox_getv(swarm, ClockTime) > 5 && zox_getv(swarm, ClockTime) < 30, "it's been played [%f] seconds", zox_getv(swarm, ClockTime));
    zox_setv(player, PlayerState, zox_player_state_paused);
    zox_run(world, zox_id(swarm_wave_system));
    const double time = zox_getv(swarm, TimerTime), played = zox_getv(swarm, ClockTime);
    zox_run(world, zox_id(timer_system));
    zox_run(world, zox_id(clock_system));
    zox_run(world, zox_id(npc2_target_system));
    zox_tst_check(zox_getv(swarm, TimerTime) == time && zox_getv(swarm, ClockTime) == played, "its timer or its clock went on while paused");
    zox_tst_check(!zox_getv(zox_get_child_by_id(world, enemies[1], zox_id(Npc2)), Target), "an npc2 goes for a paused player");
    zox_setv(player, PlayerState, zox_player_state_playing);
    zox_setv(health, StatValue, 0);
    zox_run(world, zox_id(pre_death_system));
    zox_tst_check(zox_has(swarm, SwarmOver), "its run isn't over with the player out of health");
    const uint errors = zox_log_errors_count - zox_tst_errors_start;
    zox_tst_check(!errors, "[%u] errors logged", errors);
}
