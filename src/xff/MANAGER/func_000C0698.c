#include "vu0.h"

typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;

typedef union GWork {
    struct {
        char pad0[0xA8];
        union GWork *next;
    } s;
} GWork;

typedef struct GWorkList {
    int num;
    GWork *head;
    GWork *tail;
} GWorkList;

typedef struct { Vec4 vel; Vec4 mtx[4]; } Move;

extern float *D_001370D8;
extern GWorkList B_001499B0;
extern Vec4 ZeroVector;
extern int func_000C5DF0(char *);
extern void iosUnitMatrix(void *);
extern Vec4 *GetWindVector(int, void *);
extern float iosGetRandom(void);
extern void func_000C6170(char *, char *);
extern int func_000C17C8(char *, char *, char *, char *, char *, char *);
extern void func_000C0F18(char *, char *, char *, char *, char *, char *);

#define F(b, o) (*(float *)((b) + (o)))
#define I(b, o) (*(int *)((b) + (o)))
#define Q(b, o) (((Vec4 *)((b) + (o)))->q)

static inline void quatRotation(void *dst, void *q)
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
                         : : "r"(dst), "r"(q) : "memory");
}

static inline void quatMatrix(void *dst, void *q, void *t)
{
    quatRotation(dst, q);
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(dst), "r"(t));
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

static inline void matMul(void *dst, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf14, 0x0(%0)\n"
                         "lqc2 vf15, 0x10(%0)\n"
                         "lqc2 vf16, 0x20(%0)\n"
                         "lqc2 vf17, 0x30(%0)\n"
                         "lqc2 vf24, 0x0(%1)\n"
                         "lqc2 vf25, 0x10(%1)\n"
                         "lqc2 vf26, 0x20(%1)\n"
                         "lqc2 vf27, 0x30(%1)\n"
                         "vmulax.xyzw ACC, vf14, vf24x\n"
                         "vmadday.xyzw ACC, vf15, vf24y\n"
                         "vmaddaz.xyzw ACC, vf16, vf24z\n"
                         "vmaddw.xyzw vf24, vf17, vf24w\n"
                         "vmulax.xyzw ACC, vf14, vf25x\n"
                         "vmadday.xyzw ACC, vf15, vf25y\n"
                         "vmaddaz.xyzw ACC, vf16, vf25z\n"
                         "vmaddw.xyzw vf25, vf17, vf25w\n"
                         "vmulax.xyzw ACC, vf14, vf26x\n"
                         "vmadday.xyzw ACC, vf15, vf26y\n"
                         "vmaddaz.xyzw ACC, vf16, vf26z\n"
                         "vmaddw.xyzw vf26, vf17, vf26w\n"
                         "vmulax.xyzw ACC, vf14, vf27x\n"
                         "vmadday.xyzw ACC, vf15, vf27y\n"
                         "vmaddaz.xyzw ACC, vf16, vf27z\n"
                         "vmaddw.xyzw vf27, vf17, vf27w\n"
                         "sqc2 vf24, 0x0(%2)\n"
                         "sqc2 vf25, 0x10(%2)\n"
                         "sqc2 vf26, 0x20(%2)\n"
                         "sqc2 vf27, 0x30(%2)\n"
                         : : "r"(a), "r"(b), "r"(dst) : "memory");
}

static inline int particleGWorkRemove(GWorkList *list, GWork *work)
{
    GWork *prev;
    GWork *cur;
    GWork *head;

    head = list->head;
    if (head != 0) {
        cur = head;
        prev = 0;
        do {
            if (cur == work) {
                if (prev != 0) {
                    prev->s.next = work->s.next;
                }
                if (list->head == work) {
                    list->head = work->s.next;
                }
                if (list->tail == work) {
                    list->tail = prev;
                }
                list->num--;
                return 1;
            }
            prev = cur;
            cur = cur->s.next;
        } while (cur != 0);
    }
    return 0;
}

static inline void particleGWorkAppend(GWorkList *list, GWork *work)
{
    if (work == 0) {
        return;
    }
    if (list->tail != 0) {
        list->tail->s.next = work;
    } else {
        list->head = work;
    }
    work->s.next = 0;
    list->tail = work;
    list->num++;
}

static inline GWork *particleGWorkGet(GWorkList *list)
{
    GWork *work = B_001499B0.head;

    if (work != 0) {
        if (particleGWorkRemove(&B_001499B0, work)) {
            particleGWorkAppend(list, work);
            return work;
        }
    }
    return 0;
}

