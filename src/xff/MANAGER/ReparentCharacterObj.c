typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; int i[4]; } Vec4;
extern char *GetCharacterClass(void *);
extern int MotRootDyn_XZFIT;
extern int MotRootDyn_EDGEPOINT;
extern int MotRootDyn_EDGEXZ;
extern int MotRootDyn_PARENTPOINTXZFIT;
extern void GetGeometryPointerPosition(void *, void *);
extern int ClipCollisionDirect(void *, void *, void *, void *);
extern void ParentLayoutObj(void *, void *);
extern void ForceUnparentLayoutObj(void *);

static inline void quatUp(Vec4 *out, Vec4 *q)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vaddy.z vf6, vf0, vf7y\n"
                         "vsubw.z vf6, vf6, vf7w\n"
                         "vsubx.y vf6, vf0, vf5x\n"
                         "vsubz.y vf6, vf6, vf5z\n"
                         "vaddz.x vf6, vf7, vf7z\n"
                         "vsub.w vf6, vf0, vf0\n"
                         "vadd.w vf5, vf0, vf0\n"
                         "vmulw.xyz vf6, vf6, vf5w\n"
                         "vaddw.y vf6, vf6, vf0w\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(out), "r"(q) : "memory");
}

static inline void vscale(Vec4 *v, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v), "r"(s) : "memory");
}

static inline void vadd(Vec4 *out, Vec4 *a, Vec4 *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void vsub(Vec4 *out, Vec4 *a, Vec4 *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

int ReparentCharacterObj(void *obj)
{
    char buf[0x50] __attribute__((aligned(16)));
    char *c = GetCharacterClass(obj);
    int mode = *(int *)(c + 0x438);

    if (mode == MotRootDyn_XZFIT) {
        Vec4 up;
        Vec4 top;
        Vec4 bottom;
        Vec4 *u;
        Vec4 *pos;
        int *tbl;
        float one;
        char *k;
        u = &up;
        k = GetCharacterClass(obj);
        one = 1.0f;
        tbl = (int *)(*(short *)(k + 0x370) * 4 + *(int *)(k + 0xE38));
        pos = *(Vec4 **)(k + 0x134);
        quatUp(u, *(Vec4 **)(k + 0x13C));
        vscale(u, one);
        vadd(&top, pos, u);
        vsub(&bottom, pos, u);
        if (ClipCollisionDirect(buf, &top, &bottom, tbl)) {
            ParentLayoutObj(obj, buf);
            return 1;
        }
        ForceUnparentLayoutObj(obj);
        return 0;
    } else if (mode == MotRootDyn_EDGEPOINT || mode == MotRootDyn_EDGEXZ) {
        ForceUnparentLayoutObj(obj);
        /* The Original keeps three separate unparent exits; the asm stops cross-jumping. */
        __asm__ __volatile__("");
        return 0;
    } else if (mode == MotRootDyn_PARENTPOINTXZFIT) {
        s128 pos;
        s128 up;
        s128 top;
        s128 bottom;
        Vec4 *p;
        Vec4 *u;
        int *tbl;
        float one;
        char *k;
        k = GetCharacterClass(obj);
        GetGeometryPointerPosition(&pos, k + 0xC0);
        tbl = (int *)(*(short *)(k + 0x370) * 4 + *(int *)(k + 0xE38));
        p = (Vec4 *)&pos;
        one = 1.0f;
        u = (Vec4 *)&up;
        quatUp(u, *(Vec4 **)(k + 0x13C));
        vscale(u, one);
        vadd((Vec4 *)&top, p, u);
        vsub((Vec4 *)&bottom, p, u);
        if (ClipCollisionDirect(buf, (Vec4 *)&top, (Vec4 *)&bottom, tbl)) {
            ParentLayoutObj(obj, buf);
            return 1;
        }
        ForceUnparentLayoutObj(obj);
        return 0;
    }
    ForceUnparentLayoutObj(obj);
    {
        int r = 0;
        __asm__("" : "+r"(r));
        return r;
    }
}
