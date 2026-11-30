#ifdef NONMATCHING /* 40 diffs: tail scheduling (gd/gd+0x40 kept in s0, the -2 mask hoisted above the 0x1C store, call-arg order); parent-chain walk matches; empty memory asm keeps the 0x1C/0xC0/0xEC stores and the 0x260 flag copy in order */
typedef int s128 __attribute__((mode(TI)));
typedef unsigned long long u64;

extern char *GetLayoutClass(void *);
extern char *GetCharacterClass(void *);
extern void *GetGeometryPointerObject(void *);
extern void SetGeoDispClassLightColMan(void *);
extern void iosScaleNormalLightMatrix(void *, void *, void *);
extern void iosCopyMatrix(void *, void *);
extern void glSetLightColor(void *);
extern void glSetLightVector(void *);

void CalcLightLayoutObj(void *obj)
{
    char *c = GetLayoutClass(obj);
    char *gd;
    char *gm;
    char *node;
    char *lc;
    void *cur;
    void *parent;
    void *po;
    char *ccur;
    char *cpo;

    if (*(u64 *)(*(char **)(c + 0x144) + 0x260) & 2) {
        gd = *(char **)(c + 0x140);
        cur = obj;
        parent = 0;
        node = GetLayoutClass(cur);
        lc = node;
        if (*(int *)(node + 0x124) == 0) {
            *(void **)(node + 0x198) = 0;
        } else {
        while (*(int *)(lc + 0x124) != 0) {
            po = GetGeometryPointerObject(lc + 0xC0);
            ccur = GetCharacterClass(cur);
            cpo = GetCharacterClass(po);
            lc = GetLayoutClass(po);
            if (cpo == 0 || lc == 0)
                break;
            if (ccur != 0 && *(short *)(cpo + 0x370) != 3 && *(short *)(ccur + 0x370) == 2)
                break;
            if (*(int *)(lc + 0x144) != 0) {
                parent = po;
                cur = parent;
            }
        }
        *(void **)(node + 0x198) = parent;
        }
        if (*(int *)(c + 0x198) != 0)
            return;
        {
            char *ld = *(char **)(c + 0x140);
            char *d = *(char **)(c + 0x144);
            float *m = *(float **)(c + 0x15C);
            char *geo = *(char **)(*(char **)d + 0x20);
            __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                                 "lqc2 vf14, 0x0(%1)\n"
                                 "lqc2 vf15, 0x10(%1)\n"
                                 "lqc2 vf16, 0x20(%1)\n"
                                 "lqc2 vf17, 0x30(%1)\n"
                                 "vmulax.xyzw ACC, vf14, vf8x\n"
                                 "vmadday.xyzw ACC, vf15, vf8y\n"
                                 "vmaddaz.xyzw ACC, vf16, vf8z\n"
                                 "vmaddw.xyzw vf10, vf17, vf0w\n"
                                 "sqc2 vf10, 0x0(%2)\n"
                                 : : "r"(geo + 0x20), "r"(m), "r"(ld + 0x10) : "memory");
        }
        gm = gd + 0x40;
        *(float *)(gd + 0x1C) = *(float *)(*(char **)(c + 0x144) + 0x250) * *(float *)(*(char **)(**(char ***)(c + 0x144) + 0x20) + 0x2C);
        __asm__ __volatile__("" ::: "memory");
        *(u64 *)(*(char **)(c + 0x140) + 0xC0) = (*(u64 *)(*(char **)(c + 0x140) + 0xC0) & ~1ULL) | ((unsigned short)(*(u64 *)(*(char **)(c + 0x144) + 0x260) >> 2) & 1);
        *(int *)(gd + 0xEC) = *(int *)(c + 0x130);
        __asm__ __volatile__("" ::: "memory");
        SetGeoDispClassLightColMan(gd);
        iosScaleNormalLightMatrix(gm, gm, c + 0x90);
        *(u64 *)(*(char **)(c + 0x144) + 0x260) = (*(u64 *)(*(char **)(c + 0x144) + 0x260) & ~8ULL) | ((u64)((unsigned char)(*(u64 *)(*(char **)(c + 0x140) + 0xC0) >> 1) & 1) << 3);
        __asm__ __volatile__("" ::: "memory");
        iosCopyMatrix(*(char **)(*(char **)(c + 0x144) + 0xC) + 0x50, gd + 0x80);
        iosCopyMatrix(*(char **)(*(char **)(c + 0x144) + 0xC) + 0x10, gm);
        glSetLightColor(*(char **)(*(char **)(c + 0x144) + 0xC) + 0x50);
        glSetLightVector(*(char **)(*(char **)(c + 0x144) + 0xC) + 0x10);
    }
}
#endif
