#include "vu0.h"

/* Has the character reached the current path point? If so, reports it through the callback and shifts the point off the front of the passage list. The test depends on the points left: passed or near the point, or the exact offset (and facing) for the last one. The empty asm in the last else keeps the Original's separate jump. */
typedef int s128 __attribute__((mode(TI)));
typedef union { struct { float x, y, z, w; } v; float f[4]; s128 q; } Vec4;

typedef struct {
    float x, y, z, w;
    int last;
    short point;
    short line;
    short x18;
    short x1A;
    int area;
} __attribute__((aligned(8))) Pass;

typedef void (*PassFunc)(int, int);
typedef struct { char *data; int points; int lines; char pad0C[0x18]; } PathE;
typedef struct { PathE e[4]; int n; int pad; } PathSet;

extern PathSet B_001A57E8[];
extern Vec4 ZeroVector;
extern char *getPointData(int, int);
extern int getPathColiGroupByType(int);
extern int func_000FAEC8(void *);
extern int func_000FACB0(void *, void *, void *, int, int, int (*)());
extern int pathJudgeFunc();
extern int widePathCollisionDirect(void *, void *, void *, float, int, int, int);
extern int chkAttainExecOffsetData(void *, void *, void *, void *, void *, float);
extern void StabilizeToYRotQuaternion(void *);
extern float iosGetATan2fExact(float, float);

#define W(type, o) (*(type *)(w + (o)))

static inline void quatToMatrix(void *out, void *quat, void *pos)
{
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
                         : : "r"(quat));
    __asm__ __volatile__("sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         : : "r"(out) : "memory");
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(out), "r"(pos) : "memory");
}

static inline void quatToRot(void *out, void *quat)
{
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
                         : : "r"(quat));
    __asm__ __volatile__("sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         : : "r"(out) : "memory");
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

static inline void vecZero(void *v)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(v) : "memory");
}

static inline PathE *getPathDataAddr(char *w, int id)
{
    PathSet *s = &B_001A57E8[W(int, 0x3C50)];
    int i;

    for (i = 0; i < s->n; i++) {
        if (id == *(int *)(s->e[i].data + 0x1C))
            return &s->e[i];
    }
    return 0;
}

static inline char *getPointDataByAreaIdx(char *w, int b, int area)
{
    PathE *e = getPathDataAddr(w, area);

    if (e != 0)
        return getPointData(e->points, b);
    return 0;
}

static inline void levelRot(void *q)
{
    StabilizeToYRotQuaternion(q);
}

static inline Pass *getPassage(char *w, int i)
{
    if (i < 0x14 && (unsigned)i < W(unsigned int, 0x380))
        return (Pass *)(w + (i << 5) + 0x100);
    return 0;
}

static inline int clipWay(char *w, void *from, void *to)
{
    char geom[0x50] __attribute__((aligned(16)));
    int group = getPathColiGroupByType(W(int, 0x3C50));

    return func_000FACB0(geom, from, to, group, func_000FAEC8(w), pathJudgeFunc);
}

static inline int clipWideWay(char *w, void *from, void *to)
{
    if (W(int, 0xF4) == 0)
        return clipWay(w, from, to);
    return widePathCollisionDirect(w, from, to, W(float, 0x3C3C), W(int, 0x3C40), W(int, 0xF0), 0) != 0;
}

static inline int nearPoint(char *w, char *chara, char *lay, Pass *cur)
{
    Vec4 rot;
    Vec4 m[4];
    Vec4 pos;
    float y;

    rot.q = *(s128 *)(chara + 0x470);
    if (W(int, 0xE8) != 0)
        levelRot(&rot);
    quatToMatrix(m, &rot, *(void **)(lay + 0x134));
    matInverse((float *)m, (float *)m);
    cur->w = 1.0f;
    matApply((float *)&pos, (float *)m, (float *)cur);
    y = pos.v.y;
    *(int *)&pos.v.y = 0;
    if (vu0_dot3(&pos, &pos) <= W(float, 0x3CC) * W(float, 0x3CC) && __builtin_fabsf(y) <= W(float, 0x3D0))
        return 1;
    return 0;
}

static inline int isWide(char *w)
{
    if (W(float, 0x3C3C) > 0.0f && W(int, 0x3C40) > 0)
        return 1;
    return 0;
}

