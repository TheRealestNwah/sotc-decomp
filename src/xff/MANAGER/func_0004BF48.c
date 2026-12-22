#define FIELD(p, type, offset) (*(type *)((char *)(p) + (offset)))

typedef int s128 __attribute__((mode(TI)));

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef union {
    s128 q;
    Vec4 v;
} QVec;

#define QWORD(p) (((QVec *)(p))->q)

typedef struct {
    Vec4 row[4];
} Matrix;

/* What a character is doing, in its own frame. */
typedef struct {
    int unk0;
    int unk4;
    long pad[23];
} CharacterStatus;

extern CharacterStatus D_00136800;
extern Vec4 ZUnitVector;
extern Vec4 YUnitVector;
extern Vec4 ZeroVector;

extern float GetTurnYAngleFromGlobalDir(void *, void *);
extern float iosGetACosf(float);
extern float iosGetATan2fExact(float, float);
extern void func_0004BAA0(void *);
extern void func_0004BC58(void *, void *, void *);
extern void GetCharacterClassMotionFrontDirection(void *, char *);
extern void GetCharacterClassMotionTopDirection(void *, char *);
extern void GetQuaternionByAxisDirZY(void *, void *, void *);
extern int GetDamagerClassDamageSheetType(void *);
extern void GetGeometryPointerPosition(void *, void *);
extern void iosInverseMatrix(void *, void *);

#define VU_INVERSE_MATRIX(dst, src)                        \
    __asm__ __volatile__("lqc2 vf24, 0x30(%1)\n"           \
                         "vsubw.x vf25, vf0, vf0w\n"       \
                         "vmulx.xyz vf28, vf24, vf25x\n"   \
                         "vsub.w vf28, vf28, vf28\n"       \
                         "lq $8, 0x0(%1)\n"                \
                         "lq $9, 0x10(%1)\n"               \
                         "lq $10, 0x20(%1)\n"              \
                         "qmfc2 $11, vf0\n"                \
                         "pextlw $12, $9, $8\n"            \
                         "pextuw $13, $9, $8\n"            \
                         "pextlw $14, $11, $10\n"          \
                         "pextuw $15, $11, $10\n"          \
                         "pcpyld $8, $14, $12\n"           \
                         "pcpyud $9, $12, $14\n"           \
                         "pcpyld $10, $15, $13\n"          \
                         "pcpyud $11, $13, $15\n"          \
                         "qmtc2 $8, vf24\n"                \
                         "qmtc2 $9, vf25\n"                \
                         "qmtc2 $10, vf26\n"               \
                         "vmulax.xyzw ACC, vf24, vf28x\n"  \
                         "vmadday.xyzw ACC, vf25, vf28y\n" \
                         "vmaddaz.xyzw ACC, vf26, vf28z\n" \
                         "vmaddw.xyzw vf29, vf0, vf28w\n"  \
                         "vsub.w vf29, vf29, vf29\n"       \
                         "vadd.w vf29, vf29, vf0\n"        \
                         "sqc2 vf24, 0x0(%0)\n"            \
                         "sqc2 vf25, 0x10(%0)\n"           \
                         "sqc2 vf26, 0x20(%0)\n"           \
                         "sqc2 vf29, 0x30(%0)\n"           \
                         :                                 \
                         : "r"(dst), "r"(src)              \
                         : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory")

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
                         "sqc2 vf14, 0x0(%1)\n"
                         "sqc2 vf15, 0x10(%1)\n"
                         "sqc2 vf16, 0x20(%1)\n"
                         :
                         : "r"(q), "r"(m));
}

static inline void quatMatrix(Matrix *m, void *q)
{
    __asm__(""); /* one more statement gives the pointers the Original's registers */
    quatToMatrix(m, q);
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(&m->row[3]) : "memory");
}

static inline void placementMatrix(void *m, void *q, void *position)
{
    quatToMatrix(m, q);
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         :
                         : "r"(m), "r"(position)
                         : "memory");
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

static inline void localDirY(void *out, void *q)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vaddy.z vf6, vf0, vf7y\n"
                         "vsubw.z vf6, vf6, vf7w\n"
                         "vsubx.y vf6, vf0, vf5x\n"
                         "vsubz.y vf6, vf6, vf5z\n"
                         "vaddz.x vf6, vf7, vf7z\n"
                         "vsub.w vf6, vf0, vf0\n"
                         "vadd.w vf5, vf0, vf0\n"
                         "vmulw.xyz vf6, vf6, vf5w\n"
                         "vaddw.y vf6, vf6, vf0w\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(q)
                         : "memory");
}

static inline float lengthSquared(const float *input)
{
    float square;

    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(square)
                         : "r"(input)
                         : "$2");
    return square;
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

static inline float squareRoot(float x)
{
    float root;

    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(root) : "f"(x));
    return root;
}

/* Fills out with a character's motion, tilt, velocity and damage direction, in the character's own
 * frame. wish is a speed and, at 0x10, a direction. */
