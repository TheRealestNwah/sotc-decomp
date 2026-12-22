#include "common.h"

typedef union {
    s128 q;
    float f[4];
} Vec4;

typedef struct {
    Vec4 pad[4];
    Vec4 pos;
} Hit;

typedef struct {
    Vec4 q0;
    Vec4 q10;
    Vec4 q20;
    Vec4 q30;
    Vec4 q40;
    char pad50[0x30];
    int x80;
    int pad84[3];
} SlideResult;

typedef struct {
    int a;
    int b;
} Flags;

extern Vec4 ZeroVector;
extern Vec4 ZeroPoint;
extern char *GetCharacterClass(void *);
extern void ForceUnparentLayoutObj(void *);
extern void UnlinkSecureParentInfo(void *);
extern void LinkSecureParentInfoByGP(void *, void *);
extern void charrootdyn_getRegularColFinderPosition(void *, char *, void *, void *);
extern void charrootdyn_getCollisionDB(void *, void *, void *, void *, void *, float, void *);
extern int charrootdyn_slidecollisionCB(void *, void *, void *, void *, float, float, void *,
                                        void *, void *, void *);
extern int charrootdyn_HslidecollisionCB(void *, void *, void *, void *, float, float, void *,
                                         void *, void *, void *, void *);
extern void charrootdyn_setkeepcolhitstatus(char *, void *, void *, void *, void *, float);
extern int charrootdyn_slideExceptionJudgeCB();
extern int ClipCollisionFinderCallBack(void *, void *, void *, void *, void *, void *);
extern int CheckUnderVariableXZSurface(void *, void *, void *, void *);
extern void GetCharaVCollisionStatus(char *);

static inline void quatNormalize(void *d, void *a)
{
    __asm__ __volatile__("lqc2 vf14, 0x0(%0)\n"
                         "vmul.xyzw vf15, vf14, vf14\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "vrsqrt Q, vf0w, vf15x\n"
                         "vwaitq\n"
                         "vmulq.xyzw vf15, vf14, Q\n"
                         "sqc2 vf15, 0x0(%0)\n"
                         :
                         : "r"(d)
                         : "memory");
}

static inline void rotatePoint(void *out, void *point, void *quaternion)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)" : : "r"(point));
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
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(quaternion)
                         : "memory");
}

static inline void addXYZ(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(a), "r"(b)
                         : "memory");
}

static inline void subXYZ(void *d, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(d), "r"(a), "r"(b)
                         : "memory");
}

static inline void subXYZW(void *t, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         :
                         : "r"(t), "r"(a), "r"(b)
                         : "memory");
}

static inline void scaleXYZ(void *out, void *t, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(t), "r"(s)
                         : "memory");
}

/* charrootdyn_getWaterStatus, inlined. */
static inline int getWaterStatus(char *c, Vec4 *out, void *group, void *finder, Vec4 *point,
                                 float height)
{
    Vec4 adjusted;
    Hit water;
    Hit obstacle;
    Vec4 finish;
    Hit obstacle2;
    Vec4 finish2;
    int ok;
    float below;

    adjusted.q = point->q;
    adjusted.f[1] += height;
    if (CheckUnderVariableXZSurface(&water, point, &adjusted, group)) {
        finish.q = point->q;
        finish.f[1] += height;
        if (ClipCollisionFinderCallBack(&obstacle, point, &finish, finder,
                                        charrootdyn_slideExceptionJudgeCB, 0) &&
            obstacle.pos.f[1] > water.pos.f[1]) {
            ok = 0;
        } else {
            ok = 1;
            out->q = water.pos.q;
        }
    } else {
        ok = 0;
    }
    if (ok) {
        finish2.q = out->q;
        finish2.f[1] += height + height;
        if (ClipCollisionFinderCallBack(&obstacle2, out, &finish2, finder,
                                        charrootdyn_slideExceptionJudgeCB, 0)) {
            register float y __asm__("$f0") = out->f[1];

            below = y - obstacle2.pos.f[1];
        } else {
            below = -height * 2.0f;
        }
        *(float *)(c + 0x10C4) = below;
        __asm__ __volatile__("" : : : "memory");
        *(char *)(c + 0x362) = 1;
        *(float *)(c + 0x10C8) = out->f[1];
        *(float *)(c + 0x10CC) = out->f[1] - (point->f[1] + height);
    }
    return *(char *)(c + 0x362);
}

