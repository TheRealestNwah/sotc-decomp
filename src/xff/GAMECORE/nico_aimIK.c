/* nico_aimIK: Parked, 18 differing words (same size, 669 words; 32 before both dot-product asms moved their result through $2 themselves, qmfc2 + mtc1 into an "=f" output), -O2 -G0 (110 with
   -fno-strict-aliasing). Shares the IK helpers and tricks of nico_attackIK_waist.
   Key shapes: dot4's float result pinned to an FPU register and its sign tested through a
   GNU cast-to-union (gives the mtc1/swc1/lw round trip through reload slots 0x19C/0x1A0, so
   prm's spill lands at 0x198); the aim-path slerp needs $f1 (r is live in $f0) and the decay
   path $f0, hence dot4/dot4b and slerpQ/slerpQb; the decay clamp is
   r2 = w->rate; if (!(r2 >= 0)) r2 = 0; w->rate = r2; plus an asm using r2 so the store
   is not sunk into the branch delay slot (keeps &w->q in $v0 for the setIdentity tail);
   the Identity copy goes through an s128 pointer so w->rate is not reloaded after it;
   quatToMatrix/matInverse pin their destination to $v1 and the m[3] store to $v0.
   matInverse and matApply take the inverse through a pointer local (permuter find),
   which gives matInverse's addiu v1/s3 order.
   Remaining: the aim-path slerp register numbering
   (Original lq v1, tmp a3, out a2; ours v0/a2/v1, 11), the decay path's rate/time in
   f2/f1 instead of f1/f2 (7), w->rate reloaded instead of mov.s f1,f0 after the clamp
   (1), and the decay slerp's numbering (a/tmp in a1/v0 vs a2/a1, dot in v1 vs v0, 11). */
#ifdef NONMATCHING
typedef int s128 __attribute__((mode(TI)));
typedef union {
    s128 q;
    float f[4];
} Vec4 __attribute__((aligned(16)));

extern int DldSysUndefSymbol;
extern Vec4 IdentityQuaternion;
extern Vec4 YUnitVector;
extern char gcGlobalVar[];
extern char *GetCharacterClass(int);
extern void GetMotionMatrixOfTargetFromRoot(int, int, void *, void *, int, int, int);
extern void GetMotionNodeQuaternionPos(void *, void *, int, int, int);
extern void GetQuaternionByAxisDirZY(void *, void *, void *);
extern void GetQuaternionByEulerYXZ(void *, float, float, float);
extern void getTurnAndPitchFromDir(void *, float *, float *);
extern float adjustAngleForLimit(float, float);
extern float adjustAnglePI(float);
extern void ExchangeLWQuaternion(void *, void *);
extern void DivQuaternion(void *, void *, void *);
extern void SetQuaternionByAxisRotateV(void *, short, void *);
extern float iosGetACosfExact(float);
extern float getRatioFromInterp(float, float);

typedef struct { char pad[0x38]; int id; int pad3C; } Node;
typedef struct { char pad[0x30]; int id; char pad34[0xC]; } Node2;
typedef struct {
    char pad0[8];
    Node *nodes;
    char pad0C[0x18];
    Node2 *tab;
} Skel;

typedef struct {
    int obj;
    Vec4 *q;
    int b8;
    int bC;
    Skel *sk;
    int idx;
    unsigned int *h;
    char pad1C[0xB4 - 0x1C];
    int b4;
    int b8b;
} AimIK;

typedef struct {
    float yaw;
    float pitch;
    float speed;
    float time;
    unsigned int node;
} AimPrm;

typedef struct {
    Vec4 pos;
    Vec4 q;
    int on;
    float rate;
    float time;
} AimWork;

static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = (off != 0) ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != (int *)DldSysUndefSymbol) ? (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

static inline void quatMul(void *d, void *a, void *b)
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
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

static inline float dot4(void *a, void *b)
{
    register float r __asm__("$f1");
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x0(%2)\n"
                         "vmul.xyzw vf15, vf14, vf15\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "qmfc2.ni $2, vf15\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
    return r;
}

static inline float dot4b(void *a, void *b)
{
    register float r __asm__("$f0");
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x0(%2)\n"
                         "vmul.xyzw vf15, vf14, vf15\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "qmfc2.ni $2, vf15\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
    return r;
}

static inline void scale4(void *v, float m)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v), "r"(m) : "memory");
}

