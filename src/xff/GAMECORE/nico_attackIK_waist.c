/* nico_attackIK_waist: Parked, 21 differing words (same size, 567 words; 34 before the dot-product asm moved its result through $2 itself, qmfc2 + mtc1 into an "=f" output), -O2 -G0, with or
   without -fno-strict-aliasing (34 both). Three of the 34 are relocated addends (RO_00181718,
   B_001A5B30) that try_compilers compares raw; the splice step should place them.
   Key shapes: cc is a reload spill at sp+0x130 and the two slerp sign tests go through
   reload-time slots 0x134/0x138 (GNU cast-to-union of a float dot4 result held in $f0);
   m = cc + 0x1C0 is computed before the second GetCharacterClass call (gives the separate
   addiu/lw 0); b1/b2 are bitfields read b1 then b2; quatRotate's asm has no clobber so CSE
   flushes and &cpos is rebuilt in s0 like the Original; &w->q is never held in a variable;
   the flag-path slerp copies its source inside the inline (path 2 copies Identity outside).
   Remaining: flag path slerp register numbering (Original lq into v1 and a3 = copy of s5 for
   out; ours v0/v1), and the decay path's float registers (Original rate in f1/time in f2,
   clamp result stored then copied to f1 for t; ours swaps f1/f2 and reloads w->rate) plus
   v0/v1/a1/a2 numbering in its slerp. Variants that fix the clamp (rt = w->rate before the
   time test, or rt read after the compare) cut the aligned diffs to 28 but drop the nop
   before the final setIdentity block, shifting the tail. */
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
extern char B_001A5B30[];
extern char RO_00181718[];
extern char *GetCharacterClass(int);
extern char *GetLayoutClass(int);
extern void iosJumpRecoverPoint(void *);
extern void GetQuaternionByAxisDirZY(void *, void *, void *);
extern void DivQuaternion(void *, void *, void *);
extern void adjustQuaternionYXZForLimit(void *, void *, float, float);
extern void GetStabYRotQuaternion(void *, void *);
extern void GetCharacterClassOptionNodeLocalQuaternionPos(void *, void *, void *, unsigned int, int);
extern void ExchangeLWQuaternion(void *, void *);
extern void StabilizeToYRotQuaternion(void *);
extern int ClipCollisionDirect(void *, void *, void *, void *);
extern void GetDifferencialQuaternionWithNoRegularize(void *, void *, void *, void *);
extern float getRatioFromInterp(float, float);

typedef struct { char pad[0x38]; int id; int pad3C; } Node;
typedef struct { Vec4 m[3]; Vec4 pos; } Mtx;
typedef struct { char pad0[8]; Node *nodes; } Skel;

typedef struct {
    int obj;
    Vec4 *q;
    Mtx *mtx;
    int bC;
    Skel *sk;
    int idx;
    unsigned int *h;
} WaistIK;

typedef struct {
    float yaw;
    float pitch;
    float speed;
    float time;
    unsigned int node;
} WaistPrm;

typedef struct {
    Vec4 pos;
    Vec4 q;
    int on;
    float rate;
    float time;
} WaistWork;

typedef struct {
    char pad[0x40];
    Vec4 pos;
} Hit;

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

static inline void quatRotate(void *out, void *v, void *q)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%2)\n"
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
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(out), "r"(v), "r"(q));
}

static inline void vecAdd3(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void scale3to(void *out, void *v, float m)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(v), "r"(m) : "memory");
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

