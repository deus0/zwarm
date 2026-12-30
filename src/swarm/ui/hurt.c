#define swarm_hurt_time 0.6f        // seconds till it's gone

// red round the edges of a player's view, over all of it, there while it plays and seen as it's hit
static void player_state_swarm_hurt(ecs* world, entity player, byte state) {
    const entity canvas = player_own_canvas(world, player), realm = zox_get_link(world, local_game, RealmLink);
    const entity shown = zox_valid(canvas) ? zox_get_child_by_id(world, canvas, zox_id(SwarmHurt)) : 0;
    if (state == zox_player_state_play_begin && zox_valid(canvas) && zox_valid(realm) && !zox_valid(shown)) {
        const entity graph = find_texture_graph(world, "hurt");
        if (!graph) {
            zox_loge("what's seen as a player's hit has no picture");
            return;
        }
        const int2 size = zox_getv(canvas, LayoutSize);
        const entity e = spawn_ui(world, prefab_element, canvas, float2_half, int2_zero, size, size);
        zox_add(e, SwarmHurt);
        zox_link(world, e, MeshTextureLink, spawn_texture_frame(world, e, graph, 0, 0, 0));
        zox_setv(e, Alpha, 0);
        zox_setv(e, FadeOutTime, swarm_hurt_time);
        zox_setv(e, AnimationStart, zox_current_time - swarm_hurt_time);
    } else if ((state == zox_player_state_pause_begin || state == zox_player_state_the_end) && zox_valid(shown)) {
        zox_delete(shown);
    }
}

// a player's character is hit
void swarm_hurt_event(iter* it) {
    zox_sys_world();
    for (int i = 0; i < it->count; i++) {
        const entity player = zox_get_link(world, it->entities[i], PlayerLink), canvas = zox_valid(player) ? player_own_canvas(world, player) : 0;
        const entity e = zox_valid(canvas) ? zox_get_child_by_id(world, canvas, zox_id(SwarmHurt)) : 0;
        if (zox_valid(e)) {
            zox_setv(e, AnimationStart, zox_current_time);
        }
    }
}
