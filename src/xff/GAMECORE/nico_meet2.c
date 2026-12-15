/* Meet2 head IK Source group: nico_Meet2Main and its collision callback func_00125B30, in
   Original order.

   nico_Meet2Main: meeting-event head IK step. Blends the head toward the target over the
   parameter's interpolation, casts a collision ray with the func_00125B30 callback, and on a
   hit builds the corrected orientation from the hit normal and clamps its euler angles. The
   second ray passes a70 through a pointer assigned in the argument list (a70p), the parent
   index is read twice instead of kept in a local, and cond is masked in a separate statement;
   together these give the Original's hit = 0 placement and flags register.

   func_00125B30: accepts every collision surface whose attribute class is not 0x30000000. */
typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; int i[4]; } Vec;

typedef struct {
    float rx, ry, rz;
    int pad;
    int init;
    int active;
    float blend;
} MeetEnt;

typedef struct {
    float scale;
    float time;
    float dist;
    float deg;
    int flag10;
    int flag14;
} MeetParam;

typedef struct {
    int obj;
    Vec *quats;
    void *p8;
    void *pC;
    char *skel;
    int idx;
    unsigned int *param;
    char pad1C[0x98];
    void *pB4;
    void *pB8;
} MeetWork;

extern char gcGlobalVar[];
extern int *DldSysUndefSymbol;
extern Vec ZUnitVector;
extern char *GetCharacterClass(int);
extern char **GetAnimationClass(int);
extern char *GetLayoutClass(int);
extern void GetEulerYXZFromQuaternion(void *, void *);
extern void GetQuaternionByEulerYXZ(void *, float, float, float);
extern void GetMotionMatrixOfTargetFromParent(void *, void *, void *, void *, void *, void *, int);
extern void GetMotionNodeQuaternionPos(void *, void *, int, int, int);
extern void GetMotionNodeQuaternionPosToolCoord(void *, void *, int, int, int);
extern int ClipCollisionDirectCallBackDoubleSide(void *, void *, void *, void *, int, int, int, int, int (*)(void *), int);
extern long *GetCollisionDBAttributeAdr(void *);
static int func_00125B30(void *);
extern void GetDifferencialQuaternionWithNoRegularize(void *, void *, void *, void *);

#define GV(o) (*(float *)(gcGlobalVar + (o)))

static inline void quatDirZ(void *d, void *q)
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
                         : : "r"(d), "r"(q) : "memory");
}

static inline void quatDirY(void *d, void *q)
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
                         : : "r"(d), "r"(q) : "memory");
}

static inline float vlen(void *v)
{
    float d;

    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(v) : "$2");
    return d;
}

static inline void scale3(void *d, void *a, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(s) : "memory");
}

static inline void vmul3(void *d, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vmul.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

static inline void vadd3(void *d, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

static inline void vsub3(void *d, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

static inline void vsub(void *d, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

static inline void normalize3(void *v)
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

static inline void normalize3m(void *v)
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
                         : "+r"(v) : : "memory");
}

static inline void vzero(void *d)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(d) : "memory");
}

static inline void quatToMatrix(void *out, void *quat)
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
                         : : "r"(out), "r"(quat) : "memory");
}

static inline void matInverse(void *dst, void *src)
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

static inline void matVec(void *d, void *m, void *v)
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
                         : : "r"(d), "r"(m), "r"(v) : "memory");
}

