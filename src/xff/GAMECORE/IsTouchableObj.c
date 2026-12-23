#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
#include "object_class.h"

extern ObjLayout *GetLayoutClass(void *);
extern void SCRGetDir(float *, void *);
extern float SCRGetAngle(float *, float *, float *);

int IsTouchableObj(void *obj, void *target, float near, float far, float angle)
{
    ObjLayout *ct = GetLayoutClass(target);
    ObjLayout *co = GetLayoutClass(obj);
    float d;
    float dir[4] __attribute__((aligned(16)));

#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG(co->worldPos);
        EeReg o2 = EE_REG(ct->worldPos);
        EeReg r2 = {{0}};
        vu0_load(4, EE_ADDR(o1, 0x0));
        vu0_load(5, EE_ADDR(o2, 0x0));
        vu0_sub(&VF(6), VU0_XYZW, VF(4), VF(5));
        vu0_mul(&VF(6), VU0_XYZ, VF(6), VF(6));
        vu0_add(&VF(6), VU0_X, VF(6), vu0_bc(VF(6), 2));
        r2 = vu0_qmfc2(6);
        o0 = r2;
        EE_OUT(d, o0);
    }
#else
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "lqc2 vf5, 0x0(%2)\n"
                         "vsub.xyzw vf6, vf4, vf5\n"
                         "vmul.xyz vf6, vf6, vf6\n"
                         "vaddz.x vf6, vf6, vf6z\n"
                         "qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d)
                         : "r"(co->worldPos), "r"(ct->worldPos)
                         : "$2");
#endif
    if (near * near < d && d < far * far) {
        SCRGetDir(dir, obj);
        if (__builtin_fabsf(SCRGetAngle(co->worldPos, dir, ct->worldPos)) < angle)
            return 1;
    }
    return 0;
}
