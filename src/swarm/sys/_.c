#include "wave.c"
#include "fire.c"

static void zox_systems_swarm(ecs* world) {
    zox_system_1(
        swarm_over_system,
        zoxp_spawn,
        [none] zoxgame.Swarm
    );
    zox_system_1(
        swarm_timer_system,
        zoxp_spawn,
        [none] zoxgame.SwarmTimer
    );
    zox_system_1(
        swarm_chest_label_system,
        zoxp_spawn,
        [none] zoxgame.SwarmChestLabel
    );
    zox_filter(chests, [in] blocks.BlockPosition2, [none] zoxgame.SwarmChest);
    zox_system_ctx_1(
        swarm_map_system,
        zoxp_spawn,
        chests,
        [in] layouts.LayoutSize,
        [in] rendering.TextureSize,
        [none] maps.MapView
    );
    zox_system_1(
        swarm_wave_system,
        zoxp_spawn,
        [in] timing.TimerState,
        [in] timing.ClockTime,
        [out] timing.ClockScale,
        [out] core.Count,
        [none] zoxgame.Swarm
    );
    zox_system(
        swarm_aim_system,
        zoxp_update,
        [in] transforms2.Position2,
        [out] core.Target,
        [none] controllers2.PlayerCharacter2
    );
    zox_system(
        swarm_fire_system,
        zoxp_contacts,
        [out] timers.ActivateBegin,
        [none] skills.Skill
    );
}
