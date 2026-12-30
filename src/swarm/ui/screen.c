// a screen of a game's own, all over its canvas: a header, and what's put on its body by places from its middle. All in pixels of a screen
//  swarm_screen across and up, as large as fits
#define swarm_ink ((color) { 16, 12, 24, 255 })
#define swarm_paper ((color) { 240, 236, 224, 255 })
#define swarm_faded ((color) { 168, 160, 188, 255 })

static const int2 swarm_screen = { 472, 272 };

static float swarm_scale(ecs* world) {
    const entity canvas = zox_get_link(world, zox_players[0], CanvasLink);
    const int2 size = zox_valid(canvas) ? zox_getv(canvas, LayoutSize) : swarm_screen;
    return float_min(size.x / (float) swarm_screen.x, size.y / (float) swarm_screen.y);
}

// returns the window, its header and its body
static entity3 spawn_swarm_screen(ecs* world, entity canvas, entity id, const char* name, const char* header, void (*on_close)(ecs*, ClickEventData)) {
    const int2 size = zox_getv(canvas, LayoutSize);
    const byte font_size = 14 * ui_scale;
    const byte2 padding = { 10 * ui_scale, 4 * ui_scale };
    const entity3 e = spawn_window(world, prefab_window, prefab_body, header, canvas, int2_zero, (int2) { size.x, size.y - font_size - padding.y * 2 },
        float2_half, font_size, padding, on_close);
    zox_set_unique_name(e.x, name);
    zox_add_id(e.x, id);
    zox_add(e.x, PreInitialize);
    zox_setv(e.z, FillColor, ((color) { 30, 24, 46, 255 }));
    return e;
}

static entity spawn_swarm_text(ecs* world, entity parent, int x, int y, byte font_size, const char* text, color fill) {
    return spawn_text(world, prefab_text, parent, (int2) { x * swarm_scale(world), y * swarm_scale(world) }, float2_half, font_size * swarm_scale(world), zox_alignment_centre,
        byte2_single(0), text, fill, swarm_ink);
}

static entity spawn_swarm_panel(ecs* world, entity parent, int x, int y, int2 size, color fill, color edge) {
    const int2 scaled = { size.x * swarm_scale(world), size.y * swarm_scale(world) };
    return spawn_uic(world, prefab_element_frame, parent, float2_half, (int2) { x * swarm_scale(world), y * swarm_scale(world) }, scaled, scaled, fill, edge);
}

static entity spawn_swarm_button(ecs* world, entity parent, int x, int y, int2 size, const char* text, color fill, void (*on_click)(ecs*, ClickEventData)) {
    const entity e = spawn_button(world, prefab_button, parent, text, (int2) { x * swarm_scale(world), y * swarm_scale(world) }, (int2) { size.x * swarm_scale(world), size.y * swarm_scale(world) },
        float2_half, zox_alignment_centre, 8 * swarm_scale(world), byte2_single(0), fill, swarm_faded, swarm_paper, swarm_ink).x;
    zox_setv(e, ClickEvent, on_click);
    zox_setv(e, SelectedFillColor, ((color) { int_min(255, fill.r + 32), int_min(255, fill.g + 32), int_min(255, fill.b + 32), fill.a }));
    zox_setv(e, SelectedOutlineColor, swarm_paper);
    return e;
}

// a texture on a screen (an item's), it's still its owner's
static entity spawn_swarm_image(ecs* world, entity parent, int x, int y, int size, entity texture) {
    const int2 scaled = int2_single(size * swarm_scale(world));
    const entity e = spawn_ui(world, prefab_element, parent, float2_half, (int2) { x * swarm_scale(world), y * swarm_scale(world) }, scaled, scaled);
    if (zox_valid(texture)) {
        zox_link(world, e, MeshTextureLink, texture);
    }
    return e;
}

static void walk_swarm_portrait(ecs* world, entity e) {
    if (zox_valid(e)) {
        play_flow(world, e, "walk");
    }
}

static void rest_swarm_portrait(ecs* world, entity e) {
    if (zox_valid(e)) {
        play_flow(world, e, "idle");
    }
}

// a picture by its graph's name that moves: one that walks does on the spot
static entity spawn_swarm_portrait(ecs* world, entity parent, int x, int y, int size, const char* name, byte walks) {
    const entity graph = find_texture_graph(world, name), e = spawn_swarm_image(world, parent, x, y, size, 0);
    if (graph && zox_valid(local_game)) {
        zox_setv(e, FlipX, 0);          // drawn with its flow's frame (characters2' picture2_frame_event)
        add_flow_player(world, e, spawn_texture_group(world, local_game, graph, 0));
        zox_setv(e, FlowSpeed, 1);
        delay_event(world, walks ? &walk_swarm_portrait : &rest_swarm_portrait, e, 0.01);      // its group's flows are there by then
    }
    return e;
}

static void color_swarm_element(ecs* world, entity e, color fill, color edge) {
    zox_setv(e, FillColor, fill);
    zox_setv(e, ElementFillColor, fill);
    zox_setv(e, OutlineColor, edge);
    zox_setv(e, ElementOutlineColor, edge);
}
