/* Parked: 41 diffs with -fno-strict-aliasing, same length and structure. The first real difference is the address of
 * step: the Original sets it right after the frame count is converted, before the rate, 30.0f and gcGlobalVar are
 * loaded, here it is set just before the scale. The scratch registers ($v0/$v1/$a1/$t0) rotate from there to the end,
 * and the x and z sums of want have $f0 and $f1 swapped. The empty do/while(0) and asm statements are scheduling
 * boundaries. Tried: all clobber subsets of the vector helpers, all orders of the statements around the frame count and
 * of the want sums, an asm that makes the rate load depend on step (right order, but chr takes another register).
 * Permuter: 30 minutes, it found the first do/while(0). */
#ifdef NONMATCHING
typedef int s128 __attribute__((mode(TI)));
typedef float Vec4[4] __attribute__((aligned(16)));

typedef struct {
    float x __attribute__((aligned(16)));
    float y, z;
    int w;
} Vec;

typedef struct {
    long b[0xC];
} VolInfo;

typedef struct {
    Vec4 pos;
    Vec4 dir;
    s128 target;
    int node;
    float weight;
    float time;
    int flag;
} PinAttackIK;

typedef struct {
    int object;
    char pad4[0x10];
    int node;
    unsigned int *ref;
    char pad1C[0x54];
    Vec4 mtx[4];
} FootIK;

extern void *DldSysUndefSymbol;
extern int CharIkTypeDef_PINATTACKIK[];
extern char gcGlobalVar[];
extern char *GetCharacterClass(int);
extern void GetMotionNodeQuaternionPosToolCoord(void *, void *, int, int, int);
extern void *GetJudgeVolumeClassObjectGroupById(void *, int);
extern void **isysGroupForFirst(void *, int);
extern void **isysGroupForNext(void **, int);
extern void isysGroupForExit(void *, int);
extern int ScriptAnimationObjCheckPositionInsideOfJudgeVolumeObject(VolInfo *, void *, s128 *);
extern float ClipJudgeVolumeInfo(s128 *, VolInfo *, s128 *);
extern int ClipCollisionDirectCallBack(void *, void *, void *, int *, int, int, int, void *, int);
extern int GetMotionResourceFrames(void *);
extern unsigned long func_0003B330(void *);

static inline void quatToMatrix(float *out, float *quat)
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
                         : : "r"(out), "r"(quat));
}

static inline void matInverse(float *dst, float *src)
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

static inline void matApply(float *out, float *m, float *v)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%2)\n"
                         : : "r"(v), "r"(m), "r"(out) : "memory");
}

static inline void setOrigin(float *v)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n"
                         : : "r"(v) : "memory");
}

static inline void add3(float *out, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void sub3(float *out, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void scale3(float *out, float *a, float s)
{
    int si;

    __asm__ __volatile__("mfc1 %0, %1" : "=r"(si) : "f"(s));
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(si) : "memory");
}

static inline void scale4(float *out, float *a, float s)
{
    int si;

    __asm__ __volatile__("mfc1 %0, %1" : "=r"(si) : "f"(s));
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(si) : "memory");
}

static inline void normalize3(float *v)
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

