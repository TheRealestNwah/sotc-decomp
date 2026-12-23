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

#include "manager/fogcoll.h"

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

static inline void scale4(void *out, void *in, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(in), "r"(s) : "memory");
}

/* getOutSide hands &v to its asm through a $3 "+r" operand (this gives bc1tl), the byte and float stores go in offset order with 0x54 last, and empty asms order the 0x44 store, ret = 1 and the 0x48 store. */
static inline float getOutSide(char *p)
{
    Vec4 v;
    float m = *(float *)(p + 0x30);
    float r;
    if (m < *(float *)(p + 0x34))
        m = *(float *)(p + 0x34);
    if (m < *(float *)(p + 0x38))
        m = *(float *)(p + 0x38);
    v.f[0] = m;
    v.f[1] = m;
    v.f[2] = m;
    {
    register Vec4 *pv asm("$3") = &v;
    __asm__ __volatile__ ("" : "+r"(pv));
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni %0, vf7\n"
                         : "=r"(r) : "r"(pv));
    }
    return r;
}

/* gluGetLookAtPosition takes (Vec4 *, float), the {10,10,10,1} initializer is block-scope inside the if, scale4 and getOutSideVectorXYZSquare are static inline helpers, 0x54 and 0x60 are float stores, and the fields are stored in the Original order. */
int NewCreateFogColClass(char *obj, int flags, int arg)
{
    char *fog = 0;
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
        *(int *)(fog + 0x40) = flags | 0x2401;
        gluGetLookAtPosition(&pos, 8.0f);
        *(s128 *)fog = pos.q;
        *(s128 *)(fog + 0x10) = IdentityQuaternion;
        *(s128 *)(fog + 0x20) = ext.q;
        scale4(fog + 0x30, fog + 0x20, 1.3f);
        *(unsigned char *)(fog + 0x4E) = 255;
        *(unsigned char *)(fog + 0x4F) = 0;
        *(unsigned char *)(fog + 0x50) = 0;
        *(unsigned char *)(fog + 0x51) = 0;
        *(unsigned char *)(fog + 0x52) = 0;
        *(unsigned char *)(fog + 0x53) = 255;
        *(float *)(fog + 0x58) = 35.0f;
        *(float *)(fog + 0x5C) = 65000.0f;
        *(float *)(fog + 0x60) = 0.0f;
        *(float *)(fog + 0x64) = 255.0f;
        *(float *)(fog + 0x68) = 62.0f;
        *(float *)(fog + 0x6C) = 0.5f;
        *(float *)(fog + 0x54) = 0.0f;
        {
        float o = getOutSide(fog);
        *(int *)(fog + 0x44) = arg;
        __asm__ __volatile__("");
        ret = 1;
        __asm__ __volatile__("");
        *(float *)(fog + 0x48) = o;
        }
    }
    return ret;
}

static int func_00071738(unsigned char *w, char *a, char *b, int pass)
{
    register int kind __asm__("$7") = *(int *)a;
    int ret = 0;
    int flags;
    int nf;
    register float *p __asm__("$4");

    switch (kind) {
    case 15:
    case 16:
        flags = *(int *)(w + 0x40);
        if (flags & 0x10)
            return 0;
        goto common;
    case 18:
    case 19:
    case 20:
    case 21:
        flags = *(int *)(w + 0x40);
    common:
        p = 0;
        __asm__("" : "+r"(kind));
        { switch (kind) {
        case 15:
            p = (float *)(b + 0x10);
            nf = flags | 0x11; *(int *)(w + 0x40) = nf; flags = nf;
            break;
        case 16:
            p = (float *)(b + 0x10);
            nf = flags | 0x12; *(int *)(w + 0x40) = nf; flags = nf;
            break;
        case 18:
            p = (float *)(b + 0x10);
            if (flags & 0x10) {
                if (!(flags & 9))
                    return 0;
                nf = flags | 0x20; *(int *)(w + 0x40) = nf; flags = nf;
            }
            nf = flags | 0x15; *(int *)(w + 0x40) = nf; flags = nf;
            break;
        case 19:
            p = (float *)(b + 0x10);
            if (flags & 0x10) {
                if (!(flags & 0xA))
                    return 0;
                nf = flags | 0x20; *(int *)(w + 0x40) = nf; flags = nf;
            }
            nf = flags | 0x16; *(int *)(w + 0x40) = nf; flags = nf;
            break;
        case 20:
            p = (float *)(b + 0x10);
            if (flags & 0x10) {
                if (!(flags & 5))
                    return 0;
                nf = flags | 0x20; *(int *)(w + 0x40) = nf; flags = nf;
            }
            nf = flags | 0x19; *(int *)(w + 0x40) = nf; flags = nf;
            break;
        case 21:
            p = (float *)(b + 0x10);
            if (flags & 0x10) {
                if (!(flags & 6))
                    return 0;
                nf = flags | 0x20; *(int *)(w + 0x40) = nf; flags = nf;
            }
            nf = flags | 0x1A; *(int *)(w + 0x40) = nf; flags = nf;
            break;
        } }
        __asm__("" : : "r"(kind));
        if (flags & 8) {
            w[0x51] = (unsigned int)p[0];
            w[0x52] = (unsigned int)p[1];
            w[0x53] = (unsigned int)p[2];
        } else {
            w[0x4E] = (unsigned int)p[0];
            w[0x4F] = (unsigned int)p[1];
            w[0x50] = (unsigned int)p[2];
            *(float *)(w + 0x58) = p[4];
            *(float *)(w + 0x5C) = p[5];
            *(float *)(w + 0x60) = p[6];
            *(float *)(w + 0x64) = p[8];
            *(float *)(w + 0x68) = p[9];
            *(float *)(w + 0x6C) = p[10];
        }
        break;
    case 32:
        *(int *)(w + 0x40) |= 0x80;
        scale4(w + 0x30, b + 0x30, 0.5f);
        break;
    case 17: { int f, nf; unsigned char *o; register s128 *q __asm__("$5"); float k;
        f = *(int *)(w + 0x40);
        if (f & 0x40)
            return 0;
        nf = f | 0x40;
        o = w + 0x20;
        
        do { *(int *)(w + 0x40) = nf; } while (0);
        q = (s128 *)(b + 0x10);
        k = 0.5f;
        b += 0x30;
        __asm__("" : "+r"(o), "+r"(q), "+f"(k), "+r"(b));
            { register s128 x __asm__("$2") = q[0];
            *(s128 *)w = x; }
            { register s128 y __asm__("$3") = q[1];
            *(s128 *)(w + 0x10) = y; }
        scale4(o, b, k); }
        break;
    default:
        goto end;
    }
    if (!IsFullFixFormat(**(int **)(a + 8)))
        *(int *)(w + 0x40) |= 0x800;
    ret = 1;
end:
    return ret;
}

