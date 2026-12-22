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

extern Vec4 ZeroVector;
extern Vec4 YUnitVector;
extern Vec4 YUnitVectorInv;
extern int MotRootDyn_XZFIT;

extern void *GetGeometryPointerSurfacePlane(void *);
extern void GetPlaneFittingVector(void *, void *, void *);
extern void GetPlaneTopDir(void *, void *);
extern float GetTargetLocalDir(void *, void *, void *);
extern float GetTurnYLimitAngleFromGlobalDir(void *, void *, void *, float);
extern float GetTurnYAngleFromGlobalDir(void *, void *);
extern void SetQuaternionByAxisRotateVWithNoRegularize(void *, short, void *);
extern void SetLayoutClassRootQuaternion(void *, void *);
extern void iosGetRotYVector(void *, void *, float);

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

/* add3 and normalize3 are one asm per operation: the instruction count decides which register
 * rotation gets in func_00052288. */
static inline void add3(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n" : : "r"(a));
    __asm__ __volatile__("lqc2 vf6, 0x0(%0)\n" : : "r"(b));
    __asm__ __volatile__("vadd.xyz vf5, vf5, vf6\n");
    __asm__ __volatile__("sqc2 vf5, 0x0(%0)\n" : : "r"(out) : "memory");
}

static inline void normalize3(void *out, void *in)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n" : : "r"(in));
    __asm__ __volatile__("vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n");
    __asm__ __volatile__("vrsqrt Q, vf0w, vf7w\n");
    __asm__ __volatile__("vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n");
    __asm__ __volatile__("sqc2 vf5, 0x0(%0)\n" : : "r"(out) : "memory");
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

/* The direction a slope makes a character slide in. */
static inline int slideDir(Vec4 *dir, char *c, char *surface, void *geometry)
{
    if (geometry != 0) {
        void *plane = GetGeometryPointerSurfacePlane(surface);
        Vec4 pull;

        QWORD(dir) = QWORD(&ZeroVector);
        dir->y += -14.699999f;
        scale3(&pull, FIELD(c, char *, 0x19C) + 0x60, 1.0f);
        add3(dir, dir, &pull);
        GetPlaneFittingVector(dir, plane, dir);
        normalize3(dir, dir);
        scale3(dir, dir, -1.0f);
        return 1;
    }
    return 0;
}

/* Replaces dir by up when it is almost straight ahead or behind. */
static inline void avoidSide(Vec4 *dir, void *rotation, Vec4 *up)
{
    Vec4 local;
    float side = GetTargetLocalDir(&local, rotation, dir);

    if (side < 0.0f ? side < -0.95f : 0.95f < side)
        QWORD(dir) = QWORD(up);
}

static inline float approach(float now, float target, float dt, float time)
{
    if (time <= 0.001f) {
        return target;
    } else {
        float ratio = dt / time;

        ratio = ratio <= 1.0f ? ratio : 1.0f;
        return target * ratio + now * (1.0f - ratio);
    }
}

static inline void turnY(Vec4 *out, void *rotation, short angle)
{
    Vec4 turn;

    SetQuaternionByAxisRotateVWithNoRegularize(&turn, angle, &YUnitVector);
    quatMul(out, rotation, &turn);
}

static inline void turnRoot(char *c, short angle)
{
    Vec4 result;
    int kind;

    turnY(&result, FIELD(c, void *, 0x13C), -angle);
    SetLayoutClassRootQuaternion(c, &result);
    kind = FIELD(c, int, 0x438);
    if (kind == MotRootDyn_XZFIT)
        iosGetRotYVector(c + 0x6D0, c + 0x6D0, angle * 3.14159265f / 32768.0f);
}

