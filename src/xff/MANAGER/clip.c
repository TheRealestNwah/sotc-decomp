#ifdef TARGET_PC
#include "vu0_regs.h"
#endif
/* The MANAGER clip tests against the camera, on the VU. */
extern char *iosgluGetCameraContext(void);

int clipBySphere(void *sphere)
{
    char *context = iosgluGetCameraContext();
    int flags;

#ifdef TARGET_PC
    {
        vu0_load(27, (char *)(sphere));
        vu0_load(28, (char *)(context + 0x1E0));
        vu0_load(29, (char *)(context + 0x1E0) + 0x10);
        vu0_load(30, (char *)(context + 0x1E0) + 0x20);
        vu0_add(&VF(26), VU0_X, VF(0), vu0_bc(VF(27), 3));
        vu0_load(31, (char *)(context + 0x1E0) + 0x30);
        vu0_move(&VF(26), 14, VF(0));
        vu0_mul(&vu0_acc, VU0_XYZW, VF(28), vu0_bc(VF(26), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(29), vu0_bc(VF(26), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(30), vu0_bc(VF(26), 2));
        vu0_madd(&VF(26), VU0_XYZW, VF(31), vu0_bc(VF(26), 3));
        vu0_load(28, (char *)(context + 0x5A0));
        vu0_load(29, (char *)(context + 0x5A0) + 0x10);
        vu0_load(30, (char *)(context + 0x5A0) + 0x20);
        vu0_load(31, (char *)(context + 0x5A0) + 0x30);
        vu0_mul(&vu0_acc, VU0_XYZW, VF(28), vu0_bc(VF(27), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(29), vu0_bc(VF(27), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(30), vu0_bc(VF(27), 2));
        vu0_madd(&VF(27), VU0_XYZW, VF(31), vu0_bc(VF(0), 3));
        vu0_add(&VF(27), VU0_W, VF(27), vu0_bc(VF(26), 0));
        vu0_clipw(VF(27), vu0_bc(VF(27), 3));
        flags = vu0_clip;
    }
#else
    __asm__ __volatile__(
        ".set noreorder\n"
        "lqc2 vf27, 0(%1)\n"
        "lqc2 vf28, 0(%2)\n"
        "lqc2 vf29, 0x10(%2)\n"
        "lqc2 vf30, 0x20(%2)\n"
        "vaddw.x vf26, vf0, vf27w\n"
        "lqc2 vf31, 0x30(%2)\n"
        "vmove.yzw vf26, vf0\n"
        "vmulax.xyzw ACC, vf28, vf26x\n"
        "vmadday.xyzw ACC, vf29, vf26y\n"
        "vmaddaz.xyzw ACC, vf30, vf26z\n"
        "vmaddw.xyzw vf26, vf31, vf26w\n"
        "lqc2 vf28, 0(%3)\n"
        "lqc2 vf29, 0x10(%3)\n"
        "lqc2 vf30, 0x20(%3)\n"
        "lqc2 vf31, 0x30(%3)\n"
        "vmulax.xyzw ACC, vf28, vf27x\n"
        "vmadday.xyzw ACC, vf29, vf27y\n"
        "vmaddaz.xyzw ACC, vf30, vf27z\n"
        "vmaddw.xyzw vf27, vf31, vf0w\n"
        "vaddx.w vf27, vf27, vf26x\n"
        "vclipw.xyz vf27, vf27w\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "cfc2.ni %0, $18\n"
        ".set reorder\n"
        : "=&r"(flags) : "r"(sphere), "r"(context + 0x1E0), "r"(context + 0x5A0) : "memory");
#endif
    return flags & 0x3F;
}

int clipByMinMaxCube(void *a, void *b, void *m)
{
    int r;
    int t;

#ifdef TARGET_PC
    {
        vu0_load(1, (char *)(a));
        vu0_load(2, (char *)(b));
        vu0_load(4, (char *)(m));
        vu0_load(5, (char *)(m) + 0x10);
        vu0_load(6, (char *)(m) + 0x20);
        vu0_move(&VF(1), VU0_W, VF(0));
        vu0_move(&VF(2), VU0_W, VF(0));
        vu0_load(7, (char *)(m) + 0x30);
    }
#else
    __asm__ __volatile__("lqc2 vf1, 0x0(%0)\n"
                         "lqc2 vf2, 0x0(%1)\n"
                         "lqc2 vf4, 0x0(%2)\n"
                         "lqc2 vf5, 0x10(%2)\n"
                         "lqc2 vf6, 0x20(%2)\n"
                         "vmove.w vf1, vf0\n"
                         "vmove.w vf2, vf0\n"
                         "lqc2 vf7, 0x30(%2)\n"
                         : : "r"(a), "r"(b), "r"(m) : "memory");
#endif
    r = 0x3F;
#ifdef TARGET_PC
    {
        vu0_move(&VF(10), VU0_XYZ, VF(1));
        vu0_move(&VF(11), VU0_X, VF(1));
        vu0_move(&VF(11), 6, VF(2));
        vu0_move(&VF(15), VU0_Y, VF(2));
        vu0_move(&VF(16), VU0_X, VF(2));
        vu0_mul(&vu0_acc, VU0_XYZW, VF(4), vu0_bc(VF(10), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(5), vu0_bc(VF(10), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(6), vu0_bc(VF(10), 2));
        vu0_madd(&VF(20), VU0_XYZW, VF(7), vu0_bc(VF(0), 3));
        vu0_move(&VF(12), VU0_Y, VF(1));
        vu0_move(&VF(12), 5, VF(2));
        vu0_move(&VF(13), VU0_Z, VF(1));
        vu0_clipw(VF(20), vu0_bc(VF(20), 3));
        vu0_mul(&vu0_acc, VU0_XYZW, VF(4), vu0_bc(VF(11), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(5), vu0_bc(VF(11), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(6), vu0_bc(VF(11), 2));
        vu0_madd(&VF(21), VU0_XYZW, VF(7), vu0_bc(VF(0), 3));
        vu0_move(&VF(13), 3, VF(2));
        t = vu0_clip;
    }
#else
    __asm__ __volatile__("vmove.xyz vf10, vf1\n"
                         "vmove.x vf11, vf1\n"
                         "vmove.yz vf11, vf2\n"
                         "vmove.y vf15, vf2\n"
                         "vmove.x vf16, vf2\n"
                         "vmulax.xyzw ACC, vf4, vf10x\n"
                         "vmadday.xyzw ACC, vf5, vf10y\n"
                         "vmaddaz.xyzw ACC, vf6, vf10z\n"
                         "vmaddw.xyzw vf20, vf7, vf0w\n"
                         "vmove.y vf12, vf1\n"
                         "vmove.xz vf12, vf2\n"
                         "vmove.z vf13, vf1\n"
                         ".word 0x4BD4A1FF\n"
                         "vmulax.xyzw ACC, vf4, vf11x\n"
                         "vmadday.xyzw ACC, vf5, vf11y\n"
                         "vmaddaz.xyzw ACC, vf6, vf11z\n"
                         "vmaddw.xyzw vf21, vf7, vf0w\n"
                         "vmove.xy vf13, vf2\n"
                         "cfc2.ni %0, $vi18\n"
                         : "=r"(t) : : "memory");
#endif
#ifdef TARGET_PC
    {
        r = (r) & (t);
    }
#else
    __asm__("and %0, %0, %1" : "+r"(r) : "r"(t));
#endif
    if (r != 0) {
#ifdef TARGET_PC
        {
            vu0_clipw(VF(21), vu0_bc(VF(21), 3));
            vu0_mul(&vu0_acc, VU0_XYZW, VF(4), vu0_bc(VF(12), 0));
            vu0_madd(&vu0_acc, VU0_XYZW, VF(5), vu0_bc(VF(12), 1));
            vu0_madd(&vu0_acc, VU0_XYZW, VF(6), vu0_bc(VF(12), 2));
            vu0_madd(&VF(20), VU0_XYZW, VF(7), vu0_bc(VF(0), 3));
            vu0_move(&VF(14), 3, VF(1));
            t = vu0_clip;
        }
#else
        __asm__ __volatile__(".word 0x4BD5A9FF\n"
                             "vmulax.xyzw ACC, vf4, vf12x\n"
                             "vmadday.xyzw ACC, vf5, vf12y\n"
                             "vmaddaz.xyzw ACC, vf6, vf12z\n"
                             "vmaddw.xyzw vf20, vf7, vf0w\n"
                             "vmove.xy vf14, vf1\n"
                             "cfc2.ni %0, $vi18\n"
                             : "=r"(t) : : "memory");
#endif
#ifdef TARGET_PC
        {
            r = (r) & (t);
        }
#else
        __asm__("and %0, %0, %1" : "+r"(r) : "r"(t));
#endif
        if (r != 0) {
#ifdef TARGET_PC
            {
                vu0_clipw(VF(20), vu0_bc(VF(20), 3));
                vu0_mul(&vu0_acc, VU0_XYZW, VF(4), vu0_bc(VF(13), 0));
                vu0_madd(&vu0_acc, VU0_XYZW, VF(5), vu0_bc(VF(13), 1));
                vu0_madd(&vu0_acc, VU0_XYZW, VF(6), vu0_bc(VF(13), 2));
                vu0_madd(&VF(21), VU0_XYZW, VF(7), vu0_bc(VF(0), 3));
                vu0_move(&VF(14), VU0_Z, VF(2));
                t = vu0_clip;
            }
#else
            __asm__ __volatile__(".word 0x4BD4A1FF\n"
                                 "vmulax.xyzw ACC, vf4, vf13x\n"
                                 "vmadday.xyzw ACC, vf5, vf13y\n"
                                 "vmaddaz.xyzw ACC, vf6, vf13z\n"
                                 "vmaddw.xyzw vf21, vf7, vf0w\n"
                                 "vmove.z vf14, vf2\n"
                                 "cfc2.ni %0, $vi18\n"
                                 : "=r"(t) : : "memory");
#endif
#ifdef TARGET_PC
            {
                r = (r) & (t);
            }
#else
            __asm__("and %0, %0, %1" : "+r"(r) : "r"(t));
#endif
            if (r != 0) {
#ifdef TARGET_PC
                {
                    vu0_clipw(VF(21), vu0_bc(VF(21), 3));
                    vu0_mul(&vu0_acc, VU0_XYZW, VF(4), vu0_bc(VF(14), 0));
                    vu0_madd(&vu0_acc, VU0_XYZW, VF(5), vu0_bc(VF(14), 1));
                    vu0_madd(&vu0_acc, VU0_XYZW, VF(6), vu0_bc(VF(14), 2));
                    vu0_madd(&VF(20), VU0_XYZW, VF(7), vu0_bc(VF(0), 3));
                    vu0_move(&VF(15), 5, VF(1));
                    t = vu0_clip;
                }
#else
                __asm__ __volatile__(".word 0x4BD5A9FF\n"
                                     "vmulax.xyzw ACC, vf4, vf14x\n"
                                     "vmadday.xyzw ACC, vf5, vf14y\n"
                                     "vmaddaz.xyzw ACC, vf6, vf14z\n"
                                     "vmaddw.xyzw vf20, vf7, vf0w\n"
                                     "vmove.xz vf15, vf1\n"
                                     "cfc2.ni %0, $vi18\n"
                                     : "=r"(t) : : "memory");
#endif
#ifdef TARGET_PC
                {
                    r = (r) & (t);
                }
#else
                __asm__("and %0, %0, %1" : "+r"(r) : "r"(t));
#endif
                if (r != 0) {
#ifdef TARGET_PC
                    {
                        vu0_clipw(VF(20), vu0_bc(VF(20), 3));
                        vu0_mul(&vu0_acc, VU0_XYZW, VF(4), vu0_bc(VF(15), 0));
                        vu0_madd(&vu0_acc, VU0_XYZW, VF(5), vu0_bc(VF(15), 1));
                        vu0_madd(&vu0_acc, VU0_XYZW, VF(6), vu0_bc(VF(15), 2));
                        vu0_madd(&VF(21), VU0_XYZW, VF(7), vu0_bc(VF(0), 3));
                        vu0_move(&VF(16), 6, VF(1));
                        t = vu0_clip;
                    }
#else
                    __asm__ __volatile__(".word 0x4BD4A1FF\n"
                                         "vmulax.xyzw ACC, vf4, vf15x\n"
                                         "vmadday.xyzw ACC, vf5, vf15y\n"
                                         "vmaddaz.xyzw ACC, vf6, vf15z\n"
                                         "vmaddw.xyzw vf21, vf7, vf0w\n"
                                         "vmove.yz vf16, vf1\n"
                                         "cfc2.ni %0, $vi18\n"
                                         : "=r"(t) : : "memory");
#endif
#ifdef TARGET_PC
                    {
                        r = (r) & (t);
                    }
#else
                    __asm__("and %0, %0, %1" : "+r"(r) : "r"(t));
#endif
                    if (r != 0) {
#ifdef TARGET_PC
                        {
                            vu0_clipw(VF(21), vu0_bc(VF(21), 3));
                            vu0_mul(&vu0_acc, VU0_XYZW, VF(4), vu0_bc(VF(16), 0));
                            vu0_madd(&vu0_acc, VU0_XYZW, VF(5), vu0_bc(VF(16), 1));
                            vu0_madd(&vu0_acc, VU0_XYZW, VF(6), vu0_bc(VF(16), 2));
                            vu0_madd(&VF(20), VU0_XYZW, VF(7), vu0_bc(VF(0), 3));
                            vu0_move(&VF(17), VU0_XYZ, VF(2));
                            t = vu0_clip;
                        }
#else
                        __asm__ __volatile__(".word 0x4BD5A9FF\n"
                                             "vmulax.xyzw ACC, vf4, vf16x\n"
                                             "vmadday.xyzw ACC, vf5, vf16y\n"
                                             "vmaddaz.xyzw ACC, vf6, vf16z\n"
                                             "vmaddw.xyzw vf20, vf7, vf0w\n"
                                             "vmove.xyz vf17, vf2\n"
                                             "cfc2.ni %0, $vi18\n"
                                             : "=r"(t) : : "memory");
#endif
#ifdef TARGET_PC
                        {
                            r = (r) & (t);
                        }
#else
                        __asm__("and %0, %0, %1" : "+r"(r) : "r"(t));
#endif
                        if (r != 0) {
#ifdef TARGET_PC
                            {
                                vu0_clipw(VF(20), vu0_bc(VF(20), 3));
                                vu0_mul(&vu0_acc, VU0_XYZW, VF(4), vu0_bc(VF(17), 0));
                                vu0_madd(&vu0_acc, VU0_XYZW, VF(5), vu0_bc(VF(17), 1));
                                vu0_madd(&vu0_acc, VU0_XYZW, VF(6), vu0_bc(VF(17), 2));
                                vu0_madd(&VF(21), VU0_XYZW, VF(7), vu0_bc(VF(0), 3));
                                t = vu0_clip;
                            }
#else
                            __asm__ __volatile__(".word 0x4BD4A1FF\n"
                                                 "vmulax.xyzw ACC, vf4, vf17x\n"
                                                 "vmadday.xyzw ACC, vf5, vf17y\n"
                                                 "vmaddaz.xyzw ACC, vf6, vf17z\n"
                                                 "vmaddw.xyzw vf21, vf7, vf0w\n"
                                                 "vnop\n"
                                                 "cfc2.ni %0, $vi18\n"
                                                 : "=r"(t) : : "memory");
#endif
#ifdef TARGET_PC
                            {
                                r = (r) & (t);
                            }
#else
                            __asm__("and %0, %0, %1" : "+r"(r) : "r"(t));
#endif
                            if (r != 0) {
#ifdef TARGET_PC
                                {
                                    vu0_clipw(VF(21), vu0_bc(VF(21), 3));
                                    t = vu0_clip;
                                }
#else
                                __asm__ __volatile__(".word 0x4BD5A9FF\n"
                                                     "vnop\n"
                                                     "vnop\n"
                                                     "vnop\n"
                                                     "vnop\n"
                                                     "vnop\n"
                                                     "cfc2.ni %0, $vi18\n"
                                                     : "=r"(t) : : "memory");
#endif
#ifdef TARGET_PC
                                {
                                    r = (r) & (t);
                                }
#else
                                __asm__("and %0, %0, %1" : "+r"(r) : "r"(t));
#endif
                                if (r != 0) {
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return r;
}

void getZ(void *a0, void *a1, void *a2)
{
#ifdef TARGET_PC
    {
        vu0_load(1, (char *)(a1));
        vu0_load(24, (char *)(a2));
        vu0_load(25, (char *)(a2) + 0x10);
        vu0_load(26, (char *)(a2) + 0x20);
        vu0_load(27, (char *)(a2) + 0x30);
        vu0_mul(&vu0_acc, VU0_XYZW, VF(24), vu0_bc(VF(1), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(25), vu0_bc(VF(1), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(26), vu0_bc(VF(1), 2));
        vu0_madd(&VF(28), VU0_XYZW, VF(27), vu0_bc(VF(0), 3));
        vu0_mr32(&VF(28), VU0_Y, VF(28));
        vu0_mr32(&VF(28), VU0_X, VF(28));
        vu0_add(&VF(28), VU0_X, VF(28), vu0_bc(VF(1), 3));
        vu0_sub(&VF(28), VU0_Z, VF(28), vu0_bc(VF(1), 3));
        vu0_store((char *)(a0), 28);
    }
#else
    __asm__ __volatile__(".set noreorder\n"
        "lqc2 vf1, 0x0(%1)\n"
        "lqc2 vf24, 0x0(%2)\n"
        "lqc2 vf25, 0x10(%2)\n"
        "lqc2 vf26, 0x20(%2)\n"
        "lqc2 vf27, 0x30(%2)\n"
        "vmulax.xyzw ACC, vf24, vf1x\n"
        "vmadday.xyzw ACC, vf25, vf1y\n"
        "vmaddaz.xyzw ACC, vf26, vf1z\n"
        "vmaddw.xyzw vf28, vf27, vf0w\n"
        "vmr32.y vf28, vf28\n"
        "vmr32.x vf28, vf28\n"
        "vaddw.x vf28, vf28, vf1w\n"
        "vsubw.z vf28, vf28, vf1w\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "sqc2 vf28, 0x0(%0)\n"
        ".set reorder\n"
        : : "r"(a0), "r"(a1), "r"(a2) : "memory");
#endif
}
