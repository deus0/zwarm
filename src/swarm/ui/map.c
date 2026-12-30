// the map of the land in a player's corner (zox's maps), the chests on it that are in view of it
#define swarm_map_chest 3       // pixels

static void set_swarm_map(ecs* world) {
    minimap_zoom = 1;           // chunks each way
    minimap_alpha = 0.85f;
    zox_maps_flip_z = 0;        // seen from above already
    spawn_map_place_style(world, zox_id(SwarmChestMarker), (color) { 255, 208, 72, 255 }, (color) { 72, 40, 20, 255 }, texture_graph_fill);
}

void swarm_map_system(iter* it) {
    zox_sys_on_begin();
    map_place_markers(it, zox_id(SwarmChestMarker), swarm_map_chest, 0, swarm_chests_most, 1);
    zox_sys_on_end();
} zoxd_system(swarm_map_system);
