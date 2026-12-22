/* Works out the accelerations of the current motion from the speeds at w+0x210 and w+0x218 and the motion's
 * parameters (w+0x64), and returns the motion's time. States 0x1E and 0x1F use one pair of accelerations
 * (+0x2B0), the others split the motion and get a second pair for its end (+0x2C0). Each distance lies between
 * the one at constant final speed and the one under constant acceleration.
 * Needs -fno-strict-aliasing (config/ee_cflags.json). */
#define F(b, o) (*(float *)((char *)(b) + (o)))
#define I(b, o) (*(int *)((char *)(b) + (o)))
#define P(b, o) (*(char **)((char *)(b) + (o)))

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

static float func_000B8850(char *w)
{
    char *param;
    float t;

    t = AI_GetTimeOfCurrMotion(GetCharacterClass(isysGetThisSubThread()), F(P(w, 0x64), 0x68));
    if (t <= 0.0f) {
        F(w, 0x2B0) = 0.0f;
        F(w, 0x2B4) = 0.0f;
        F(w, 0x2C0) = 0.0f;
        F(w, 0x2C4) = 0.0f;
        F(w, 0x2BC) = 0.0f;
        return t;
    }
    if ((unsigned)(I(w, 0x178) - 0x1E) < 2) {
        float v0, v1, lo, hi, dist;

        param = P(w, 0x64);
        F(w, 0x2BC) = t;
        v0 = F(w, 0x210);
        v1 = v0 * F(param, 0x74);
        lo = v1 * t;
        hi = (v0 + v1) * 0.5f * t;
        dist = lo + (hi - lo) * F(param, 0x70);
        calcAccel(&F(w, 0x2B0), &F(w, 0x2B4), v0, v1, dist, t);
        F(w, 0x2C0) = 0.0f;
        F(w, 0x2C4) = 0.0f;
    } else {
        float v0, v1, part, lo, hi, dist, end;

        param = P(w, 0x64);
        v0 = F(w, 0x210);
        F(w, 0x2BC) = t * F(param, 0x78);
        F(w, 0x2CC) = t * (1.0f - F(param, 0x84));
        v1 = v0 * F(param, 0x80);
        part = t * F(param, 0x78);
        lo = v1 * part;
        hi = (v0 + v1) * 0.5f * part;
        dist = lo + (hi - lo) * F(param, 0x7C);
        calcAccel(&F(w, 0x2B0), &F(w, 0x2B4), v0, v1, dist, part);

        param = P(w, 0x64);
        v1 = F(param, 0x90) + F(w, 0x210) * F(param, 0x8C);
        part = t * F(param, 0x84);
        end = F(w, 0x218);
        lo = end * part;
        hi = (v1 * 3.0f - end) * 0.5f * part;
        dist = lo + (hi - lo) * F(param, 0x88);
        if (I(w, 0x178) == 0x1C)
            calcAccel(&F(w, 0x2C0), &F(w, 0x2C4), end, v1, dist, part);
        else
            calcAccel(&F(w, 0x2C0), &F(w, 0x2C4), end, -v1, -dist, part);
    }
    F(w, 0x2B8) = F(w, 0x210);
    F(w, 0x2C8) = F(w, 0x218);
    return t;
}