static inline float sqrtF(float x)
{
    float r;

    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

static inline int isInside(void *vol, s128 *pos, VolInfo *info)
{
    return ScriptAnimationObjCheckPositionInsideOfJudgeVolumeObject(info, vol, pos);
}

static inline float clipToVolume(s128 *clip, VolInfo *info, s128 *pos)
{
    return ClipJudgeVolumeInfo(clip, info, pos);
}

static inline float remainingTime(char *chr)
{
    char *mot = chr + 0x1C0;

    return ((float)GetMotionResourceFrames(*(char **)mot + 0x50) - *(float *)(mot + 8)) / (*(float *)(chr + 0x6B0) * 30.0f);
}

/* Moves the pinned foot of a character's IK towards its target: the target is clipped into the judge volumes and onto
   the ground, and the foot follows it with a limited acceleration. */
static void func_000396F0(float *quat, float *pos, FootIK *f)
{
    Vec4 inv[4];
    Vec4 want;
    Vec4 world;
    Vec4 cur;
    Vec4 goal;
    int obj = f->object;
    unsigned int *ref = f->ref;
    unsigned int enc = *ref;
    int off = enc & 0x3FFFF;
    char *mod = off ? *(char **)((char *)ref - off) : 0;
    float *data;
    int node;
    PinAttackIK *ik;
    char *chr;

    if (mod && mod != DldSysUndefSymbol)
        data = (float *)(*(char **)(mod + 0x10) + ((enc >> 18) & 0xFFF) * *(int *)(*(char **)(mod + 8) + 0xC));
    else
        data = 0;
    node = f->node;
    chr = GetCharacterClass(obj);
    ik = (DldSysUndefSymbol != CharIkTypeDef_PINATTACKIK && *(int *)(chr + 0x1100) == *CharIkTypeDef_PINATTACKIK) ? *(PinAttackIK **)(chr + 0x1110) + (node & 0xFFFEFFFF) : 0;
    GetMotionNodeQuaternionPosToolCoord(quat, pos, obj, f->node, 1);
    if (ik != 0) {
        char *chr = GetCharacterClass(obj);
        float *dir = ik->dir;
        Vec4 rm[4];
        Vec ofs;

        matInverse(inv[0], f->mtx[0]);
        matApply(world, f->mtx[0], pos);
        ofs = (Vec){ data[2], data[3], data[4], 0 };
        {
            Vec4 tgt;
            VolInfo best;

            {
                VolInfo info;
                s128 clip[1];
                s128 *goalPos = &ik->target;
                int id = ik->node;

                if (id < 0) {
                    *(s128 *)tgt = *goalPos;
                } else {
                    float bestDist = 0.0f;
                    void **it = isysGroupForFirst(GetJudgeVolumeClassObjectGroupById(chr + 0x2A0, id), 0);
                    int first = 1;
                    void *vol = 0;

                    for (; it != 0; it = isysGroupForNext(it, 0)) {
                        int take;
                        float dist;

                        vol = *it;
                        if (isInside(vol, goalPos, &info)) {
                            *(s128 *)tgt = *goalPos;
                            best = info;
                            break;
                        }
                        take = 0;
                        dist = clipToVolume(clip, &info, goalPos);
                        if (first) {
                            first = 0;
                            take = 1;
                        } else if (dist < bestDist) {
                            take = 1;
                        }
                        if (take) {
                            bestDist = dist;
                            *(s128 *)tgt = clip[0];
                            best = info;
                        }
                    }
                    if (vol)
                        isysGroupForExit(vol, 0);
                }
                if (ik->flag != 0) {
                    s128 hit[5];

                    if (ClipCollisionDirectCallBack(hit, &best, tgt, *(int **)(chr + 0xE38) + *(short *)(chr + 0x370), 0,
                                                    0, 0, func_0003B330, 0))
                        *(s128 *)tgt = hit[4];
                }
            }
            quatToMatrix(rm[0], quat);
            setOrigin(rm[3]);
            matApply(goal, rm[0], &ofs.x);
            add3(goal, tgt, goal);
            matApply(want, f->mtx[0], goal);
            matApply(cur, f->mtx[0], ik->pos);
            {
                Vec4 next;
                Vec4 step;
                Vec4 acc;
                float left;
                float len;
                float dt;

                left = remainingTime(chr);
                {
                    char *g = gcGlobalVar;

                    dt = *(float *)(g + 0x190);
                }
                do {
                } while (0);
                scale3(step, dir, left);
                add3(next, cur, step);
                next[1] = want[1];
                do {
                } while (0);
                sub3(acc, want, next);
                acc[1] = 0.0f;
                len = sqrtF(acc[0] * acc[0] + acc[2] * acc[2]);
                len = len <= data[1] ? len : data[1];
                normalize3(acc);
                scale3(acc, acc, len);
                scale3(acc, acc, dt);
                dir[0] += acc[0];
                dir[1] = 0.0f;
                dir[2] += acc[2];
                dir[3] = 0.0f;
                {
                    char *g = gcGlobalVar;

                    scale4(next, dir, *(float *)(g + 0x190));
                }
                __asm__ __volatile__("");
                want[0] = cur[0] + next[0];
                want[1] = world[1];
                want[2] = cur[2] + next[2];
                want[3] = 1.0f;
            }
            matApply(pos, inv[0], want);
            *(s128 *)ik->pos = *(s128 *)pos;
            ik->weight = ik->time = data[5];
        }
    }
}
#endif
