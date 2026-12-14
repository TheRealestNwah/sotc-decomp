/* Parked: 5 differing words, same size (262 words). Builds the human controller's temporary
   move work: the body matrix from the character quaternion (chr + 0x470), its inverse, then
   the passage path, and steers toward the next point or restores the locked passage data.
   Register naming follows the Original once the two work-pointer copies are pinned to $s3/$s5
   and the matrix pointer, shared by the in-place inverse, iosInverseMatrix and the later
   matrix apply, is one variable pinned to $s4 (archived draft 70 -> 5). Remaining: the
   Original sets $f20 = 0 before the iosInverseMatrix call and stores st into the work after
   setting up func_0010AE08's argument; a zero local, barriers and comma forms do not move them. */
#ifdef NONMATCHING
typedef int u128 __attribute__((mode(TI)));
typedef struct { float x, y, z, w; } Vec4 __attribute__((aligned(16)));
typedef struct { long long d[4]; } Save;
typedef struct {
    int *state;
    int path;
    int obj;
    int w0;
    int w1;
    char *chr;
    int layout;
    void *in;
    Vec4 mtx[4];
    Vec4 inv[4];
    char padA0[0xC0 - 0xA0];
    char mp[8];
    int fC8;
    char *st;
    Vec4 fD0;
    Vec4 fE0;
    Vec4 fF0;
    Vec4 f100;
    Vec4 f110;
    char pad120[0x144 - 0x120];
    int f144;
    char pad148[8];
    Vec4 f150;
} Work;

extern Vec4 fltMaxVector;
extern void _initBaseMoveTmpWork(int, Work *, char *, char *);
extern void iosInverseMatrix(Vec4 *, Vec4 *);
extern void func_0010AE08(Work *);
extern void SCRCharaTurnDirectInput(int, float);
extern void _initMovePathWork(Work *, float, void *);
extern int _compPassagePos(Work *);
extern void func_0010B6B0(char *);
extern void func_0010B200(Vec4 *, Vec4 *, int, int, Work *);
extern void setLockPassageWork(char *, int);
extern int chkAttainExecLayout(void *, int, int, void *);
static inline void vecSub(Vec4 *d, Vec4 *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

static inline float vecLength(Vec4 *v)
{
    float r;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(v) : "$2");
    return r;
}

static inline void vecNormalize(Vec4 *v)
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

static inline float vecDot(Vec4 *a, Vec4 *b)
{
    float r;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
    return r;
}

static inline void vecScale(Vec4 *d, Vec4 *a, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(s) : "memory");
}

static inline void applyMatrix(void *d, void *m, void *v)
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


void updateHumanCtrlWork(int obj, char *st, char *path)
{
    Work w;
    Vec4 tmp;
    Save save;
    register Work *p asm("$19") = &w;
    register Work *q asm("$21") = &w;
    register Vec4 *mt asm("$20");

    __asm__("" : "+r"(p), "+r"(q));

    _initBaseMoveTmpWork(obj, &w, st, path);
    {
        register Vec4 *mA __asm__("$3") = w.mtx;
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
                             "addiu %0, %0, 0x30\n"
                             "sqc2 vf0, 0x0(%0)\n"
                             : "+r"(mA) : "r"(w.chr + 0x470) : "memory");
    }
    mt = q->mtx;
    {
        register int t0 __asm__("$8"), t1 __asm__("$9"), t2 __asm__("$10"), t3 __asm__("$11"), t4 __asm__("$12"), t5 __asm__("$13"), t6 __asm__("$14"), t7 __asm__("$15");
        __asm__ __volatile__("lqc2 vf24, 0x30(%8)\n"
                             "vsubw.x vf25, vf0, vf0w\n"
                             "vmulx.xyz vf28, vf24, vf25x\n"
                             "vsub.w vf28, vf28, vf28\n"
                             "lq %0, 0x0(%8)\n"
                             "lq %1, 0x10(%8)\n"
                             "lq %2, 0x20(%8)\n"
                             "qmfc2.ni %3, vf0\n"
                             "pextlw %4, %1, %0\n"
                             "pextuw %5, %1, %0\n"
                             "pextlw %6, %3, %2\n"
                             "pextuw %7, %3, %2\n"
                             "pcpyld %0, %6, %4\n"
                             "pcpyud %1, %4, %6\n"
                             "pcpyld %2, %7, %5\n"
                             "pcpyud %3, %5, %7\n"
                             "qmtc2.ni %0, vf24\n"
                             "qmtc2.ni %1, vf25\n"
                             "qmtc2.ni %2, vf26\n"
                             "vmulax.xyzw ACC, vf24, vf28x\n"
                             "vmadday.xyzw ACC, vf25, vf28y\n"
                             "vmaddaz.xyzw ACC, vf26, vf28z\n"
                             "vmaddw.xyzw vf29, vf0, vf28w\n"
                             "vsub.w vf29, vf29, vf29\n"
                             "vadd.w vf29, vf29, vf0\n"
                             "sqc2 vf24, 0x0(%8)\n"
                             "sqc2 vf25, 0x10(%8)\n"
                             "sqc2 vf26, 0x20(%8)\n"
                             "sqc2 vf29, 0x30(%8)\n"
                             : "=&r"(t0), "=&r"(t1), "=&r"(t2), "=&r"(t3), "=&r"(t4), "=&r"(t5), "=&r"(t6), "=&r"(t7)
                             : "r"(mt) : "memory");
    }
    iosInverseMatrix(q->inv, mt);
    p->st = st;
    func_0010AE08(p);
    SCRCharaTurnDirectInput(obj, 0.0f);
    _initMovePathWork(p, *(float *)(st + 0x34), p->mp);
    if (_compPassagePos(p)) {
        *(u128 *)(st + 0x10) = *(u128 *)q->w0;
        func_0010B6B0(st);
    }
    if (*(int *)(st + 4) == 0) {
        *(u128 *)(st + 0x10) = *(u128 *)&fltMaxVector;
        func_0010B6B0(st);
        return;
    }
    if (q->w0 == 0)
        return;
    if (q->w1 != 0) {
        float len;
        vecSub(&tmp, &p->f100, &p->f110);
        tmp.y = 0.0f;
        len = vecLength(&tmp);
        vecScale(&tmp, &tmp, 1.0f / len);
        vecDot(&tmp, &p->fD0);
        if (p->fC8 == 0)
            func_0010B200(&p->f100, &p->fE0, 0, 0, p);
        else
            func_0010B200(&p->f100, &p->fF0, 0, 0, p);
        return;
    }
    save = *(Save *)(path + 0x3E0);
    if (*(int *)(path + 0xE0) == 0)
        setLockPassageWork(path, 1);
    else
        setLockPassageWork(path, 0);
    if (*(int *)(q->chr + 0x750) == *(int *)(st + 0x20) && chkAttainExecLayout(path, q->w0, q->layout, q->chr) == 1) {
        setLockPassageWork(path, 0);
    } else if (p->f144 != 0) {
        applyMatrix(&tmp, mt, &p->f150);
        tmp.y = 0.0f;
        vecNormalize(&tmp);
        func_0010B200(&p->f100, &tmp, 0, 1, p);
    } else {
        func_0010B200(&p->f100, &p->fD0, 0, 1, p);
    }
    if (*(int *)(path + 0xE0) == 0)
        *(Save *)(path + 0x3E0) = save;
}
#endif
