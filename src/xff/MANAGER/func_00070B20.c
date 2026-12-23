/* Fog volume selection and colour blending. The blend is a local call in the Original. */

#include "port.h"
#ifdef TARGET_PC
#include "vu0_regs.h"
#endif

typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; int i[4]; } Vec4;

typedef struct FogWork {
    Vec4 pos;           /* 0x00 */
    Vec4 rot;           /* 0x10 */
    Vec4 ext;           /* 0x20 */
    Vec4 ext2;          /* 0x30 */
    int flags;          /* 0x40 */
    int name;           /* 0x44 */
    float radius;       /* 0x48 */
    char pad4C[2];
    unsigned char r, g, b; /* 0x4E */
    unsigned char r2, g2, b2; /* 0x51 */
    float dist;         /* 0x54 */
    float nearDist;     /* 0x58 */
    float farDist;      /* 0x5C */
    float offset;       /* 0x60 */
    float nearRate;     /* 0x64 */
    float farRate;      /* 0x68 */
    float fogMax;       /* 0x6C */
    float rate;         /* 0x70 */
    float weight;       /* 0x74 */
    int effect;         /* 0x78 */
    int eflags;         /* 0x7C */
    int enable;         /* 0x80 */
    char pad84[0xC];
} FogWork;

typedef struct FogColMan {
    FogWork def;        /* 0x00 */
    int flags;          /* 0x90 */
    int count;          /* 0x94 */
    char freeGroup[4];
    char g9C[4];
    char activeGroup[4];
    FogWork *list[128 + 1]; /* 128 volumes plus the default blend entry */
} FogColMan;

typedef struct {
    char pad[0x60];
} FsEntry;

extern FogColMan B_00148A40;
extern int DldSysUndefSymbol;
extern char SH_FsEffectDEFAULT[];

extern void **isysGroupForFirst(void *, int);
extern void **isysGroupForNext(void **, int);
extern int isysAddGroupWithLinkParam(void *, void *, int, int);
extern void _isysDeleteGroup(void *, void *, int);
extern void isysGroupForExit(void *, int);
extern int *getFogUnderWater(void);
extern float *getFogNearDist(void);
extern float *getFogFarDist(void);
extern float *getFogNearRate(void);
extern float *getFogFarRate(void);
extern int *getFogOffset(void);
extern int *getFogColorR(void);
extern int *getFogColorG(void);
extern int *getFogColorB(void);
extern Vec4 *get_camera_position(int);
extern Vec4 *get_camera_direction(int);
extern void GetInverseMatrixFromQuaternionPos(void *, void *, void *);
extern float GetRateInOutEllipticalSphereVolumeWithInverseMatrix(void *, void *, void *, void *);
extern float GetRateInOutCubeVolumeWithInverseMatrix(void *, void *, void *, void *);
extern void fsEffectSetParam(FsEntry *);
extern void fsEffectDefault(void);
extern void foginterp(void);
extern void *memset(void *, int, unsigned int);