/* Updates every particle of an emitter; returns how many are still alive. */
static inline int updateParticles(char *e, char *p, char *s, char *prm, Move *move)
{
    int n = I(e, 0x124);
    char *work = (char *)I(e, 0x128);
    int alive = 0;
    int i;

    for (i = 0; i < n; i++) {
        char *next = (char *)I(work, 0xA8);

        if (F(work, 0x40) != 0.0f)
        {
            if (func_000C17C8(work, e, p, s, prm, (char *)move) == 0)
                alive++;
        }
        work = next;
    }
    return alive;
}

/* One frame of a particle emitter: how far it moved or turned, its wind, its live particles, then
   the new particles its rate allows. Returns 1 once a finished emitter has no particles left. */
static int func_000C0698(char *e, char *p, char *s, char *prm, int flag)
{
    Vec4 scale;
    Move move;
    float rate;
    int i;

    vu0_scale3(&scale, e + 0x30, F(prm, 4));
    if (I(s, 0) == 1 || I(s, 0) == 3) {
        vu0_sub3(&move.vel, e + 0x10, e + 0x40);
        if (func_000C5DF0(p) == 1)
            move.vel.f[1] = 0.0f;
    }
    if (I(s, 0) == 2 || I(s, 0) == 3) {
        if (F(e, 0x50) != F(e, 0x20) || F(e, 0x54) != F(e, 0x24) || F(e, 0x58) != F(e, 0x28) || F(e, 0x5C) != F(e, 0x2C)) {
            Vec4 a[4];
            Vec4 b[4];
            Vec4 inv[4];

            quatMatrix(a, e + 0x50, e + 0x40);
            quatMatrix(b, e + 0x20, e + 0x40);
            matInverse(inv, a);
            matMul(move.mtx, b, inv);
            matMul(move.mtx, inv, move.mtx);
            matMul(move.mtx, a, move.mtx);
        } else {
            iosUnitMatrix(move.mtx);
        }
    }
    if (F(prm, 0x4C) == 0.0f && F(prm, 0x154) == 0.0f)
        Q(e, 0) = ZeroVector.q;
    else
        Q(e, 0) = GetWindVector(0, e + 0x10)->q;
    /* Lengthen e's live range by two instructions, which gives it $s1 as in the Original. */
    __asm__("");
    __asm__("");
    func_000C6170(e, s);
    if (I(e, 0x114) == 1) {
        if (updateParticles(e, p, s, prm, &move))
            goto zero;
        return 1;
    }
    rate = 0.0f;
    if (flag == 1) {
        rate = (F(prm, 0x10) + F(prm, 0x14) * iosGetRandom()) * *D_001370D8;
        F(e, 0x11C) += rate - (int)rate;
        if (F(e, 0x11C) >= 1.0f) {
            F(e, 0x11C) -= 1.0f;
            rate += 1.0f;
        }
        if (I(e, 0x190) == 1 && rate < 1.0f) {
            F(e, 0x11C) = 0.0f;
            rate = 1.0f;
        }
        I(e, 0x190) = 0;
    } else {
        F(e, 0x11C) = 0.0f;
    }
    if (I(s, 0x10) == 0) {
        updateParticles(e, p, s, prm, &move);
        if (flag == 1) {
            int n = I(p, 0x1C) - I(e, 0x124);

            for (i = 0; i < n; i++) {
                if (rate >= 1.0f) {
                    char *work = (char *)particleGWorkGet((GWorkList *)(e + 0x124));

                    if (work != 0)
                        func_000C0F18(work, (char *)&scale, e, p, s, prm);
                    I(e, 0x120)++;
                    rate -= 1.0f;
                } else {
                    break;
                }
            }
        }
        if (I(e, 0x120) >= I(prm, 8)) {
            I(e, 0x114) = 1;
            I(e, 0xC4) = 0;
        }
    } else {
        updateParticles(e, p, s, prm, &move);
        if (flag == 1) {
            int n = I(p, 0x1C) - I(e, 0x124);

            for (i = 0; i < n; i++) {
                if (rate >= 1.0f) {
                    char *work = (char *)particleGWorkGet((GWorkList *)(e + 0x124));

                    if (work != 0)
                        func_000C0F18(work, (char *)&scale, e, p, s, prm);
                    rate -= 1.0f;
                } else {
                    break;
                }
            }
        }
    }
zero:
    return 0;
}
