// the realm's coins, the basest first: each worth coin_step of the one before it (zox's coin_worth), its picture its own
//  (res/graphs/textures/<name>.graph)
static const struct { const char* name; byte chance; } swarm_coins[] = {     // in a hundred coins dropped
    { "coin", 100 },
    { "silver", 15 },
    { "gold", 2 }
};
#define swarm_coins_count ((int) (sizeof(swarm_coins) / sizeof(*swarm_coins)))
