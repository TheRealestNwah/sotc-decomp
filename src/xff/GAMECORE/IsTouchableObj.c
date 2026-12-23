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
    if (near * near < d && d < far * far) {
        SCRGetDir(dir, obj);
        if (__builtin_fabsf(SCRGetAngle(co->worldPos, dir, ct->worldPos)) < angle)
            return 1;
    }
    return 0;
}
