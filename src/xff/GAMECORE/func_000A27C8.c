typedef struct {
    char pad[8];
    float v8;
} Lim;

static inline float distXYZ(char *a, char *b)
{
    float d;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vsqrt Q, vf7w\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
    return d;
}

/* Decides whether a creature is close enough, by its state, height and distance thresholds. */
static int func_0009EF98(char *c)
{
    float f0;
    float f4;
    int mode = *(int *)c;

    if (mode == 8) {
        if (*(float *)(c + 0x290) > 5.0f)
            return 1;
        if (*(float *)(c + 0x150) < 15.0f)
            return 1;
        if (!(*(float *)(c + 0x158) < (*(Lim **)(c + 0x20))->v8))
            goto zero;
        return 1;
    }
    if (mode == 6) {
        f0 = *(float *)(c + 0x58C);
        if (f0 > 0.0f)
            f0 = 0.0f;
        if (*(float *)(c + 0x218) < (*(Lim **)(c + 0x20))->v8 * (1.0f - f0))
            return 1;
        if (!(*(float *)(c + 0x2F0) < 0.5f))
            goto zero;
        return 1;
    }
    if (*(int *)(c + 0x580) != 0) {
        f4 = *(float *)(c + 0x1B0);
        if (f4 < 50.0f) {
            float d = distXYZ(c + 0x5B0, c + 0x590);
            float h = 0.5f;
            int v = (*(float *)(c + 0x5B4) - *(float *)(c + 0x594)) / d > h;

            if (v != 0)
                return 1;
        }
        if (*(float *)(c + 0x2E8) < 5.0f)
            return 1;
        if (*(float *)(c + 0x218) < (*(Lim **)(c + 0x20))->v8)
            return 1;
        if (*(float *)(c + 0x1B8) < 0.0f)
            return 1;
        if (f4 < 15.0f)
            return 1;
        if (!(*(float *)(c + 0x2F0) < 0.5f))
            goto zero;
        return 1;
    }
    if (*(float *)(c + 0x158) < (*(Lim **)(c + 0x20))->v8)
        return 1;
zero:
    return 0;
}

/* Decides whether a creature is out of reach, by its state, height and distance thresholds. */
/* The type 8/6 compare leaves through the tail's shared `return 0` (goto zero): a `return 0` of its own
 * gets its v0 = 0 hoisted above the branch. range218/scale588 are pinned for the multiply's registers. */
static inline float creatureDist(const float *a, const float *b)
{
    float d;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vsqrt Q, vf7w\n"
                         "vwaitq\n"
                         "cfc2 $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
    return d;
}

typedef struct {
    int type;
    char pad4[0x20 - 4];
    float *param;
    char pad24[0x158 - 0x24];
    float range158;
    char pad15C[0x1B0 - 0x15C];
    float f1B0;
    char pad1B4[4];
    float f1B8;
    char pad1BC[0x218 - 0x1BC];
    float range218;
    char pad21C[0x274 - 0x21C];
    int mode;
    char pad278[0x298 - 0x278];
    float f298;
    char pad29C[0x2E8 - 0x29C];
    float f2E8;
    char pad2EC[4];
    float f2F0;
    char pad2F4[0x580 - 0x2F4];
    int flag580;
    char pad584[4];
    float scale588;
    char pad58C[4];
    float posA[4] __attribute__((aligned(16)));
    char pad5A0[0x10];
    float posB[4] __attribute__((aligned(16)));
} Creature;

static int func_0009F170(Creature *c)
{
    float limit;
    float *p;
    float *q;

    if (c->type == 8) {
        if ((unsigned)(c->mode - 12) < 2) return 0;
        limit = c->range158;
        q = c->param;
        goto compare;
    }
    if (c->type == 6) {
        register float r __asm__("$f1") = c->range218;
        register float s __asm__("$f2") = c->scale588;
        limit = r * s;
        q = c->param;
    compare:
        if (q[1] < limit) return 1;
        goto zero;
    }
    if (c->flag580) {
        int steep;
        limit = c->range218;
        p = c->param;
        if (limit < p[1]) return 0;
        if (c->f1B8 < 0.0f) return 0;
        if (c->f1B0 < 15.0f) return 0;
        if (c->f298 < 3.0f) return 0;
        if (c->f2F0 < 0.5f) return 0;
        if (c->f2E8 < 5.0f) return 0;
        if (c->f1B0 < 50.0f) {
            steep = 0.5f < (c->posB[1] - c->posA[1]) / creatureDist(c->posB, c->posA);
            if (steep) return 0;
        }
        return 1;
    }
    limit = c->range158;
    p = c->param;
    if (p[1] < limit) return 1;
zero:
    return 0;
}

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

extern char *GetLayoutClass(void *);
extern int func_0009F6E8(char *, char *);
extern int func_0009F308(char *);
extern float func_000A1DD0(char *, char *, char *);

#define I(o) (*(int *)(w + (o)))
#define F(o) (*(float *)(w + (o)))

static inline float distSq(void *a, void *b)
{
    float d;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
    return d;
}

