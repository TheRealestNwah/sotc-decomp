/* Parked: 2 diffs with -fno-strict-aliasing (10 before), same size (158 words; Original continues into the split tail func_00047FD0, a tail call to func_000479F0). Animal path-follow step: updates velocity, compares the squared distances (VU0 sum of squares; vrsqrt .word, Q read by cfc2.ni) against a speed limit, advances the cursor at +0x340, and when it changes scans the path (+0x70) for the next point whose scaled distance fits, then picks a random duration and calls func_000479F0. The changed-cursor block comes first (cur != old), w+0x50 and the gcGlobalVar address are hoisted into locals before the scan loop, the cursor is re-read after the increment and pinned to a1, and 20.0f is one local shared by the divide and the last argument. The scan loop has its own qa2/lim2 (shared locals made them global pseudos and swapped the float registers), its distance asm is an inline vdist(w + 0x50, p60) with w+0x60 in a local, so only w+0x50 gets the loop copy. The path point is read offset first, (cur << 4) + path, with cur unpinned (10 to 5). The pointer the scan asm reads is an explicit copy qc of q50 made between gv and p60, kept distinct by an empty asm with a "+r" operand and passed to func_00047278, so q50 no longer prefers $a3 (5 to 2). Remaining: that copy is scheduled before the gcGlobalVar addiu instead of after it (24 statement orders and gv as an extra asm operand all give 2). */
#ifdef NONMATCHING
typedef int s128 __attribute__((mode(TI)));

extern char gcGlobalVar[];
extern void AI_UpdateVelocity(char *, float, float);
extern float AI_GetRandomRange(float, float);
extern void func_00046F48(char *, char *);
extern void func_00047278(char *, char *, char *, char *);
extern void func_00047C78(char *);
extern void func_000479F0(char *, char *, float, float, float);

static inline float vdist(void *a, void *b)
{
    float d;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d)
                         : "r"(a), "r"(b)
                         : "$2", "memory");
    return d;
}
void func_00047D88(char *o)
{
    char *w;
    int old;
    int cur;
    int hit;
    float qa;
    float qb;
    float lim;
    float qa2;
    float lim2;
    float r;
    float pa;
    float pb;
    char *p180;
    char *p190;
    char *p160;
    char *q50;
    char *gv;
    char *p60;
    char *qc;

    w = o + 0x100;
    old = *(int *)(o + 0x340);
    AI_UpdateVelocity(o + 0x358, 25.0f, 10.0f);
    p180 = o + 0x180;
    p190 = o + 0x190;
    p160 = o + 0x160;
    pb = *(float *)(w + 0xA4);
    pa = *(float *)(w + 0xA0);
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(qa)
                         : "r"(p180), "r"(p160)
                         : "$2", "memory");
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(qb)
                         : "r"(p190)
                         : "$2", "memory");
    lim = *(float *)(gcGlobalVar + 0x190) * *(float *)(o + 0x350);
    hit = 1;
    if (!(qa <= qb * lim) && !(pa < pb))
        hit = 0;
    if (hit != 0)
        *(int *)(o + 0x340) = *(int *)(o + 0x340) + 1;
    cur = *(int *)(o + 0x340);
    if (!(cur < *(int *)(o + 0x84)))
        return;
    if (cur != old) {
        *(s128 *)(w + 0x30) = *(s128 *)(w + 0x90);
        if (!(*(int *)(o + 0x340) < *(int *)(o + 0x84)))
            return;
        q50 = w + 0x50;
        gv = gcGlobalVar;
        qc = q50; __asm__("" : "+r"(qc));
        p60 = w + 0x60;
        do {
            *(s128 *)(w + 0x50) = *(s128 *)((cur << 4) + *(int *)(o + 0x70));
            qa2 = vdist(qc, p60);
            qa2 = qa2 / *(float *)(o + 0x358);
            *(float *)(w + 0xA0) = qa2;
            lim2 = *(float *)(gv + 0x190) * *(float *)(o + 0x350);
            *(float *)(w + 0xA4) = lim2;
            if (lim2 <= qa2)
                goto found;
            *(int *)(o + 0x340) = *(int *)(o + 0x340) + 1;
            cur = *(int *)(o + 0x340);
        } while (cur < *(int *)(o + 0x84));
    found:
        if (!(*(int *)(o + 0x340) < *(int *)(o + 0x84)))
            return;
        *(s128 *)(o + 0x310) = *(s128 *)q50;
        func_00047278(o, w, w + 0x60, qc);
    } else {
        func_00046F48(o, w);
    }
    func_00047C78(o);
    r = AI_GetRandomRange(0.3f, 0.6f);
    {
        float k = 20.0f;
        func_000479F0(o, o + 0x260, r, r * 3.1415927f / k, k);
    }
}
#endif