static inline void scale3(void *v, float m)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v), "r"(m) : "memory");
}

static inline void lerp4(void *out, void *a, void *b, float t)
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

static inline void normalize4(void *v)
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

static inline void setIdentity(void *v)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(v));
}

static inline void quatConj(void *v)
{
    __asm__ __volatile__("lqc2 vf11, 0x0(%0)\n"
                         "vsubw.x vf5, vf0, vf0w\n"
                         "vmulx.xyz vf11, vf11, vf5x\n"
                         "sqc2 vf11, 0x0(%0)\n"
                         : : "r"(v) : "memory");
}

static inline void quatDirZ(void *out, void *q)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vmr32.xyzw vf6, vf6\n"
                         "vmul.xyzw vf8, vf6, vf4\n"
                         "vsubx.z vf6, vf0, vf5x\n"
                         "vsuby.z vf6, vf6, vf5y\n"
                         "vaddw.y vf6, vf7, vf7w\n"
                         "vsuby.x vf6, vf8, vf8y\n"
                         "vsub.w vf6, vf0, vf0\n"
                         "vadd.w vf5, vf0, vf0\n"
                         "vmulw.xyz vf6, vf6, vf5w\n"
                         "vaddw.z vf6, vf6, vf0w\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(out), "r"(q) : "memory");
}

static inline void quatDirY(void *out, void *q)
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

static inline void vecSub(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void vecNormalize(void *dst, void *src)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(src) : "memory");
}

static inline void quatToMatrix(void *out_, void *quat)
{
     register void *out __asm__("$3") = out_; 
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
                         : : "r"(out), "r"(quat) : "memory");
}