static inline int hitJudge(void *out, void *from, void *to, void *finder)
{
    return ClipCollisionFinderCallBack(out, from, to, finder, charrootdyn_slideExceptionJudgeCB, 0);
}

/* Slides against walls; the layout definition picks which walls are skipped. */
static inline int slideByDef(void *out, void *from, void *to, void *delta, void *finder, char *def,
                             float radius, Flags *flags)
{
    if (def != 0) {
        register Flags *p __asm__("$3") = flags;
        Flags *f = p;

        p->a = (*(unsigned int *)(def + 0x68) >> 11) & 1;
        flags->b = (*(unsigned int *)(def + 0x68) >> 15) & 1;
        return charrootdyn_slidecollisionCB(out, from, to, delta, radius, 0.01f, finder, 0,
                                            charrootdyn_slideExceptionJudgeCB, f);
    }
    return charrootdyn_slidecollisionCB(out, from, to, delta, radius, 0.01f, finder, 0, 0, 0);
}

/* Root update without root motion: only pushes the character out of walls, then checks ground and
 * water. */
void norootdynamics(void *obj, void *a1, float f0, void *a2, float dt, float f2, int collide,
                    float f3, void *a4)
{
    char *c = GetCharacterClass(obj);
    void *q = *(void **)(c + 0x13C);
    Vec4 *pos = *(Vec4 **)(c + 0x134);
    void *prev = *(void **)(c + 0x138);
    SlideResult r;
    Vec4 to;
    Vec4 from;
    Vec4 v;
    Vec4 at;
    Vec4 *vel;

    quatNormalize(q, q);
    ForceUnparentLayoutObj(obj);
    if (collide != 0) {
        void *col = c + 0x4C0;
        char *def = *(char **)(c + 0x1C0);
        float radius = *(float *)(c + 0xE34);
        int *finder = (int *)(c + 0xE20);
        Vec4 *off = (Vec4 *)(c + 0x6D0);

        charrootdyn_getRegularColFinderPosition(col, c, q, pos);
        charrootdyn_getCollisionDB(finder, *(char **)(c + 0xE38) + *(short *)(c + 0x370) * 4, obj,
                                   col, c + 0x4D0, radius, def);
        if (*finder != 0) {
            float r0 = *(float *)(c + 0xE0C);
            int hit;
            Vec4 *p;

            rotatePoint(&v, c + 0xE00, q);
            addXYZ(&from, prev, &v);
            addXYZ(&to, pos, &v);
            /* The Original forms ZeroVector's high half before the branch and never uses it there.
             */
            p = &ZeroVector;
            p = &to;
            if (*(unsigned char *)(c + 0xA25) == 1 ||
                (*(unsigned char *)(c + 0xA25) == 2 && p->f[1] >= from.f[1])) {
                hit = charrootdyn_HslidecollisionCB(&r, &from, &to, &ZeroVector, r0, 0.01f, finder,
                                                    0, 0, 0, 0);
                __asm__("" : "+r"(hit));
            } else {
                hit = slideByDef(&r, &from, &to, &ZeroVector, finder, def, r0, (Flags *)&at);
            }
            /* Raises the callback address's allocation priority so it takes $s5. */
            __asm__("" : "+r"(hit) : "m"(*(int *)charrootdyn_slideExceptionJudgeCB));
            if (hit != 0) {
                charrootdyn_setkeepcolhitstatus(c, &r.q20, &to, &r.q30, &r.q40, r0);
                if (*(signed char *)(c + 0xB20) == 0) {
                    subXYZ(prev, &r.q10, &v);
                }
                subXYZ(pos, &r, &v);
            }
            {
                float h = -*(float *)(c + 0x3DC);

                at.q = pos->q;
                at.f[1] += h;
            }
            if (hitJudge(&r, prev, &at, finder) != 0) {
                off->q = ZeroVector.q;
                UnlinkSecureParentInfo(c + 0xF70);
                LinkSecureParentInfoByGP(c + 0xF70, &r);
                *(int *)(c + 0xFC0) = 0;
                *(char *)(c + 0x35D) = 1;
            }
            GetCharaVCollisionStatus(c);
        }
        if (*(char *)(def + 0x6B) & 1) {
            getWaterStatus(c, &at, *(char **)(c + 0xE38) + *(short *)(c + 0x370) * 4, finder, pos,
                           -*(float *)(c + 0x3DC));
        }
    }
    vel = (Vec4 *)(c + 0x30);
    subXYZW(&r, pos, prev);
    scaleXYZ(vel, &r, f2);
    vel->f[3] = 0.0f;
}
