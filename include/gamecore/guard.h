#ifndef GAMECORE_GUARD_H
#define GAMECORE_GUARD_H

typedef float Vec4[4] __attribute__((aligned(16)));

typedef unsigned int u_long128 __attribute__((mode(TI)));

typedef union {
    u_long128 q;
    Vec4 f;
} VecQ;

void guardMainCommon(void *obj, int *flag, void *path, void *hc, char *ctrl, float yaw, float scale);
void nico_guardAStart(void);
void nico_guardBStart(void);
void nico_guardDStart(void);
void SCRGuardArrowShoot(void *character);

#endif /* GAMECORE_GUARD_H */
