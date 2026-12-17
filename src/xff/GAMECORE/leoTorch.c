/* Parked: 20 differing words, same size (150 words). The torch loop: while the target is
 * within 2.0 of the torch holder, places the torch at the tool coordinate rotated half a
 * turn about Y and attaches it when within 1.0. The VU0 work goes through static inline
 * helpers (vdist, qmul, vscale, qposmul) so loop invariant motion hoists the constants and
 * sp+N pointers. pc is a real loop variable: vscale and qposmul write through it and it is
 * reset to &c inside the if, so loop.c hoists a second copy of &c (the Original's
 * s0 = s2 after the second p0 load) for vdist; setting pc before the first p0 load and the
 * other pointer locals between the two p0 loads gives the Original's preheader. Remaining:
 * the pc reset lands after the second vdist instead of right after the qposmul asm (written
 * there, cse folds vdist's &c into pc and nothing is hoisted), and the hoisted &c and &rq
 * registers are swapped (s5/s2 vs s2/s5). SetQuaternionByAxisRotateVWithNoRegularize gets
 * &rq through an empty asm (opaque), so it is a fresh sp+0x50 like the Original instead of
 * the hoisted copy; that also fixed the tg/ppos registers (26 -> 20). The do/while (0) around the
 * block after GetMotionNodeQuaternionPosToolCoord is a permuter find (29 -> 26). */
#ifdef NONMATCHING
typedef int s128 __attribute__((mode(TI)));

typedef union {
    struct {
        float x, y, z, w;
    };
    s128 q;
} Vec;

extern char gcGlobalVar[];
extern Vec ZUnitVector;
extern Vec YUnitVector;
extern int *ScrParam_leoTorchLimit;
extern int isysGetThisSubThread(void);
extern int SCRGetFirstObj(void *);
extern char *GetLayoutClass(int);
extern void GetMotionNodeQuaternionPosToolCoord(void *, void *, int, int, int);
extern void SetQuaternionByAxisRotateVWithNoRegularize(void *, int, void *);
extern void torchAttached(int, float);
extern void scrRunM(int);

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

static inline void qmul(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf11, 0x0(%1)\n"
                         "lqc2 vf12, 0x0(%2)\n"
                         "vmul.xyzw vf13, vf11, vf12\n"
                         "vaddy.x vf13, vf13, vf13y\n"
                         "vaddz.x vf13, vf13, vf13z\n"
                         "vsubx.w vf13, vf13, vf13x\n"
                         "vmulw.xyz vf14, vf12, vf11w\n"
                         "vmulw.xyz vf15, vf11, vf12w\n"
                         "vopmula.xyz ACC, vf12, vf11\n"
                         "vopmsub.xyz vf16, vf11, vf12\n"
                         "vadd.xyz vf13, vf14, vf15\n"
                         "vadd.xyz vf13, vf13, vf16\n"
                         "sqc2 vf13, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(a), "r"(b)
                         : "memory");
}

static inline void vscale(void *out, void *in, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         :
                         : "r"(in), "r"(s), "r"(out)
                         : "memory");
}

static inline void qposmul(void *v0_, void *q, void *pos)
{
    register void *v __asm__("$2") = v0_;
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "lqc2 vf18, 0x0(%2)\n"
                         "vmove.w vf18, vf0\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%1)\n"
                         "vmr32.w vf14, vf0\n"
                         "vmr32.w vf15, vf0\n"
                         "vmr32.w vf16, vf0\n"
                         "vopmula.xyz ACC, vf11, vf12\n"
                         "vmadd.xyz vf11, vf0, vf0\n"
                         "vmadd.xyz vf10, vf11, vf12\n"
                         "vmul.xyz vf13, vf11, vf10\n"
                         "vopmula.xyz ACC, vf11, vf10\n"
                         "vmaddw.xyz vf15, vf10, vf11w\n"
                         "vmsubw.xyz vf16, vf10, vf11w\n"
                         "vopmula.xyz ACC, vf13, vf12\n"
                         "vmadd.xyz vf17, vf13, vf12\n"
                         "vopmula.xyz ACC, vf15, vf12\n"
                         "vmadd.xyz vf15, vf0, vf0\n"
                         "vsub.xyz vf14, vf12, vf17\n"
                         "vmove.yz vf17, vf14\n"
                         "vmove.y vf14, vf16\n"
                         "vmove.y vf16, vf15\n"
                         "vmove.y vf15, vf17\n"
                         "vmove.z vf14, vf15\n"
                         "vmove.z vf15, vf16\n"
                         "vmove.z vf16, vf17\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf18, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         :
                         : "r"(v), "r"(q), "r"(pos)
                         : "memory");
}

static inline Vec *opaque(Vec *p)
{
    Vec *t_;
    __asm__("" : "=r"(t_) : "0"(p));
    return t_;
}

void leoTorch(void)
{
    Vec p0;
    Vec p1;
    Vec pos;
    Vec c;
    Vec q;
    Vec rq;
    float d;
    int th;
    int tg;
    char *layTh;
    char *layTg;
    Vec *pz; Vec *pc; Vec *pp1; Vec *prq; Vec *pq; Vec *ppos;

    th = isysGetThisSubThread();
    tg = SCRGetFirstObj(gcGlobalVar + 0x2B0);
    layTh = GetLayoutClass(th);
    layTg = GetLayoutClass(tg);
    pc = &c;
    p0.q = **(s128 **)(layTh + 0x134);
    pz = &ZUnitVector; pp1 = &p1; prq = &rq; pq = &q; ppos = &pos;
    p0.q = **(s128 **)(layTh + 0x134);
    while (1) {
        p1.q = **(s128 **)(layTg + 0x134);
        if (vdist(&p0, pp1) < 2.0f) {
            GetMotionNodeQuaternionPosToolCoord(pq, ppos, tg, 0x10000, 1);
            do {
                SetQuaternionByAxisRotateVWithNoRegularize(opaque(&rq), -0x8000, &YUnitVector);
                qmul(pq, pq, prq);
                vscale(pc, pz, 0.65f);
                c.w = 1.0f;
                qposmul(pc, pq, ppos);
                d = vdist(&p0, &c);
                pc = &c;
            } while (0);
            if (d < 1.0f)
                torchAttached(tg, *(float *)(ScrParam_leoTorchLimit + 1));
        }
        scrRunM(1);
    }
}
#endif
