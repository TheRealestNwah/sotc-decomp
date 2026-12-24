#ifdef TARGET_PC
#include "port.h"
#include "vu0_gpr.h"
#endif
#include "object_class.h"

extern void **isysGroupForFirst(void *, int);
extern void **isysGroupForNext(void *, int);
extern void isysGroupForExit(void *, int);
extern ObjLayout *GetLayoutClass(void *);

static const union {
    int i;
    float f;
} RO_0017D540 = { PS2_MAX_BITS };

void *SearchNearestObjByGroup(void *group, float *pos, char **cls, float *dist)
{
    float best = RO_0017D540.f;
    void *obj = 0;
    void *found = 0;
    void **g;

    for (g = isysGroupForFirst(group, 0); g != 0; g = isysGroupForNext(g, 0)) {
        ObjLayout *c;
        float d;

        obj = *g;
        c = GetLayoutClass(obj);
#ifdef TARGET_PC
        {
            EeReg o0 = {{0}};
            EeReg o1 = EE_REG(c->worldPos);
            EeReg o2 = EE_REG(pos);
            EeReg r2 = {{0}};
            vu0_load(4, EE_ADDR(o1, 0x0));
            vu0_load(5, EE_ADDR(o2, 0x0));
            vu0_sub(&VF(6), VU0_XYZW, VF(4), VF(5));
            vu0_mul(&VF(6), VU0_XYZ, VF(6), VF(6));
            vu0_add(&VF(6), VU0_X, VF(6), vu0_bc(VF(6), 1));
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
                             "vaddy.x vf6, vf6, vf6y\n"
                             "vaddz.x vf6, vf6, vf6z\n"
                             "qmfc2.ni $2, vf6\n"
                             "mtc1 $2, %0\n"
                             : "=f"(d) : "r"(c->worldPos), "r"(pos) : "$2");
#endif
        if (c->accessSwitch != 0 && d < best) {
            *cls = c;
            best = d;
            found = obj;
        }
    }
    if (obj != 0)
        isysGroupForExit(obj, 0);
    *dist = best;
    return found;
}
