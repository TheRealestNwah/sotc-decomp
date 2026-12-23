/* The lights picked for one lit object. */
#include "vu0.h"
#include "manager/globallight.h"

/* The next free work light, or 0 when all three are taken. */
WorkLight *GetNextWorkLightClass(GlobalLightContext *gl)
{
    WorkLight *next = 0;
    int n = gl->workNum;

    if (n < 3) {
        next = &gl->work[n];
        gl->activeWork[n] = next;
        gl->workNum += 1;
    }
    return next;
}

WorkLight *GetImpactWorstWorkLightClass(GlobalLightContext *gl)
{
    int n = gl->workNum;
    WorkLight *worst = gl->activeWork[0];
    int i;

    for (i = 1; i < n; i++) {
        if (gl->activeWork[i]->impact < worst->impact)
            worst = gl->activeWork[i];
    }
    return worst;
}

void GetDirColorFromWorkLight(s128 *dir, void *color, WorkLight *light)
{
    *dir = light->dir.q;
    vu0_scale3(color, &light->color, 1.0f / 255.0f);
}
