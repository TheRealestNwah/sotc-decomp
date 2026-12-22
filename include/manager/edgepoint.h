#ifndef MANAGER_EDGEPOINT_H
#define MANAGER_EDGEPOINT_H

#include "common.h"

/* MANAGER edge root dynamics (src/xff/MANAGER/edgepoint.c). */

/* A charrootdyn_slidecollision result. */
typedef struct {
    s128 q0;
    s128 q10;
    s128 q20;
    s128 q30;
    s128 q40;
    char pad50[0x30];
    int x80;
    int pad84[3];
} SlideResult;

void SetCharacterObjForceNoExpressionInterp(void *actor);
void edgepoint(void *id, float *vel, float t, float unused, float dt);
int charrootdyn_edgepointstab(void *q, s128 *plane, void *a2, void *a3, char *obj, float f0, float f1, float f2,
                              int t1, int t2, int useEdge, int exchange, int a9);
void motrootdyn_startedgepoint_from_pendulum_with_edge(void *self, char *p);
void motrootdyn_setupedgepoint(char *m);
void motrootdyn_startedgepoint(void *self, char *p);

/* src/xff/MANAGER/edgexz.c */
void edgexz(void *id, s128 *vel, float *yaw, float t, float s, float dt);

#endif /* MANAGER_EDGEPOINT_H */
