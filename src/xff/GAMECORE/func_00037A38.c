typedef int s128 __attribute__((mode(TI)));
typedef union {
    s128 q;
    float f[4];
} Vec4;
typedef struct {
    char pad00[0x40];
    Vec4 pos;
} Geo;

extern int character_ikcolattrfilter(void *, void *);
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, int, int, int, void *, int);
extern int ClipCollisionFinderCallBack(void *, void *, void *, void *, void *, int);

static inline void scaleXYZ(Vec4 *out, Vec4 *v, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         : : "r"(v), "r"(s), "r"(out) : "memory");
}

static inline void addXYZ(Vec4 *out, Vec4 *a, Vec4 *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         : : "r"(a), "r"(b), "r"(out) : "memory");
}

static inline void subXYZ(Vec4 *out, Vec4 *a, Vec4 *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         : : "r"(a), "r"(b), "r"(out), "r"(out), "r"(b) : "memory");
}

static inline void lerpXYZ(Vec4 *out, Vec4 *a, Vec4 *b, float t)
{
    __asm__ __volatile__("mfc1 $8, %2\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyz ACC, vf5, vf7x\n"
                         "vmaddw.xyz vf5, vf6, vf8w\n"
                         "sqc2 vf5, 0x0(%3)\n"
                         : : "r"(a), "r"(b), "f"(t), "r"(out) : "$8", "memory");
}

/* Finds the furthest free point between a and b, both moved along dir by step0: while the line hits something
 * it pushes the middle out by step1 and pulls the end back to the hit, at most ten times. Falls back to b. */
static void func_00037A38(Vec4 *out, Vec4 *a, Vec4 *b, Vec4 *dir, int direct, void *finder, float step0, float step1)
{
    Vec4 ofs;
    Vec4 from;
    Vec4 to;
    Geo hit;
    Vec4 mid;
    Vec4 push;
    Vec4 next;
    int count;
    int r;

    scaleXYZ(&ofs, dir, step0);
    addXYZ(&from, a, &ofs);
    addXYZ(&to, b, &ofs);
    count = 10;
    for (;;) {
        if (direct != 0)
            r = ClipCollisionDirectCallBack(&hit, &from, &to, finder, 0, 0, 0, character_ikcolattrfilter, 0);
        else
            r = ClipCollisionFinderCallBack(&hit, &from, &to, finder, character_ikcolattrfilter, 0);
        if (r == 0) {
            subXYZ(out, &to, &ofs);
            return;
        }
        lerpXYZ(&mid, &from, &to, 0.5f);
        scaleXYZ(&push, dir, step1);
        addXYZ(&next, &mid, &push);
        if (--count != 0) {
            if (direct != 0) {
                if (ClipCollisionDirectCallBack(&hit, &next, &mid, finder, 0, 0, 0, character_ikcolattrfilter, 0) != 0) {
                    addXYZ(&to, &hit.pos, &ofs);
                    continue;
                }
                out->q = b->q;
                return;
            } else {
                if (ClipCollisionFinderCallBack(&hit, &next, &mid, finder, character_ikcolattrfilter, 0) != 0) {
                    addXYZ(&to, &hit.pos, &ofs);
                    continue;
                }
                out->q = b->q;
                return;
            }
        } else {
            out->q = b->q;
            return;
        }
    }
}
