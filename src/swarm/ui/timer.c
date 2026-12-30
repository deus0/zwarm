// the time till what comes gets out of hand, then red and up from there, top middle while it's played (as player_state_stats_ui)
static void player_state_swarm_timer(ecs* world, entity player, byte state) {
    const entity canvas = player_own_canvas(world, player);
    const entity shown = zox_valid(canvas) ? zox_get_child_by_id(world, canvas, zox_id(SwarmTimer)) : 0;
    if (state == zox_player_state_play_begin && zox_valid(canvas) && !zox_valid(shown)) {
        const entity e = spawn_label(world, prefab_label2t, canvas, (int2) { 0, -8 * ui_scale }, float2_top, byte2_single(4 * ui_scale), "",
            10 * ui_scale, zox_alignment_top, 1, color_clear, color_clear, color_white, (color) { 20, 20, 28, 255 });
        zox_set_unique_name(e, "swarm_timer");
        zox_add(e, SwarmTimer);
    } else if ((state == zox_player_state_pause_begin || state == zox_player_state_the_end) && zox_valid(shown)) {
        zox_delete(shown);
    }
}

static void swarm_time_text(char* text, size_t size, double seconds) {
    const int whole = (int) fmax(0, seconds);
    snprintf(text, size, "%i:%02i", whole / 60, whole % 60);
}

void swarm_timer_system(iter* it) {
    zox_sys_on_begin();
    zox_sys_world();
    const entity swarm = local_swarm(world);
    for (int i = 0; swarm && i < it->count; i++) {
        char text[16];
        const double left = swarm_seconds - zox_getv(swarm, ClockTime);
        swarm_time_text(text, sizeof(text), left > 0 ? ceil(left) : -left);
        if (set_entity_text(world, it->entities[i], text) && left <= 0) {
            set_entity_text_fill(world, it->entities[i], (color) { 255, 84, 72, 255 });
        }
    }
    zox_sys_on_end();
} zoxd_system(swarm_timer_system);
