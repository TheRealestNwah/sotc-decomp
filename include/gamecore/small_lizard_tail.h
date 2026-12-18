#ifndef GAMECORE_SMALL_LIZARD_TAIL_H
#define GAMECORE_SMALL_LIZARD_TAIL_H

typedef int s128 __attribute__((mode(TI)));

typedef union { s128 q; float f[4]; int i[4]; } Vec4;

typedef struct {
    char pad0[4];
    int ctrl;
} ScriptCtrlDef;

typedef struct {
    char pad0[0x20];
    int owner;
    int old;
    int state;
    int flag;
    s128 value;
} PartState;

void lizard_berry(void);
void nico_SmallLizardTailStart(void);

#endif /* GAMECORE_SMALL_LIZARD_TAIL_H */