static inline void quatRotateVector(Vec4 *out, Vec4 *quat, Vec4 *vec)
{
    register Vec4 *q REGPIN("$4") = quat;
#ifdef TARGET_PC
    {
        vu0_load(8, (char *)(vec));
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, (char *)(q));
        vu0_mr32(&VF(14), VU0_W, VF(0));
        vu0_mr32(&VF(15), VU0_W, VF(0));
        vu0_mr32(&VF(16), VU0_W, VF(0));
        vu0_opmula(VF(11), VF(12));
        vu0_madd(&VF(11), VU0_XYZ, VF(0), VF(0));
        vu0_madd(&VF(10), VU0_XYZ, VF(11), VF(12));
        vu0_mul(&VF(13), VU0_XYZ, VF(11), VF(10));
        vu0_opmula(VF(11), VF(10));
        vu0_madd(&VF(15), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_msub(&VF(16), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_opmula(VF(13), VF(12));
        vu0_madd(&VF(17), VU0_XYZ, VF(13), VF(12));
        vu0_opmula(VF(15), VF(12));
        vu0_madd(&VF(15), VU0_XYZ, VF(0), VF(0));
        vu0_sub(&VF(14), VU0_XYZ, VF(12), VF(17));
        vu0_move(&VF(17), 6, VF(14));
        vu0_move(&VF(14), VU0_Y, VF(16));
        vu0_move(&VF(16), VU0_Y, VF(15));
        vu0_move(&VF(15), VU0_Y, VF(17));
        vu0_move(&VF(14), VU0_Z, VF(15));
        vu0_move(&VF(15), VU0_Z, VF(16));
        vu0_move(&VF(16), VU0_Z, VF(17));
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(0), vu0_bc(VF(8), 3));
    }
#else
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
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
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         : : "r"(vec), "r"(q));
#endif
#ifdef TARGET_PC
    {
        vu0_store((char *)(out), 10);
    }
#else
    __asm__ __volatile__("sqc2 vf10, 0x0(%0)\n" : : "r"(out) : "memory");
#endif
}

static inline float dot3(Vec4 *a, Vec4 *b)
{
    float r;
#ifdef TARGET_PC
    {
        vu0_load(5, (char *)(a));
        vu0_load(6, (char *)(b));
        vu0_add(&VF(7), VU0_X, VF(0), vu0_bc(VF(0), 3));
        vu0_mul(&VF(6), VU0_XYZ, VF(5), VF(6));
        vu0_add(&vu0_acc, VU0_X, VF(0), vu0_bc(VF(6), 0));
        vu0_madd(&vu0_acc, VU0_X, VF(7), vu0_bc(VF(6), 1));
        vu0_madd(&VF(6), VU0_X, VF(7), vu0_bc(VF(6), 2));
        { __typeof__((r) + 0) d_; __builtin_memcpy(&d_, &VF(6), sizeof(r)); r = d_; }
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni %0, vf6\n"
                         : "=r"(r) : "r"(a), "r"(b));
#endif
    return r;
}

static inline void setFogParam(FogWork *w)
{
    char *fx = 0;
    *getFogNearDist() = w->nearDist;
    *getFogFarDist() = w->farDist;
    *getFogNearRate() = w->nearRate;
    *getFogFarRate() = w->farRate;
    *getFogOffset() = w->offset;
    *getFogColorR() = w->r;
    *getFogColorG() = w->g;
    *getFogColorB() = w->b;
    fx = (char *)DldSysUndefSymbol != SH_FsEffectDEFAULT ? SH_FsEffectDEFAULT : 0;
    if (w->eflags & 2) {
        *getFogUnderWater() = 1;
    }
    if (fx != 0) {
        FsEntry *list = *(FsEntry **)(fx + 0x10);
        if (list != 0 && w->effect != -1) {
            fsEffectSetParam(&list[w->effect]);
        }
    }
}

