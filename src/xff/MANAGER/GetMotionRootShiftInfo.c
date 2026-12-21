typedef int s128 __attribute__((mode(TI)));

extern void GetMotionRootIntFrame(void *, void *, int);
extern void GetMotionRootFloatFrame(void *, void *, float);
extern int GetMotionResourceFrames(void *);

static inline void vecSub(void *dst, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(dst), "r"(a), "r"(b) : "memory");
}

static inline void vecAdd(void *dst, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(dst), "r"(a), "r"(b) : "memory");
}

extern void iosSetCurrentMatrix(void *);
extern void iosApplyCurrentMatrix(void *, void *);

static inline void rootDelta(float *delta, float *pos, void *motion, float frame, float prevFrame)
{
    s128 prev;
    s128 first;
    s128 last;
    s128 tail;
    s128 head;

    GetMotionRootFloatFrame(&prev, motion, prevFrame);
    if (prevFrame <= frame) {
        __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                             "lqc2 vf6, 0x0(%2)\n"
                             "vsub.xyz vf5, vf5, vf6\n"
                             "sqc2 vf5, 0x0(%0)\n"
                             : : "r"(delta), "r"(pos), "r"(&prev) : "memory");
    } else {
        GetMotionRootIntFrame(&first, motion, 0);
        GetMotionRootIntFrame(&last, motion, GetMotionResourceFrames(motion));
        vecSub(&tail, &last, &prev);
        vecSub(&head, pos, &first);
        vecAdd(delta, &tail, &head);
    }
}

static inline void quatRows(s128 *out, float *quat, s128 *r1, s128 *r2)
{
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%3)\n"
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
                         "sqc2 vf14, 0x0(%2)\n"
                         "sqc2 vf15, 0x10(%2)\n"
                         "sqc2 vf16, 0x20(%2)\n"
                         : "=m"(*r1), "=m"(*r2) : "r"(out), "r"(quat));
}

/* The rows are separate TImode locals so their stack slots come after the others, as in the Original. */
static inline void setQuat(float *quat)
{
    s128 m0, m1, m2, m3;

    quatRows(&m0, quat, &m1, &m2);
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(&m3));
    iosSetCurrentMatrix(&m0);
}

/* Root motion delta of motion m0 plus the delta of m1 rotated by quat, scaled; pos gets m0's root position. */
void GetMotionRootShiftInfo(float *pos, float *delta, void *m0, void *m1, float frame0, float prev0, float frame1,
                            float prev1, float scale, float *quat)
{
    float pos2[4] __attribute__((aligned(16)));
    float delta2[4] __attribute__((aligned(16)));
    /* Unused pins: they steer m0 to $s1 and pos to $s2, as in the Original. */
    register void *mm asm("$17") = m0;
    register float *pp asm("$18") = pos;

    GetMotionRootFloatFrame(pos, m0, frame0);
    rootDelta(delta, pos, m0, frame0, prev0);
    GetMotionRootFloatFrame(pos2, m1, frame1);
    rootDelta(delta2, pos2, m1, frame1, prev1);
    setQuat(quat);
    iosApplyCurrentMatrix(pos2, pos2);
    iosApplyCurrentMatrix(delta2, delta2);
    delta2[3] = 0.0f;
    pos2[3] = 1.0f;
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(delta), "r"(delta2) : "memory");
    __asm__ __volatile__("mfc1 $2, %1\n"
                         "lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni $2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(delta), "f"(scale) : "$2", "memory");
    delta[3] = 0.0f;
}
