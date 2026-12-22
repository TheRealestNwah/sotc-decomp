#ifndef MANAGER_ROOTFITTING_H
#define MANAGER_ROOTFITTING_H

#include "common.h"

/* MANAGER root and foot fitting (src/xff/MANAGER/rootfitting.c). */

typedef union {
    s128 q;
    float f[4];
} Vec4;

void charrootdyn_debugDispParentGeometryStatus(char *c);
int getIkExpressionSwBool(void);
void *getRootFittingEnableFlag(void);
void *getRootFittingMode(void);
void *getIkExpressionSw(void);
void GetCharacterClassOptionNodeBasePos(Vec4 *out, void *motion, Vec4 *pos, Vec4 *quat, char *cls,
                                        int node);
void resetExpressionLocalHeightDiff(char *c);
void CalcRootFitting(void *object, void *arg1, void *arg2, float arg3, float arg4);

#endif /* MANAGER_ROOTFITTING_H */
