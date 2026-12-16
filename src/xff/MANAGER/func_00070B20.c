/* Parked: 6 diffs with -fno-strict-aliasing (set for this file in config/ee_cflags.json; 44 without). Static fog-colour blend called by ExecFogColMan, which is still unmatched; the two make up the rest of their group. */
#ifdef NONMATCHING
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
extern void func_00070B20(FogColMan *, int, Vec4 *, Vec4 *);
static inline void quatRotateVector(Vec4 *out, Vec4 *quat, Vec4 *vec)
{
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
                         : : "r"(vec), "r"(quat));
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
            Vec4 v = { .f = { 0.0f, 0.0f, 1.0f, 1.0f } };
            float d, a;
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
#endif
