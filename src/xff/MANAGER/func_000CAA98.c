#ifdef NONMATCHING
/* Parked: 13 diffs, same size. Wind emitter update: expires the emitter once its life (volume xC) runs out, refreshes the wind parameters from the script animation, the direction from the rotation quaternion and the strength (xD0), and when attached to geometry rebuilds the inverse matrix and the scaled offset (x140/x150/x160).
 * Shaped with: a $5 pin on the geometry argument (the Original sets a1 before a0), a separate one = 1 loaded after an empty asm so it lands in the x4 test's delay slot, and pinned pointers for the two final VU0 scales.
 * Remaining: the first block reloads the constant 1 in the bc1f delay slot (ours reuses v0, so three branches are one word short), e->volume is loaded before the xD0 multiply, and the x160 result uses f1 where ours uses f0. */
typedef union { int q __attribute__((mode(TI))); float v[4]; } s128;

typedef struct {
    int pad0;
    int x4;
    int x8;
    float xC;
    float x10;
} WindVolume;

typedef struct {
    float x0;
    float x4;
    float x8;
    float xC;
    s128 pos;
    s128 rot;
    s128 x30;
} WindParam;

typedef struct {
    int type;
    WindVolume *volume;
    int x8;
    int pad0C;
    char geometry[0x10];
    char geometry2[0x40];
    WindParam param;
    int active;
    float xA4;
    int padA8[2];
    s128 pos;
    s128 dir;
    float xD0;
    int padD4[3];
    s128 up;
    int xF0;
    int xF4;
    int xF8;
    int padFC;
    char mat[0x40];
    s128 x140;
    s128 x150;
    float x160;
} WindEmitter;

extern void GetScriptAnimationWindParam(void *, void *);
extern void *GetGeometryPointerObject(void *);
extern char *GetLayoutClass(void *);
extern void iosInverseMatrix(void *, void *);

static inline void quatDir(void *out, void *q)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%0)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vmr32.xyzw vf6, vf6\n"
                         "vmul.xyzw vf8, vf6, vf4\n"
                         "vsubx.z vf6, vf0, vf5x\n"
                         "vsuby.z vf6, vf6, vf5y\n"
                         "vaddw.y vf6, vf7, vf7w\n"
                         "vsuby.x vf6, vf8, vf8y\n"
                         "vsub.w vf6, vf0, vf0\n"
                         "vadd.w vf5, vf0, vf0\n"
                         "vmulw.xyz vf6, vf6, vf5w\n"
                         "vaddw.z vf6, vf6, vf0w\n"
                         "sqc2 vf6, 0x0(%1)\n"
                         : : "r"(q), "r"(out) : "memory");
}

static inline void vecScale(void *out, void *in, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(in), "r"(s) : "memory");
}

static inline void quatPosMatrix(void *m0, void *q0, void *pos0)
{
    register void *m asm("$2") = m0;
    register void *q asm("$3") = q0;
    register void *pos asm("$4") = pos0;
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%1)\n"
                         "vmr32.w vf14, vf0\n"
                         "vmr32.w vf15, vf0\n"
                         "vmr32.w vf16, vf0\n"
                         "vopmula.xyz ACC, vf11, vf12\n"
                         "vmadd.xyz vf11, vf0, vf0\n"
                         "vmadd.xyz vf10, vf11, vf12\n"
                         "vmul.xyz vf13, vf11, vf10\n"
                         "vopmula.xyz ACC, vf11, vf10\n"
                         "vmaddw.xyz vf15, vf10, vf11w\n"
                         "vmsubw.xyz vf16, vf10, vf11w\n"
                         "vopmula.xyz ACC, vf13, vf12\n"
                         "vmadd.xyz vf17, vf13, vf12\n"
                         "vopmula.xyz ACC, vf15, vf12\n"
                         "vmadd.xyz vf15, vf0, vf0\n"
                         "vsub.xyz vf14, vf12, vf17\n"
                         "vmove.yz vf17, vf14\n"
                         "vmove.y vf14, vf16\n"
                         "vmove.y vf16, vf15\n"
                         "vmove.y vf15, vf17\n"
                         "vmove.z vf14, vf15\n"
                         "vmove.z vf15, vf16\n"
                         "vmove.z vf16, vf17\n"
                         "sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         "lqc2 vf4, 0x0(%2)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(m), "r"(q), "r"(pos));
}

static inline float lenSq(void *v)
{
    float r;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni %0, vf7\n"
                         : "=r"(r) : "r"(v));
    return r;
}

void func_000CAA98(WindEmitter *e, int force, float dt)
{
    WindVolume *v;
    char *lc;
    int act;
    int one;
    WindParam *p;

    act = e->active;
    if (act == 1 && 0.0f < e->volume->xC) {
        float life = e->volume->xC;
        if (life < (e->xA4 += dt)) {
            e->active = 0;
            act = 0;
        }
    }
    __asm__ __volatile__("");
    if (act != 1)
        return;
    p = &e->param;
    if (e->x8 == 1) {
        register void *g asm("$5") = e->geometry;
        __asm__ __volatile__("" : : "r"(g));
        GetScriptAnimationWindParam(p, g);
        v = e->volume;
    } else {
        __asm__ __volatile__("");
        v = e->volume;
    }
    if (v->x8 == act || force == act)
        e->pos.q = p->pos.q;
    quatDir(&e->dir, &p->rot);
    e->xD0 = p->x4 * v->x10;
    __asm__ __volatile__("");
    one = 1;
    if (e->volume->x4 == 0)
        vecScale(&e->up, &e->dir, e->xD0);
    __asm__ __volatile__("");
    if (e->x8 == one) {
        lc = GetLayoutClass(GetGeometryPointerObject(e->geometry2));
        quatPosMatrix(e->mat, &e->param.rot, &e->pos);
        iosInverseMatrix(e->mat, e->mat);
        {
            register void *o1 asm("$4") = &e->x140;
            __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                                 "qmtc2.ni %2, vf6\n"
                                 "vmulx.xyz vf5, vf5, vf6x\n"
                                 "sqc2 vf5, 0x0(%0)\n"
                                 : : "r"(o1), "r"(lc + 0x90), "r"(e->param.x8) : "memory");
        }
        {
            register void *o2 asm("$3") = &e->x150;
            register void *i2 asm("$4") = &e->x140;
            __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                                 "qmtc2.ni %2, vf6\n"
                                 "vmulx.xyz vf5, vf5, vf6x\n"
                                 "sqc2 vf5, 0x0(%0)\n"
                                 : : "r"(o2), "r"(i2), "r"(e->param.xC) : "memory");
            e->x160 = lenSq(o2);
        }
    }
}
#endif
