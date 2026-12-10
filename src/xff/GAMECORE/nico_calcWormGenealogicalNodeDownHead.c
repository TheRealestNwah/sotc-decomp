typedef int s128 __attribute__((mode(TI)));

extern int D_0017B8C8;
extern int D_0017B8CC;
extern char *GetSCRCharaAIWorkPtr(int);
extern char *GetCharacterClass(int);
extern void func_00129E10(void *, void *, int, void *, void *, void *, int);
extern void GetQuaternionByAxisDirZY(void *, void *, void *);
extern void GetMotionMatrix(int, int, int, int, int, int);
extern void nico_calcWormGenealogicalNodeHeadBase(void *);

#ifdef NONMATCHING /* 10 diffs with -fno-strict-aliasing (config/ee_cflags.json; 40 without, since gcc then hoists the second copy's m+0x14/m+8 int loads above the first quad sq). Structure, VU blocks and call arguments match. Pinning the tail counter to $3 stops gcc cross-jumping the two D_0017B8C8 += 1 tails. Left: v0/v1/a0/t3 choices and addu operand order in the stride-0x50/0x10 address adds. Reading D_0017B8C8 into idx before the 0xA20 address (permuter) saves one. 23 to 10: func_00129E10's m/s2/wk/wk arguments go through register pins set before the two quad copies (the Original sets them up there), the first idx and e are pinned to $v0/$a0, and the second e and the 0xA20 address are written offset first ((char *)(idx * 0x50 + (int)wk)) for the Original's addu operand order. Left: v0/v1 and t3/v1 choices in the second quad copy and the 0xA20 copy. */
void nico_calcWormGenealogicalNodeDownHead(char *m)
{
    char sp[0x20] __attribute__((aligned(16)));
    int s2 = *(int *)m;
    char *wk = (char *)(((int)GetSCRCharaAIWorkPtr(s2) + 0x41B3) & ~0xF);
    char *cc;
    char *e;
    int idx;

    *(char *)(wk + 0x129B) = 1;
    D_0017B8C8 = 0;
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
                         : : "r"(sp), "r"(wk + 0xA20) : "memory");
    if (*(signed char *)(wk + 0x129A) == 0) {
        {
        register char * pa1 __asm__("$5");
        register int pa2 __asm__("$6");
        register char * pa3 __asm__("$7");
        register char * pt0 __asm__("$8");
        cc = GetCharacterClass(s2);
        {
        register int i0 __asm__("$2") = D_0017B8C8;
        register char *e0 __asm__("$4");
        pa1 = m; pa2 = s2;
        e0 = wk + i0 * 0x50;
        *(s128 *)(wk + i0 * 0x10 + 0xC20) = *(s128 *)(e0 + 0x10);
        e = e0;
        }
        pa3 = wk; pt0 = wk;
        *(s128 *)(wk + D_0017B8C8 * 0x50 + 0x10) = *(s128 *)(*(char **)(m + 8) + (*(int *)(m + 0x14) << 6) + 0x30);
        func_00129E10(e + 0x70, pa1, pa2, pa3, pt0, cc, 1);
        }
        idx = D_0017B8C8;
        e = (char *)(idx * 0x50 + (int)wk);
        __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                             "lqc2 vf6, 0x0(%2)\n"
                             "vsub.xyz vf5, vf5, vf6\n"
                             "sqc2 vf5, 0x0(%0)\n"
                             : : "r"(sp + 0x10), "r"(e + 0x10), "r"(e + 0x60) : "memory");
        __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                             "vmul.xyz vf7, vf5, vf5\n"
                             "vmulax.w ACC, vf0, vf7x\n"
                             "vmadday.w ACC, vf0, vf7y\n"
                             "vmaddz.w vf7, vf0, vf7z\n"
                             "vrsqrt Q, vf0w, vf7w\n"
                             "vwaitq\n"
                             "vmulq.xyz vf5, vf5, Q\n"
                             "sqc2 vf5, 0x0(%0)\n"
                             : : "r"(sp + 0x10) : "memory");
        GetQuaternionByAxisDirZY((char *)*(int *)(m + 4) + *(int *)(m + 0x14) * 0x10, sp + 0x10, sp);
        GetMotionMatrix(*(int *)(m + 8), *(int *)(m + 0xC), *(int *)(m + 0x10), *(int *)(m + 4), *(int *)(m + 0xB4), *(int *)(m + 0xB8));
        *(s128 *)(wk + D_0017B8C8 * 0x10 + 0xA20) = *(s128 *)((char *)*(int *)(m + 4) + *(int *)(m + 0x14) * 0x10);
        idx = D_0017B8C8;
        e = (char *)(idx * 0x10 + (int)wk) + 0xA20;
        __asm__ __volatile__("lqc2 vf14, 0x0(%0)\n"
                             "vmul.xyzw vf15, vf14, vf14\n"
                             "vaddy.x vf15, vf15, vf15y\n"
                             "vaddz.x vf15, vf15, vf15z\n"
                             "vaddw.x vf15, vf15, vf15w\n"
                             "vrsqrt Q, vf0w, vf15x\n"
                             "vwaitq\n"
                             "vmulq.xyzw vf15, vf14, Q\n"
                             "sqc2 vf15, 0x0(%0)\n"
                             : : "r"(e) : "memory");
        { register int n __asm__("$3") = D_0017B8C8; D_0017B8CC = 0; D_0017B8C8 = n + 1; }
        return;
    }
    nico_calcWormGenealogicalNodeHeadBase(m);
    D_0017B8C8 += 1;
}
#endif
