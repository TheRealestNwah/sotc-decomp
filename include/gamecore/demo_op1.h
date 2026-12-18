#ifndef GAMECORE_DEMO_OP1_H
#define GAMECORE_DEMO_OP1_H

typedef struct { int i0; int i4; int obj; } GObj;

typedef struct { int h; int del; int obj; } Arg;

typedef struct { char pad0[0x1204]; int i1204; } SChara;

typedef struct { char pad0[0x48]; int disp; } Lay;

typedef struct { int frame; int vol; int seq; } SeqEnt;

void demo_op1_setHorseBridle(void);
void demo_op2(void);

#endif /* GAMECORE_DEMO_OP1_H */
