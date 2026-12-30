// a run is over: how it went and what it got, all over the screen, its button leaves for the main menu
static entity spawn_menu_swarm_over(ecs* world, entity canvas, entity swarm) {
    const entity character = zox_get_link(world, zox_players[0], CharacterLink);
    const double seconds = zox_getv(swarm, ClockTime);
    int kills = 0, level = 0, coins = 0;
    if (zox_valid(character)) {
        kills = zox_getv(zox_get_child_by_id(world, character, zox_id(StatKills)), StatValue);
        level = zox_getv(zox_get_child_by_id(world, character, zox_id(StatSoul)), StatValue);
        coins = count_swarm_coins(world, character);
    }
    const entity3 e = spawn_swarm_screen(world, canvas, zox_id(MenuPaused), "menu_swarm_over", seconds >= swarm_seconds ? "You lasted" : "You fell",
        &button_event_end_game);
    char line[32], time[16];
    spawn_swarm_portrait(world, e.z, -160, 40, 96, get_swarm_class(world, character)->name, 0);
    snprintf(line, sizeof(line), "%i", kills);
    spawn_swarm_text(world, e.z, 40, 96, 8, "Kills", swarm_faded);
    spawn_swarm_text(world, e.z, 40, 76, 20, line, (color) { 248, 200, 88, 255 });
    swarm_time_text(time, sizeof(time), seconds);
    const char* names[] = { "Time", "Level", "Coins" };
    for (int i = 0; i < 3; i++) {
        const int x = -30 + i * 70, numbers[] = { 0, level, coins };
        const entity panel = spawn_swarm_panel(world, e.z, x, 32, (int2) { 64, 36 }, (color) { 48, 40, 72, 255 }, (color) { 92, 80, 128, 255 });
        snprintf(line, sizeof(line), "%i", numbers[i]);
        spawn_swarm_text(world, panel, 0, 6, 10, !i ? time : line, swarm_paper);
        spawn_swarm_text(world, panel, 0, -10, 6, names[i], swarm_faded);
    }
    spawn_swarm_text(world, e.z, 40, -6, 8, "Items", swarm_faded);
    int count = 0;
    zox_each_child(world, zox_valid(character) ? zox_get_child_by_id(world, character, zox_id(Inventory)) : 0, zox_id(Slot), slot) {
        const entity item = zox_get_link(world, slot, DataLink);
        if (count < swarm_carries && zox_valid(item)) {
            const entity panel = spawn_swarm_panel(world, e.z, -86 + count % swarm_carries * 36, -34, int2_single(32), (color) { 48, 40, 72, 255 }, (color) { 92, 80, 128, 255 });
            spawn_swarm_image(world, panel, 0, 3, 22, zox_get_link(world, item, TextureLink));
            snprintf(line, sizeof(line), "%i", zox_getv(item, Quantity));
            spawn_swarm_text(world, panel, 9, -10, 5, line, swarm_paper);
            count++;
        }
    }
    if (!count) {
        spawn_swarm_text(world, e.z, 40, -34, 6, "none", swarm_faded);
    }
    zox_add(spawn_swarm_button(world, e.z, 0, -90, (int2) { 168, 30 }, "Main Menu", (color) { 44, 112, 60, 255 }, &button_event_end_game), NavigationStart);
    return e.x;
}

// what a paused game shows (huds' spawn_pause_menu)
static entity spawn_menu_swarm(ecs* world, entity canvas) {
    const entity swarm = local_swarm(world);
    if (swarm && zox_has(swarm, SwarmOver)) {
        return spawn_menu_swarm_over(world, canvas, swarm);
    }
    const entity chooser = get_swarm_chooser(world);
    return chooser ? spawn_menu_swarm_level(world, canvas, chooser) : spawn_menu_paused(world, canvas);
}

// a run that's over, or with a gift to pick, stays paused, its screen up, till it's left or picked
void swarm_over_system(iter* it) {
    zox_sys_on_begin();
    zox_sys_world();
    for (int i = 0; i < it->count; i++) {
        zox_sys_e();
        if ((zox_has(e, SwarmOver) || get_swarm_chooser(world)) && zox_valid(local_game) &&
            zox_getv(local_game, GameState) == zox_game_state_playing) {
            zox_setv(local_game, GameStateTarget, zox_game_state_paused);
        }
    }
    zox_sys_on_end();
} zoxd_system(swarm_over_system);
