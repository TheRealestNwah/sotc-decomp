/* The lights picked for one lit object. */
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
    __asm__ __volatile__(".set noreorder\n"
                         "lqc2 vf5, 0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0(%0)\n"
                         ".set reorder\n"
                         :
                         : "r"(color), "r"(&light->color), "r"(1.0f / 255.0f)
                         : "memory");
}
