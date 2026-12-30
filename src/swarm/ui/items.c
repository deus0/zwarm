// an empty slot's frame, its theme's dark (a frame with an item in it has its own)
static void spawn_swarm_style_picks(ecs* world) {
    spawn_style_pick(world, zox_id(Frame), zox_id(FillColor), zox_id(ColorNeutral), zox_id(ColorDark), zox_id(ColorMuted), 110);
    spawn_style_pick(world, zox_id(Frame), zox_id(OutlineColor), zox_id(ColorNeutral), zox_id(ColorMid), zox_id(ColorMuted), 80);
}

// the items a player carries, bottom middle while it plays
static void player_state_swarm_items(ecs* world, entity player, byte state) {
    const entity canvas = player_own_canvas(world, player), character = zox_get_link(world, player, CharacterLink);
    const entity shown = zox_valid(canvas) ? ui_open_child_by_id(world, canvas, zox_id(SwarmItems)) : 0;
    const entity carried = zox_valid(character) ? zox_get_child_by_id(world, character, zox_id(Inventory)) : 0;
    if (state == zox_player_state_play_begin && zox_valid(canvas) && zox_valid(carried) && !zox_valid(shown)) {
        const entity e = spawn_datagrid_slots(world, prefab_window, prefab_frame, prefab_icon, prefab_label2, 5 * ui_scale, canvas, character,
            carried, (byte2) { swarm_carries, 1 }, "", fill_color_frame_action, outline_color_frame_action, (float2) { 0.5f, 0 },
            (int2) { 0, default_frame_size / 8 * ui_scale }, zox_id(ItemFrame), 0, 0, (ClickEvent) { NULL });
        zox_add(e, SwarmItems);
    } else if ((state == zox_player_state_pause_begin || state == zox_player_state_the_end) && zox_valid(shown)) {
        zox_delete(shown);
    }
}
