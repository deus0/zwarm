# Todo

## Audit the tests

- [ ] Go through every test in `src/tst/`: a game mostly holds data and needs few tests of its own
    - one that checks what the engine does belongs in the zox module that owns it (characters2, npcs2, combat, stats), or is there
      already: take it out of here
    - what stays checks zwarm's design decisions (what a wave is made of, where it comes from, what ends a run), not engine assertions
    - each gives the same answer every run: a fixed seed and fixed frame steps, no real clock. A flaky one is redone, not loosened
- [ ] `zwarm_swarm` is off (manual) since 2026-12-31: it checks a wave's pace 1.9 seconds after it came, on the real clock, and an npc2
  takes 2 to get to its full speed (`npc2_wakes`), so a slow machine fails it (0.799 of 0.8)
    - its pace: zox's `npc2_drives` has that. Its keeping apart: `character2_crowd_system` has no test in zox yet
    - its design, i.e. each kind coming on open ground from the ring: redone here, small
