typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; int i[4]; } Vec4;

typedef struct {
    int chara;
    Vec4 *unk4;
    char *unk8;
    Vec4 *unkC;
    int unk10;
    int unk14;
    unsigned int *unk18;
    char pad1C[0xB4 - 0x1C];
    int unkB4;
    int unkB8;
} TailCtrl;

typedef struct {
    char pad0[0x68];
    unsigned int unk68;
} TailFlags;

typedef struct {
    Vec4 rot[0x14];
    Vec4 vel[0x14];
    Vec4 pos[0x14];
    int unk3C0;
    int unk3C4;
    float unk3C8;
} TailWork;

extern int *DldSysUndefSymbol;
extern int D_0017B8C4;
extern Vec4 ZUnitVector;
extern Vec4 YUnitVector;
extern char *GetCharacterClass(int);
extern void GetMotionMatrixOfTargetFromParent(char *, Vec4 *, int, Vec4 *, int, int, int);
extern void GetDifferencialQuaternionWithNoRegularize(Vec4 *, Vec4 *, Vec4 *, Vec4 *);
extern void GetLimitationQuaternion(Vec4 *, Vec4 *, float);

static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != DldSysUndefSymbol) ? (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

static inline void quatToMatrix(Vec4 *m, Vec4 *q)
{
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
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
                         "sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         : : "r"(m), "r"(q) : "memory");
}

static inline void setTrans(Vec4 *m, Vec4 *p)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(m), "r"(p) : "memory");
}

static inline void matInverse(Vec4 *dst, Vec4 *src)
{
    __asm__ __volatile__("lqc2 vf24, 0x30(%1)\n"
                         "vsubw.x vf25, vf0, vf0w\n"
                         "vmulx.xyz vf28, vf24, vf25x\n"
                         "vsub.w vf28, vf28, vf28\n"
                         "lq $8, 0x0(%1)\n"
                         "lq $9, 0x10(%1)\n"
                         "lq $10, 0x20(%1)\n"
                         "qmfc2.ni $11, vf0\n"
                         "pextlw $12, $9, $8\n"
                         "pextuw $13, $9, $8\n"
                         "pextlw $14, $11, $10\n"
                         "pextuw $15, $11, $10\n"
                         "pcpyld $8, $14, $12\n"
                         "pcpyud $9, $12, $14\n"
                         "pcpyld $10, $15, $13\n"
                         "pcpyud $11, $13, $15\n"
                         "qmtc2.ni $8, vf24\n"
                         "qmtc2.ni $9, vf25\n"
                         "qmtc2.ni $10, vf26\n"
                         "vmulax.xyzw ACC, vf24, vf28x\n"
                         "vmadday.xyzw ACC, vf25, vf28y\n"
                         "vmaddaz.xyzw ACC, vf26, vf28z\n"
                         "vmaddw.xyzw vf29, vf0, vf28w\n"
                         "vsub.w vf29, vf29, vf29\n"
                         "vadd.w vf29, vf29, vf0\n"
                         "sqc2 vf24, 0x0(%0)\n"
                         "sqc2 vf25, 0x10(%0)\n"
                         "sqc2 vf26, 0x20(%0)\n"
                         "sqc2 vf29, 0x30(%0)\n"
                         : : "r"(dst), "r"(src) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
}

static inline void matApply(Vec4 *out, Vec4 *m, Vec4 *v)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%2)\n"
                         "lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(out), "r"(m), "r"(v) : "memory");
}

static inline void normalize3(Vec4 *v)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v) : "memory");
}

static inline void scale3(Vec4 *v, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v), "r"(s) : "memory");
}

static inline void scale4(Vec4 *v, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v), "r"(s) : "memory");
}

static inline void normalize4(Vec4 *v)
{
    __asm__ __volatile__("lqc2 vf14, 0x0(%0)\n"
                         "vmul.xyzw vf15, vf14, vf14\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "vrsqrt Q, vf0w, vf15x\n"
                         "vwaitq\n"
                         "vmulq.xyzw vf15, vf14, Q\n"
                         "sqc2 vf15, 0x0(%0)\n"
                         : : "r"(v) : "memory");
}

static inline void normalize4nc(Vec4 *v)
{
    __asm__ __volatile__("lqc2 vf14, 0x0(%0)\n"
                         "vmul.xyzw vf15, vf14, vf14\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "vrsqrt Q, vf0w, vf15x\n"
                         "vwaitq\n"
                         "vmulq.xyzw vf15, vf14, Q\n"
                         "sqc2 vf15, 0x0(%0)\n"
                         : : "r"(v));
}