static inline void matInverse(void *dst_, void *src)
{
     register void *dst __asm__("$3") = dst_; 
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

static inline void matApply(void *out, void *m, void *v)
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

static inline void slerpQ(Vec4 *b, Vec4 *out, Vec4 *a, Vec4 *src, float t)
{
    float d;
    b->q = src->q;
    d = dot4(a, b);
    if (((union { float f; int i; })d).i < 0)
        scale4(b, -1.0f);
    lerp4(out, a, b, t);
    normalize4(out);
}
static inline void slerpQb(Vec4 *b, Vec4 *out, Vec4 *a, Vec4 *src, float t)
{
    float d;
     b->q = src->q; 
    d = dot4b(a, b);
    if (((union { float f; int i; })d).i < 0)
        scale4(b, -1.0f);
    lerp4(out, a, b, t);
    normalize4(out);
}
static inline int isActive(char *cc)
{
    char *p;
    int i;

    p = *(char **)(cc + 0x30C);
    if ((*(unsigned int *)(*(char **)(cc + 0x1C0) + 0x68) >> 1) & 1)
        return 1;
    for (i = 0; i < *(int *)(cc + 0x3FC); i++, p += 0x80) {
        char *o = *(char **)(p + 4);
        if (o != 0 && *(int *)(p + 0x44) != -2 && ((*(unsigned int *)(o + 0x68) >> 1) & 1))
            return 1;
    }
    return 0;
}

void nico_aimIK(AimIK *ik)
{
    Vec4 pad0[1];
    Vec4 q0, pos0, pos1, q1, qa, dir, dirZ, qe, qz, v;
    Vec4 inv[4];
    Vec4 m[4];
    Vec4 up, qb, qc, qd, qr, tmp;
    float yaw, pitch;
    AimPrm *prm;
    AimWork *w;
    char *tgt;
    char *cc;
    int obj;

    obj = ik->obj;
    prm = (AimPrm *)dldResolve(ik->h);
    cc = GetCharacterClass(obj);
    w = *(AimWork **)(GetCharacterClass(obj) + 0x1110);
    tgt = dldResolve(&prm->node);
    if (isActive(cc)) {
        GetMotionMatrixOfTargetFromRoot(ik->b8, ik->bC, ik->sk, ik->q, ik->b4, ik->b8b, ik->sk->nodes[ik->idx].id);
        GetMotionMatrixOfTargetFromRoot(ik->b8, ik->bC, ik->sk, ik->q, ik->b4, ik->b8b, ik->sk->tab[*(unsigned int *)(tgt + 8) & 0xFFFEFFFF].id);
        GetMotionNodeQuaternionPos(&q0, &pos0, obj, ik->sk->nodes[ik->idx].id, 1);
        GetMotionNodeQuaternionPos(&q1, &pos1, obj, *(int *)(tgt + 8), 1);
        quatDirZ(&dirZ, &q1);
        vecSub(&dir, &w->pos, &pos1);
        vecNormalize(&dir, &dir);
        dir.f[3] = 1.0f;
        GetQuaternionByAxisDirZY(&qz, &dirZ, &YUnitVector);
        quatToMatrix(m, &qz);
         { register void *pm __asm__("$2") = &m[3]; __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(pm)); } 
        {
            Vec4 *ip = inv;

            matInverse(ip, m);
            matApply(&v, ip, &dir);
        }
        getTurnAndPitchFromDir(&v, &yaw, &pitch);
        yaw = adjustAngleForLimit(yaw, prm->yaw * 0.0174532925f);
        pitch = adjustAngleForLimit(pitch, prm->pitch * 0.0174532925f);
        GetQuaternionByEulerYXZ(&qe, pitch, yaw, 0.0f);
        quatDirZ(&v, &qe);
        matApply(&dir, m, &v);
        ExchangeLWQuaternion(&q0, &q0);
        ExchangeLWQuaternion(&q1, &q1);
        quatDirY(&up, &q1);
        scale3(&dirZ, -1.0f);
        scale3(&dir, -1.0f);
        GetQuaternionByAxisDirZY(&qb, &dirZ, &up);
        GetQuaternionByAxisDirZY(&qc, &dir, &up);
        DivQuaternion(&qa, &qc, &qb);
        normalize4(&qa);
        DivQuaternion(&qd, &q1, &q0);
        quatMul(&qa, &qd, &qa);
        quatConj(&qd);
        quatMul(&qa, &qa, &qd);
        normalize4(&qa);
        DivQuaternion(&qr, &qa, &w->q);
        normalize4(&qr);
        SetQuaternionByAxisRotateV(&qr, (short)(int)(adjustAnglePI(2.0f * iosGetACosfExact(qr.f[3])) * 32768.0f / 3.1415926f), &qr);
        normalize4(&qr);
        {
            float r = getRatioFromInterp(2.0f * iosGetACosfExact(qr.f[3]) / (prm->speed * 0.0174532925f), *(float *)(gcGlobalVar + 0x190));
            float h = 0.5f;
            if (r > h)
                r = h;
            slerpQ(&tmp, &w->q, &qa, &w->q, r);
        }
        quatMul(&ik->q[ik->idx], &w->q, &ik->q[ik->idx]);
        normalize4(&ik->q[ik->idx]);
        w->on = 1;
        return;
    }
    if (w->on != 0) {
        w->rate = 1.0f;
        w->time = prm->time;
    }
     if (w->rate > 0.0f) { 
         if (w->time > 0.0f) 
             w->rate = w->rate - *(float *)(gcGlobalVar + 0x190) / w->time; 
        else
            w->rate = 0.0f;
          { float r2 = w->rate; if (!(r2 >= 0.0f)) r2 = 0.0f; w->rate = r2;  __asm__ __volatile__("" :: "f"(r2));  } 
          if (w->rate > 0.0f) { 
             *(s128 *)&tmp = IdentityQuaternion.q; 
            slerpQb(&tmp, &w->q, &w->q, &tmp, w->rate);
            quatMul(&ik->q[ik->idx], &w->q, &ik->q[ik->idx]);
            normalize4(&ik->q[ik->idx]);
            w->on = 0;
            return;
        }
    }
    setIdentity(&w->q);
    w->on = 0;
}
#endif
