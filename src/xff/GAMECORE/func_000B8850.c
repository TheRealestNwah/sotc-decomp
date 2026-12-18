/* func_000B8850: Parked attempt, 73 diffs, same size. Static helper of func_000B8AF8; the inline calcAccel(pa, pb, v0, v1, dist, t) gives the s0/s1 store pointers. An empty asm at the start (sweep) took it from 80. Remaining: the Original uses six saved float registers ($f20-$f25) and allocates them differently. */
#ifdef NONMATCHING
extern int isysGetThisSubThread(void);
extern void *GetCharacterClass(int);
extern float AI_GetTimeOfCurrMotion(void *, float);
extern float AI_GetAccelA(float, float, float, float);
extern float AI_GetAccelB(float, float, float, float);

static inline void calcAccel(float *pa, float *pb, float v0, float v1, float dist, float t)
{
    float b = AI_GetAccelB(v0, v1, dist, t);
    *pb = b;
    *pa = AI_GetAccelA(v0, v1, t, b);
}

#define F(o) (*(float *)(w + (o)))
#define P(o) (*(float *)(p + (o)))

static float func_000B8850(char *w)
{
    char *p;
    float t, a, b, c, d;
    __asm__ volatile("");

    t = AI_GetTimeOfCurrMotion(GetCharacterClass(isysGetThisSubThread()), *(float *)(*(char **)(w + 0x64) + 0x68));
    if (t <= 0.0f) {
        F(0x2BC) = 0.0f;
        F(0x2B0) = 0.0f;
        F(0x2B4) = 0.0f;
        F(0x2C0) = 0.0f;
        F(0x2C4) = 0.0f;
        return t;
    }
    if ((unsigned)(*(int *)(w + 0x178) - 0x1E) < 2) {
        p = *(char **)(w + 0x64);
        F(0x2BC) = t;
        a = F(0x210);
        b = a * P(0x74);
        calcAccel(&F(0x2B0), &F(0x2B4), a, b, b * t + ((a + b) * 0.5f * t - b * t) * P(0x70), t);
        F(0x2C0) = 0.0f;
        F(0x2C4) = 0.0f;
    } else {
        p = *(char **)(w + 0x64);
        a = F(0x210);
        F(0x2BC) = t * P(0x78);
        F(0x2CC) = t * (1.0f - P(0x84));
        b = a * P(0x80);
        c = t * P(0x78);
        calcAccel(&F(0x2B0), &F(0x2B4), a, b, b * c + ((a + b) * 0.5f * c - b * c) * P(0x7C), c);
        p = *(char **)(w + 0x64);
        b = P(0x90) + F(0x210) * P(0x8C);
        c = t * P(0x84);
        a = F(0x218);
        d = a * c + ((b * 3.0f - a) * 0.5f * c - a * c) * P(0x88);
        if (*(int *)(w + 0x178) == 0x1C) {
            calcAccel(&F(0x2C0), &F(0x2C4), a, b, d, c);
        } else {
            calcAccel(&F(0x2C0), &F(0x2C4), a, -b, -d, c);
        }
    }
    F(0x2B8) = F(0x210);
    F(0x2C8) = F(0x218);
    return t;
}

#endif
