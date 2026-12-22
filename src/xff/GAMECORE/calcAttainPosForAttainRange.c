/* Finds a position from which the character can reach target: straight ahead (or straight back when there is a judge volume behind), then at the eight turn angles, starting from the one that worked last time. Sets *turned when it had to try the angles. */
#include "vu0.h"
typedef int s128 __attribute__((mode(TI)));
typedef union { struct { float x, y, z, w; } v; float f[4]; s128 q; } Vec4;

extern void StabilizeToYRotQuaternion(void *);
extern int CheckPositionInsideOfJudgeVolumeObject(void *, void *, void *, void *);
extern void iosApplyRotMatrix(void *, void *, void *);
extern void iosRotMatrixY(void *, float);
static int func_000FD058(char *obj, void *out, void *rot, char *l, float r, Vec4 *m, Vec4 *dir, Vec4 *pos, Vec4 *target);

#define F(p, o) (*(float *)((char *)(p) + (o)))
#define I(p, o) (*(int *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))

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

static const float turnAngles[8] = { 0.0f, 45.0f, -45.0f, 90.0f, -90.0f, 135.0f, -135.0f, 180.0f };

int calcAttainPosForAttainRange(char *w, int *turned, void *out, void *rot, Vec4 *target, int level, int wide)
{
    char *path = P(w, 4);
    char *range = path + 0x3E0;
    char *volume = P(P(w, 0), 0x24);
    char *lay = P(w, 0x18);
    char *judge = P(w, 8);
    float half = 0.0f;
    Vec4 inv[4];
    Vec4 m[4];
    Vec4 pos;
    Vec4 dir;
    Vec4 q;
    int i;
    int turn;

    *turned = 0;
    if (F(range, 0x18) < 2.3561943f)
        half = (F(range, 0x10) + F(range, 0x14)) * 0.5f;
    else if (__builtin_fabsf(F(range, 8)) < 0.1f && __builtin_fabsf(F(range, 0)) < 0.1f)
        return 0;
    q.q = *(s128 *)P(lay, 0x13C);
    if (level != 0)
        StabilizeToYRotQuaternion(&q);
    if ((__builtin_fabsf(F(range, 0)) < 0.1f && I(path, 0x40) == -1) || I(path, 0xA8) != 0) {
        quatToMatrix(m, &q, P(lay, 0x134));
        matInverse((float *)inv, (float *)m);
        matApply((float *)&pos, (float *)inv, (float *)target);
        if (I(path, 0xA8) == 0) {
            if (pos.v.z < 0.0f && volume != 0) {
                char work[0x60] __attribute__((aligned(16)));

                vu0_scale3(&dir, &pos, -1.0f);
                dir.v.y = 0.0f;
                dir.v.w = 1.0f;
                vu0_normalize3(&dir, &dir);
                if (func_000FD058(path, out, rot, lay, half, m, &dir, &pos, target) != 0 &&
                    CheckPositionInsideOfJudgeVolumeObject(work, judge, volume, out) != 0)
                    return 1;
            }
            dir.q = pos.q;
        } else {
            iosApplyRotMatrix(&dir, inv, path + 0xB0);
        }
        *(int *)&dir.v.y = 0;
        dir.v.w = 1.0f;
        vu0_normalize3(&dir, &dir);
        if (func_000FD058(path, out, rot, lay, half, m, &dir, &pos, target) != 0)
            return 1;
        if (I(path, 0xA8) != 0)
            return 1;
        if (wide == 0)
            return 1;
    }
    *turned = 1;
    quatToMatrix(m, &q, path + 0x50);
    matInverse((float *)inv, (float *)m);
    matApply((float *)&pos, (float *)inv, (float *)target);
    dir.q = pos.q;
    *(int *)&dir.v.y = 0;
    dir.v.w = 1.0f;
    vu0_normalize3(&dir, &dir);
    turn = I(path, 0x40);
    if (turn < 0)
        turn = 0;
    for (i = 0; i < 8; i++) {
        Vec4 work[4];
        Vec4 d2;

        iosRotMatrixY(work, turnAngles[turn] * 0.017453293f);
        matApply((float *)&d2, (float *)work, (float *)&dir);
        if (func_000FD058(path, out, rot, lay, half, m, &d2, &pos, target) != 0) {
            I(path, 0x40) = turn;
            return 1;
        }
        turn++;
        turn &= 7;
    }
    return 0;
}
