#define FIELD(p, type, offset) (*(type *)((char *)(p) + (offset)))

typedef int s128 __attribute__((mode(TI)));

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) V4;

typedef union {
    s128 q;
    V4 v;
} Vec4;

typedef struct {
    Vec4 row[4];
} Matrix;

typedef struct {
    int unk0;
    int count;
} Skeleton;

typedef struct {
    char *motion;
    int unk4;
    float frame;
    float previousFrame;
} MotionReference;

extern char *DldSysUndefSymbol;
extern Vec4 XUnitVector;
extern Vec4 YUnitVector;
extern Vec4 ZeroPoint;

extern int GetMotionRootIntFrame(void *, void *, int);
extern int GetMotionResourceRotAngle(int);
extern void SetQuaternionByAxisRotateVWithNoRegularize(void *, short, void *);
extern void GetMotionRootInfo(void *, void *, void *, float, float, float);
extern void func_00048D48(void *, void *, char *, void *, char *, void *, int);
extern void GetMotionFloatFrame(void *, void *, void *, float);
extern void MultiGlobalQuaternionToRootSkeleton(void *, void *, void *);
extern void GetMotionMatrix(void *, void *, void *, void *, void *, void *);
extern void GetMultiLocalizeMatrix(void *, void *, int);
extern void func_00049C60(Skeleton *, int, void *, char *, void *, Vec4 *, Vec4 *, Vec4 *, Vec4 *,
                          void *, int);

static inline void *dldEntry(unsigned int *reference)
{
    unsigned int encoded = *reference;
    unsigned int offset = encoded & 0x3FFFF;
    char *module = offset != 0 ? *(char **)((char *)reference - offset) : 0;

    return module != 0 && module != DldSysUndefSymbol
               ? *(char **)(module + 0x10) +
                     ((encoded >> 18) & 0xFFF) * *(int *)(*(char **)(module + 8) + 0xC)
               : 0;
}

static inline void zero(Vec4 *v)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(v) : "memory");
}

static inline void quatMul(Vec4 *dst, Vec4 *a, Vec4 *b)
{
    __asm__ __volatile__("lqc2 vf11, 0x0(%1)\n"
                         "lqc2 vf12, 0x0(%2)\n"
                         "vmul.xyzw vf13, vf11, vf12\n"
                         "vaddy.x vf13, vf13, vf13y\n"
                         "vaddz.x vf13, vf13, vf13z\n"
                         "vsubx.w vf13, vf13, vf13x\n"
                         "vmulw.xyz vf14, vf12, vf11w\n"
                         "vmulw.xyz vf15, vf11, vf12w\n"
                         "vopmula.xyz ACC, vf12, vf11\n"
                         "vopmsub.xyz vf16, vf11, vf12\n"
                         "vadd.xyz vf13, vf14, vf15\n"
                         "vadd.xyz vf13, vf13, vf16\n"
                         "sqc2 vf13, 0x0(%0)\n"
                         :
                         : "r"(dst), "r"(a), "r"(b)
                         : "memory");
}

static inline void rotateX(Vec4 *out, Vec4 *a, int rot)
{
    Vec4 r;

    SetQuaternionByAxisRotateVWithNoRegularize(&r, -(rot << 16) >> 16, &XUnitVector);
    quatMul(out, a, &r);
}

/* Two asm blocks: the Original shares the stores between two branches. */
static inline void quatToMatrix(void *m, void *q)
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
                         :
                         : "r"(q));
    __asm__ __volatile__("sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         :
                         : "r"(m)
                         : "memory");
}

static inline void quatMatrix(Matrix *m, void *q)
{
    quatToMatrix(m, q);
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(&m->row[3]) : "memory");
}

static inline void transform(void *out, void *m, void *v)
{
    __asm__ __volatile__("lqc2 vf8, 0(%2)\n"
                         "lqc2 vf14, 0(%1)\n"
                         "lqc2 vf15, 16(%1)\n"
                         "lqc2 vf16, 32(%1)\n"
                         "lqc2 vf17, 48(%1)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0(%0)\n"
                         :
                         : "r"(out), "r"(m), "r"(v)
                         : "memory");
}

static inline void scale4(void *out, void *in, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(in), "r"(s)
                         : "memory");
}

static inline void scale3(void *out, void *in, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(in), "r"(s)
                         : "memory");
}

static inline void sub4(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(a), "r"(b)
                         : "memory");
}

static inline void mul3(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vmul.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(a), "r"(b)
                         : "memory");
}

static inline void lerp3(void *out, void *a, void *b, float t)
{
    __asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyz ACC, vf5, vf7x\n"
                         "vmaddw.xyz vf5, vf6, vf8w\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(a), "r"(b), "f"(t)
                         : "$8", "memory");
}

static inline void lerp4(void *out, void *a, void *b, float t)
{
    __asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyzw ACC, vf5, vf7x\n"
                         "vmaddw.xyzw vf9, vf6, vf8w\n"
                         "sqc2 vf9, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(a), "r"(b), "f"(t)
                         : "$8", "memory");
}

static inline float dot4(void *a, void *b)
{
    float r;

    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x0(%2)\n"
                         "vmul.xyzw vf15, vf14, vf15\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "qmfc2.ni $2, vf15\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r)
                         : "r"(a), "r"(b)
                         : "$2");
    return r;
}

