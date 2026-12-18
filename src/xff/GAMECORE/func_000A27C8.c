/* func_000A27C8: Parked attempt, 183 diffs, same size. Archived draft (dropped at 221) plus edits from tools/sweep.py (empty asm / register pin). Remaining: register allocation and scheduling. */
#ifdef NONMATCHING
extern void *isysGetThisSubThread(void);
extern char *GetLayoutClass(void *);
extern int func_0009F470(char *);
extern int func_0009F6E8(char *, char *);
extern int func_0009F170(char *);
extern int func_0009EF98(char *);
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
    int r = 0;

    register int k __asm__("$2") = 7;

    if (I(0x274) == k && *p == 2) {
        if (!(25.0f < distSq(w + 0x820, *(char **)(lc + 0x134))))
            r = 1;
    }
    return r;
}

static inline int isWait(char *w, int *p)
{
    if (I(0x274) == 7 && I(0x26C) == 15)
        return *p == 3;
    return 0;
}

static inline int isSlow(int st)
{
    return st == 3 || st == 5;
}

static inline int isGround(int st)
{
    return !isAir(st);
}

static inline int canDive(char *w, char *q)
{
    int st = I(0x274);

    if (!(15.0f < *(float *)(q + 0x40))) {
        if (st == 2 || st == 4 || st == 6 || st == 8) {
            if (10.0f < F(0x290))
                return 1;
            if (F(0x31C) < func_000A1DD0(w, q, w + 0x6B0))
                return 0;
            return 1;
        }
    }
    return 0;
}

static inline int canGlide(char *w, char *q)
{
    int st = I(0x274);

    if (st == 7) {
        if (*(float *)(q + 0x40) < 10.0f)
            return 1;
    }
    if (st == 3 || st == 5) {
        if (15.0f < *(float *)(q + 0x40))
            return 0;
        return 1;
    }
    return 0;
}

static inline int canLand(char *w)
{
    if (isWait(w, (int *)(w + 0x7D0)))
        return 1;
    if (isSlow(I(0x274)))
        return 0;
    return 1;
}

static void func_000A27C8(char *w)
{
    register char * q asm("$5");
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
        } else if (func_0009F170(w)) {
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
        } else if (I(0x274) != 1) {
            I(0x27C) = 4;
        } else if (func_0009EF98(w)) {
            I(0x27C) = 4;
        } else if (func_0009F170(w)) {
            if (I(0x274) != 1)
                I(0x27C) = 6;
            else if (5.0f < F(0x298))
                I(0x27C) = 6;
        }
        break;
    case 9:
        q = w + 0xB0;
        if (isGround(I(0x274))) {
            I(0x27C) = 13;
        } else if (canDive(w, q)) {
            I(0x27C) = 14;
        } else if (canGlide(w, q)) {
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

#endif
