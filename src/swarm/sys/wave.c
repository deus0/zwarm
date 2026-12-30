// one of the kinds that come by this wave, of those it has room for more of (picked: how many of each it has)
static const swarm_kind* pick_swarm_kind(byte wave, int picked[swarm_kinds_count]) {
    int kinds[swarm_kinds_count], count = 0;
    for (int i = 0; i < swarm_kinds_count; i++) {
        const swarm_kind* kind = &swarm_kinds[i];
        if (kind->from <= wave && (!kind->builds || picked[i] <= (wave - kind->from) / kind->builds)) {
            kinds[count++] = i;
        }
    }
    const int kind = kinds[rand_range(0, count)];
    picked[kind]++;
    return &swarm_kinds[kind];
}

// a wave each tick of its timer, bigger and stronger than the last, a boss first in some, in a ring round the players; its clock stands while none plays
void swarm_wave_system(iter* it) {
    zox_sys_on_begin();
    zox_sys_world();
    entity prey[max_players];
    const int preys = get_npc2_prey(world, prey);
    zox_sys_begin();
    zox_sys_in(TimerState);
    zox_sys_in(ClockTime);
    zox_sys_out(ClockScale);
    zox_sys_out(Count);
    for (int i = 0; i < it->count; i++) {
        zox_sys_e();
        zox_sys_i(TimerState, tick);
        zox_sys_i(ClockTime, played);
        zox_sys_o(ClockScale, scale);
        zox_sys_o(Count, wave);
        scale->value = preys > 0;
        if (!preys || !tick->value) {
            continue;
        }
        wave->value += wave->value < 255;
        for (int j = 0; j < preys; j++) {      // where its run is, in its save
            const entity time = zox_get_child_by_id(world, prey[j], zox_id(StatTime));
            if (zox_valid(time)) {
                zox_setv(time, StatValue, played->value);
            }
        }
        const entity terrain = zox_get_child_by_id(world, zox_get_parent(world, e), zox_id(Chunk2Parent));
        const int count = int_min(swarm_first + swarm_level(wave->value) - 1, swarm_most - (int) zox_get_children_count_by_id(world, e, zox_id(SwarmEnemy)));
        const float strength = swarm_strength(played->value);
        int picked[swarm_kinds_count] = { 0 };
        for (int j = 0; j < count; j++) {
            const swarm_kind* kind = pick_swarm_kind(wave->value, picked);
            float2 spot;
            if (find_swarm_spot(world, terrain, zox_getv(prey[j % preys], Position2), kind->flies, &spot)) {
                spawn_swarm_enemy(world, e, terrain, kind, spot, strength, !j && wave->value % swarm_boss_waves == 0);
            }
        }
    }
    zox_sys_on_end();
} zoxd_system(swarm_wave_system);