static inline void quatMul(Vec4 *out, Vec4 *a, Vec4 *b)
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
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline float dot4(Vec4 *a, Vec4 *b)
{
    float r;
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x0(%2)\n"
                         "vmul.xyzw vf15, vf14, vf15\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "qmfc2.ni $2, vf15
" "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
    return r;
}

static inline void lerp4(Vec4 *out, Vec4 *a, Vec4 *b, float t)
{
    __asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyzw ACC, vf5, vf7x\n"
                         "vmaddw.xyzw vf9, vf6, vf8w\n"
                         "sqc2 vf9, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b), "f"(t) : "$8", "memory");
}

#define CALC(a) GetMotionMatrixOfTargetFromParent((a)->unk8, (a)->unkC, (a)->unk10, (a)->unk4, (a)->unkB4, (a)->unkB8, (a)->unk14)

 /* Parked: 68 diffs, full length (380 words). Needs -fno-strict-aliasing, so D_0017B8C4 is reloaded after each quadword store as in the Original. The first 1.0f store goes through an empty asm, so the second rebuilds the constant instead of reusing $f1. q is a TImode scalar (its address is resolved late, so &q is rebuilt after GetDifferencialQuaternionWithNoRegularize instead of kept in $s2), and normalize4nc and GetLimitationQuaternion share one pointer to it. a, t and chara are pinned to the Original s-registers. Left: temp register numbering and scheduling in the address blocks. */
#ifdef NONMATCHING
void nico_calcTailGenealogicalNodeNext(TailCtrl *a_)
{
    register TailCtrl *a asm("$16") = a_;
    Vec4 m[4];
    Vec4 inv[4];
    Vec4 v;
    s128 qs;
    union { float f; int i; } d;
    register int chara asm("$18") = a->chara;
    register TailWork *t asm("$17") = *(TailWork **)(GetCharacterClass(chara) + 0x1118);
    float *lim = (float *)dldResolve(a->unk18);

    if (t->unk3C0 != 0) {
        if (((*(TailFlags **)(GetCharacterClass(chara) + 0x1C0))->unk68 >> 3) & 1) {
            Vec4 *e, *tgt, *pp, *prev;
            float r;

            CALC(a);
            e = &t->rot[D_0017B8C4];
            tgt = e + 0x29;
            prev = e - 1;
            pp = e + 0x28;
            r = *lim;
            pp->q = ((Vec4 *)(a->unk8 + (a->unk14 << 6) + 0x30))->q;
            { float one = 1.0f; __asm__("" : "+f"(one)); pp->f[3] = one; }
            quatToMatrix(m, prev);
            setTrans(m, pp);
            matInverse(inv, m);
            matApply(&v, inv, tgt);
            normalize3(&v);
            scale3(&v, -1.0f);
            v.f[3] = 1.0f;
            GetDifferencialQuaternionWithNoRegularize((Vec4 *)&qs, &v, &ZUnitVector, &YUnitVector);
            {
                Vec4 *qp = (Vec4 *)&qs;

                normalize4nc(qp);
                r = r * 0.017453293f;
                GetLimitationQuaternion(&a->unk4[a->unk14], qp, r + r);
            }
            quatMul(&t->rot[D_0017B8C4], &t->rot[D_0017B8C4] - 1, &a->unk4[a->unk14]);
            normalize4(&t->rot[D_0017B8C4]);
            t->vel[D_0017B8C4].q = a->unk4[a->unk14].q;
            CALC(a);
        } else {
            float s = t->unk3C8;
            if (0.0f < s) {
                Vec4 *p = &a->unk4[a->unk14];
                Vec4 *vel;

                m[0].q = p->q;
                vel = &t->vel[D_0017B8C4];
                d.f = dot4(vel, &m[0]);
                if (d.i < 0)
                    scale4(&m[0], -1.0f);
                lerp4(p, vel, &m[0], s);
                normalize4(&a->unk4[a->unk14]);
                CALC(a);
            } else {
                t->vel[D_0017B8C4].q = a->unk4[a->unk14].q;
            }
            t->pos[D_0017B8C4].q = ((Vec4 *)(a->unk8 + (a->unk14 << 6) + 0x30))->q;
            t->rot[D_0017B8C4].q = a->unkC[a->unk14].q;
        }
    } else {
        t->pos[D_0017B8C4].q = ((Vec4 *)(a->unk8 + (a->unk14 << 6) + 0x30))->q;
        t->rot[D_0017B8C4].q = a->unkC[a->unk14].q;
        t->vel[D_0017B8C4].q = a->unk4[a->unk14].q;
    }
    D_0017B8C4++;
}
#endif
