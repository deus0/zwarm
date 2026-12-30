// what the chest a player's by costs, over its character while it's played
static void player_state_swarm_chest(ecs* world, entity player, byte state) {
    const entity canvas = player_own_canvas(world, player);
    const entity shown = zox_valid(canvas) ? zox_get_child_by_id(world, canvas, zox_id(SwarmChestLabel)) : 0;
    if (state == zox_player_state_play_begin && zox_valid(canvas) && !zox_valid(shown)) {
        const entity e = spawn_label(world, prefab_label2t, canvas, (int2) { 0, 40 * ui_scale }, float2_half, byte2_single(4 * ui_scale), "",
            10 * ui_scale, zox_alignment_centre, 1, color_clear, color_clear, color_white, (color) { 20, 20, 28, 255 });
        zox_set_unique_name(e, "swarm_chest_label");
        zox_add(e, SwarmChestLabel);
        zox_link(world, e, PlayerLink, player);
    } else if ((state == zox_player_state_pause_begin || state == zox_player_state_the_end) && zox_valid(shown)) {
        zox_delete(shown);
    }
}

void swarm_chest_label_system(iter* it) {
    zox_sys_on_begin();
    zox_sys_world();
    const entity swarm = local_swarm(world);
    for (int i = 0; swarm && i < it->count; i++) {
        const entity player = zox_get_link(world, it->entities[i], PlayerLink), character = zox_valid(player) ? zox_get_link(world, player, CharacterLink) : 0;
        char text[48] = "";
        byte enough = 1;
        if (find_swarm_chest(world, character)) {
            const uint price = swarm_chest_cost(world, character), has = user_purse(world, character, zox_get_parent(world, swarm)).total;
            enough = has >= price;
            snprintf(text, sizeof(text), enough ? "E: %u coins" : "%u coins", price);
        }
        if (set_entity_text(world, it->entities[i], text)) {
            set_entity_text_fill(world, it->entities[i], enough ? color_white : (color) { 255, 84, 72, 255 });
        }
    }
    zox_sys_on_end();
} zoxd_system(swarm_chest_label_system);

// its key pressed: the chest a player's by is opened
void swarm_open_event(iter* it) {
    zox_sys_world();
    for (int i = 0; i < it->count; i++) {
        const entity player = get_input_action_player(world, it->entities[i]), character = zox_valid(player) ? player2_plays(world, player) : 0;
        const entity chest = character ? find_swarm_chest(world, character) : 0;
        if (chest) {
            const float2 at = zox_getv(chest, Position2);
            if (open_swarm_chest(world, character, chest)) {
                spawn_swarm_puff(world, local_swarm(world), at, swarm_chest_size * zwarm_tile_scale, (color) { 255, 214, 84, 255 });
            }
        }
    }
}

static void spawn_swarm_actions(ecs* world) {
    add_input_action(world, zox_id(ActionOpen), 1, 0);
    bind_key(world, zox_id(MapGameplay), zox_id(ActionOpen), zox_key_e);      // X is the editor's
    bind_button(world, zox_id(MapGameplay), zox_id(ActionOpen), zox_btn_a);
}