extern char *strstr(const char *, const char *);
extern int strcmp(const char *, const char *);
extern int MakeStrHashValue(const char *);

static int func_00071AF0(unsigned char *w, char *a, void *b, int pass, void *obj, void *unused)
{
    FogColMan *man = &B_00148A40;
    int ret = 0;

    if (*(int *)(w + 0x40) == 0) {
        char *s;
        int name;
        char *p;
        int i;

        if (func_00071738(w, a, b, pass) == 0)
            goto end;
        *(int *)(w + 0x40) |= 0x100;
        name = *(int *)(a + 4);
        *(int *)(w + 0x44) = name;
        s = strstr((char *)name, "eff_");
        p = 0;
        *(int *)(w + 0x7C) = 0;
        if (s != 0)
            p = s + 4;
        *(int *)(w + 0x78) = -1;
        *(int *)(w + 0x80) = 1;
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
                        *(int *)(w + 0x78) = i;
                        if (e->flags & 3)
                            *(int *)(w + 0x7C) |= 2;
                        break;
                    }
                    i++;
                } while (i < n);
            }
        }
        isysAddGroupWithLinkParam(obj, &man->g[1], 0, 0);
        _isysDeleteGroup(obj, &man->g[0], 0);
        ret = 1;
    } else if (*(int *)(w + 0x40) & 0x100) {
        int flags;
        int mask;
        int nf;
        float v[4] __attribute__((aligned(16)));
        float f;

        if (strcmp(*(char **)(w + 0x44), *(char **)(a + 4)) != 0)
            goto end;
        if (func_00071738(w, a, b, pass) == 0)
            goto end;
        flags = *(int *)(w + 0x40);
        mask = (flags & 0xC) ? 0x1F0 : 0x1D0;
        if ((flags & mask) == mask) {
        f = *(float *)(w + 0x30);
        if (f < *(float *)(w + 0x34))
            f = *(float *)(w + 0x34);
        if (f < *(float *)(w + 0x38))
            f = *(float *)(w + 0x38);
        v[0] = f;
        v[1] = f;
        v[2] = f;
        __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                             "vmul.xyz vf7, vf7, vf7\n"
                             "vaddy.x vf7, vf7, vf7y\n"
                             "vaddz.x vf7, vf7, vf7z\n"
                             "qmfc2.ni $2, vf7\n"
                             "mtc1 $2, %0\n"
                             : "=f"(f) : "r"(v) : "$2", "memory");
        *(float *)(w + 0x48) = f;
        nf = flags & ~mask;
        *(int *)(w + 0x40) = nf;
        if (!(nf & 0x800))
            *(int *)(w + 0x40) = nf | 0x400;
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
    unsigned char *work;

    for (node = isysGroupForFirst(&man->g[2], 0); node != 0; node = isysGroupForNext(node, 0)) {
        obj = *node;
        work = GetObjWork(obj, 0x18);
        if (work == 0 || work != coll) {
            continue;
        }
        *(int *)(work + 0x40) = 0;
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
