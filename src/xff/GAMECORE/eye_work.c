#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
/* The eye work: steps through eye colour conditions and blends the colours. */
#include "port.h"
#include "vu0.h"
#include "script_ctrl_work.h"

typedef struct {
    float x, y, z, w;
} V4 __attribute__((aligned(8)));

typedef unsigned int u_long128 __attribute__((mode(TI)));

typedef struct {
    unsigned int target;
    unsigned int cur;
    float timer;
    int pad;
    V4 col[5] __attribute__((aligned(16)));
} EyeWork;

typedef struct {
    unsigned int cond;
    unsigned int next;
    float time;
} EyeCond;

typedef struct {
    unsigned int tex;
    float x, y, z, w;
    float time;
} EyeCol;

typedef struct {
    char pad[0x190];
    float dt;
} GcGlobal;

extern SCRDataCtrlWork *getSCRDataCtrlWork(void *);
extern int execCondition(void *, void *);
extern void texScaleClut(int, V4 *);
extern int DldSysUndefSymbol;
extern int SCRConditionDef_ORIENT_FINISH;
extern GcGlobal gcGlobalVar;

static inline char *dldResolve(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;

    return (t != 0 && t != (char *)DldSysUndefSymbol) ?
            *(char **)(t + 0x10) + ((*h >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
}

static inline char *dldBase(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;

    return (t != 0 && t != (char *)DldSysUndefSymbol) ? *(char **)(t + 0x10) : 0;
}

void updateEyeWork(void *obj)
{
    EyeWork *e = (EyeWork *)(getSCRDataCtrlWork(obj)->eye);
    EyeCond *c;
    EyeCol *l;
    EyeCol *k;

    union {
        V4 v;
        u_long128 q;
    } col;
    V4 tmp;
    int clut;
    int i;

    if (e->cur != 0 && dldResolve(&((EyeCond *)e->cur)->next) != 0) {
        c = (EyeCond *)dldResolve(&((EyeCond *)e->cur)->next);
        while ((char *)SCRConditionDef_ORIENT_FINISH != dldResolve(&c->cond)) {
            if (c->time <= e->timer && execCondition(obj, c)) {
                e->target = (unsigned int)dldResolve(&c->next);
                break;
            }
            c++;
        }
    }
    if (e->cur != e->target) {
        if (e->cur == 0) {
            k = (EyeCol *)dldResolve((unsigned int *)e->target);
            if (k != 0) {
                for (i = 0; dldBase(&k->tex) != 0; i++) {
                    tmp.x = k->x;
                    tmp.y = k->y;
                    tmp.z = k->z;
                    tmp.w = k->w;
                    k++;
                    col.v = tmp;
                    *(u_long128 *)&e->col[i] = col.q;
                }
            }
        }
        e->cur = e->target;
        e->timer = 0.0f;
    }
    if (e->cur != 0) {
        l = (EyeCol *)dldResolve((unsigned int *)e->cur);
        if (l != 0) {
            i = 0;
            while (dldBase(&l->tex) != 0) {
                clut = *(int *)(dldBase(&l->tex) + 0xC);
                { register float f0; register float f1 REGPIN("$f1"); /* f1 is pinned to match */
                f0 = l->x; tmp.x = f0;
                f1 = l->y; tmp.y = f1;
                f0 = l->z; tmp.z = f0;
                f1 = l->w; tmp.w = f1; }
                col.v = tmp;
                if (l->time > e->timer) {
                    vu0_sub4(&tmp, &col.v, &e->col[i]);
                    vu0_scale4(&tmp, &tmp, gcGlobalVar.dt / (l->time - e->timer));
                    vu0_add4(&e->col[i], &e->col[i], &tmp);
                } else {
                    *(u_long128 *)&e->col[i] = col.q;
                }
                texScaleClut(clut, &e->col[i]);
                i++;
                l++;
                if (i >= 5)
                    return;
            }
        }
        e->timer += gcGlobalVar.dt;
    }
}

void createEyeWork(void *o, unsigned int *h)
{
    int *w = (int *)(getSCRDataCtrlWork(o)->eye);
    char *p = dldResolve(h);
    char *q;
    int i;

    w[1] = 0;
    w[2] = 0;
    w[0] = (int)p;
    q = (char *)(w + 4);
    for (i = 0; i < 5; i++) {
#ifdef TARGET_PC
        {
            EeReg o0 = EE_REG(q);
            vu0_store(EE_ADDR(o0, 0x0), 0);
        }
#else
        __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(q) : "memory");
#endif
        q += 0x10;
    }
}
