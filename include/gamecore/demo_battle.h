#ifndef GAMECORE_DEMO_BATTLE_H
#define GAMECORE_DEMO_BATTLE_H

typedef struct { int a; int b; unsigned int h; } DemoEnt;

int IsGeoColStatus(void *g, int mask, int value);
void demo_battle(void);

#endif /* GAMECORE_DEMO_BATTLE_H */
