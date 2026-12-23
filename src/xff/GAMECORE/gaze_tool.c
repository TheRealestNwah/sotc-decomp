#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
/* The gaze debug tool: a marker placed in front of the camera. */
#include "common.h"

typedef union { s128 q; float f[4]; int i[4]; } Vec4;

extern void *iosgluGetCameraContext(void);
extern void createParamMenu(char *, int);
extern void cursorLockParamMenu(char *, int);
extern void glColor4f(float, float, float, float);
extern void DebugDispRadiusIndicator(void *, float, int);
extern Vec4 B_001A5A50;
extern char D_0017B840[];
extern int D_0017B870;

static inline void scale(Vec4 *o, Vec4 *v, float s)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(o);
        EeReg o1 = EE_REG(v);
        EeReg o2 = EE_REG(s);
        vu0_load(5, EE_ADDR(o1, 0));
        vu0_qmtc2(6, o2);
        vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_bc(VF(6), 0));
        vu0_store(EE_ADDR(o0, 0), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf05, 0(%1)\n"
                         "qmtc2 %2, vf06\n"
                         "vmulx.xyz vf05, vf05, vf06x\n"
                         "sqc2 vf05, 0(%0)\n"
                         : : "r"(o), "r"(v), "r"(s) : "memory");
#endif
}

static inline void add(Vec4 *o, Vec4 *a, Vec4 *b)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(o);
        EeReg o1 = EE_REG(a);
        EeReg o2 = EE_REG(b);
        vu0_load(5, EE_ADDR(o1, 0));
        vu0_load(6, EE_ADDR(o2, 0));
        vu0_add(&VF(5), VU0_XYZ, VF(5), VF(6));
        vu0_store(EE_ADDR(o0, 0), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf05, 0(%1)\n"
                         "lqc2 vf06, 0(%2)\n"
                         "vadd.xyz vf05, vf05, vf06\n"
                         "sqc2 vf05, 0(%0)\n"
                         : : "r"(o), "r"(a), "r"(b) : "memory");
#endif
}

void initGazeTool(void)
{
    char *c = iosgluGetCameraContext();
    scale(&B_001A5A50, (Vec4 *)(c + 0x150), 15.0f);
    add(&B_001A5A50, (Vec4 *)(c + 0x140), &B_001A5A50);
    B_001A5A50.f[3] = 1.0f;
    createParamMenu(D_0017B840, 0);
    cursorLockParamMenu(D_0017B840, 1);
    c = 0;
}

void drawGazeTool(void)
{
    if (D_0017B870 != 0) {
        glColor4f(0.0f, 0.0f, 1.0f, 1.0f);
        DebugDispRadiusIndicator(&B_001A5A50, 0.5f, 5);
    }
}

int chkGazeTool(void)
{
    return D_0017B870;
}
