static entity prefab_swarm_puff;        // a bit of the dust one comes in

static void spawn_prefabs_swarm(ecs* world) {
    zox_prefab_child(prefab_particle2_quad);
    zox_prefab_name("swarm_puff");
    zox_setv(e, Scale1, zwarm_tile_scale * 0.2f);
    prefab_swarm_puff = e;
}