/* Turns a character toward the direction its motion asks for. */
static void func_00052288(char *c, float dt)
{
    char *motion = FIELD(c, char *, 0x1C0);

    if (motion != 0) {
        char *surface;
        void *geometry;
        Vec4 *dir;
        int turnSpeed;
        void *rotation;

        FIELD(c, int, 0x43C) = 0;
        surface = c + 0xC0;
        geometry = FIELD(c, void *, 0x124);
        dir = (Vec4 *)(c + 0xC70);
        turnSpeed = FIELD(motion, int, 0x74);
        rotation = FIELD(c, void *, 0x13C);
        if (turnSpeed >= 0) {
            float scale;
            float speed;
            float now;

            if (FIELD(c, char, 0x362) != 0 && FIELD(c, float, 0x10CC) > FIELD(motion, float, 0x40))
                scale = FIELD(motion, float, 0x3C);
            else
                scale = 1.0f;
            speed = (float)turnSpeed * scale;
            { /* the block frees the stack slots of the helpers' vectors */
                switch (FIELD(c, int, 0xC54)) {
                case 5:
                    if (!slideDir(dir, c, surface, geometry))
                        break;
                    goto turn;
                case 3:
                    if (geometry == 0)
                        break;
                    GetPlaneTopDir(dir, GetGeometryPointerSurfacePlane(surface));
                    avoidSide(dir, rotation, &YUnitVector);
                    goto turn;
                case 4:
                    if (geometry == 0)
                        break;
                    GetPlaneTopDir(dir, GetGeometryPointerSurfacePlane(surface));
                    avoidSide(dir, rotation, &YUnitVectorInv);
                    scale3(dir, dir, -1.0f);
                case 1:
                turn:
                    {
                        Vec4 local;
                        float angle = -GetTurnYLimitAngleFromGlobalDir(&local, rotation, dir,
                                                                       speed * dt * 0.01745329252f);

                        FIELD(c, float, 0x72C) =
                            approach(FIELD(c, float, 0x72C), angle / dt * 57.29578f, dt,
                                     FIELD(motion, float, 0x78));
                        break;
                    }
                default:
                    FIELD(c, int, 0xC60) = 0;
                case 2:
                    FIELD(c, float, 0x72C) =
                        approach(FIELD(c, float, 0x72C), speed * FIELD(c, float, 0xC60), dt,
                                 FIELD(motion, float, 0x78));
                    break;
                }
            }
            now = FIELD(c, float, 0x72C);
            if (now < 0.0f ? now < -0.001f : 0.001f < now) {
                turnRoot(c, -(int)(now * dt * 32768.0f / 180.0f));
                FIELD(c, float, 0x43C) = FIELD(c, float, 0x72C) * 0.01745329252f *
                                         FIELD(c, float, 0xA20) * 0.01f * FIELD(c, float, 0x3D4);
            }
        } else {
            FIELD(c, int, 0x72C) = 0;
            switch (FIELD(c, unsigned int, 0xC54)) {
            case 3:
                if (geometry == 0)
                    break;
                GetPlaneTopDir(dir, GetGeometryPointerSurfacePlane(surface));
                avoidSide(dir, rotation, &YUnitVector);
                goto face;
            case 4:
                if (geometry == 0)
                    break;
                GetPlaneTopDir(dir, GetGeometryPointerSurfacePlane(surface));
                scale3(dir, dir, -1.0f);
                avoidSide(dir, rotation, &YUnitVectorInv);
            case 1:
            face:
                turnRoot(c, GetTurnYAngleFromGlobalDir(rotation, dir) * 32768.0f / 180.0f);
                FIELD(c, int, 0xC54) = 0;
                break;
            case 2:
                break;
            }
        }
    }
    {
        float time = FIELD(c, float, 0x404);

        FIELD(c, int, 0xC54) = 0;
        if (time < dt) {
            FIELD(c, float, 0x728) = FIELD(c, float, 0x43C);
        } else {
            float ratio = dt / time;

            FIELD(c, float, 0x728) =
                FIELD(c, float, 0x728) * (1.0f - ratio) + FIELD(c, float, 0x43C) * ratio;
        }
    }
}