static void func_00070B20(FogColMan *man, int n, Vec4 *pos, Vec4 *dir)
{
    FogWork tmp;
    Vec4 col;
    Vec4 *pc;
    float total;
    int i;
    FogWork *w;
    float k;

    memset(&tmp, 0, sizeof(tmp));
    total = 0.0f;
    i = 0;
    if (n > 0) {
        w = man->list[0];
        k = w->rate;
        total += k;
        w->weight = k;
        if (total >= 1.0f) {
            i = 1;
            goto done;
        }
    loop:
        i++;
        if (i < n) {
            w = man->list[i];
            k = w->rate * (1.0f - total);
            total += k;
            w->weight = k;
            if (total >= 1.0f) {
                i++;
                goto done;
            }
            goto loop;
        }
    }
done:
    n = i;
    if (total < 1.0f) {
        man->list[i] = &man->def;
        k = 1.0f - total;
        man->def.weight = k;
        n = i + 1;
    }
    for (i = 0; i < n; i++) {
        float k1;
        float k2;

        w = man->list[i];
        k = w->weight;
        tmp.name = w->name;
        tmp.eflags = w->eflags;
        tmp.effect = w->effect;
        tmp.nearDist += w->nearDist * k;
        tmp.farDist += w->farDist * k;
        tmp.nearRate += w->nearRate * k;
        tmp.farRate += w->farRate * k;
        tmp.fogMax += w->fogMax * k;
        tmp.offset += w->offset * k;
        if (w->flags & 0xC) {
            static const Vec4 vz = { .f = { 0.0f, 0.0f, 1.0f, 1.0f } };
            Vec4 v;
            float d, a;
            { const unsigned long long *s = (const unsigned long long *)&vz; register unsigned long long t0 REGPIN("$2") = s[0]; register unsigned long long t1 REGPIN("$3") = s[1];
              ((unsigned long long *)&v)[0] = t0; ((unsigned long long *)&v)[1] = t1; }
            quatRotateVector(&v, &w->rot, &v);
            d = dot3(dir, &v); a = d;
            if (d < 0.0f) {
                if (a < 0.0f) a = -a;
                k2 = k * a * 0.5f + 0.5f;
                k1 = k * (1.0f - a) * 0.5f;
            } else {
                k1 = k * d * 0.5f + 0.5f;
                k2 = k * (1.0f - d) * 0.5f;
            }
            col.f[0] = w->r2 * k2;
            col.f[1] = w->g2 * k2;
            col.f[2] = w->b2 * k2;
        } else {
            pc = &col; k1 = k;
#ifdef TARGET_PC
            {
                __builtin_memset((char *)(pc), 0, 16);
            }
#else
            __asm__ __volatile__("sq $0, 0x0(%0)" : : "r"(pc) : "memory");
#endif
        }
        col.f[0] += w->r * k1 + tmp.r;
        if (col.f[0] > 255.0f) {
            col.f[0] = 255.0f;
        }
        col.f[1] += w->g * k1 + tmp.g;
        if (col.f[1] > 255.0f) {
            col.f[1] = 255.0f;
        }
        col.f[2] += w->b * k1 + tmp.b;
        if (col.f[2] > 255.0f) {
            col.f[2] = 255.0f;
        }
        tmp.r = (unsigned int)col.f[0];
        tmp.g = (unsigned int)col.f[1];
        tmp.b = (unsigned int)col.f[2];
    }
    setFogParam(&tmp);
}

#define OBJ_FOG 0x18

static inline unsigned char *GetObjWork(unsigned char *obj, int type)
{
    if (obj[8] == type) {
        return obj + 0x20;
    }
    return 0;
}

/* Passing the matrix into this inline keeps its stack address local to each call. */
static inline int fogVolumeHit(float *mtx, Vec4 *pos, FogWork *w)
{
    int hit = 0;

    GetInverseMatrixFromQuaternionPos(mtx, &w->rot, &w->pos);
    if (w->flags & 1) {
        w->rate = GetRateInOutEllipticalSphereVolumeWithInverseMatrix(mtx, pos, &w->ext, &w->ext2);
        if (w->rate >= 0.0f)
            hit = 1;
    } else if (w->flags & 2) {
        w->rate = GetRateInOutCubeVolumeWithInverseMatrix(mtx, pos, &w->ext, &w->ext2);
        if (w->rate >= 0.0f)
            hit = 1;
    }
    return hit;
}

