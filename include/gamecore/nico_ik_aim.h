#ifndef GAMECORE_NICO_IK_AIM_H
#define GAMECORE_NICO_IK_AIM_H

typedef int s128 __attribute__((mode(TI)));

typedef union {
    s128 q;
    float f[4];
} Vec4;

typedef struct {
    Vec4 r[4];
} Mat;

typedef struct {
    char pad[0x20];
    Vec4 q;
    char pad30[8];
    int parent;
    int pad3C;
} Node;

typedef struct {
    int obj;
    Vec4 *q;
    char *base;
    Vec4 *cur;
    struct {
        int pad[2];
        Node *nodes;
    } *sk;
    int idx;
    unsigned int *h;
} IkTarget;

typedef struct {
    float pad0;
    float min;
    float max;
    char pad[0x1C];
} Limit;

void nico_IK_targetAiming(int base, IkTarget *ik, int arg2);
void nico_IK_setTargetQFromSkeletonRestWithLimit(IkTarget *ik, void *base, int open, float rate);

#endif /* GAMECORE_NICO_IK_AIM_H */
