#include "object_class.h"
#include "gamecore/back_stage_gobj_load.h"

extern BackStageSlot B_00183B58;
extern BackStageSlot B_00183B7C;
extern BackStageSavedPose B_00183BA0;
extern char *bossStatGetActiveBoss(void);
extern int *DldSysUndefSymbol;

typedef struct {
    int v[0x93];
} CheckPoint;
extern ObjLayout *GetLayoutClass(void *);
extern void GetEulerYXZFromQuaternion(float *, void *);
typedef union {
    float *p;
    int i;
} PU;
extern int _gameFlagChk(int);

static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    if (t != 0 && t != DldSysUndefSymbol)
        return (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3];
    return 0;
}

/* Fills a checkpoint record: the object's id, its position and its rotation in degrees. */
static inline void saveCp(float *cp, unsigned char *o, float *eul)
{
    ObjLayout *lc;
    float e0, e1, e2, m0, m1, m2;
    __asm__("" : "+r"(cp));
    *(int *)cp++ = *(unsigned short *)(o + 0xE);
    lc = GetLayoutClass(*(void **)(o + 8));
    GetEulerYXZFromQuaternion(eul, lc->worldQuat);
    e1 = eul[1]; e0 = eul[0]; e2 = eul[2];
    cp[0] = -((PU *)((char *)lc + 0x134))->p[0];
    cp[1] = ((PU *)((char *)lc + 0x134))->p[1];
    cp[2] = -((PU *)((char *)lc + 0x134))->p[2];
    m0 = e0 * 57.29578f; m2 = e2 * 57.29578f; m1 = -(e1 * 57.29578f);
    cp[3] = m0; cp[4] = m1; cp[5] = m2;
}

/* Saves the object's placement in the checkpoint record of its kind. */
void backStageGobjSave(unsigned char *o)
{
    float eul[4];
    char *s1;
    int t;

    if (o == 0)
        return;
    s1 = dldResolve((unsigned int *)(o + 0x10));
    t = 0;
    if (s1 != 0) {
        t = *(int *)(s1 + 4);
        if (t == 0x303) {
            t = dldResolve((unsigned int *)s1) == bossStatGetActiveBoss() ? *(int *)(s1 + 4) : 0;
        }
    }
    switch (t) {
    case 0x103:
        saveCp((float *)&B_00183B58, o, eul);
        break;
    case 0x203:
        saveCp((float *)&B_00183B7C, o, eul);
        break;
    case 0x303:
        saveCp((float *)&B_00183BA0, o, eul);
        break;
    }
}

/* The same with a given position and rotation; the boss record is left alone. */
void backStageGobjSaveWithPos(unsigned char *o0, float *pos0, float *rot)
{
    register unsigned char *o __asm__("$19") = o0;
    register float *pos __asm__("$18") = pos0;
    char *s1;
    int t;
    int *cp;

    if (o == 0)
        return;
    s1 = dldResolve((unsigned int *)(o + 0x10));
    t = 0;
    if (s1 != 0) {
        t = *(int *)(s1 + 4);
        if (t == 0x303) {
            t = dldResolve((unsigned int *)s1) == bossStatGetActiveBoss() ? *(int *)(s1 + 4) : 0;
        }
    }
    switch (t) {
    case 0x103:
        cp = (int *)&B_00183B58;
        *cp++ = *(unsigned short *)(o + 0xE);
        break;
    case 0x203:
        cp = (int *)&B_00183B7C;
        *cp++ = *(unsigned short *)(o + 0xE);
        break;
    case 0x303:
    default:
        return;
    }
    ((float *)cp)[0] = -pos[0];
    ((float *)cp)[1] = pos[1];
    ((float *)cp)[2] = -pos[2];
    ((float *)cp)[3] = rot[0];
    ((float *)cp)[4] = rot[1];
    ((float *)cp)[5] = rot[2];
}

/* Whether the checkpoint record of the object's kind is filled; the boss record must name this object. */
int backStageGobjCheckEntry(unsigned char *o, int flag)
{
    char *s1;
    int t;

    s1 = dldResolve((unsigned int *)(o + 0x10));
    t = 0;
    if (s1 != 0) {
        t = *(int *)(s1 + 4);
        if (t == 0x303) {
            t = dldResolve((unsigned int *)s1) == bossStatGetActiveBoss() ? *(int *)(s1 + 4) : 0;
        }
    }
    switch (t) {
    case 0x103:
        return *(int *)&B_00183B58 != -1;
    case 0x203:
        {
            int *p = (int *)&B_00183B7C;
            if (*p != -1) {
                int k = -0x24;

                __asm__ volatile("" ::: "memory");
                return (((int)p - 0x24) ^ k) != 0;
            }
        }
        return 0;
    case 0x303:
        if (flag == 0)
            return 0;
        {
            int *p = (int *)&B_00183BA0;
            if (*p == *(unsigned short *)(o + 0xE))
                return (((int)p - 0x48) ^ -0x48) != 0;
        }
        return 0;
    default:
        return 0;
    }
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

static inline char *dldResolveSeg(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;

    return (t != 0 && t != (char *)DldSysUndefSymbol)
        ? *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC)
        : 0;
}

/* Returns 0 when the segment's game flag says it must not be loaded. */
int backStageCheckLoadSeg(unsigned int *h)
{
    int f = *(int *)(dldResolveSeg(h) + 0xC);

    if (f == 0)
        return 1;
    return !_gameFlagChk(f);
}

/* Copies the checkpoint records out to the caller's buffer. */
void backStageCheckPointSave(CheckPoint *dst)
{
    *dst = *(CheckPoint *)&B_00183B58;
}

/* Restores the checkpoint records from the caller's buffer. */
void backStageCheckPointLoad(CheckPoint *src)
{
    *(CheckPoint *)&B_00183B58 = *src;
}

/* Returns the boss checkpoint record. */
void *backStageGetBossSaveArea(void)
{
    return &B_00183BA0;
}

/* Marks the three checkpoint records empty. */
void backStageInit(void)
{
    ((int *)&B_00183B58)[0] = -1;
    ((int *)&B_00183B58)[0x24 / 4] = -1;
    ((int *)&B_00183B58)[0x48 / 4] = -1;
}
