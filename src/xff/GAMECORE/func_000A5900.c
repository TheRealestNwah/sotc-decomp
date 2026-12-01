typedef int s128 __attribute__((mode(TI)));

extern char *GetLayoutClass(int);
extern void *isysGetThisSubThread(void);
extern void AI_GetVelocity3XYZ(float *, float *, float *, float *, float *, float);
extern void AI_GetPosition3XYZ(float *, float *, float *, float *, float *, float *, float);
extern int AI_GetSideSignalFromDirLev(void *, void *);
extern float AI_GetRotVelocity(float, float, float, float);
extern void AI_UpdateVelocity(float *, float, float);
extern float iosGetACosfExact(float);
extern float iosGetASinfExact(float);
extern s128 ZeroVector;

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

static inline void normalize3to(float *dst, float *v)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(v) : "memory");
}

#ifdef NONMATCHING /* 4 diffs with -fno-strict-aliasing (config/ee_cflags.json), same word count. As in func_000A5660, the thread lookup comes first and the 0x290 load sits between it and GetLayoutClass, which fixes the prologue float-save order and the delay slot; no barrier before AI_GetPosition3XYZ. The 0x134 destination is loaded and vel read into a local before the pos copy, which puts the copies in the Original's order. Remaining: the dir pointer (s0 = sp+0x20) is still set up after the copies instead of right after AI_GetPosition3XYZ, and vel's lq follows the pos copy (an early pd local is worse). */
static void func_000A5900(char *p_)
{
    register char *p __asm__("$18") = p_;
    float vel[4] __attribute__((aligned(16)));
    float pos[4] __attribute__((aligned(16)));
    float dir[4] __attribute__((aligned(16)));
    float nv[4] __attribute__((aligned(16)));
    float nw[4] __attribute__((aligned(16)));
    float t, d, ang, as;
    char *obj;
    char *q;

    {
    void *th = isysGetThisSubThread();
    t = *(float *)(p + 0x290);
    obj = GetLayoutClass((int)th);
    }
    AI_GetVelocity3XYZ(vel, (float *)(p + 0x6B0), (float *)(p + 0x6C0), (float *)(p + 0x6D0), (float *)(p + 0x6E0), t);
    AI_GetPosition3XYZ(pos, (float *)(p + 0x6B0), (float *)(p + 0x6C0), (float *)(p + 0x6D0), (float *)(p + 0x700), (float *)(p + 0x6E0), t);
    pos[3] = 1.0f;
    {
    s128 *dst = *(s128 **)(obj + 0x134);
    s128 vv = *(s128 *)vel;
    *dst = *(s128 *)pos;
    *(s128 *)dir = vv;
    }
    do {
        dir[1] = 0.0f;
        normalize3(dir);
        q = p + 0x240;
        __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                             "lqc2 vf6, 0x0(%2)\n"
                             "vaddw.x vf7, vf0, vf0w\n"
                             "vmul.xyz vf6, vf5, vf6\n"
                             "vaddax.x ACC, vf0, vf6x\n"
                             "vmadday.x ACC, vf7, vf6y\n"
                             "vmaddz.x vf6, vf7, vf6z\n"
                             "qmfc2.ni %0, vf6\n"
                             : "=r"(d) : "r"(dir), "r"(q));
        ang = iosGetACosfExact(d);
        {
            int side = AI_GetSideSignalFromDirLev(q, dir);
            *(float *)(p + 0x2F0) = d;
            *(float *)(p + 0x2F4) =
                AI_GetRotVelocity(*(float *)(p + 0x2F4) * 90.0f * 3.1415927f / 180.0f, ang * (float)side, 1.0f, 0.1f) * 180.0f / 282.74332f;
        }
        normalize3to(nv, vel);
        as = iosGetASinfExact(nv[1]);
        AI_UpdateVelocity((float *)(p + 0x304), as, 1.0f);
    } while (0);
    AI_UpdateVelocity((float *)(p + 0x2FC), as, 1.0f);
    *(s128 *)(p + 0x730) = *(s128 *)vel;
    *(s128 *)(p + 0x2E0) = ZeroVector;
    normalize3to(nw, (float *)(p + 0x730));
    *(float *)(p + 0x304) = iosGetASinfExact(nw[1]);
    *(float *)(p + 0x314) = 1.0f;
    *(float *)(p + 0x30C) = 1.0f;
    *(float *)(p + 0x318) = 0.0f;
}
#endif
