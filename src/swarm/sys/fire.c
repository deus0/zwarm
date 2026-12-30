#define fire_looks 256      // bodies near one looked at, at most

// a player's character is after the nearest enemy in reach, none while it isn't played
void swarm_aim_system(iter* it) {
    zox_sys_on_begin();
    zox_sys_world();
    zox_sys_begin();
    zox_sys_in(Position2);
    zox_sys_out(Target);
    for (int i = 0; i < it->count; i++) {
        zox_sys_e();
        zox_sys_i(Position2, position);
        zox_sys_o(Target, target);
        target->value = 0;
        if (!is_npc2_prey(world, e)) {
            continue;
        }
        entity bodies[fire_looks];
        const int count = find_bodies2_near(world, zox_get_link(world, e, TerrainLink), position->value,
            swarm_aim_range * zwarm_tile_scale, bodies, fire_looks);
        float nearest = FLT_MAX;
        for (int j = 0; j < count; j++) {
            const float distance = float2_distance(position->value, zox_getv(bodies[j], Position2));
            if (distance < nearest && zox_has(bodies[j], SwarmEnemy) && !zox_has(bodies[j], Dead)) {
                nearest = distance;
                target->value = bodies[j];
            }
        }
    }
    zox_sys_on_end();
} zoxd_system(swarm_aim_system);

// an enemy's beside a player's character: what its punch reaches
static byte swarm_punches(ecs* world, entity skill, entity user) {
    const float2 at = zox_getv(user, Position2);
    entity prey[max_players];
    const int count = get_npc2_prey(world, prey);
    for (int i = 0; i < count; i++) {
        if (float2_distance(at, zox_getv(prey[i], Position2)) < zox_getv(skill, SkillRange) + zox_getv(prey[i], Scale1) * body2_part) {
            return 1;
        }
    }
    return 0;
}

// an enemy punches who's beside it, as soon as it's ready. A pal bites by itself (pals2), a player's skills are used by themselves (AutoActions)
void swarm_fire_system(iter* it) {
    zox_sys_on_begin();
    zox_sys_world();
    zox_sys_begin();
    zox_sys_out(ActivateBegin);
    for (int i = 0; i < it->count; i++) {
        zox_sys_e();
        zox_sys_o(ActivateBegin, begin);
        const entity user = zox_get_parent(world, e);
        if (!timer_busy(world, e) && zox_valid(user) && zox_has(user, SwarmEnemy) && !zox_has(user, Dead) && swarm_punches(world, e, user)) {
            begin->value = zox_dirty_trigger;
        }
    }
    zox_sys_on_end();
} zoxd_system(swarm_fire_system);
