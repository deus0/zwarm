// the main menu (huds' spawn_main_menu): a run left goes on (its newest), a new one is set up on its own screen (run.c)
static void button_event_run_continue(ecs* world, ClickEventData event) {
    main_menu_leave(world, event);
    autostart_continue(world, event.clicker);
}

static entity spawn_menu_swarm_main(ecs* world, entity player, const char* header) {
    const entity canvas = zox_get_link(world, player, CanvasLink);
    if (!zox_valid(canvas)) {
        return 0;
    }
    SpawnListElement elements[6];
    entity rows[6] = { 0 };
    int count = 0;
    if (has_save_game_directory(game_name)) {
        elements[count++] = (SpawnListElement) { .text = "Continue Run", .on_click = { &button_event_run_continue } };
    }
    elements[count++] = (SpawnListElement) { .text = "New Run", .on_click = { &button_event_menu_run } };
    elements[count++] = (SpawnListElement) { .text = "Shop", .on_click = { &button_event_menu_shop } };
    elements[count++] = (SpawnListElement) { .text = "Achievements", .on_click = { &button_event_menu_achievements } };
    elements[count++] = (SpawnListElement) { .text = "Options", .on_click = { &button_event_menu_options } };
#if !defined(zox_android) && !defined(zox_web)
    elements[count++] = (SpawnListElement) { .text = "Quit", .on_click = { &button_event_exit_app } };
#endif
    char name[32];
    const entity e = spawn_menu_swarm_list(world, canvas, zox_id(MenuMain), "main_menu", name_text(header, name, sizeof(name)), elements, count, NULL, rows);
    zox_add(rows[int_min(main_menu_left_by, count - 1)], NavigationStart);
    return e;
}
