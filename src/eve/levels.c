// where a run is: its land is by its realm's seed, that says which level it is too (its last digits), so a resumed run's is the same
typedef struct {
    const char* name;
    const char* about;
    int half;           // tiles each way from its middle
    float rough;        // of the land's ups and downs: lakes and rocks
    byte chests;        // swarm_chests_most at most
} zwarm_level;

static const zwarm_level zwarm_levels[] = {
    { "meadow", "wide open, lakes and rocks", 64, 1, 24 },
    { "pit", "40 tiles, walls all round", 20, 0.55f, 5 }
};
#define zwarm_levels_count ((int) (sizeof(zwarm_levels) / sizeof(*zwarm_levels)))
#define zwarm_level_seeds 4096      // a level each, those with none the first

static const zwarm_level* find_zwarm_level(lint seed) {
    const uint i = (uint) seed % zwarm_level_seeds;
    return &zwarm_levels[i < zwarm_levels_count ? i : 0];
}

// a seed like it, of a level
static lint seed_zwarm_level(lint seed, byte level) {
    const uint any = (uint) seed_of(seed, "level", level);
    return any - any % zwarm_level_seeds + level;
}

// chunks each way from a level's middle
static int zwarm_chunks(lint seed) {
    return (find_zwarm_level(seed)->half + chunk2_length - 1) / chunk2_length;
}
