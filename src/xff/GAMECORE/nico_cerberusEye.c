/* Parked at 6 differences in 288 words. The global and matrix addresses
 * and the second matrix pointer are scheduled differently before the loop. */
#ifdef NONMATCHING
typedef float Vec4[4] __attribute__((aligned(16)));

static inline void matApply(float *out, float *m, float *v)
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
                         : : "r"(out), "r"(m), "r"(v) : "memory");
}

static inline void quatPosMatrix(void *m0, void *q, void *p)
{
    register void *m __asm__("$2") = m0;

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
                         : : "r"(m), "r"(q), "r"(p) : "memory");
}

static inline void sub4(float *d, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

extern struct {
    char pad[0x180];
    float dt;
    char rest[0x2B0 - 0x184];
    char player[1];
} gcGlobalVar;
extern char IdentityQuaternion[], YUnitVector[], XUnitVector[], ZeroPoint[];
extern void *isysGetThisSubThread(void);
extern void *SCRGetFirstObj(void *);
extern char *GetLayoutClass(void *);
extern void *GetGeometryPointerObject(void *);
extern void scrRun(void);
extern void iosInverseMatrix(float *, float *);
extern float SCRGetXZAngle(float *);
extern float SCRGetYZAngle(float *);
extern void SetQuaternionByAxisRotateVWithNoRegularize(float *, short, void *);
extern void SCRSetLWSGeometryWithNoParentChange(void *, void *, float *);

static inline void quatMul(float *d, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf11, 0x0(%0)\n"
                         "lqc2 vf12, 0x0(%1)\n"
                         "vmul.xyzw vf13, vf11, vf12\n"
                         "vaddy.x vf13, vf13, vf13y\n"
                         "vaddz.x vf13, vf13, vf13z\n"
                         "vsubx.w vf13, vf13, vf13x\n"
                         "vmulw.xyz vf14, vf12, vf11w\n"
                         "vmulw.xyz vf15, vf11, vf12w\n"
                         "vopmula.xyz ACC, vf12, vf11\n"
                         "vopmsub.xyz vf16, vf11, vf12\n"
                         "vadd.xyz vf13, vf14, vf15\n"
                         "vadd.xyz vf13, vf13, vf16\n"
                         "sqc2 vf13, 0x0(%2)\n"
                         : : "r"(a), "r"(b), "r"(d) : "memory");
}

static inline void rotQuat(float *d, float *a, int ang, void *axis)
{
    float r[4] __attribute__((aligned(16)));

    SetQuaternionByAxisRotateVWithNoRegularize(r, ang, axis);
    quatMul(d, a, r);
}

static inline int negAngle(float angle)
{
    /* Negate in the high half, then sign-extend the 16-bit angle. */
    return (int)-((unsigned int)(int)angle << 16) >> 16;
}

#define ABSF(x) ((x) < 0 ? -(x) : (x))

void nico_cerberusEye(void)
{
    Vec4 d;
    Vec4 v;
    Vec4 q;
    Vec4 m[4];
    Vec4 inv[4];
    register float *mp asm("$22");
    register float *base asm("$23");
    void *obj = isysGetThisSubThread();
    void *first = SCRGetFirstObj(gcGlobalVar.player);
    char *lay = GetLayoutClass(obj);
    char *tlay = GetLayoutClass(first);
    register char *glay asm("$18");
    void *geo;
    float curX = 0.0f;
    float curY = 0.0f;
    float ax;
    float ay;
    float dx;
    float dy;
    float t;
    float limX = 60.0f;
    float limY = 60.0f;
    float spd = 60.0f;
    register float scale asm("$f28");

    do {
        geo = GetGeometryPointerObject(lay + 0xC0);
        scrRun();
    } while (geo == 0);
    glay = GetLayoutClass(geo);
    asm("" : "+r"(glay));
    /* The loop carries the matrix destination separately from the inverse input. */
    mp = m[0];
    asm("" : "+r"(mp));
    base = mp;
    scale = 32768.0f;
    asm("" : "+f"(scale));

    for (;;) {
        {
            register void *dst asm("$2");
            register float *qq asm("$3");
            float *pp;

            dst = mp;
            asm("" : "+r"(dst));
            pp = *(float **)(glay + 0x134);
            qq = *(float **)(glay + 0x13C);
            asm("" : "+r"(qq));
            quatPosMatrix(dst, qq, pp);
        }
        iosInverseMatrix(inv[0], base);
        mp = base;
        sub4(d, *(float **)(tlay + 0x134), *(float **)(glay + 0x134));
        matApply(v, inv[0], d);
        ax = SCRGetXZAngle(v) * 180.0f / 3.1415926f;
        ay = SCRGetYZAngle(v) * 180.0f / 3.1415926f;
        if (ABSF(ax) > limX)
            ax = ax < 0 ? -limX : limX;
        if (ABSF(ay) > limY)
            ay = ay < 0 ? -limY : limY;
        dx = ax - curX;
        if (ABSF(dx) < spd * gcGlobalVar.dt)
            curX = ax;
        else {
            t = curX + (dx < 0 ? -limX : limX) * gcGlobalVar.dt;
            curX = t;
        }
        dy = ay - curY;
        if (ABSF(dy) < spd * gcGlobalVar.dt)
            curY = ay;
        else {
            t = curY + (dy < 0 ? -limY : limY) * gcGlobalVar.dt;
            curY = t;
        }
        rotQuat(q, (float *)IdentityQuaternion, negAngle(curX * scale / 180.0f), YUnitVector);
        rotQuat(q, q, negAngle(-curY * scale / 180.0f), XUnitVector);
        SCRSetLWSGeometryWithNoParentChange(obj, ZeroPoint, q);
        scrRun();
    }
}
#endif
