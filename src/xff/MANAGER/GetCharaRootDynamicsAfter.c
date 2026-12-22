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
    char pad0[0x34];
    int next;
    char pad38[8];
} Node;

typedef struct {
    int unk0;
    int count;
    Node *nodes;
} Skel;

extern char *DldSysUndefSymbol;
extern int MotRootDyn_FREEFALL;
extern int MotRootDyn_FREEFALL_FORCESTOP;
extern int MotRootDyn_PENDULUM;
extern float IdentityQuaternion[4];
extern float YUnitVector[4];

extern float iosGetACosfExact(float);
extern void SetQuaternionByAxisRotateVWithNoRegularize(void *, short, void *);
extern void GetGeometryPointerPosition(void *, void *);
extern void GetGeometryPointerQuaternion(void *, void *);
extern void GetDifferencialQuaternionWithNoRegularize(void *, void *, void *, void *);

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

static inline void quatMul(void *out, void *a, void *b)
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
                         : "r"(out), "r"(a), "r"(b)
                         : "memory");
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
/* A macro, so a vector's stack address goes straight into the asm. */
#define sub3(out, a, b)                                                      \
    do {                                                                     \
        __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n" : : "r"(a));              \
        __asm__ __volatile__("lqc2 vf6, 0x0(%0)\n" : : "r"(b));              \
        __asm__ __volatile__("vsub.xyz vf5, vf5, vf6\n");                    \
        __asm__ __volatile__("sqc2 vf5, 0x0(%0)\n" : : "r"(out) : "memory"); \
    } while (0)

static inline void normalizeXYZ(float *output, const float *input)
{
    __asm__ __volatile__(".set noreorder\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         ".set reorder\n"
                         :
                         : "r"(output), "r"(input)
                         : "memory");
}

static inline void conjugate(void *out, void *in)
{
    __asm__ __volatile__("lqc2 vf11, 0x0(%1)\n"
                         "vsubw.x vf5, vf0, vf0w\n"
                         "vmulx.xyz vf11, vf11, vf5x\n"
                         "sqc2 vf11, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(in)
                         : "memory");
}

static inline float lengthSquared(const float *input)
{
    float length;
    __asm__ __volatile__(".set noreorder\n"
                         "lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni %0, vf7\n"
                         ".set reorder\n"
                         : "=r"(length)
                         : "r"(input)
                         : "memory");
    return length;
}
static inline int rotationSpeed(float *output, float *quaternion, float scale)
{
    float angle = iosGetACosfExact(quaternion[3]);
    angle = (angle + angle) * scale;
    output[4] = angle;
    if (lengthSquared(quaternion) != 0.0f && angle != 0.0f) {
        normalizeXYZ(output, quaternion);
        output[3] = 0.0f;
        return 1;
    }
    return 0;
}

static inline void direction(void *out, void *to, void *from)
{
    sub3(out, to, from);
    normalizeXYZ(out, out);
}

/* Finishes a character's root motion for the frame: carries its rotation on into the nodes, and
 * records the root's axis and speed of rotation. */
void GetCharaRootDynamicsAfter(char *c, int kind, float dt, float rate)
{
    void *root = c + 0x4B0;
    Vec4 *nodes = FIELD(c, Vec4 *, 0x2E8);
    float ratio = FIELD(c, float, 0x724);

    FIELD(c, unsigned char, 0x10C0) = FIELD(c, unsigned char, 0x124);
    if (kind == MotRootDyn_FREEFALL || kind == MotRootDyn_FREEFALL_FORCESTOP) {
        FIELD(c, char, 0x10C0) = 0;
        if (FIELD(c, char, 0x529) != 0) {
            Vec4 turn;
            char *damping;
            Vec4 *node;

            SetQuaternionByAxisRotateVWithNoRegularize(
                &turn, FIELD(FIELD(c, char *, 0x19C), float, 0x50) * dt * 32768.0f / 3.14159265f,
                FIELD(c, char *, 0x19C) + 0x40);
            damping = dldEntry((unsigned int *)(FIELD(c, char *, 0x1C0) + 0x24));
            if (damping != 0)
                FIELD(FIELD(c, char *, 0x19C), float, 0x50) *= FIELD(damping, float, 0x10);
            quatMul(root, &turn, root);
            normalize4(root, root);
            node = nodes;
            if (FIELD(c, Skel *, 0x358) != 0) {
                Node *tree = FIELD(c, Skel *, 0x358)->nodes;
                int i = 0;

                for (; node != 0; node = i >= 0 ? &nodes[i] : 0) {
                    quatMul(node, root, node);
                    i = tree[i].next;
                }
            } else {
                quatMul(node, root, node);
            }
        }
    } else if (kind == MotRootDyn_PENDULUM) {
        { /* the block frees these vectors' stack slots for the next branch */
            Vec4 position;
            Vec4 now;
            Vec4 before;
            Vec4 *to;
            Vec4 *from;
            Vec4 turn;

            GetGeometryPointerPosition(&position, c + 0xC0);
            to = &before;
            direction(to, c + 0xB30, FIELD(c, char *, 0x19C) + 0x20);
            from = &now;
            sub3(from, c + 0xB40, &position);
            normalizeXYZ(from, from);
            GetDifferencialQuaternionWithNoRegularize(&turn, from, to, YUnitVector);
            FIELD(c, char, 0x529) =
                rotationSpeed((float *)(FIELD(c, char *, 0x19C) + 0x40), (float *)&turn, rate);
            blendQuaternion(root, IdentityQuaternion, root, ratio);
            normalize4(root, root);
        }
    } else {
        Vec4 turn;
        Vec4 inverse;
        int i;

        conjugate(&inverse, c + 0xA70);
        quatMul(&turn, nodes, &inverse);
        quatMul(&turn, c + 0xA10, &turn);
        FIELD(c, char, 0xA26) = rotationSpeed((float *)(c + 0xA30), (float *)&turn, rate);
        FIELD(c, s128, 0xA70) = nodes->q;
        FIELD(c, char, 0x529) =
            rotationSpeed((float *)(FIELD(c, char *, 0x19C) + 0x40), (float *)&turn, rate);
        FIELD(c, char, 0x529) =
            rotationSpeed((float *)(FIELD(c, char *, 0x19C) + 0x40), (float *)(c + 0xA10), rate);
        blendQuaternion(root, IdentityQuaternion, root, ratio);
        normalize4(root, root);
        i = 0;
        do {
            quatMul(&nodes[i], root, &nodes[i]);
            i = FIELD(c, Skel *, 0x358) != 0 ? FIELD(c, Skel *, 0x358)->nodes[i].next : -1;
        } while (i >= 0);
    }
    if (FIELD(c, int, 0x124) != 0) {
        GetGeometryPointerPosition(FIELD(c, char *, 0x19C) + 0x20, c + 0xC0);
        GetGeometryPointerQuaternion(c + 0xA00, c + 0xC0);
    }
    if (FIELD(c, char, 0x10A1) != 0) {
        if (FIELD(c, char, 0x10A2) == 0)
            FIELD(c, char, 0x10A3) = 1;
    } else {
        if (FIELD(c, char, 0x10A2) != 0)
            FIELD(c, char, 0x10A4) = 1;
    }
    FIELD(c, unsigned char, 0x10A2) = FIELD(c, unsigned char, 0x10A1);
}
