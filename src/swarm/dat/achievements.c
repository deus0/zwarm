// what a player's best runs have done: how many of a best (its setting) it takes
typedef enum { swarm_best_kills, swarm_best_seconds, swarm_best_level, swarm_bests_count } swarm_best;

static const struct { const char* name; const char* about; byte best; float amount; } swarm_achievements[] = {
    { "First blood", "10 kills in a run", swarm_best_kills, 10 },
    { "Slayer", "250 kills in a run", swarm_best_kills, 250 },
    { "Reaper", "1000 kills in a run", swarm_best_kills, 1000 },
    { "Survivor", "last 5 minutes", swarm_best_seconds, 300 },
    { "Past the timer", "last 10 minutes", swarm_best_seconds, swarm_seconds },
    { "Veteran", "level 10 in a run", swarm_best_level, 10 }
};
#define swarm_achievements_count ((int) (sizeof(swarm_achievements) / sizeof(*swarm_achievements)))
