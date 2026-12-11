/* Parked: 113 diffs. Collision clip plus surface normal refresh: after ClipCollisionDB hits, key[1] < 0 selects the layout-class surface table (cls+0x174 +0x24, 96-byte entries) and otherwise the collision tree (cls+0x184 +0x20, 144-byte nodes) with func_0009AE78. When the entry is not yet marked it rebuilds the plane at dst with VU0 (cross product of the three corner points, normalised, w = -dot) and calls EntryModifiedManager. Either way the plane quad is copied to a1. Remaining: the first-branch address arithmetic is scheduled before the key[1] test in ours, and some temps are allocated differently. */
#ifdef NONMATCHING
extern int ClipCollisionDB(int, int, int, int *);
extern void *GetLayoutClass(int);
extern void func_000999E0(int *, int *, void *, int, int);
extern void func_0009AE78(int *, int *, int, int, int, int, int, int);
extern void EntryModifiedManager(void *, int);

int func_000A3F00(int a0, int a1_, int a2, int a3, int *key)
{
    int hit;
    int *s0p;
    int idx, kind, packed;
    char *cls;
    char *entry;
    char *rec;
    float *dst;
    int p1[4];
    int p2[4];
    int q1[4];
    int q2[8];

    hit = ClipCollisionDB(a0, a2, a3, key);
    if (hit == 0)
        return 0;
    kind = key[1] & 0xFFFFFF;
    idx = ((unsigned)key[1] >> 24) & 0x7F;
    cls = (char *)GetLayoutClass(key[0]);
    if (key[1] < 0) {
        entry = (char *)*(int *)(*(int *)(cls + 0x174) + 0x24) + idx * 96 + 0x30;
        rec = (char *)*(int *)(entry + 0x14);
        dst = (float *)(rec + kind * 16);
        if (*(unsigned char *)(*(int *)(entry + 8) + kind) == 0) {

        func_000999E0(p1, p2, cls, idx, kind);
        __asm__ __volatile__("lqc2 vf29, 0x0(%0)\n" : : "r"(p1[0]) : "memory");
        __asm__ __volatile__("lqc2 vf30, 0x0(%0)\n"
                         "vsub.xyzw vf31, vf29, vf30\n"
                         "vmove.xyzw vf18, vf31\n"
                         "vmove.xyzw vf29, vf30\n"
                         : : "r"(p1[1]) : "memory");
        __asm__ __volatile__("lqc2 vf30, 0x0(%0)\n"
                         "vsub.xyzw vf31, vf29, vf30\n"
                         "vmove.xyzw vf29, vf18\n"
                         "vmove.xyzw vf30, vf31\n"
                         "vopmula.xyz ACC, vf29, vf30\n"
                         "vopmsub.xyz vf31, vf30, vf29\n"
                         "vsub.w vf31, vf31, vf31\n"
                         "vmove.xyzw vf29, vf31\n"
                         "vmul.xyz vf7, vf29, vf29\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf29, vf29, Q\n"
                         "vmove.xyzw vf31, vf29\n"
                         "sqc2 vf31, 0x0(%1)\n"
                         : : "r"(p1[2]), "r"(dst) : "memory");
        __asm__ __volatile__("lqc2 vf4, 0x0(%0)\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "vmul.xyz vf5, vf4, vf5\n"
                         "vaddy.x vf5, vf5, vf5y\n"
                         "vaddz.x vf5, vf5, vf5z\n"
                         "vsubw.xyzw vf6, vf0, vf0w\n"
                         "vsubx.w vf4, vf6, vf5x\n"
                         "sqc2 vf4, 0x0(%0)\n"
                         : : "r"(dst), "r"(p1[0]) : "memory");
        EntryModifiedManager(entry, kind);
        }
    } else {
        char *g = *(char **)(*(char **)(cls + 0x184) + 0x20);
        char *tab = *(char **)(g + 8);
        char *q;
        entry = (char *)*(int *)(cls + 0x174) + 0x58;
        idx = *(int *)(*(int *)(tab + idx * 144 + 0x54) + kind * 4);
        dst = (float *)(*(char **)(entry + 0x14) + idx * 16);
        if (*(unsigned char *)(*(int *)(entry + 8) + idx) == 0) {

        q = *(char **)(cls + 0x154 + 0x20);
        func_0009AE78(q1, q2, (int)(q + 0x28), *(int *)(q + 0x24), *(int *)(cls + 0x154 + 8), (int)tab, *(int *)(g + 0x14), *(int *)(g + 0x18) + idx * 64);
        __asm__ __volatile__("lqc2 vf29, 0x0(%0)\n" : : "r"(q1[0]) : "memory");
        __asm__ __volatile__("lqc2 vf30, 0x0(%0)\n"
                         "vsub.xyzw vf31, vf29, vf30\n"
                         "vmove.xyzw vf18, vf31\n"
                         "vmove.xyzw vf29, vf30\n"
                         : : "r"(q1[1]) : "memory");
        __asm__ __volatile__("lqc2 vf30, 0x0(%0)\n"
                         "vsub.xyzw vf31, vf29, vf30\n"
                         "vmove.xyzw vf29, vf18\n"
                         "vmove.xyzw vf30, vf31\n"
                         "vopmula.xyz ACC, vf29, vf30\n"
                         "vopmsub.xyz vf31, vf30, vf29\n"
                         "vsub.w vf31, vf31, vf31\n"
                         "vmove.xyzw vf29, vf31\n"
                         "vmul.xyz vf7, vf29, vf29\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf29, vf29, Q\n"
                         "vmove.xyzw vf31, vf29\n"
                         "sqc2 vf31, 0x0(%1)\n"
                         : : "r"(q1[2]), "r"(dst) : "memory");
        __asm__ __volatile__("lqc2 vf4, 0x0(%0)\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "vmul.xyz vf5, vf4, vf5\n"
                         "vaddy.x vf5, vf5, vf5y\n"
                         "vaddz.x vf5, vf5, vf5z\n"
                         "vsubw.xyzw vf6, vf0, vf0w\n"
                         "vsubx.w vf4, vf6, vf5x\n"
                         "sqc2 vf4, 0x0(%0)\n"
                         : : "r"(dst), "r"(q1[0]) : "memory");
        EntryModifiedManager(entry, idx);
        }
    }
    *(int __attribute__((mode(TI))) *)a1_ = *(int __attribute__((mode(TI))) *)dst;
    return hit;
}
#endif
