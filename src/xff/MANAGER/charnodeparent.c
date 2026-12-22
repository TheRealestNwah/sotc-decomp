#include "common.h"

typedef union {
    s128 q;
    float f[4];
} Vec4;

typedef struct {
    Vec4 pad[4];
    Vec4 pos;
} Hit;

typedef struct {
    Vec4 q0;
    Vec4 q10;
    Vec4 q20;
    Vec4 q30;
    Vec4 q40;
    char pad50[0x30];
    int x80;
    int pad84[3];
} SlideResult;

typedef struct {
    int a;
    int b;
} Flags;

typedef struct {
    char pad[0x68];
    unsigned int pad0 : 5;
    unsigned int b5 : 1;
    unsigned int b6 : 1;
    unsigned int b7 : 1;
    unsigned int b8 : 1;
    unsigned int b9 : 1;
    unsigned int b10 : 1;
    unsigned int pad11 : 1;
    unsigned int b12 : 1;
    unsigned int pad13 : 1;
    unsigned int b14 : 1;
    unsigned int pad15 : 1;
    unsigned int b16 : 1;
} CollAttr;

typedef struct {
    int f0;
    int f4;
    int f8;
    int fC;
    int f10;
    int f14;
    int f18;
    int f1C;
    int f20;
    float f24;
    float f28;
    int pad2C;
    float v30[4];
} CollFilter;

extern Vec4 ZeroVector;
extern Vec4 ZeroPoint;
extern char *GetCharacterClass(void *);
extern void *memset(void *, int, unsigned int);
extern void *GetGeometryPointerObject(void *);
extern void charrootdyn_updateCharacterClassParentGeometry(void *, void *, void *);
extern void charrootdyn_getRegularColFinderPosition(void *, char *, void *, void *);
extern void GetCollisionDBCallBack(void *, void *, void *, void *, int (*)(), int, int, int (*)(),
                                   void *, float);
extern int charrootdyn_slidecollisionCB(void *, void *, void *, void *, float, float, void *,
                                        void *, void *, void *);
extern void charrootdyn_setkeepcolhitstatus(char *, void *, void *, void *, void *, float);
extern int charrootdyn_slideExceptionJudgeCB();
extern void GetCharaVCollisionStatus(char *);
extern int func_00064D80();
static int func_00058F50();

/* Collision filter plus the object being moved, for func_00064D80. */
typedef struct {
    CollFilter f;
    void *obj;
    void *geom;
} __attribute__((aligned(16))) CollFilterObj;

static inline void addXYZ(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(a), "r"(b)
                         : "memory");
}

static inline void subXYZW(void *t, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         :
                         : "r"(t), "r"(a), "r"(b)
                         : "memory");
}

static inline void scaleXYZ(void *out, void *t, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(t), "r"(s)
                         : "memory");
}

static inline void interpVector(Vec4 *out, Vec4 *a, Vec4 *b, float t)
{
    if (t >= 1.0f) {
        out->q = a->q;
    } else {
        __asm__ __volatile__("mfc1 $8, %3\n"
                             "qmtc2.ni $8, vf7\n"
                             "lqc2 vf5, 0x0(%1)\n"
                             "lqc2 vf6, 0x0(%2)\n"
                             "vsubx.w vf8, vf0, vf7x\n"
                             "vmulax.xyzw ACC, vf5, vf7x\n"
                             "vmaddw.xyzw vf9, vf6, vf8w\n"
                             "sqc2 vf9, 0x0(%0)\n"
                             :
                             : "r"(out), "r"(a), "r"(b), "f"(t)
                             : "$8", "memory");
    }
    out->f[3] = 0.0f;
}

static inline void setFilter(CollFilterObj *w, CollFilter *fp, CollAttr *attr)
{
    if (attr != 0) {
        w->f.fC = attr->b10;
        w->f.f18 = attr->b12;
        w->f.f1C = attr->b14;
        w->f.f20 = attr->b16;
        fp->f0 = attr->b5;
        w->f.f4 = attr->b6;
        w->f.f8 = attr->b7;
        w->f.f10 = attr->b8;
        w->f.f14 = attr->b9;
    } else {
        w->f.f1C = 0;
        w->f.f18 = 0;
        w->f.f14 = 0;
        w->f.f10 = 0;
        w->f.fC = 0;
        w->f.f8 = 0;
        w->f.f4 = 0;
        fp->f0 = 0;
        w->f.f20 = 1;
    }
}

