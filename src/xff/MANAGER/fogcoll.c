/* The MANAGER fog collision Source group (NewCreateFogColClass ..
 * DeleteCollMan), in Original order. func_00071AF0's strcmp test only gets the
 * Original's bnez (not bnel) when its static callee func_00071738 is defined in the same file;
 * both are statics in the Original, and AddCollMan calls func_00071AF0
 * section-relative, so all three share this file. In func_00071738's case
 * 17, w+0x20, b+0x10, the 0.5f scale and b+0x30 are fixed by one empty
 * (non-volatile) asm taking all four as operands after the flag store; the
 * store itself stays in a do { } while (0). In AddCollMan, both group
 * addresses are named as locals before the ternary: that stops loop.c from
 * hoisting their lui halves, so they are built straight into a0/v0. */

#include "port.h"
#include "vu0.h"
#include "manager/fogcoll.h"
#ifdef TARGET_PC
#include "vu0_regs.h"
#endif

extern FogColMan B_00148A40;
extern int DldSysUndefSymbol;
extern char SH_FsEffectDEFAULT[];

extern int IsFullFixFormat(int);

extern s128 IdentityQuaternion;
extern void **isysGroupForFirst(void *, int);
extern void **isysGroupForNext(void **, int);
extern void isysAddGroupWithLinkParam(void *, void *, int, int);
extern void _isysDeleteGroup(void *, void *, int);
extern void isysGroupForExit(void *, int);
extern void gluGetLookAtPosition(Vec4 *, float);

/* getOutSide hands &v to its asm through a $3 "+r" operand (this gives bc1tl), the byte and float stores go in offset order with 0x54 last, and empty asms order the 0x44 store, ret = 1 and the 0x48 store. */
static inline float getOutSide(FogCol *p)
{
    Vec4 v;
    float m = p->outerExtent.f[0];
    float r;
    if (m < p->outerExtent.f[1])
        m = p->outerExtent.f[1];
    if (m < p->outerExtent.f[2])
        m = p->outerExtent.f[2];
    v.f[0] = m;
    v.f[1] = m;
    v.f[2] = m;
    {
    register Vec4 *pv REGPIN("$3") = &v;
    ASM_BARRIER_VOLATILE("" : "+r"(pv));
#ifdef TARGET_PC
    {
        vu0_load(7, (char *)(pv));
        vu0_mul(&VF(7), VU0_XYZ, VF(7), VF(7));
        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 1));
        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 2));
        { __typeof__((r) + 0) d_; __builtin_memcpy(&d_, &VF(7), sizeof(r)); r = d_; }
    }
#else
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni %0, vf7\n"
                         : "=r"(r) : "r"(pv));
#endif
    }
    return r;
}

/* gluGetLookAtPosition takes (Vec4 *, float), the {10,10,10,1} initializer is block-scope inside the if, scale4 and getOutSideVectorXYZSquare are static inline helpers, 0x54 and 0x60 are float stores, and the fields are stored in the Original order. */
int NewCreateFogColClass(char *obj, int flags, int arg)
{
    FogCol *fog = 0;
    char *grp = 0;
    int ret = 0;
    void **first;

    first = isysGroupForFirst(obj + 0x98, 0);
    if (first != 0) {
        grp = (char *)*first;
        fog = ((*(unsigned char *)(grp + 8) ^ 0x18) == 0) ? grp + 0x20 : 0;
        isysAddGroupWithLinkParam(grp, obj + 0xA0, 0, 0);
        _isysDeleteGroup(grp, obj + 0x98, 0);
        *(int *)(obj + 0x90) |= 1;
    }
    if (grp != 0)
        isysGroupForExit(grp, 0);
    if (fog != 0) {
        Vec4 ext = { .f = { 10.0f, 10.0f, 10.0f, 1.0f } };
        Vec4 pos;
        fog->flags = flags | 0x2401;
        gluGetLookAtPosition(&pos, 8.0f);
        *(s128 *)fog = pos.q;
        fog->quat.q = IdentityQuaternion;
        fog->extent.q = ext.q;
        vu0_scale4((char *)&fog->outerExtent, (char *)&fog->extent, 1.3f);
        fog->red1 = 255;
        fog->green1 = 0;
        fog->blue1 = 0;
        fog->red2 = 0;
        fog->green2 = 0;
        fog->blue2 = 255;
        fog->x058 = 35.0f;
        fog->x05C = 65000.0f;
        fog->x060 = 0.0f;
        fog->x064 = 255.0f;
        fog->x068 = 62.0f;
        fog->x06C = 0.5f;
        fog->x054 = 0.0f;
        {
        float o = getOutSide(fog);
        fog->name = arg;
        ASM_BARRIER_VOLATILE("");
        ret = 1;
        ASM_BARRIER_VOLATILE("");
        fog->outerRadius = o;
        }
    }
    return ret;
}