static inline int isAir(int st)
{
    if (st == 2 || st == 4 || st == 6 || st == 3 || st == 5 || st == 8)
        return 1;
    return 0;
}

static inline int isLanding(int st, int *p)
{
    return st == 7 && *p == 1;
}

static inline int isFree(int st, int *p)
{
    int r = 1;

    if (st == 7)
        r = *p != 1;
    return r;
}

static inline int isWalk(char *w)
{
    return I(0x274) == 7;
}

static inline int isNear(char *w, int *p)
{
    char *lc = GetLayoutClass(isysGetThisSubThread());
    register int k __asm__("$2") = 7;

    if (I(0x274) != k)
        return 0;
    if (*p != 2)
        return 0;
    if (25.0f < distSq(w + 0x820, *(char **)(lc + 0x134)))
        return 0;
    return 1;
}

static inline int isWait(char *w, int *p)
{
    if (I(0x274) != 7 || I(0x26C) != 15)
        return 0;
    return *p == 3;
}

static inline int isGround(int st)
{
    return !isAir(st);
}

static inline int canDive(char *w, char *q)
{
    int st = I(0x274);

    if (15.0f < *(float *)(q + 0x40))
        return 0;
    if (!(st == 2 || st == 4 || st == 6 || st == 8))
        return 0;
    if (10.0f < F(0x290))
        return 1;
    if (F(0x31C) < func_000A1DD0(w, q, w + 0x6B0))
        return 0;
    return 1;
}

static inline int canGlide(char *w, char *q)
{
    int st = I(0x274);

    if (st == 7 && *(float *)(q + 0x40) < 10.0f)
        return 1;
    if (st != 3 && st != 5)
        return 0;
    if (15.0f < *(float *)(q + 0x40))
        return 0;
    return 1;
}

static inline int canLand(char *w)
{
    int st = I(0x274);

    if (isWait(w, (int *)(w + 0x7D0)))
        return 1;
    if (st == 3 || st == 5)
        return 0;
    return 1;
}

/* Picks a flying creature's next state (0x27C) from the current one (0x268), its height, its speed and
 * the player's position. func_0009EF98, func_0009F170 and func_0009F470 are defined above in this file
 * because gcc only emits the Original's plain branches around the calls when it has seen their bodies. */
static void func_000A27C8(char *w)
{
    int *p;
    int st;

    isysGetThisSubThread();
    switch (I(0x268)) {
    case 0:
        if (I(0x288) == 0)
            I(0x288) = func_0009F470(w);
        if (func_0009F6E8(w, w + 0xB0))
            I(0x27C) = 2;
        break;
    case 4:
        st = I(0x274);
        if (isAir(st)) {
            I(0x27C) = 9;
        } else if (p = (int *)(w + 0x7D0), isLanding(st, p)) {
            I(0x27C) = 5;
        } else if (isNear(w, p)) {
            I(0x27C) = 7;
        } else if (func_0009F170((Creature *)w)) {
            I(0x27C) = 6;
        } else if (I(0x274) == 1 && 5.0f < F(0x290)) {
            I(0x27C) = 5;
        }
        break;
    case 6:
        if (I(0x40)) {
            I(0x27C) = 4;
        } else if (st = I(0x274), isAir(st)) {
            I(0x27C) = 9;
        } else if (p = (int *)(w + 0x7D0), isLanding(st, p)) {
            I(0x27C) = 5;
        } else if (isNear(w, p)) {
            I(0x27C) = 7;
        } else if (func_0009EF98(w)) {
            I(0x27C) = 4;
        } else if (I(0x274) == 1 && F(0x298) < 5.0f) {
            I(0x27C) = 5;
        }
        break;
    case 7:
        if (isWalk(w))
            I(0x27C) = 4;
        break;
    case 5:
        if (I(0) == 8) {
            if (isFree(I(0x274), (int *)(w + 0x7D0)))
                I(0x27C) = 6;
        } else {
            register int now __asm__("$2") = I(0x274);

            if (now != 1 || func_0009EF98(w)) {
                I(0x27C) = 4;
            } else if (func_0009F170((Creature *)w)) {
                if (I(0x274) != 1 || 5.0f < F(0x298))
                    I(0x27C) = 6;
            }
        }
        break;
    case 9:
        if (isGround(I(0x274))) {
            I(0x27C) = 13;
        } else if (canDive(w, w + 0xB0)) {
            I(0x27C) = 14;
        } else if (canGlide(w, w + 0xB0)) {
            I(0x27C) = 15;
        }
        break;
    case 14:
        if (F(0x290) >= F(0x740))
            I(0x27C) = 0;
        break;
    case 15:
        if (canLand(w))
            I(0x27C) = 16;
        break;
    case 18:
        if (func_0009F308(w))
            I(0x27C) = 19;
        break;
    case 20:
        if (F(0x290) > F(0x28C) || I(0x40))
            I(0x27C) = 4;
        break;
    case 2:
    case 13:
    case 16:
        I(0x27C) = 4;
        break;
    }
}
