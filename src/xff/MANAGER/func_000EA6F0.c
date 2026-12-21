#ifdef NONMATCHING
typedef int s128 __attribute__((mode(TI)));
typedef struct { float x, y, z, w; } Vec4 __attribute__((aligned(16)));
typedef struct { int a[4]; } V2 __attribute__((aligned(8)));

typedef struct {
    char pad0[8];
    unsigned int flags;
} TargetFuncs;

typedef struct {
    char *owner;
    float pos[3];
    float quat[4];
    float scale[3];
    float ext[2];
    TargetFuncs *funcs;
    int type;
} TargetWork;

typedef struct {
    float pos[4];
    float quat[4];
    float v20[4];
    float v30[4];
    float scale[4];
    int type;
    float ext[2];
    int pad;
} JudgeVolumeInfo;

extern void *memset(void *, int, unsigned int);
extern int CheckPositionInsideOfJudgeVolumeInfo(JudgeVolumeInfo, void *);
extern char *GetCharacterClass(char *);
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, int, int, int, void *, int);
extern int func_000EBC78();

static inline void mulMatVec(void *out, void *mat, void *vec)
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
                         : : "r"(out), "r"(mat), "r"(vec) : "memory");
}

static inline void quatMatrix(void *mat, void *quat, void *trans)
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
                         "lqc2 vf4, 0x0(%2)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(mat), "r"(quat), "r"(trans));
}

static inline void quatMatrix2(void *quat, void *mat, void *trans)
{
    register void *m asm("$4") = mat;
    register void *q asm("$5") = quat;
    register void *t asm("$6") = trans;
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%0)\n"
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
                         "sqc2 vf14, 0x0(%1)\n"
                         "sqc2 vf15, 0x10(%1)\n"
                         "sqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf4, 0x0(%2)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%1)\n"
                         : : "r"(q), "r"(m), "r"(t));
}

static inline int visible(TargetWork *w, char *obj, void *buf, void *vec, void *p)
{
    char *cc;

    if (w->funcs->flags & 0x10000) {
        cc = GetCharacterClass(obj);
        if (cc != 0 && ((*(unsigned int *)(*(char **)(cc + 0x1140) + 0x38) >> 2) & 1)) {
            if (ClipCollisionDirectCallBack(buf, vec, p, *(char **)(cc + 0xE38) + *(short *)(cc + 0x370) * 4, 0, 0, 0, func_000EBC78, 0) != 0)
                return 0;
        }
    }
    return 1;
}

/* Judge-volume test for the damage letters: like func_000E9E50, finds the hit point, then tests it against the sender's judge volume (position, quaternion, scale, type and extents) with CheckPositionInsideOfJudgeVolumeInfo and checks the line of sight.
   Parked: 22 diffs, same size (194 words). The volume info is built in a union with the line-of-sight buffer (they share 0xC0 in the Original) and copied for the by-value argument.
   Remaining: the scheduling of the first info block (the Original keeps pos[1] in $f4 and stores pos[3] = 1.0 before quat[0]) and of v30[3] = 1.0, which the Original stores first after the second memset. Source order, a shared `one` and a 30 min permuter run (best valid 300) didn't move it. */
static int func_000EA6F0(TargetWork *w, char *dmg, char *tgt, char *obj)
{
    Vec4 pos;
    Vec4 mat[4];
    Vec4 *p;
    Vec4 *out;
    int idx;
    int ok;
    int in;
    JudgeVolumeInfo arg;
    union {
        JudgeVolumeInfo info;
        char buf[0x50];
    } u;

    p = &pos;
    out = p;
    idx = *(int *)(dmg + 0x6C);
    if (idx >= 0) {
        if (*(int *)(dmg + 0x70) != 0)
            mulMatVec(out, *(char **)(tgt + 0x158) + idx * 64, dmg + 0x80);
        else
            p = (Vec4 *)(*(char **)(tgt + 0x158) + idx * 64 + 0x30);
    } else {
        if (*(int *)(dmg + 0x70) != 0) {
            quatMatrix(mat, *(void **)(tgt + 0x13C), *(void **)(tgt + 0x134));
            mulMatVec(out, mat, dmg + 0x80);
        } else
            p = *(Vec4 **)(tgt + 0x134);
    }
    {
        u.info.pos[0] = w->pos[0];
        u.info.quat[0] = w->quat[0];
        u.info.pos[1] = w->pos[1];
        u.info.pos[2] = w->pos[2];
        u.info.pos[3] = 1.0f;
        u.info.quat[1] = w->quat[1];
        u.info.quat[2] = w->quat[2];
        u.info.quat[3] = w->quat[3];
        memset(u.info.v20, 0, sizeof(u.info.v20));
        u.info.v20[3] = 1.0f;
        memset(u.info.v30, 0, sizeof(u.info.v30));
        u.info.v30[3] = 1.0f;
        u.info.scale[0] = w->scale[0];
        u.info.scale[1] = w->scale[1];
        u.info.scale[2] = w->scale[2];
        u.info.scale[3] = 1.0f;
        u.info.type = w->type;
        u.info.ext[0] = w->ext[0];
        u.info.ext[1] = w->ext[1];
        u.info.pad = 0;
        arg = u.info;
        ok = 0;
        in = CheckPositionInsideOfJudgeVolumeInfo(arg, p);
    }
    if (in) {
        ok = visible(w, obj, u.buf, w->pos, p) != 0;
    }
    return ok;
}
#endif