static int func_00071738(FogCol *w, char *a, char *b, int pass)
{
    register int kind REGPIN("$7") = *(int *)a;
    int ret = 0;
    int flags;
    int nf;
    register float *p REGPIN("$4");

    switch (kind) {
    case 15:
    case 16:
        flags = w->flags;
        if (flags & 0x10)
            return 0;
        goto common;
    case 18:
    case 19:
    case 20:
    case 21:
        flags = w->flags;
    common:
        p = 0;
        ASM_BARRIER("" : "+r"(kind));
        { switch (kind) {
        case 15:
            p = (float *)(b + 0x10);
            nf = flags | 0x11; w->flags = nf; flags = nf;
            break;
        case 16:
            p = (float *)(b + 0x10);
            nf = flags | 0x12; w->flags = nf; flags = nf;
            break;
        case 18:
            p = (float *)(b + 0x10);
            if (flags & 0x10) {
                if (!(flags & 9))
                    return 0;
                nf = flags | 0x20; w->flags = nf; flags = nf;
            }
            nf = flags | 0x15; w->flags = nf; flags = nf;
            break;
        case 19:
            p = (float *)(b + 0x10);
            if (flags & 0x10) {
                if (!(flags & 0xA))
                    return 0;
                nf = flags | 0x20; w->flags = nf; flags = nf;
            }
            nf = flags | 0x16; w->flags = nf; flags = nf;
            break;
        case 20:
            p = (float *)(b + 0x10);
            if (flags & 0x10) {
                if (!(flags & 5))
                    return 0;
                nf = flags | 0x20; w->flags = nf; flags = nf;
            }
            nf = flags | 0x19; w->flags = nf; flags = nf;
            break;
        case 21:
            p = (float *)(b + 0x10);
            if (flags & 0x10) {
                if (!(flags & 6))
                    return 0;
                nf = flags | 0x20; w->flags = nf; flags = nf;
            }
            nf = flags | 0x1A; w->flags = nf; flags = nf;
            break;
        } }
        ASM_BARRIER("" : : "r"(kind));
        if (flags & 8) {
            w->red2 = (unsigned int)p[0];
            w->green2 = (unsigned int)p[1];
            w->blue2 = (unsigned int)p[2];
        } else {
            w->red1 = (unsigned int)p[0];
            w->green1 = (unsigned int)p[1];
            w->blue1 = (unsigned int)p[2];
            w->x058 = p[4];
            w->x05C = p[5];
            w->x060 = p[6];
            w->x064 = p[8];
            w->x068 = p[9];
            w->x06C = p[10];
        }
        break;
    case 32:
        w->flags |= 0x80;
        vu0_scale4((char *)&w->outerExtent, b + 0x30, 0.5f);
        break;
    case 17: { int f, nf; unsigned char *o; register s128 *q REGPIN("$5"); float k;
        f = w->flags;
        if (f & 0x40)
            return 0;
        nf = f | 0x40;
        o = (char *)&w->extent;
        
        do { w->flags = nf; } while (0);
        q = (s128 *)(b + 0x10);
        k = 0.5f;
        b += 0x30;
        ASM_BARRIER("" : "+r"(o), "+r"(q), "+f"(k), "+r"(b));
            { register s128 x REGPIN("$2") = q[0];
            *(s128 *)w = x; }
            { register s128 y REGPIN("$3") = q[1];
            w->quat.q = y; }
        vu0_scale4(o, b, k); }
        break;
    default:
        goto end;
    }
    if (!IsFullFixFormat(**(int **)(a + 8)))
        w->flags |= 0x800;
    ret = 1;
end:
    return ret;
}

extern char *strstr(const char *, const char *);
extern int strcmp(const char *, const char *);
extern int MakeStrHashValue(const char *);