void ExecFogColMan(int cam_)
{
    register int cam REGPIN("$23") = cam_;
    FogColMan *man = &B_00148A40;
    int n;
    int c = 0;
    Vec4 pos;
    Vec4 dir;
    float mtx[16] __attribute__((aligned(16)));
    FogWork *w;

    *getFogUnderWater() = 0;
    if (man->flags & 3) {
        if (man->flags & 2) {
            unsigned char *last = 0;
            void **it;
            for (it = isysGroupForFirst(man->activeGroup, 0); it != 0; it = isysGroupForNext(it, 0)) {
                last = *it;
                w = (FogWork *)GetObjWork(last, OBJ_FOG);
                if (w->flags & 0x2000) {
                    w->flags = 0;
                    w = (FogWork *)&B_00148A40;
                    {
                        /* Keep the free group address in a1 before setting up the zero arguments. */
                        register void *obj REGPIN("$4") = last;
                        register void *group REGPIN("$5") = ((FogColMan *)w)->freeGroup;
                        ASM_BARRIER("" : : "r"(group));
                        isysAddGroupWithLinkParam(obj, group, 0, 0);
                    }
                    _isysDeleteGroup(last, ((FogColMan *)w)->activeGroup, 0);
                }
            }
            if (last != 0) {
                isysGroupForExit(last, 0);
            }
        }
        man->count = 0;

        {
            unsigned char *last = 0;
            void **it;
            for (it = isysGroupForFirst(man->activeGroup, 0); it != 0; it = isysGroupForNext(it, 0)) {
                last = *it;
                c++;
            }
            if (last != 0) {
                isysGroupForExit(last, 0);
            }
        }
        man->count = c;
    }
    {
        unsigned char *last;
        void **it;
        FogWork **p;

        w = (FogWork *)man->activeGroup;
        n = 0;
        last = 0;
        pos.q = get_camera_position(cam)->q;
        dir.q = get_camera_direction(cam)->q;
        it = isysGroupForFirst(w, 0);
        if (it != 0) {
            register int type REGPIN("$23");
            /* Reuse the camera register for the object type once the list is nonempty. */
            p = man->list;
            type = OBJ_FOG;
            do {
                last = *it;
                w = (FogWork *)GetObjWork(last, type);
                if (w != 0 && w->enable != 0) {
                    float d;
#ifdef TARGET_PC
                    {
                        vu0_load(5, (char *)(w));
                        vu0_load(6, (char *)(&pos));
                        vu0_sub(&VF(7), VU0_XYZW, VF(5), VF(6));
                        vu0_mul(&VF(7), VU0_XYZ, VF(7), VF(7));
                        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 1));
                        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 2));
                        { __typeof__((d) + 0) d_; __builtin_memcpy(&d_, &VF(7), sizeof(d)); d = d_; }
                    }
#else
                    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                                         "lqc2 vf6, 0x0(%2)\n"
                                         "vsub.xyzw vf7, vf5, vf6\n"
                                         "vmul.xyz vf7, vf7, vf7\n"
                                         "vaddy.x vf7, vf7, vf7y\n"
                                         "vaddz.x vf7, vf7, vf7z\n"
                                         "qmfc2.ni %0, vf7\n"
                                         : "=r"(d) : "r"(w), "r"(&pos));
#endif
                    w->dist = d;
                    if (d < w->radius) {
                        int hit = fogVolumeHit(mtx, &pos, w);
                        if (hit) {
                            *p++ = w;
                            n++;
                        }
                    }
                }
                it = isysGroupForNext(it, 0);
            } while (it != 0);
        }
        if (last != 0) {
            isysGroupForExit(last, 0);
        }
    }

    if (n == 0) {
        if (!(man->flags & 0x20)) {
            setFogParam(&man->def);
            man->flags |= 0x20;
        }
        fsEffectDefault();
    } else {
        if (n != 1) {
            int i, j;
            /* Blend smaller volumes first, keeping equal radii in group order. */
            for (i = 1; i < n; i++) {
                FogWork *t = man->list[i];
                for (j = i - 1; j >= 0 && t->radius < man->list[j]->radius; j--) {
                    man->list[j + 1] = man->list[j];
                }
                man->list[j + 1] = t;
            }
        }
        func_00070B20(man, n, &pos, &dir);
        man->flags &= ~0x20;
    }
    man->flags &= ~3;
    foginterp();
}
