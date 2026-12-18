/* Particle spawner: for each count up to the emitter's limit, takes a particle off the free list at em+0x120 when the camera is within range of the spawner's origin, gives it a life from AI_GetInterRatio, a position (the origin, or the origin plus a random XZ offset after the first) and a random facing; then counts the burst and zeroes or decays the spawner's amount. Needs -fno-strict-aliasing (config/ee_cflags.json). What matters: the body sits under if (p != 0) with break in the else, so the null test stays at the loop top; the float zero is (float)z of an int that stays 0, converted before that test; iosgluGetCameraContext is called without arguments; range is read before the camera position is copied; size is read before life is stored; and counter is zeroed before amount.
   func_00052A38 below (path-follow per-frame update, sibling of func_00052790 and func_000523E8) has to share this file: its last bc1f comes out as bc1fl while func_00052558 is external. It zeroes the move accumulator at owner+0x140, adds a weighted pull toward each waypoint (VU0 length through .word 0x4BA703BD, AI_GetInterRatioOutCut weight), the damped -o+0x108 * a+0x50 term, and a random jitter along the normalised offset to a+0x40 when iosGetRandom is below 0.1 * o+0x110; calls func_00052790, then func_00052558 when the speed bound at o+0x114 is exceeded, and adds gcGlobalVar.f190 to a+0x74. Helper shapes that matter there: the scale takes its float under an "r" constraint (the mfc1 is a reload); the length helpers write cfc2/mtc1 through $2 in the asm text with a "$2" clobber; the second AI_GetInterRatioOutCut call takes five floats; the loop's zero argument is a variable assigned twice so it is not hoisted; each scale factor is its own variable; a + 0x20 is written out at each use. */
typedef int s128 __attribute__((mode(TI)));

typedef struct Particle Particle;
struct Particle {
    s128 pos;
    float sc[2];
    char pad18[8];
    int active;
    float pad24;
    float life;
    float size;
    char pad30[4];
    void *owner;
    Particle *next;
};

typedef struct {
    char pad0[0x34];
    float range;
    char pad38[8];
    float count;
    float emitLimit;
    char pad48[0x14];
    float size;
    char pad60[4];
    float decay;
    float decayMin;
    float spread;
} EmitParams;

typedef struct {
    char pad0[0xFC];
    float rA;
    float rB;
    char pad104[0x10];
    EmitParams *params;
    char pad118[8];
    int slotsPad;
    Particle *freeList;
} Emitter;

typedef struct {
    Emitter *em;
    float rate;
    float amount;
    float limit;
    float pad10;
    int counter;
    char pad18[8];
    s128 origin;
} Spawner;

typedef struct { int pad; Particle *head; } List;
extern float AI_GetInterRatio(float, float, float, float, float);
extern float iosGetRandom(void);
extern void iosGetSinCosf(void *, float);
extern char *iosgluGetCameraContext();

static inline float dist2(void *a, void *b)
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

static inline void vadd3(void *d, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

static void func_00052558(Spawner *sp)
{
    union { s128 q; float f[4]; } cam;
    float off[4] __attribute__((aligned(16)));
    int z = 0;
    int n;
    float f;
    List *l = (List *)((char *)sp->em + 0x120);
    Particle *p;
    float r;
    float sz;
    char *c;

    for (n = 0; (float)n < sp->em->params->emitLimit; n++) {
        p = l->head;
        f = (float)z;
        if (p != 0) {
            c = iosgluGetCameraContext();
            r = sp->em->params->range;
            cam.q = *(s128 *)(c + 0x140);
            if (r * r > dist2(&cam, &sp->origin)) {
                float v = AI_GetInterRatio(sp->rate, f, 1.0f, sp->em->rA, sp->em->rB) + f;

                l->head = p->next;
                p->active = 1;
                p->next = 0;
                p->owner = sp;
                sz = sp->em->params->size;
                p->life = v;
                p->size = sz;
                if (n == 0) {
                    p->pos = sp->origin;
                } else {
                    off[0] = (2.0f * iosGetRandom() - 1.0f) * sp->em->params->spread;
                    off[1] = f;
                    off[2] = (2.0f * iosGetRandom() - 1.0f) * sp->em->params->spread;
                    off[3] = f;
                    vadd3(p, &sp->origin, off);
                }
                iosGetSinCosf((char *)p + 0x10, iosGetRandom() * 6.2831853f);
            }
        } else {
            break;
        }
    }
    if (n > 0) {
        EmitParams *pr;

        sp->counter++;
        pr = sp->em->params;
        if (pr->count <= (float)sp->counter || sp->limit < pr->decayMin) {
            sp->counter = 0;
            sp->amount = 0.0f;
        } else {
            sp->amount = sp->amount * pr->decay;
        }
    }
}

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
extern float AI_GetInterRatioOutCut(float, float, float, float, float);

extern void func_000523E8(char *);
extern void func_00052790(char *);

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
            func_00052558((Spawner *)a);
    }
    *(float *)(a + 0x74) = *(float *)(a + 0x74) + gcGlobalVar.f190;
}