static inline float facesPoint(char *w, char *chara)
{
    Vec4 m[4];
    Vec4 dir;

    quatToRot(m, chara + 0x470);
    vecZero(&m[3]);
    matInverse((float *)m, (float *)m);
    matApply((float *)&dir, (float *)m, (float *)(w + 0xB0));
    *(int *)&dir.v.y = 0;
    vu0_normalize3(&dir, &dir);
    return iosGetATan2fExact(dir.v.x, dir.v.z);
}

static int func_000F69B8(char *w, char *chara, char *lay)
{
    Pass *cur = getPassage(w, 0);
    int reached = 0;
    int i;

    if (cur == 0)
        return 0;
    if (W(unsigned int, 0x380) >= 2) {
        Vec4 to;
        Vec4 moved;
        Vec4 left;
        float dm;
        float dt;

        vu0_sub4(&moved, w, w + 0x30);
        vu0_sub4(&to, cur, w + 0x30);
        vu0_sub4(&left, cur, w);
        if (W(int, 0xE8) != 0) {
            *(int *)&moved.v.y = 0;
            *(int *)&to.v.y = 0;
            *(int *)&left.v.y = 0;
        }
        dm = vu0_dot3(&moved, &moved);
        dt = vu0_dot3(&to, &to);
        vu0_normalize3(&left, &left);
        vu0_normalize3(&to, &to);
        if (vu0_dot3(&left, &to) < 0.0f && dt < dm)
            reached = 1;
    }
    if (W(int, 0x3A0) == 1 && W(int, 0x394) != 0)
        goto done;
    if (W(int, 0x3A0) == 0 && W(int, 0x380) == 1 && W(float, 0x3F4) == 0.0f)
        goto done;
    if (W(unsigned int, 0x380) >= 2 || W(int, 0x3A0) == 1) {
        if (nearPoint(w, chara, lay, cur)) {
            if (getPassage(w, 1) == 0) {
                reached = 1;
            } else if (clipWideWay(w, w, getPassage(w, 1)) == 0) {
                reached = 1;
            } else if (isWide(w)) {
                if (clipWay(w, w, getPassage(w, 1)) == 0 && clipWideWay(w, getPassage(w, 0), getPassage(w, 1)) != 0)
                    reached = 1;
            }
        }
    } else if (chkAttainExecOffsetData(w, cur, lay, &ZeroVector, chara, 0.0f) == 1) {
        if (W(int, 0xA8) == 0 || W(float, 0xE4) == 3.1415926f || W(int, 0xE0) != 0 || __builtin_fabsf(facesPoint(w, chara)) < W(float, 0xE4))
            reached = 1;
        else
                __asm__("");
    }
done:
    if (reached != 0) {
        if (W(int, 0x380) == 1 && W(int, 0xAC) != 0) {
            cur->x18 = 1;
            W(int, 0xAC) = 0;
        }
        if (cur->x18 != 0 && W(unsigned int, 0x380) < 2)
            goto fail;
        W(int, 0x424) = cur->point;
        W(int, 0x428) = cur->area;
        W(int, 0x42C) = cur->point;
        W(int, 0x430) = cur->area;
        if (W(void *, 0x3C44) != 0) {
            char *p = getPointDataByAreaIdx(w, cur->point, cur->area);

            if (p != 0)
                W(PassFunc, 0x3C44)(W(int, 0x3C48), *(short *)(p + 0x1C));
        }
        if (W(int, 0x380) != 0) {
            Pass *pass = (Pass *)(w + 0x100);

            for (i = 0; (unsigned)i < W(int, 0x380) - 1U; i++) {
                *(Pass *)(w + (i << 5) + 0x100) = *(Pass *)(w + ((i + 1) << 5) + 0x100);
                ((Pass *)(w + (i << 5) + 0x100))->x18 = 0;
            }
            W(int, 0x380)--;
        }
        W(s128, 0x50) = W(s128, 0x30) = W(s128, 0x0);
        W(int, 0x40) = -1;
        if (W(int, 0x3A0) == 0 && W(int, 0x380) == 0)
            W(int, 0x408) = 1;
        return 1;
    }
fail:
    return 0;
}
