#ifndef GAMECORE_DEMO_END_H
#define GAMECORE_DEMO_END_H

#include "script_ctrl_def.h"

typedef struct { int frame; int vol; int seq; } SeqEnt;

typedef struct { int i0; int i4; int trig; } Pad;

void demo_PlayerDeathEffectEnd(void);
void demo_end2(void);
void demo_end3(void);

#endif /* GAMECORE_DEMO_END_H */
