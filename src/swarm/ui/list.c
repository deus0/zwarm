#define swarm_list_most 16

// a list on a canvas, its rows into rows if given, a menu of a kind (id): a MenuPaused is taken for the pause menu (get_pause_menu)
static entity spawn_menu_swarm_list(ecs* world, entity canvas, entity id, const char* name, const char* header, SpawnListElement* elements, int count,
    void (*on_close)(ecs*, ClickEventData), entity* rows) {
    const byte font_size = zox_huds_element_font_size * ui_scale;
    const entity e = spawn_window_list_on(world, prefab_window, canvas, header, font_size, font_size, (ClickEvent) { on_close }, 1, 0, 0,
        zox_huds_window_alignment, zox_huds_window_anchor, byte2_single(zox_huds_list_padding * ui_scale), rows, elements, count, count).x;
    zox_set_unique_name(e, name);
    zox_add_id(e, id);
    zox_add(e, PreInitialize);
    return e;
}
