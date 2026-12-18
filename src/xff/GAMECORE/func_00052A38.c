/* Parked: 1 diff, same length (184 words including the split tail func_00052CE0). It is MATCH? once func_00052558 is defined static earlier in the same file (a dummy body is enough to test): the last bc1f comes out as bc1fl only while that callee is external. So this matches when func_00052558 (parked) does; put both in one file then. Path-follow per-frame update (sibling of func_00052790 and func_000523E8): zeroes the move accumulator at owner+0x140, adds a weighted pull toward each of the owner's waypoints (VU0 length through .word 0x4BA703BD, AI_GetInterRatioOutCut weight), the damped -o+0x108 * a+0x50 term, and a random jitter along the normalised offset to a+0x40 when iosGetRandom is below 0.1 * o+0x110; calls func_00052790, then func_00052558 when the speed bound at o+0x114 is exceeded, and finally adds gcGlobalVar.f190 to a+0x74. Helper shapes that matter: the scale takes its float under an "r" constraint (the mfc1 is a reload); the length helpers write cfc2/mtc1 through $2 in the asm text with a "$2" clobber. The second AI_GetInterRatioOutCut call takes five floats, the fifth being o+0x110 read once into a local; the loop's zero argument is a variable assigned twice so it is not hoisted; each scale factor is its own variable; a + 0x20 is written out at each use. */
#ifdef NONMATCHING
typedef int s128 __attribute__((mode(TI)));

typedef union {
    struct {
        float x, y, z, w;
    };
    s128 q;
} Vec;

extern struct {
    char pad[0x190];
    float f190;
} gcGlobalVar;
extern float iosGetRandom(void);
extern float AI_GetInterRatioOutCut(float, float, float, float, float);

extern void func_000523E8(char *);
extern void func_00052790(char *);
extern void func_00052558(char *);

static inline float vlen(void *v)
{
    float f;

    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n" "vmul.xyz vf7, vf7, vf7\n" "vmulax.w ACC, vf0, vf7x\n" "vmadday.w ACC, vf0, vf7y\n" "vmaddz.w vf7, vf0, vf7z\n" ".word 0x4BA703BD\n" "vwaitq\n" "cfc2.ni $2, $vi22\n" "mtc1 $2, %0\n" : "=f"(f) : "r"(v) : "$2", "memory");
    return f;
}

static inline float vdist(void *a, void *b)
{
    float f;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n" "lqc2 vf6, 0x0(%2)\n" "vsub.xyzw vf7, vf5, vf6\n" "vmul.xyz vf7, vf7, vf7\n" "vmulax.w ACC, vf0, vf7x\n" "vmadday.w ACC, vf0, vf7y\n" "vmaddz.w vf7, vf0, vf7z\n" ".word 0x4BA703BD\n" "vwaitq\n" "cfc2.ni $2, $vi22\n" "mtc1 $2, %0\n" : "=f"(f) : "r"(a), "r"(b) : "$2", "memory");
    return f;
}

static inline void vscale(void *dst, void *src, float f)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n" "qmtc2.ni %1, vf6\n" "vmulx.xyzw vf5, vf5, vf6x\n" "sqc2 vf5, 0x0(%2)\n" : : "r"(src), "r"(f), "r"(dst) : "memory");
}
#define SCALE(s,d,f) vscale(d,s,f)

#define ADD3(a, b, d)                                           \
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"                  \
                         "lqc2 vf6, 0x0(%1)\n"                  \
                         "vadd.xyz vf5, vf5, vf6\n"             \
                         "sqc2 vf5, 0x0(%2)\n"                  \
                         :                                      \
                         : "r"(a), "r"(b), "r"(d)               \
                         : "memory")

static void func_00052A38(char *a)
{
    Vec t0;
    Vec t1;
    Vec t2;
    Vec t3;
    Vec t4;
    char *p;
    int i;
    int n;
    float len;
    float len2;
    float ratio;
    float k;
    float lim;
    float rate;
    float z;
    float inv;
    float w;
    Vec *d;

    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(*(char **)a + 0x140) : "memory");
    func_000523E8(a);
    n = *(int *)*(char **)a;
    p = *(char **)a + 0x10;
    for (i = 0; i < n; i++) {
        __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                             "lqc2 vf6, 0x0(%1)\n"
                             "vsub.xyz vf5, vf5, vf6\n"
                             "sqc2 vf5, 0x0(%2)\n"
                             :
                             : "r"(a + 0x20), "r"(p), "r"(&t0)
                             : "memory");
        len = vlen(&t0);
        z = 0.0f;
        z = AI_GetInterRatioOutCut(len, z, *(float *)(p + 0x14), 1.0f, z);
        w = *(float *)(p + 0x10) * z / len;
        d = &t1;
        SCALE(&t0, d, w);
        t1.y = 0.0f;
        ADD3(*(char **)a + 0x140, d, *(char **)a + 0x140);
        p += 0x20;
    }
    k = -*(float *)(*(char **)a + 0x108);
    SCALE(a + 0x50, &t2, k);
    ADD3(*(char **)a + 0x140, &t2, *(char **)a + 0x140);
    rate = *(float *)(*(char **)a + 0x110);
    lim = rate * 0.1f;
    vdist(a + 0x40, a + 0x20);
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         :
                         : "r"(a + 0x40), "r"(a + 0x20), "r"(&t3)
                         : "memory");
    len2 = vlen(&t3);
    if (0.0f < len2) {
        inv = 1.0f / len2;
        SCALE(&t3, &t3, inv);
    }
    ratio = AI_GetInterRatioOutCut(len2, 0.0f, *(float *)(*(char **)a + 0xF0), 0.0f, rate);
    ratio = ratio * ratio;
    SCALE(&t3, &t4, ratio);
    if (iosGetRandom() < lim)
        ADD3(*(char **)a + 0x140, &t4, *(char **)a + 0x140);
    func_00052790(a);
    {
        char *q = *(char **)(*(char **)a + 0x114);
        float f4 = *(float *)(a + 0xC);

        if (*(float *)(q + 0x38) < *(float *)(a + 8) * (f4 * *(float *)(q + 0x3C) + 1.0f) && *(float *)(q + 0x68) < f4)
            func_00052558(a);
    }
    *(float *)(a + 0x74) = *(float *)(a + 0x74) + gcGlobalVar.f190;
}
#endif
