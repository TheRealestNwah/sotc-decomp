/* Tests a point against a judge volume: type 0 is an elliptical cylinder (pre-check against the
   larger of the X/Z radii and the Y half-height), 1 an elliptical sphere (pre-check against the
   largest radius), 2 a box. Each builds the volume matrix from its quaternion and centre. The shape
   {f54, f58, 1, 1} goes by value (a 16-byte copy passed by address). The pins and the empty asm put
   the 1.0f load after the shape loads for the cylinder and before them for the sphere. */
typedef int s128 __attribute__((mode(TI)));
typedef struct { float a, b, c, d; } Shape __attribute__((aligned(8)));

extern int CheckEllipticalCylinderVolumeShape(void *, void *, float *, Shape *);
extern int CheckEllipticalSphereVolumeShape(void *, void *, float *, Shape *);
extern int CheckCubeVolume(void *, void *, float *);

typedef struct {
    s128 pos;
    s128 quat;
    char pad20[0x20];
    float scale[4];
    int type;
    float f54;
    float f58;
} VolInfo;

static inline float dist2(void *a, void *b)
{
    float r;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
    return r;
}

static inline void quatMatrix(void *dst, void *q, void *t)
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
                         : : "r"(dst), "r"(q) : "memory");
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(dst), "r"(t));
}

static inline void quatMatrix2(void *dst0, void *q0, void *t)
{
    register void *dst asm("$3") = dst0;
    register void *q asm("$2") = q0;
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
                         : : "r"(dst), "r"(q) : "memory");
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(dst), "r"(t));
}

static inline int inCylinder(VolInfo *info, void *p)
{
    s128 m[4];
    Shape t;
    Shape s;
    register Shape *a3 __asm__("$7");
    register s128 *a0 __asm__("$4");
    register float x __asm__("$f2");
    register float y __asm__("$f0");
    register float one __asm__("$f1");
    float *sc = info->scale;
    float d = dist2(info, p);
    float r = sc[2] <= sc[0] ? sc[0] : sc[2];

    if (!(d < sc[1] * sc[1] + r * r))
        return 0;
    quatMatrix(m, &info->quat, &info->pos);
    y = info->f54;
    a3 = &t;
    x = info->f58;
    a0 = m;
    __asm__ __volatile__("" : : "f"(x), "f"(y), "r"(a0), "r"(a3));
    one = 1.0f;
    s.a = y;
    s.b = x;
    s.c = one;
    s.d = one;
    t = s;
    return CheckEllipticalCylinderVolumeShape(a0, p, sc, a3);
}

static inline int inSphere(VolInfo *info, void *p)
{
    s128 m[4];
    Shape t;
    Shape s;
    register Shape *a3 __asm__("$7");
    register s128 *a0 __asm__("$4");
    register float x __asm__("$f2");
    register float y __asm__("$f0");
    register float one __asm__("$f1");
    float *sc = info->scale;
    float d = dist2(info, p);
    float r = sc[0] > sc[1] ? (sc[2] < sc[0] ? sc[0] : sc[2]) : (sc[2] < sc[1] ? sc[1] : sc[2]);

    if (!(d < r * r))
        return 0;
    quatMatrix(m, &info->quat, &info->pos);
    one = 1.0f;
    __asm__ __volatile__("" : : "f"(one));
    y = info->f54;
    a3 = &t;
    x = info->f58;
    a0 = m;
    s.b = x;
    s.a = y;
    s.c = one;
    s.d = one;
    t = s;
    return CheckEllipticalSphereVolumeShape(a0, p, sc, a3);
}

static inline int inCube(VolInfo *info, void *p)
{
    s128 m[4];

    quatMatrix2(m, &info->quat, &info->pos);
    return CheckCubeVolume(m, p, info->scale);
}

int CheckPositionInsideOfJudgeVolumeInfo(VolInfo *info, void *p)
{
    VolInfo *v;

    switch (info->type) {
    case 0:
        return inCylinder(info, p);
    case 1:
        v = info;
        return inSphere(v, p);
    case 2:
        return inCube(info, p);
    }
    return 0;
}