#define q0 (*q0_)
#define dir (*dir_)
#define qz (*qz_)
#define cpos (*pos_)
#define qs (*qs_)
#define ql (*ql_)
#define p0 (*p0_)
#define p1 (*p1_)
#define hit (*hit_)
#define lpos (*lpos_)
#define lq (*lq_)
#define tmp (*tmp_)
#define d2 (*d2_)
#define qd (*qd_)
void nico_attackIK_waist(WaistIK *ik)
{
    Vec4 pad0[1];
    Vec4 q0_[1];
    Vec4 dir_[1];
    Vec4 qz_[1];
    Vec4 pos_[1];
    Vec4 qs_[1];
    Vec4 ql_[1];
    Vec4 p0_[1];
    Vec4 p1_[1];
    Hit hit_[1];
    Vec4 lpos_[1];
    Vec4 lq_[1];
    Vec4 tmp_[1];
    Vec4 d2_[1];
    Vec4 qd_[1];
    char *cc;
    char **m;
    WaistPrm *prm;
    WaistWork *w;
    unsigned int f;
    int b1, b2;
    int obj;
    float r;

    obj = ik->obj;
    prm = (WaistPrm *)dldResolve(ik->h);
    cc = GetCharacterClass(obj);
    m = (char **)(cc + 0x1C0);
    w = *(WaistWork **)(GetCharacterClass(obj) + 0x1110);
    b1 = ((struct { unsigned a:1, b1:1, b2:1; } *)(*m + 0x68))->b1;
    b2 = ((struct { unsigned a:1, b1:1, b2:1; } *)(*m + 0x68))->b2;
    if (ik->sk->nodes[ik->idx].id != -1)
        iosJumpRecoverPoint(RO_00181718);
    if (b1) {
        if (!b2) {
            vecSub(&dir, &w->pos, &ik->mtx[ik->idx].pos);
            dir.f[1] = 0.0f;
            vecNormalize(&dir, &dir);
            GetQuaternionByAxisDirZY(&qz, &dir, &YUnitVector);
            DivQuaternion(&q0, &qz, B_001A5B30);
            adjustQuaternionYXZForLimit(&q0, &q0, prm->yaw * 0.0174532924f, prm->pitch * 0.0174532924f);
            normalize4(&q0);
        } else {
            GetStabYRotQuaternion(&q0, &w->q);
        }
        if (dldResolve(&prm->node) != 0) {
            GetCharacterClassOptionNodeLocalQuaternionPos(&lq, &lpos, cc, *(unsigned int *)(dldResolve(&prm->node) + 8) & 0xFFFEFFFF, 1);
            ExchangeLWQuaternion(&ql, *(void **)(GetLayoutClass(obj) + 0x13C));
            quatMul(&qs, &w->q, &ql);
            StabilizeToYRotQuaternion(&qs);
            ExchangeLWQuaternion(&qs, &qs);
            quatRotate(&cpos, &lpos, &qs);
            vecAdd3(&cpos, &cpos, *(void **)(GetLayoutClass(obj) + 0x134));
            scale3to(&p0, &YUnitVector, 10.0f);
            scale3to(&p1, &YUnitVector, -10.0f);
            vecAdd3(&p0, &p0, &cpos);
            vecAdd3(&p1, &p1, &cpos);
            p0.f[3] = 1.0f;
            p1.f[3] = 1.0f;
            if (ClipCollisionDirect(&hit, &p0, &p1, gcGlobalVar + 0x238)) {
                vecSub(&tmp, &cpos, &ik->mtx[ik->idx].pos);
                vecSub(&d2, &hit.pos, &ik->mtx[ik->idx].pos);
                vecNormalize(&tmp, &tmp);
                vecNormalize(&d2, &d2);
                tmp.f[3] = 1.0f;
                d2.f[3] = 1.0f;
                GetDifferencialQuaternionWithNoRegularize(&qd, &d2, &tmp, &YUnitVector);
                normalize4(&qd);
                quatMul(&q0, &qd, &q0);
                normalize4(&q0);
            }
        }
        r = getRatioFromInterp(prm->speed, *(float *)(gcGlobalVar + 0x190));
        slerpQ(&tmp, &w->q, &q0, &w->q, r);
        quatMul(&ik->q[ik->idx], &w->q, &ik->q[ik->idx]);
        normalize4(&ik->q[ik->idx]);
        w->on = 1;
        return;
    }
    if (w->on) {
        w->rate = 1.0f;
        w->time = prm->time;
    }
    if (w->rate > 0.0f) {
        if (w->time > 0.0f)
            w->rate -= *(float *)(gcGlobalVar + 0x190) / w->time;
        else
            w->rate = 0.0f;
        { float r = w->rate; w->rate = (r >= 0.0f) ? r : 0.0f; }
        if (w->rate > 0.0f) {
            tmp.q = IdentityQuaternion.q;
            slerpQ(&tmp, &w->q, &w->q, &tmp, w->rate);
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
