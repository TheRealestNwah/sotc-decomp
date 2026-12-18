/* func_00070B20 is matched: the inline quatRotateVector takes quat in $a0, and the 16-byte {0,0,1,1} constant is copied through two u64 temps pinned to $v0/$v1 from one base pointer (a plain struct copy swaps them). Parked: ExecFogColMan 22 diffs (38 before the empty asm taking mtx after the matrix call and the separate count-loop counter c; 81 with the old cam $s3 / last $a1 pins; the delete loop reuses w for &B_00148A40, as the Original recomputes it from a kept %hi in $s3 into w's register; cam is pinned to $s7; the main loop takes its group from w set before the camera calls, and stores through man->list[n++] so loop.c derives the list pointer), with -fno-strict-aliasing (set for this file in config/ee_cflags.json). ExecFogColMan calls the static fog-colour blend func_00070B20 section-relative, so both live in this file; ExecFogColMan is the last unmatched function of its group. Same length; left is register allocation in the count and main loops (the count-loop counter and the main-loop counter are separate registers in the Original; the Original rematerialises &mtx for each call where ours holds it in $s1). */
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
    char g98[4];
    char g9C[4];
    char gA0[4];
    FogWork *list[1];   /* 0xA4 */
} FogColMan;

typedef struct {
    char pad[0x60];
} FsEntry;

extern FogColMan B_00148A40;
extern int DldSysUndefSymbol;
extern char SH_FsEffectDEFAULT[];

extern void **isysGroupForFirst(void *, int);
extern void **isysGroupForNext(void **, int);
extern void isysAddGroupWithLinkParam(void *, void *, int, int);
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
extern void foginterp(void);
extern void *memset(void *, int, unsigned int);
static inline void quatRotateVector(Vec4 *out, Vec4 *quat, Vec4 *vec)
{
    register Vec4 *q asm("$4") = quat;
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
    __asm__ __volatile__("sqc2 vf10, 0x0(%0)\n" : : "r"(out) : "memory");
}

static inline float dot3(Vec4 *a, Vec4 *b)
{
    float r;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni %0, vf6\n"
                         : "=r"(r) : "r"(a), "r"(b));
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
            { const unsigned long long *s = (const unsigned long long *)&vz; register unsigned long long t0 asm("$2") = s[0]; register unsigned long long t1 asm("$3") = s[1];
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
            __asm__ __volatile__("sq $0, 0x0(%0)" : : "r"(pc) : "memory");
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

#ifdef NONMATCHING
static inline unsigned char *GetObjWork(unsigned char *obj, int type)
{
    if (obj[8] == type) {
        return obj + 0x20;
    }
    return 0;
}

void ExecFogColMan(int cam_)
{
    register int cam asm("$23") = cam_;
    FogColMan *man = &B_00148A40;
    int n = 0;
    int c = 0;
    void *grp = man->gA0;
    Vec4 pos;
    Vec4 dir;
    float mtx[16] __attribute__((aligned(16)));
    FogWork *w;

    *getFogUnderWater() = 0;
    if (man->flags & 3) {
        if (man->flags & 2) {
            unsigned char *last = 0;
            void **it;
            for (it = isysGroupForFirst(man->gA0, 0); it != 0; it = isysGroupForNext(it, 0)) {
                last = *it;
                w = (FogWork *)GetObjWork(last, 0x18);
                if (w->flags & 0x2000) {
                    w->flags = 0;
                    w = (FogWork *)&B_00148A40;
                    isysAddGroupWithLinkParam(last, ((FogColMan *)w)->g98, 0, 0);
                    _isysDeleteGroup(last, ((FogColMan *)w)->gA0, 0);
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
            for (it = isysGroupForFirst(man->gA0, 0); it != 0; it = isysGroupForNext(it, 0)) {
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
    w = (FogWork *)man->gA0;
    n = 0;
    last = 0;
    pos.q = get_camera_position(cam)->q;
    dir.q = get_camera_direction(cam)->q;
    for (it = isysGroupForFirst(w, 0); it != 0; it = isysGroupForNext(it, 0)) {
        last = *it;
        w = (FogWork *)GetObjWork(last, 0x18);
        if (w != 0 && w->enable != 0) {
            float d;
            __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                                 "lqc2 vf6, 0x0(%2)\n"
                                 "vsub.xyzw vf7, vf5, vf6\n"
                                 "vmul.xyz vf7, vf7, vf7\n"
                                 "vaddy.x vf7, vf7, vf7y\n"
                                 "vaddz.x vf7, vf7, vf7z\n"
                                 "qmfc2.ni %0, vf7\n"
                                 : "=r"(d) : "r"(w), "r"(&pos));
            w->dist = d;
            if (d < w->radius) {
                int hit = 0;
                float r;
                GetInverseMatrixFromQuaternionPos(mtx, &w->rot, &w->pos);
                __asm__ volatile("" :: "r"(mtx));
                if (w->flags & 1) {
                    r = GetRateInOutEllipticalSphereVolumeWithInverseMatrix(mtx, &pos, &w->ext, &w->ext2);
                } else if (w->flags & 2) {
                    r = GetRateInOutCubeVolumeWithInverseMatrix(mtx, &pos, &w->ext, &w->ext2);
                } else {
                    goto skip;
                }
                w->rate = r;
                if (r >= 0.0f) {
                    hit = 1;
                }
            skip:
                if (hit) {
                    man->list[n] = w;
                    n++;
                }
            }
        }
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
#endif