static inline int allSet(CollFilter *fp)
{
    return fp->f0 && fp->f4 && fp->f8 && fp->fC && fp->f10 && fp->f14 && fp->f18 && fp->f1C;
}

/* charrootdyn_getCollisionDB, inlined with a filter callback. */
static inline void getCollisionDB(void *finder, void *group, void *col, void *geom, int (*cb)(),
                                  CollFilterObj *w, CollAttr *attr, float radius)
{
    CollFilter *fp = &w->f;

    setFilter(w, fp, attr);
    GetCollisionDBCallBack(finder, group, col, geom, cb, 0, 0, allSet(fp) ? 0 : func_00058F50, fp,
                           radius);
}

static inline int slideByDef(void *out, void *from, void *to, void *delta, void *finder, char *def,
                             float radius, Flags *flags)
{
    if (def != 0) {
        flags->a = (*(unsigned int *)(def + 0x68) >> 11) & 1;
        flags->b = (*(unsigned int *)(def + 0x68) >> 15) & 1;
        return charrootdyn_slidecollisionCB(out, from, to, delta, radius, 0.01f, finder, 0,
                                            charrootdyn_slideExceptionJudgeCB, flags);
    }
    return charrootdyn_slidecollisionCB(out, from, to, delta, radius, 0.01f, finder, 0, 0, 0);
}

/* Moves a character that rides on a layout node, pushing it out of walls relative to that node. */
void charnodeparent(void *obj, void *move, float rate, void *a2, float f1, float f2, int collide)
{
    char *c = GetCharacterClass(obj);
    Vec4 *pos = *(Vec4 **)(c + 0x134);
    void *q = *(void **)(c + 0x13C);
    Vec4 *prev = *(Vec4 **)(c + 0x138);
    float radius = *(float *)(c + 0xE34);
    char *def = *(char **)(c + 0x1C0);
    Vec4 *off = (Vec4 *)(c + 0x6D0);
    int *finder = (int *)(c + 0xE20);
    void *col = c + 0x4C0;
    void *gp = c + 0xC0;
    CollFilterObj w = {{0}, obj, GetGeometryPointerObject(gp)};

    {
        Vec4 v;
        Vec4 t;
        SlideResult r;
        Vec4 *vel;

        addXYZ(&v, move, c + 0x70);
        interpVector(off, &v, off, rate);
        charrootdyn_updateCharacterClassParentGeometry(c, &ZeroPoint, off);
        if (collide != 0) {
            charrootdyn_getRegularColFinderPosition(col, c, q, pos);
            getCollisionDB(finder, *(char **)(c + 0xE38) + *(short *)(c + 0x370) * 4, col,
                           c + 0x4D0, func_00064D80, &w, (CollAttr *)def, radius);
            if (*finder != 0) {
                float r0 = *(float *)(c + 0x3E4);
                Vec4 *zero = &ZeroVector;
                int hit;
                char *self;

                if (def != 0) {
                    Flags *f = (Flags *)&t;

                    f->a = (*(unsigned int *)(def + 0x68) >> 11) & 1;
                    f->b = (*(unsigned int *)(def + 0x68) >> 15) & 1;
                    hit = charrootdyn_slidecollisionCB(&r, prev, pos, zero, r0, 0.01f, finder, 0,
                                                       charrootdyn_slideExceptionJudgeCB, f);
                } else {
                    hit = charrootdyn_slidecollisionCB(&r, prev, pos, zero, r0, 0.01f, finder, 0, 0,
                                                       0);
                }
                /* Keeps the copy of c in the branch's delay slot, not in the jump before it. */
                __asm__("");
                self = c;
                if (hit != 0) {
                    __asm__("" : "+r"(c));
                    pos->q = r.q0.q;
                    prev->q = r.q10.q;
                    charrootdyn_setkeepcolhitstatus(self, &r.q20, pos, &r.q30, &r.q40,
                                                    *(float *)(c + 0x3E4));
                }
                GetCharaVCollisionStatus(c);
            }
        }
        vel = (Vec4 *)(c + 0x30);
        subXYZW(&t, pos, prev);
        scaleXYZ(vel, &t, f2);
        vel->f[3] = 0.0f;
    }
}