static inline char *dldParam(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != DldSysUndefSymbol) ? (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

void nico_Meet2Main(MeetWork *w)
{
    struct {
        Vec dirY;    /* 0x10 */
        Vec pos;     /* 0x20 */
        Vec toolq;   /* 0x30 */
        Vec tgt;     /* 0x40 */
        Vec q;       /* 0x50 */
        Vec dirZ;    /* 0x60 */
        Vec a70;
        Vec a80;
        Vec col;     /* 0x90 */
        Vec m[3];    /* 0xA0 */
        Vec hit;     /* 0xD0 */
        Vec dq;      /* 0xE0 */
        Vec aF0;
        Vec e0;      /* 0x100 */
        Vec e1;      /* 0x110 */
    } L;
    MeetParam *P;
    int obj;
    int **pp;
    char **anim;
    int idx;
    MeetEnt *E;
    int node;
    int idx64;
    int o16;
    char *nodes;
    float len;
    Vec *a70p;
    int cond;
    unsigned int flags;
    int hit;
    float lim;
    float d;
    float x;

    obj = w->obj;
    P = (MeetParam *)dldParam(w->param);
    pp = *(int ***)(GetCharacterClass(obj) + 0x1118);
    anim = GetAnimationClass(obj);
    idx = w->idx;
    E = (MeetEnt *)((char *)*pp + idx * 32);
    idx64 = idx << 6;
    node = *(int *)((char *)(idx64 + (int)*(char **)(w->skel + 8)) + 0x38);
    if (0.0f < E->blend) {
        if (0.0f < P->time)
            E->blend = E->blend - GV(0x190) / P->time;
        else
            E->blend = 0.0f;
        {
            float f = E->blend;
            if (!(0.0f <= f))
                f = 0.0f;
            E->blend = f;
        }
    }
    o16 = idx << 4;
    if (0.0f < E->blend) {
        GetEulerYXZFromQuaternion(&L.pos, (Vec *)((char *)w->quats + o16));
        x = E->rx * E->blend + L.pos.f[0] * (1.0f - E->blend);
        GetQuaternionByEulerYXZ((Vec *)((char *)w->quats + o16), x, L.pos.f[1], L.pos.f[2]);
    } else {
        __asm__ __volatile__("" : : : "memory");
    }
    GetMotionMatrixOfTargetFromParent(w->p8, w->pC, w->skel, w->quats, w->pB4, w->pB8, node);
    GetMotionMatrixOfTargetFromParent(w->p8, w->pC, w->skel, w->quats, w->pB4, w->pB8, w->idx);
    if (E->init == 0) {
        E->init = 1;
        goto end;
    }
    GetMotionNodeQuaternionPos(&L.q, &L.pos, obj, idx, 0);
    quatDirZ(&L.dirZ, &L.q);
    quatDirY(&L.dirY, &L.q);
    nodes = *(char **)(w->skel + 8);
    if (*(int *)((char *)(idx64 + (int)nodes) + 0x30) >= 0)
        scale3(&L.dirZ, &L.dirZ, vlen(nodes + *(int *)((char *)(idx64 + (int)nodes) + 0x30) * 64 + 0x10));
    else
        scale3(&L.dirZ, &L.dirZ, vlen(nodes + idx64 + 0x10));
    vmul3(&L.dirZ, &L.dirZ, GetLayoutClass(obj) + 0x90);
    len = vlen(&L.dirZ);
    vadd3(&L.tgt, &L.dirZ, &L.pos);
    L.tgt.f[3] = 1.0f;
    hit = 0;
    __asm__("" : "+r"(hit));
    GetMotionNodeQuaternionPosToolCoord(&L.toolq, &L.dirZ, obj, node, 0);
    flags = *(unsigned int *)(*anim + 0x68);
    cond = flags >> 3;
    cond = cond & 1;
    if (P->flag10 != 0 && ((flags >> 1) & 1))
        cond = 0;
    if (cond) {
        int r;
        scale3(&L.a70, &L.dirY, P->scale);
        vadd3(&L.a70, &L.a70, &L.tgt);
        scale3(&L.a80, &L.dirY, -P->dist);
        vadd3(&L.a80, &L.a80, &L.tgt);
        L.a70.f[3] = 1.0f;
        L.a80.f[3] = 1.0f;
        if (P->flag14 != 0)
            r = ClipCollisionDirectCallBackDoubleSide(&L.col, &L.a80, &L.a70, gcGlobalVar + 0x264, 1, 0, 0, 0, func_00125B30, 0);
        else
            r = ClipCollisionDirectCallBackDoubleSide(&L.col, &L.a80, a70p = &L.a70, gcGlobalVar + 0x238, 1, 0, 0, 0, func_00125B30, 0);
        if (r) {
            hit = 1;
            scale3(&L.dq, &L.dirY, P->dist);
            vadd3(&L.hit, &L.hit, &L.dq);
            vsub3(&L.tgt, &L.hit, &L.pos);
            normalize3(&L.tgt);
            scale3(&L.tgt, &L.tgt, len);
            vadd3(&L.tgt, &L.tgt, &L.pos);
            L.tgt.f[3] = 1.0f;
        }
    }
    if (hit) {
        {
            Vec *c = &L.col;
            __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(c) : "memory");
            __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                                 "lqc2 vf6, 0x0(%2)\n"
                                 "vsub.xyzw vf7, vf5, vf6\n"
                                 "sqc2 vf7, 0x0(%0)\n"
                                 : : "r"(c), "r"(&L.tgt), "r"(&L.pos) : "memory");
            __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                                 "vmul.xyz vf7, vf5, vf5\n"
                                 "vmulax.w ACC, vf0, vf7x\n"
                                 "vmadday.w ACC, vf0, vf7y\n"
                                 "vmaddz.w vf7, vf0, vf7z\n"
                                 "vrsqrt Q, vf0w, vf7w\n"
                                 "vwaitq\n"
                                 "vmulq.xyz vf5, vf5, Q\n"
                                 "sqc2 vf5, 0x0(%0)\n"
                                 : "+r"(c) : : "memory");
        }
        L.col.f[3] = 1.0f;
        {
            Vec *out = L.m;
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
                         : "+r"(out) : "r"(&L.toolq) : "memory");
        }
        vzero(&L.hit);
        matInverse(L.m, L.m);
        matVec(&L.col, L.m, &L.col);
        scale3(&L.col, &L.col, -1.0f);
        matVec(&L.aF0, L.m, &L.dirY);
        GetDifferencialQuaternionWithNoRegularize(&L.dq, &L.col, &ZUnitVector, &ZUnitVector);
        normalize4(&L.dq);
        lim = P->deg * 0.0174532930f * GV(0x190);
        GetEulerYXZFromQuaternion(&L.e0, (Vec *)((char *)w->quats + o16));
        GetEulerYXZFromQuaternion(&L.e1, &L.dq);
        x = L.e1.f[0];
        d = x - L.e0.f[0];
        if (lim < d)
            x = L.e0.f[0] + lim;
        else if (d < -lim)
            x = L.e0.f[0] - lim;
        GetQuaternionByEulerYXZ((Vec *)((char *)w->quats + o16), x, L.e0.f[1], L.e0.f[2]);
        E->active = 1;
        E->blend = 1.0f;
    } else {
        if (E->active != 0)
            E->blend = 1.0f;
        E->active = 0;
    }
end:
    GetEulerYXZFromQuaternion(E, (Vec *)((char *)w->quats + o16));
}

static int func_00125B30(void *collision)
{
    return (*GetCollisionDBAttributeAdr(collision) & 0x7C000000) != 0x30000000;
}
