/* func_000A6450: Parked attempt, 304 diffs, same size. Built with -fno-strict-aliasing, which gives the Original frame (0x110). Remaining: register allocation (s7 used where the Original saves f24) and scheduling. */
#ifdef NONMATCHING
typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;

extern char gcGlobalVar[];
extern void *isysGetThisSubThread(void);
extern char *GetLayoutClass(void *);
extern float iosGetRandom(void);
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, int (*)(), int, int, int (*)(), int);
extern char *GetGeometryPointerCollisionDB(void *);
extern float *GetCollisionDBPlane(void *);
extern int AI_JudgeNotCharaObjFunc();
extern int AI_JudgeColAttrFunc();
extern void AI_UpdateVelocity(float *, float, float);
extern float AI_UpdateVelocity2(float, float, float, float);
extern float AI_GetInterRatio(float, float, float, float, float);
extern float AI_GetInterRatioOutCut(float, float, float, float, float);
extern void AI_GetYRotQuaternion(Vec4 *, int);

#define I(o) (*(int *)(w + (o)))
#define F(o) (*(float *)(w + (o)))

static inline void addXYZ(Vec4 *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void quatRotateVector(void *out0, Vec4 *quat0, Vec4 *vec0)
{
    register Vec4 *vec __asm__("$17") = vec0;
    register void *out __asm__("$2") = out0;
    register Vec4 *quat __asm__("$16") = quat0;
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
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
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         "sqc2 vf10, 0x0(%2)\n"
                         : : "r"(vec), "r"(quat), "r"(out) : "memory");
}

static void func_000A6450(char *w)
{
    register char * lc asm("$19");
    Vec4 hit;
    Vec4 pos;
    float r, d, s, t;

    lc = GetLayoutClass(isysGetThisSubThread());
    if (I(0x274) == 11) {
        if (F(0x8B8) > F(0x8C0)) {
            if (I(0x8C8) != 0) {
                r = iosGetRandom() + 2.0f;
                F(0x8B0) = iosGetRandom() - 0.5f < 0.0f ? -r : r;
            } else {
                F(0x8B0) = 0.0f;
            }
            F(0x8B8) = 0.0f;
            F(0x8C0) = iosGetRandom() * 0.5f + 1.0f;
            I(0x8C8) = I(0x8C8) == 0;
        }
        {
            int ok;
            Vec4 a, b;
            char res[0x50] __attribute__((aligned(16)));

            addXYZ(&pos, *(void **)(lc + 0x134), w + 0x8E0);
            b.q = a.q = pos.q;
            b.f[1] -= *(float *)(*(char **)(w + 0x20) + 0xF8);
            ok = 0;
            if (ClipCollisionDirectCallBack(res, &a, &b, gcGlobalVar + 0x230, AI_JudgeNotCharaObjFunc, 0, 0, AI_JudgeColAttrFunc, 0)) {
                if (GetCollisionDBPlane(GetGeometryPointerCollisionDB(res))[1] > 0.70710665f) {
                    ok = 1;
                    hit.q = *(s128 *)(res + 0x40);
                } else {
                    ok = 0;
                }
            }
            if (ok && pos.f[1] - hit.f[1] < *(float *)(*(char **)(w + 0x20) + 0xF4)) {
                F(0x8B4) = 2.0f;
            } else if (F(0x8BC) > F(0x8C4)) {
                if (I(0x8CC) != 0) {
                    r = iosGetRandom() + 2.0f;
                    F(0x8B4) = iosGetRandom() - 0.5f < 0.0f ? -r : r;
                } else {
                    F(0x8B4) = 0.0f;
                }
                F(0x8BC) = 0.0f;
                F(0x8C4) = iosGetRandom() * 1.5f;
                I(0x8CC) = I(0x8CC) == 0;
            }
        }
    }
    {
    Vec4 a, b;
    __asm__ volatile("");
    AI_UpdateVelocity((float *)(w + 0x8A8), F(0x8B0), 3.0f);
    AI_UpdateVelocity((float *)(w + 0x8AC), F(0x8B4), 3.0f);
    a.f[0] = AI_GetInterRatioOutCut(F(0x890) < 0.0f ? -F(0x890) : F(0x890), 0.0f, 3.0f, 3.0f, 1.0f);
    a.f[1] = AI_GetInterRatioOutCut(F(0x894) < 0.0f ? -F(0x894) : F(0x894), 0.0f, 3.0f, 3.0f, 1.0f);
    {
        float old[2];

        F(0x8F0) += F(0x8A8) * *(float *)(gcGlobalVar + 0x190);
        b.f[0] = F(0x8F0) + F(0x8F8);
        F(0x8F4) += F(0x8AC) * *(float *)(gcGlobalVar + 0x190);
        b.f[1] = F(0x8F4) + F(0x8FC);
        old[0] = F(0x8F8);
        old[1] = F(0x8FC);
        F(0x8F8) = AI_UpdateVelocity2(b.f[0], 0.0f, -F(0x890), a.f[0]) - F(0x8F0);
        F(0x8FC) = AI_UpdateVelocity2(b.f[1], 0.0f, -F(0x894), a.f[1]) - F(0x8F4);
        F(0x900) = (F(0x8F8) - old[0]) / *(float *)(gcGlobalVar + 0x190);
        F(0x904) = (F(0x8FC) - old[1]) / *(float *)(gcGlobalVar + 0x190);
    }
    F(0x890) += (F(0x8F8) + F(0x8F0)) * *(float *)(gcGlobalVar + 0x190);
    F(0x894) += (F(0x8FC) + F(0x8F4)) * *(float *)(gcGlobalVar + 0x190);
    a.f[0] = F(0x8A8) + F(0x900);
    a.f[1] = F(0x8AC) + F(0x904);
    t = AI_GetInterRatio(a.f[0] < 0.0f ? -a.f[0] : a.f[0], 0.0f, 2.0f, 0.0f, 0.7853981f);
    if (a.f[0] < 0.0f)
        t = -t;
    b.f[0] = t;
    t = AI_GetInterRatio(a.f[1] < 0.0f ? -a.f[1] : a.f[1], 0.0f, 2.0f, 0.0f, 0.7853981f);
    if (a.f[1] < 0.0f)
        t = -t;
    b.f[1] = t;
    if (t < 0.0f)
        s = 1.0f - -t / 0.7853981f;
    else
        s = 1.0f - t / 0.7853981f;
    s = b.f[0] * (s * 0.20000005f + 0.79999995f);
    d = s - F(0x8D0);
    if (d < 0.0f)
        d = -d * 10.0f;
    else
        d = d * 10.0f;
    AI_UpdateVelocity((float *)(w + 0x8D0), s, d);
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(&a) : "memory");
    a.f[0] = F(0x890);
    AI_GetYRotQuaternion(&b, *(int *)(lc + 0x13C));
    quatRotateVector(w + 0x8E0, &b, &a);
    F(0x8E4) = F(0x894);
    }
}

#endif