static void func_0004BF48(char *out, char *c, float *wish)
{
    void *rotation = FIELD(c, void *, 0x13C);
    Matrix toLocal;
    Vec4 up;
    Vec4 unit;

    *(CharacterStatus *)out = D_00136800;
    if (wish[0] > 0.009999998f) {
        float turn = GetTurnYAngleFromGlobalDir(FIELD(c, void *, 0x13C), wish + 4);

        FIELD(out, float, 4) = turn;
        FIELD(out, int, 0) = 1;
    }
    localDirY(&up, rotation);
    FIELD(out, float, 0x4C) = iosGetACosf(up.y) * 57.29578f;
    quatMatrix(&toLocal, rotation);
    VU_INVERSE_MATRIX(&toLocal, &toLocal);
    transform(out + 0x10, &toLocal, FIELD(c, char *, 0x19C) + 0x30);
    transform(out + 0x20, &toLocal, FIELD(c, char *, 0x19C));
    func_0004BAA0(out + 0x10);
    func_0004BAA0(out + 0x20);
    {
        char *velocity = FIELD(c, char *, 0x19C);
        float square = lengthSquared((float *)velocity);

        FIELD(out, float, 0x74) = square;
        if (square > 0.0000999999902f) {
            float length = squareRoot(square);

            scale4(out + 0x60, velocity, -1.0f / length);
            transform(out + 0x50, &toLocal, velocity);
            scale4(&unit, out + 0x50, 1.0f / length);
            FIELD(out, float, 0x70) = iosGetATan2fExact(unit.x, unit.z) * 57.29578f;
        } else {
            QWORD(out + 0x60) = QWORD(&ZUnitVector);
            QWORD(out + 0x50) = QWORD(&ZeroVector);
            FIELD(out, int, 0x70) = 0;
        }
    }
    {
        char *velocity = FIELD(c, char *, 0x19C) + 0x70;
        float square = lengthSquared((float *)velocity);

        if (square > 0.0000999999902f) {
            float length = squareRoot(square);
            float inverse = 1.0f / length;

            scale4(out + 0x90, velocity, inverse);
            transform(out + 0x80, &toLocal, velocity);
            scale3(out + 0x80, out + 0x80, -1.0f);
            scale4(&unit, out + 0x80, inverse);
            FIELD(out, float, 0xA0) = iosGetATan2fExact(unit.x, unit.z) * 57.29578f;
        } else {
            QWORD(out + 0x90) = QWORD(&ZeroVector);
            QWORD(out + 0x80) = QWORD(&ZeroVector);
            FIELD(out, int, 0xA0) = 0;
        }
    }
    if (FIELD(c, char, 0x35D) != 0) {
        FIELD(out, float, 0x40) = lengthSquared((float *)(c + 0x540));
        transform(out + 0x30, &toLocal, c + 0x540);
    }
    if (FIELD(c, unsigned char, 0x35D) != 0) {
        Matrix toMotion;
        Vec4 down;
        Vec4 motion;
        Vec4 front;
        Vec4 top;

        FIELD(out, int, 0x48) = 0;
        FIELD(out, float, 0x44) = -90.0f;
        scale3(&unit, &YUnitVector, -1.0f);
        GetCharacterClassMotionFrontDirection(&front, c);
        GetCharacterClassMotionTopDirection(&top, c);
        GetQuaternionByAxisDirZY(&motion, &front, &top);
        quatMatrix(&toMotion, &motion);
        VU_INVERSE_MATRIX(&toMotion, &toMotion);
        transform(&down, &toMotion, &unit);
        func_0004BC58(out + 0x48, out + 0x44, &down);
    }
    if (FIELD(c, char, 0x529) != 0) {
        Matrix toRoot;
        Vec4 turned;
        Vec4 axis;

        quatMul(&turned, c + 0x4B0, rotation);
        quatMatrix(&toRoot, &turned);
        VU_INVERSE_MATRIX(&toRoot, &toRoot);
        transform(&axis, &toRoot, FIELD(c, char *, 0x19C) + 0x40);
        FIELD(out, float, 0xB8) = iosGetACosf(axis.y) * 57.29578f;
    } else {
        FIELD(out, int, 0xB8) = 0;
    }
    {
        char *damager = c + 0x200;

        switch (FIELD(damager, int, 0)) {
        case 3:
            FIELD(out, int, 0xA8) = 1;
            break;
        case 1:
            FIELD(out, int, 0xA4) = GetDamagerClassDamageSheetType(damager);
            break;
        }
        if (FIELD(damager, int, 0) == 1 || FIELD(damager, int, 0) == 3) {
            Vec4 position;
            Vec4 direction;

            GetGeometryPointerPosition(&position, damager + 0x10);
            placementMatrix(&toLocal, rotation, FIELD(c, void *, 0x134));
            iosInverseMatrix(&toLocal, &toLocal);
            transform(&position, &toLocal, &position);
            normalizeXYZ((float *)&direction, (float *)&position);
            func_0004BC58(out + 0xAC, out + 0xB0, &direction);
        }
    }
}
