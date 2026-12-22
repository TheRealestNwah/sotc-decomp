/* Picks the player's target position around the colossus arena's centre (RO_00180DB0): finds which angular
 * section and height band the player (or the event position) is in, maps the section through one of two
 * tables, and puts the position at that angle, 19.5 plus the AI's radius out, at the band's height. */
typedef float Vec4[4] __attribute__((aligned(16)));
typedef unsigned int u_long128 __attribute__((mode(TI)));
typedef union { u_long128 q; Vec4 f; } VecQ;
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) V4s;
typedef struct { int sec[4]; int lo, hi; } SecPair;
typedef struct { int band, sec, pad, out; } SecMap;

extern void *GetSCRCharaAIWorkPtr(void);
extern char *getSCRDataCtrlWork(void *);
extern float iosGetATan2fExact(float, float);
extern void iosRotMatrixY(Vec4 *, float);
extern int GetDebugDispType(void);
extern void glColor4f(float, float, float, float);
extern void DebugDispRadiusIndicator(float *, int, float);
extern Vec4 IdentityQuaternion;
extern Vec4 ZDirVector;
extern SecPair D_0017B400[];
extern SecMap D_0017B460[];

static const V4s RO_00180DB0 = { -965.0f, -58.4f, 950.0f, 1.0f };
static const union { unsigned int i; float f; } RO_00180DC0 = { 0xFFFFFFFF };

static inline void vecNormalize(float *dst, float *src)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(src) : "memory");
}

static inline void quatPosToMatrix(float *out, float *quat, float *pos)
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
                         : : "r"(out), "r"(quat) : "memory");
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(out), "r"(pos));
}


static inline void matInverse(float *dst, float *src)
{
    __asm__ __volatile__("lqc2 vf24, 0x30(%1)\n"
                         "vsubw.x vf25, vf0, vf0w\n"
                         "vmulx.xyz vf28, vf24, vf25x\n"
                         "vsub.w vf28, vf28, vf28\n"
                         "lq $8, 0x0(%1)\n"
                         "lq $9, 0x10(%1)\n"
                         "lq $10, 0x20(%1)\n"
                         "qmfc2 $11, vf0\n"
                         "pextlw $12, $9, $8\n"
                         "pextuw $13, $9, $8\n"
                         "pextlw $14, $11, $10\n"
                         "pextuw $15, $11, $10\n"
                         "pcpyld $8, $14, $12\n"
                         "pcpyud $9, $12, $14\n"
                         "pcpyld $10, $15, $13\n"
                         "pcpyud $11, $13, $15\n"
                         "qmtc2 $8, vf24\n"
                         "qmtc2 $9, vf25\n"
                         "qmtc2 $10, vf26\n"
                         "vmulax.xyzw ACC, vf24, vf28x\n"
                         "vmadday.xyzw ACC, vf25, vf28y\n"
                         "vmaddaz.xyzw ACC, vf26, vf28z\n"
                         "vmaddw.xyzw vf29, vf0, vf28w\n"
                         "vsub.w vf29, vf29, vf29\n"
                         "vadd.w vf29, vf29, vf0\n"
                         "sqc2 vf24, 0x0(%0)\n"
                         "sqc2 vf25, 0x10(%0)\n"
                         "sqc2 vf26, 0x20(%0)\n"
                         "sqc2 vf29, 0x30(%0)\n"
                         : : "r"(dst), "r"(src) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
}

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

static inline void vecScale(float *out, float *in, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(in), "r"(s) : "memory");
}

static inline void vecAdd(float *out, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline float secAng(int n)
{
    float r;
    if (n & 1)
        r = (n / 2) * 45.0f + 32.0f;
    else
        r = (n / 2) * 45.0f + 14.0f;
    return r;
}

static void func_000D1A80(void *obj, float *out, int useMap, int ev)
{
    V4s org;
    VecQ p;
    Vec4 m[4];
    VecQ v;
    VecQ d;
    Vec4 rot[4];
    char *ai;
    char *w;
    float ang, lo, hi, a;
    float step, base;
    int sec, band, j;

    sec = 0;
    ai = GetSCRCharaAIWorkPtr();
    w = getSCRDataCtrlWork(obj);
    org = RO_00180DB0;
    step = 7.5f;
    base = 1.4f;
    a = RO_00180DC0.f;
    quatPosToMatrix(m[0], IdentityQuaternion, &org.x);
    matInverse(m[0], m[0]);
    if (ev != 0)
        matApply(p.f, m[0], (float *)(w + 0x4030));
    else
        matApply(p.f, m[0], *(float **)(*(char **)(w + 0x407C) + 0x134));
    d.q = p.q;
    d.f[1] = 0;
    vecNormalize(d.f, d.f);
    ang = 180.0f - iosGetATan2fExact(d.f[0], d.f[2]) * 57.29578f;
    lo = 0.0f;
    hi = 23.0f;
    do {
        if (lo <= ang && ang <= hi) {
            a = secAng(sec);
            break;
        }
        lo = hi;
        hi = lo + 22.5f;
        sec++;
        if (hi > 355.0f)
            hi = 360.0f;
    } while (lo <= 355.0f);
    band = -1;
    if (a == RO_00180DC0.f)
        return;
    __asm__ volatile("");
    v.f[1] = RO_00180DC0.f;
    if (p.f[1] <= 0.0f) {
        v.f[1] = -6.1f;
    } else {
        /* The pin keeps the counter out of $v1, which the Original uses for the loop test. */
        register int next asm("$2") = 0;

    nextBand:
        band = next;
        if (band < 5) {
            next = band + 1;
            if (!(p.f[1] <= next * step))
                goto nextBand;
            v.f[1] = band * step + base;
        }
    }
    if (v.f[1] == RO_00180DC0.f)
        return;
    if (band == -1) {
        for (j = 0; j < 4; j++) {
            if (D_0017B400[j].sec[0] == sec || D_0017B400[j].sec[1] == sec || D_0017B400[j].sec[2] == sec
                || D_0017B400[j].sec[3] == sec) {
                a = (secAng(D_0017B400[j].lo) + secAng(D_0017B400[j].hi)) * 0.5f;
                break;
            }
        }
    } else if (useMap != 0) {
        int k;

        for (k = 0; k < 0x16; k++) {
            if (D_0017B460[k].band == band && D_0017B460[k].sec == sec) {
                a = secAng(D_0017B460[k].out);
                break;
            }
        }
    }
    iosRotMatrixY(rot, -a * 0.017453293f);
    vecScale(v.f, ZDirVector, -(*(float *)(ai + 0x41C4) + 19.5f));
    v.f[3] = 1.0f;
    matApply(v.f, rot[0], v.f);
    v.f[1] = band * step + base;
    vecAdd(out, v.f, &org.x);
    out[3] = 1.0f;
    if (GetDebugDispType() == 3) {
        glColor4f(1.0f, 0.0f, 0.0f, 1.0f);
        DebugDispRadiusIndicator(out, 5, 2.5f);
    }
}