static int func_00071AF0(FogCol *w, char *a, void *b, int pass, void *obj, void *unused)
{
    FogColMan *man = &B_00148A40;
    int ret = 0;

    if (w->flags == 0) {
        char *s;
        int name;
        char *p;
        int i;

        if (func_00071738(w, a, b, pass) == 0)
            goto end;
        w->flags |= 0x100;
        name = *(int *)(a + 4);
        w->name = name;
        s = strstr((char *)name, "eff_");
        p = 0;
        w->x07C = 0;
        if (s != 0)
            p = s + 4;
        w->effect = -1;
        w->x080 = 1;
        if (p != 0) {
            char *d = (char *)DldSysUndefSymbol != SH_FsEffectDEFAULT ? SH_FsEffectDEFAULT : 0;
            int n = *(int *)(d + 0xC);
            FsEntry *list = *(FsEntry **)(d + 0x10);
            FsEntry *e;

            i = 0;
            if (i < n) {
                do {
                    e = &list[i];
                    if (e->hash == MakeStrHashValue(p)) {
                        w->effect = i;
                        if (e->flags & 3)
                            w->x07C |= 2;
                        break;
                    }
                    i++;
                } while (i < n);
            }
        }
        isysAddGroupWithLinkParam(obj, &man->g[1], 0, 0);
        _isysDeleteGroup(obj, &man->g[0], 0);
        ret = 1;
    } else if (w->flags & 0x100) {
        int flags;
        int mask;
        int nf;
        float v[4] __attribute__((aligned(16)));
        float f;

        if (strcmp(*(char **)&w->name, *(char **)(a + 4)) != 0)
            goto end;
        if (func_00071738(w, a, b, pass) == 0)
            goto end;
        flags = w->flags;
        mask = (flags & 0xC) ? 0x1F0 : 0x1D0;
        if ((flags & mask) == mask) {
        f = w->outerExtent.f[0];
        if (f < w->outerExtent.f[1])
            f = w->outerExtent.f[1];
        if (f < w->outerExtent.f[2])
            f = w->outerExtent.f[2];
        v[0] = f;
        v[1] = f;
        v[2] = f;
        f = vu0_lengthSq3(v);
        w->outerRadius = f;
        nf = flags & ~mask;
        w->flags = nf;
        if (!(nf & 0x800))
            w->flags = nf | 0x400;
        isysAddGroupWithLinkParam(obj, &man->g[2], 0, 0);
        _isysDeleteGroup(obj, &man->g[1], 0);
        }
        ret = 1;
    }
end:
    return ret;
}

extern void *memset(void *, int, unsigned int);
extern void isysInitGroup(FogColGroup *);

void InitFogColMan(void)
{
    FogColMan *m = &B_00148A40;
    int i;
    memset(m, 0, 0x2B0);
    for (i = 127; i >= 0; i--)
        m->a[i] = 0;
    isysInitGroup(&m->g[0]);
    isysInitGroup(&m->g[1]);
    isysInitGroup(&m->g[2]);
}

extern char B_00148AD8[];
extern char B_00148ADC[];

static inline unsigned char *GetObjWork(unsigned char *obj, int type)
{
    if (obj[8] == type) {
        return obj + 0x20;
    }
    return 0;
}

unsigned char *AddCollMan(void *a, void *b, void *c)
{
    unsigned char *w = 0;
    int found;
    int pass;

    found = 0;
    for (pass = 0; pass < 2; pass++) {
        void **node;
        unsigned char *last;

        if (found) {
            continue;
        }
        {
            char *g0 = B_00148ADC; char *g1 = B_00148AD8;
            void *g = pass ? g1 : g0;
            node = isysGroupForFirst(g, 0);
        }
        last = 0;
        for (; node != 0; node = isysGroupForNext(node, 0)) {
            last = *node;
            w = GetObjWork(last, 0x18);
            if (w == 0) {
                continue;
            }
            if (func_00071AF0(w, a, b, pass, last, c) != 0) {
                found = 1;
                break;
            }
        }
        if (last != 0) {
            isysGroupForExit(last, 0);
        }
    }
    B_00148A40.flags |= 1;
    return found ? w : 0;
}

int DeleteCollMan(void *coll)
{
    FogColMan *man = &B_00148A40;
    void **node;
    unsigned char *obj = 0;
    FogCol *work;

    for (node = isysGroupForFirst(&man->g[2], 0); node != 0; node = isysGroupForNext(node, 0)) {
        obj = *node;
        work = (char *)GetObjWork(obj, 0x18);
        if (work == 0 || work != coll) {
            continue;
        }
        work->flags = 0;
        {
            FogColMan *m = &B_00148A40;
            isysAddGroupWithLinkParam(obj, &m->g[0], 0, 0);
            _isysDeleteGroup(obj, &m->g[2], 0);
        }
        break;
    }
    if (obj != 0) {
        isysGroupForExit(obj, 0);
    }
    man->flags |= 2;
    return 0;
}
