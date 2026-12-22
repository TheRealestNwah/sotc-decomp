typedef struct { float x, y, z, w; } __attribute__((aligned(16))) Vec4;

extern struct { unsigned int now; char pad04[0xF94]; unsigned int now2; char padF9C[0x52]; unsigned char rx2; unsigned char ry2; } padManagerData;
extern struct { char pad[0x180]; float frame; } gcGlobalVar;
extern Vec4 ZeroPoint;
extern int DEBUG_is_locking_debug_camera(void);
extern char *GetLayoutClass(void *);
extern void GAMEUTIL_get_local_directionX(void *, void *);
extern void GAMEUTIL_get_local_directionY(void *, void *);
extern void GAMEUTIL_get_local_directionZ(void *, void *);
extern void iosRotMatrixAxis(void *, float, void *, int);
extern void create_original_view_matrix(void *, void *, void *, void *);
extern void iosInverseMatrix(void *, void *);
extern void GetQuaternionFromMatrix(void *, void *);
extern void UpdateLayoutClassPastSimpleGeometry(char *);
extern void UpdateLayoutClassSimpleGeometry(char *, float);

#define P(p, o) (*(char **)((char *)(p) + (o)))
#define FABS(x) ((x) < 0.0f ? -(x) : (x))

#define DEADZONE(v, lim, dead) \
    { \
        float r_; \
\
        if (!(FABS(v) < (dead))) \
            r_ = ((v) < 0.0f ? -1.0f : 1.0f) * ((FABS(v) - (dead)) * ((lim) / ((lim) - (dead)))); \
        else \
            r_ = 0.0f; \
        (v) = r_; \
    }

static inline float fsqrt(float x)
{
    float r;
    __asm__ __volatile__("sqrt.s %0, %1\n" : "=f"(r) : "f"(x));
    return r;
}

static inline void matVec(void *d, void *m, void *v)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%2)\n"
                         "lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(d), "r"(m), "r"(v) : "memory");
}

/* Turns an object with the second controller's right stick while the debug camera is locked. Nothing calls it. */
static void func_00000B18(void *obj, float dt)
{
    Vec4 axis;
    Vec4 up;
    Vec4 upOut;
    Vec4 front;
    Vec4 frontOut;
    float m[4][4] __attribute__((aligned(16)));
    char *lay;
    float turn;
    float tilt;
    float len;

    if (DEBUG_is_locking_debug_camera() != 1)
        return;
    if ((padManagerData.now & 3) != 0 || (padManagerData.now2 & 3) != 0)
        return;
    lay = GetLayoutClass(obj);
    tilt = (float)padManagerData.rx2 / 127.5f - 1.0f;
    turn = -((float)padManagerData.ry2 / 127.5f - 1.0f);
    len = tilt * tilt + turn * turn;
    if (len < 0.15999997f) {
        tilt = turn = 0.0f;
    } else {
        float mag = fsqrt(len);
        float s = 1.0f / mag;
        float nx;
        float ny;

        ny = tilt * s;
        nx = turn * s;

        if (mag > 1.0f) {
            tilt = ny;
            turn = nx;
        } else {
            float ly = FABS(ny);
            float lx = FABS(nx);
            float dedy = ly * 0.4f;
            float dedx = lx * 0.4f;

            DEADZONE(tilt, ly, dedy)
            DEADZONE(turn, lx, dedx)
        }
    }
    tilt = tilt < 0.0f ? tilt * -tilt : tilt * tilt;
    turn = turn < 0.0f ? turn * -turn : turn * turn;
    tilt *= dt * 6.5f;
    turn *= dt * 6.5f;
    GAMEUTIL_get_local_directionY(&up, obj);
    GAMEUTIL_get_local_directionZ(&front, obj);
    if (FABS(tilt) > FABS(turn)) {
        GAMEUTIL_get_local_directionY(&axis, obj);
        iosRotMatrixAxis(m, tilt, &axis, 0);
    } else {
        GAMEUTIL_get_local_directionX(&axis, obj);
        iosRotMatrixAxis(m, turn, &axis, 0);
    }
    matVec(&upOut, m, &up);
    matVec(&frontOut, m, &front);
    create_original_view_matrix(m, &ZeroPoint, &frontOut, &upOut);
    iosInverseMatrix(m, m);
    GetQuaternionFromMatrix(P(lay, 0x13C), m);
    UpdateLayoutClassPastSimpleGeometry(lay);
    UpdateLayoutClassSimpleGeometry(lay, gcGlobalVar.frame);
}
