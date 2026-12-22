#ifndef GAMECORE_TAIL_IK_H
#define GAMECORE_TAIL_IK_H

#include "common.h"

/* GAMECORE tail IK nodes (src/xff/GAMECORE/tail_ik.c). */

typedef union { s128 q; float f[4]; int i[4]; } Vec4;

typedef struct {
    int chara;
    Vec4 *unk4;
    Vec4 (*unk8)[4];
    Vec4 *unkC;
    int unk10;
    int unk14;
    unsigned int *unk18;
    char pad1C[0xB4 - 0x1C];
    int unkB4;
    int unkB8;
} TailCtrl;

void nico_calcTailGenealogicalNodeHead(TailCtrl *a);
void nico_calcTailGenealogicalNodeNext(TailCtrl *a);
int getSizeTailIKWork(void);
void initTailIKWork(int a, int b, char *p);
void nico_calcTailGenealogicalNodeTail(int *obj);

#endif /* GAMECORE_TAIL_IK_H */
