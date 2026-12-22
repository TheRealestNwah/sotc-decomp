/* Sends damage to the first object hit by one of three rays (ahead, right, left) in the character's frame, as filtered by func_00040B28. */
typedef int s128 __attribute__((mode(TI)));

typedef union {
    struct { float x, y, z, w; } v;
    s128 q;
} Vec;
typedef struct { char pad[0x40]; Vec at; } Hit;
typedef struct { char pad0[0x238]; char x238[1]; } GcGlobal;

extern GcGlobal gcGlobalVar;
extern Vec ZeroPoint;
extern char *GetLayoutClass(void *);
extern char *getSCRDataCtrlWork(void *);
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, void *, int, int, int, int);
static int func_00041908();
static int func_00040B28(void *, Hit *, long, long, float, int);

typedef struct { float x, y, z, w; } __attribute__((aligned(16))) V4;
static inline void quatToMatrix(float *out, float *quat)
{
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
                         : : "r"(out), "r"(quat), "r"(quat));
}

static inline void matVec(void *d, void *m, void *v)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%2)\n"
                         "lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(d), "r"(m), "r"(v) : "memory");
}

static inline void setPosRow(float *m, void *pos)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(m), "r"(pos) : "memory");
}

static inline void makeMatrix(float (*m)[4], float *q, void *pos)
{
    quatToMatrix(m[0], q);
    setPosRow(m[0], pos);
}

static inline int clipLocal(void *obj, Hit *hit, Vec *from, Vec *to)
{
    float m[4][4] __attribute__((aligned(16)));
    Vec a;
    Vec b;
    char *layout;

    layout = GetLayoutClass(obj);
    makeMatrix(m, *(float **)(layout + 0x13C), *(void **)(layout + 0x134));
    matVec(&a, m, from);
    matVec(&b, m, to);
    return ClipCollisionDirectCallBack(hit, &a, &b, gcGlobalVar.x238, func_00041908, 0, 0, 0, *(int *)(getSCRDataCtrlWork(obj) + 0x4078));
}

int SCRConditionSendDamageToCollisionObject3(void *obj, int a1, int a2, int a3, float angle, float side, float far, long mask, long match, int t2, int table)
{
    Hit hit __attribute__((aligned(16)));
    V4 p0 = { 0.0f, 0.0f, far, 1.0f };
    V4 p1 = { side, 0.0f, far, 1.0f };
    V4 p2 = { -side, 0.0f, far, 1.0f };

    if (clipLocal(obj, &hit, &ZeroPoint, (Vec *)&p0) && func_00040B28(obj, &hit, mask, match, angle, table))
        return 1;
    if (clipLocal(obj, &hit, &ZeroPoint, (Vec *)&p1) && func_00040B28(obj, &hit, mask, match, angle, table))
        return 1;
    if (clipLocal(obj, &hit, &ZeroPoint, (Vec *)&p2) && func_00040B28(obj, &hit, mask, match, angle, table))
        return 1;
    return 0;
}
