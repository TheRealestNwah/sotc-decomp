/* func_000FD058: Parked attempt, 96 diffs, same size. Static wall check for calcAttainPosForAttainRange: offsets the position back along dir by the body radius, transforms it into the layout's space and tests the move with the slope-limited finder, the user-path and the path-type collision groups. Pinning cls to $4 (146 -> 102) and o to $3 (96) fixed most of the early numbering; the $4 pin costs one extra copy before the 0x400 load. Remaining: register numbering through the vector helpers, and the matInverse base the Original rematerializes. */
#ifdef NONMATCHING
typedef int s128 __attribute__((mode(TI)));
typedef float Vec4[4] __attribute__((aligned(16)));

typedef struct {
    Vec4 m[4];
    float lim;
} WallJudge;

extern char YUnitVector[];
extern void GetQuaternionByAxisDirZY(void *, void *, void *);
extern void iosApplyRotMatrix(void *, void *, void *);
extern void *isysGetThisSubThread(void);
extern char *GetCharacterClass(void *);
extern int ClipCollisionFinderWithKeepSlopeLimitCB(void *, void *, void *, void *, float, int, void *, int, void *);
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, int, int, int, void *, void *);
extern int ClipCollisionDirect(void *, void *, void *, void *);
extern void *getColiGroupByUserPathWork(void *);
extern void *getPathColiGroupByType(int);
extern int moveCtrlWallJudgeFunc(void *, char *);

static inline void quatAxisX(float *out, float *q)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vmr32.xyzw vf6, vf6\n"
                         "vmul.xyzw vf8, vf6, vf4\n"
                         "vsubz.x vf6, vf7, vf7z\n"
                         "vaddx.y vf6, vf0, vf6x\n"
                         "vsuby.x vf6, vf0, vf5y\n"
                         "vsubz.x vf6, vf6, vf5z\n"
                         "vaddw.z vf6, vf8, vf8w\n"
                         "vsub.w vf6, vf6, vf6\n"
                         "vsub.w vf6, vf0, vf0\n"
                         "vadd.w vf5, vf0, vf0\n"
                         "vmulw.xyz vf6, vf6, vf5w\n"
                         "vaddw.x vf6, vf6, vf0w\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(out), "r"(q) : "memory");
}

static inline void vecScale(void *out, void *v, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         : : "r"(v), "r"(s), "r"(out) : "memory");
}

static inline void vecAdd(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}
static inline void quatPosToMatrix(float *out, float *quat, float *pos)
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
                         : : "r"(out), "r"(quat) : "memory");
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(out), "r"(pos) : "memory");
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

static int func_000FD058(char *obj, float *out, float *rot, char *l, float r, float *m, float *dir, s128 *pos,
                         float *end)
{
    Vec4 ax;
    Vec4 p;
    Vec4 q;
    Vec4 a;
    Vec4 b;
    char hit[0x50];
    char hit2[0x30];
    Vec4 e;
    Vec4 lm[4];
    WallJudge j;
    register char *cls asm("$4");
    register float *o asm("$3");

    *(s128 *)p = *pos;
    GetQuaternionByAxisDirZY(q, dir, YUnitVector);
    o = (float *)(obj + 0x3E0);
    quatAxisX(ax, q);
    vecScale(a, dir, -(o[2] + r));
    vecScale(b, ax, -o[0]);
    vecAdd(p, p, a);
    vecAdd(p, p, b);
    matApply(out, m, p);
    iosApplyRotMatrix(rot, m, dir);
    cls = GetCharacterClass(isysGetThisSubThread());
    j.lim = *(float *)(cls + 0x400) * 57.29578f;
    quatPosToMatrix(lm[0], *(float **)(l + 0x13C), *(float **)(l + 0x134));
    matInverse(j.m[0], lm[0]);
    matApply(p, j.m[0], out);
    *(s128 *)e = *(s128 *)p;
    *(int *)&e[1] = 0;
    matApply(e, lm[0], e);
    if (ClipCollisionFinderWithKeepSlopeLimitCB(hit2, *(void **)(l + 0x134), e, cls + 0xE20,
                                                *(float *)(cls + 0x3E4) + *(float *)(cls + 0x3B8) + 1.0f, 0,
                                                moveCtrlWallJudgeFunc, 0, &j) ||
        ClipCollisionDirectCallBack(hit, *(void **)(l + 0x134), e, getColiGroupByUserPathWork(obj), 0, 0, 0,
                                    moveCtrlWallJudgeFunc, &j) ||
        ClipCollisionDirect(hit, *(void **)(l + 0x134), e, getPathColiGroupByType(*(int *)(obj + 0x3C50))) ||
        ClipCollisionDirect(hit, e, end, getPathColiGroupByType(*(int *)(obj + 0x3C50))))
        return 0;
    return 1;
}
#endif
