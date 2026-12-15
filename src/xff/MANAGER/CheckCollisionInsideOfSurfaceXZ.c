/* For each independent-surface boundary whose XZ circle holds pos, it gets
 * the triangle corners and computes barycentric s, t with VU0. The division is
 * inside the asm with $f2/$f3 hard-coded, since a C division gets two nops
 * from gcc before div.s and the Original has none. A hit copies the surface
 * attribute to *out and returns 1. The asm operands go through pointer locals
 * pd0/pd1/pd2 set at the top of the loop, so the stack addresses are hoisted
 * before the 0x80000000 constant, and i is left unpinned. */
extern char *GetLayoutClass(int);
extern char *getLayoutClassCollisionIndepSurfBoundary(char *, int, int);
extern void GetCollisionDBVertexPoint(int **, int *);
extern long long *GetCollisionDBAttributeAdr(int *);

int CheckCollisionInsideOfSurfaceXZ(long long *out, int obj, float *pos)
{
    int key[2];
    int *vp[4];
    float d0[4];
    float d1[4];
    float d2[4];
    volatile float s_;
    volatile float t_;
    register float s __asm__("$f0");
    register float t __asm__("$f1");
    float f1, f2, f3;
    char *cls;
    char *grp;
    char *b;
    int i;
    int n;
    int *pa;
    float *pd0, *pd1, *pd2;

    cls = GetLayoutClass(obj);
    if (cls[0x1B8] != 0 && cls[0x1BB] != 0) {
        grp = *(char **)(*(char **)(*(char **)(cls + 0x184) + 0x20) + 8);
        {
            for (i = 0; i < *(int *)(grp + 0x10); i++) {
                pd0 = d0;
                pd1 = d1;
                pd2 = d2;
                b = getLayoutClassCollisionIndepSurfBoundary(cls, 0, i);
                f3 = *(float *)(b + 0xC);
                __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                             "lqc2 vf6, 0x0(%2)\n"
                             "vsub.xyzw vf7, vf5, vf6\n"
                             "vmul.xz vf7, vf7, vf7\n"
                             "vaddz.x vf7, vf7, vf7z\n"
                             "qmfc2.ni $2, vf7\n"
                             "mtc1 $2, %0\n"
                                     : "=f"(f1) : "r"(b), "r"(pos) : "$2", "memory");
                f2 = f3 * f3;
                if (f1 < f2) {
                    key[0] = obj;
                    key[1] = i | 0x80000000;
                    GetCollisionDBVertexPoint(vp, key);
                __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                             "lqc2 vf6, 0x0(%1)\n"
                             "vsub.xyz vf5, vf5, vf6\n"
                             "sqc2 vf5, 0x0(%2)\n"
                                     :  : "r"(vp[1]), "r"(vp[0]), "r"(pd0) : "memory");
                __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                             "lqc2 vf6, 0x0(%1)\n"
                             "vsub.xyz vf5, vf5, vf6\n"
                             "sqc2 vf5, 0x0(%2)\n"
                                     :  : "r"(vp[2]), "r"(vp[0]), "r"(pd1) : "memory");
                __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                             "lqc2 vf6, 0x0(%1)\n"
                             "vsub.xyz vf5, vf5, vf6\n"
                             "sqc2 vf5, 0x0(%2)\n"
                                     :  : "r"(pos), "r"(vp[0]), "r"(pd2) : "memory");
                    d0[1] = d1[1] = d2[1] = 0.0f;
        __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                             "lqc2 vf6, 0x0(%2)\n"
                             "lqc2 vf7, 0x0(%3)\n"
                             "vopmula.xyz ACC, vf5, vf6\n"
                             "vopmsub.xyz vf8, vf6, vf5\n"
                             "vsub.w vf8, vf8, vf8\n"
                             "vopmula.xyz ACC, vf8, vf6\n"
                             "vopmsub.xyz vf9, vf6, vf8\n"
                             "vsub.w vf9, vf9, vf9\n"
                             "vaddw.x vf10, vf0, vf0w\n"
                             "vmul.xyz vf11, vf9, vf7\n"
                             "vaddax.x ACC, vf0, vf11x\n"
                             "vmadday.x ACC, vf10, vf11y\n"
                             "vmaddz.x vf10, vf10, vf11z\n"
                             "qmfc2.ni $2, vf10\n"
                             "mtc1 $2, $f2
"
                             "vaddw.x vf10, vf0, vf0w\n"
                             "vmul.xyz vf11, vf9, vf5\n"
                             "vaddax.x ACC, vf0, vf11x\n"
                             "vmadday.x ACC, vf10, vf11y\n"
                             "vmaddz.x vf10, vf10, vf11z\n"
                             "qmfc2.ni $2, vf10\n"
                             "mtc1 $2, $f3
"
                             "div.s %0, $f2, $f3
"
                             : "=f"(s) : "r"(pd0), "r"(pd1), "r"(pd2) : "$2", "$f2", "$f3", "memory");
        __asm__ __volatile__("vopmula.xyz ACC, vf8, vf5\n"
                             "vopmsub.xyz vf9, vf5, vf8\n"
                             "vsub.w vf9, vf9, vf9\n"
                             "vaddw.x vf10, vf0, vf0w\n"
                             "vmul.xyz vf11, vf9, vf7\n"
                             "vaddax.x ACC, vf0, vf11x\n"
                             "vmadday.x ACC, vf10, vf11y\n"
                             "vmaddz.x vf10, vf10, vf11z\n"
                             "qmfc2.ni $2, vf10\n"
                             "mtc1 $2, $f2
"
                             "vaddw.x vf10, vf0, vf0w\n"
                             "vmul.xyz vf11, vf9, vf6\n"
                             "vaddax.x ACC, vf0, vf11x\n"
                             "vmadday.x ACC, vf10, vf11y\n"
                             "vmaddz.x vf10, vf10, vf11z\n"
                             "qmfc2.ni $2, vf10\n"
                             "mtc1 $2, $f3
"
                             "div.s %0, $f2, $f3
"
                             : "=f"(t) :  : "$2", "$f2", "$f3");
                s_ = s;
                t_ = t;
                    if (s > -0.00002f && t > -0.00002f && s + t - 1.0f < 0.00002f) {
                        *out = *GetCollisionDBAttributeAdr(key);
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
