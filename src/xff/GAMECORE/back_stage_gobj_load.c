#include "gamecore/back_stage_gobj_load.h"

extern BackStageSlot B_00183B58;
extern BackStageSlot B_00183B7C;
extern BackStageSavedPose B_00183BA0;
extern char *bossStatGetActiveBoss(void);
extern int *DldSysUndefSymbol;

static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    if (t != 0 && t != DldSysUndefSymbol)
        return (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3];
    return 0;
}

int backStageGobjLoad(BackStageLayout *dst, BackStageObject *obj, BackStageLayout *src)
{
    char *resource;
    int type;
    BackStageSavedPose *rec;
    BackStagePose *pose;
    int restored;

    resource = dldResolve(&obj->resource);
    type = 0;
    /* Constrain the resolved pointer briefly so dst stays in $s0
     * without rescheduling the alignment check for the record copy. */
    {
        register char *resolved __asm__("$18") = resource;
        __asm__("" : "+r"(resolved));
        resource = resolved;
    }
    if (resource != 0) {
        int kind = *(int *)(resource + 4);
        if (kind == 0x303) {
            register char *boss __asm__("$17") = dldResolve((unsigned int *)resource);
            if (boss != bossStatGetActiveBoss()) {
                type = 0;
                goto copyLayout;
            }
            kind = *(int *)(resource + 4);
        }
        type = kind;
    }
copyLayout:
    *dst = *src;
    switch (type) {
    default:
        return 0;
    case 0x103:
        rec = B_00183B58.pose.id != -1 ? &B_00183B58.pose : 0;
        break;
    case 0x203: {
        BackStageSavedPose *cp = B_00183B7C.pose.id != -1 ? &B_00183B7C.pose : 0;
        /* Keep the case tails separate while leaving the move in the delay slot. */
        __asm__ volatile("");
        rec = cp;
        break;
    }
    case 0x303:
        rec = B_00183BA0.id == obj->id ? &B_00183BA0 : 0;
        break;
    }
    if (rec != 0) {
        restored = 1;
        /* Keep the pose address calculation with the first load. */
        do {
            pose = &rec->transform;
            dst->position[0] = pose->position[0];
        } while (0);
        dst->position[1] = pose->position[1];
        dst->position[2] = pose->position[2];
        dst->euler[0] = pose->euler[0];
        dst->euler[1] = pose->euler[1];
        dst->euler[2] = pose->euler[2];
    } else {
        restored = 0;
    }
    return restored;
}