static inline void blendQuaternion(void *out, void *a, void *b, float t)
{
    Vec4 tmp;
    union {
        float f;
        int i;
    } dot;

    tmp.q = ((Vec4 *)b)->q;
    dot.f = dot4(a, &tmp);
    if (dot.i < 0)
        scale4(&tmp, &tmp, -1.0f);
    lerp4(out, a, &tmp, t);
}

static inline void normalize4(void *out, void *in)
{
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "vmul.xyzw vf15, vf14, vf14\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "vrsqrt Q, vf0w, vf15x\n"
                         "vwaitq\n"
                         "vmulq.xyzw vf15, vf14, Q\n"
                         "sqc2 vf15, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(in)
                         : "memory");
}

static inline void fixPosition(Vec4 *position, int type)
{
    int rot = GetMotionResourceRotAngle(type);

    if (type != 0) {
        Vec4 q;
        Matrix m;

        zero(&q);
        rotateX(&q, &q, rot);
        quatMatrix(&m, &q);
        transform(position, &m, position);
    }
}

static inline void fixPositions(Vec4 *position, Vec4 *delta, int type)
{
    int rot = GetMotionResourceRotAngle(type);

    if (type != 0) {
        Vec4 q;
        Matrix m;

        zero(&q);
        rotateX(&q, &q, rot);
        quatMatrix(&m, &q);
        transform(position, &m, position);
        transform(delta, &m, delta);
    }
}

static inline void fixPose(void *pose, void *skeleton, int type)
{
    int rot = GetMotionResourceRotAngle(type);

    if (type != 0) {
        Vec4 q;

        zero(&q);
        rotateX(&q, &q, rot);
        MultiGlobalQuaternionToRootSkeleton(pose, &q, skeleton);
    }
}

/* Poses a character's sub geometry from its motion: moves and blends it from the last pose, and
 * lets the skeleton follow. */
static int func_0004A5F8(void *mats, void *quats, Skeleton *skeleton, void *scale, void *unused,
                         void *rests, MotionReference *reference, Vec4 *lastMove, float moveScale,
                         float blend, float boneScale, void *unused2, Vec4 *lastPose,
                         int moveOthers)
{
    char *motion = reference->motion;
    char *source = dldEntry((unsigned int *)(motion + 0x28));
    void *sourceResource = source != 0 ? source + 0x50 : 0;
    void *resource = motion + 0x50;
    Vec4 move;
    {
        Vec4 start;

        if (sourceResource != 0) {
            GetMotionRootIntFrame(&start, sourceResource, 0);
            fixPosition(&start, FIELD(source, int, 0x34));
        } else {
            GetMotionRootIntFrame(&start, resource, 0);
            fixPosition(&start, FIELD(motion, int, 0x34));
        }
        {
            Vec4 now;
            Vec4 delta;

            GetMotionRootInfo(&now, &delta, resource, reference->frame, reference->previousFrame,
                              1.0f);
            fixPositions(&now, &delta, FIELD(motion, int, 0x34));
            sub4(&move, &now, &start);
        }
    }
    if (blend < 1.0f) {
        lerp3(lastMove, &move, lastMove, blend);
        move.q = lastMove->q;
    } else {
        lastMove->q = move.q;
    }
    if (moveScale < 1.0f)
        scale3(&move, lastMove, moveScale);
    mul3(&move, &move, scale);
    if (motion + 0x50 != 0) {
        int count = skeleton->count;
        Vec4 rest[count];

        func_00048D48(rest, sourceResource, source, resource, motion, skeleton, count);
        {
            Vec4 pose[count];

            GetMotionFloatFrame(pose, resource, skeleton, reference->frame);
            fixPose(pose, skeleton, FIELD(motion, int, 0x34));
            if (blend < 1.0f) {
                Vec4 *from = lastPose;
                Vec4 *to = pose;
                int n = count;

                while (n-- != 0) {
                    blendQuaternion(from, to, from, blend);
                    normalize4(from, from);
                    to->q = from->q;
                    from++;
                    to++;
                }
            } else {
                int n = count;
                Vec4 *to = lastPose;
                Vec4 *from = pose;

                while (n-- != 0) {
                    to->q = from->q;
                    from++;
                    to++;
                }
            }
            {
                int count = skeleton->count;
                Vec4 positions[count];
                Vec4 fronts[count];

                {
                    Matrix local[count];
                    Vec4 bone;

                    scale3(&bone, scale, boneScale);
                    GetMotionMatrix(local, 0, skeleton, pose, &move, &bone);
                    {
                        Vec4 *front = fronts;
                        Vec4 *position = positions;
                        Matrix *m = local;
                        int n = count;

                        while (n-- != 0) {
                            transform(position, m, &ZeroPoint);
                            transform(front, m, &YUnitVector);
                            front++;
                            position++;
                            m++;
                        }
                    }
                    GetMotionMatrix(local, 0, skeleton, rest, &ZeroPoint, &bone);
                    GetMultiLocalizeMatrix(local, local, count);
                    {
                        Vec4 *position = positions;
                        Vec4 *front = fronts;
                        Matrix *m = local;
                        int n = count;

                        while (n-- != 0) {
                            transform(position, m, position);
                            transform(front, m, front);
                            position++;
                            front++;
                            m++;
                        }
                    }
                    {
                        char dirty[count];
                        int i;

                        for (i = 0; i < count; i++)
                            dirty[i] = 1;
                        func_00049C60(skeleton, 0, mats, dirty, quats, positions, fronts, rest,
                                      pose, rests, moveOthers);
                    }
                }
            }
        }
    }
}
