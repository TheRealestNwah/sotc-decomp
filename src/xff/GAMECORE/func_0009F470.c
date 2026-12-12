extern char gcGlobalVar[];
extern void *isysGetThisSubThread(void);
extern int AI_CheckDamage_Impact(void *, void *);
extern int AI_CheckNearArrow(int, int, float *);
extern int getSelectWeapon(void);
typedef struct {
    unsigned char *obj;
} SysGroup;

extern SysGroup *isysGroupForFirst(void *, int);
extern SysGroup *isysGroupForNext(SysGroup *, int);
extern void isysGroupForExit(void *, int);
extern char *GetScriptCharacterClass(unsigned char *);
extern int AI_CheckSightOn(int, float);


static inline int sightCheck(char *o)
{
    int w, found;
    unsigned char *ent;
    SysGroup *e;

    w = getSelectWeapon();
    if (w < 8)
        if (w >= 4) {
            found = 0;
            ent = 0;
            e = isysGroupForFirst(gcGlobalVar + 0x2BC, 0);
            while (e) {
                char *c, *t;
                ent = e->obj;
                c = GetScriptCharacterClass(ent);
                t = *(char **)(c + 0x1200);
                if (t != 0 && *(int *)t == 1 && *(int *)(t + 8) == *(int *)(o + 8) && *(int *)(t + 4) == *(int *)(o + 4)
                    && *(int *)(t + 0x26C) != 0x12 && *(int *)(t + 0x260) == 0x1C
                    && AI_CheckSightOn((int)ent, *(float *)(o + 0x7C0)) != 0) {
                    found = 1;
                    break;
                }
                e = isysGroupForNext(e, 0);
            }
            if (ent != 0)
                isysGroupForExit(ent, 0);
            if (found)
                return 1;
            __asm__ volatile("");
            return 0;
        }
    return 0;
}

/* Includes the epilogue split out at func_0009F6B0. */
static int func_0009F470(char *o)
{
    char buf[16] __attribute__((aligned(16)));
    char *pos;
    float f1, dist;
    register int sight_result asm("$2");

    if (*(int *)(o + 0x288) != 0)
        return 1;
    if (*(int *)(o + 0x38) == 0)
        goto tail;
    pos = o + 0x470;
    f1 = *(float *)(o + 0x324);
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(dist) : "r"(pos), "r"(o + 0x50) : "$2");
    if (50.0f < f1) {
        if (dist < 20.0f)
            return 1;
    }
    if (2.0f < f1) {
        if (dist < 4.0f)
            return 1;
    }
    if (f1 <= 2.0f) {
        if (dist < 3.0f)
            return 1;
    }
    {
        void *thr = isysGetThisSubThread();
        void *a1 = pos;
        int hit;
        if (*(int *)(o + 0x7C4) == 0 && AI_CheckDamage_Impact(0, thr) != 0)
            hit = 1;
        else
            hit = AI_CheckNearArrow((int)buf, (int)a1, (float *)(o + 0x7C8));
        if (hit)
            return 1;
    }
    /* Keep the inlined 0/1 result materialized for the second test. */
    sight_result = sightCheck(o);
    __asm__("" : "+r"(sight_result));
    if (sight_result == 0)
        goto zero;
    return 1;
tail:
    if (*(int *)(*(char **)(o + 0x2C) + 0x288))
        return 1;
zero:
    __asm__ volatile("");
    return 0;
}
