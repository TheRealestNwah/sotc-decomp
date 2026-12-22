typedef int s128 __attribute__((mode(TI)));
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) Vec4;

extern struct { unsigned int now; char pad04[0x50]; unsigned char rx; unsigned char ry; unsigned char lx; unsigned char ly; } padManagerData;
extern struct { char pad[0x170]; float speed; } gcGlobalVar;
extern s128 ZeroVector;
extern Vec4 ZUnitVector;
extern float D_001798C4;
extern char *GetLayoutClass(void *);
extern char *GetCharacterClass(void *);
extern void *memset(void *, int, unsigned int);
extern void GetMoveVectorOnWV(void *, void *, void *, int, float);
extern void DEBUG_update_position(void *, void *);
extern void ForceUnparentLayoutObj(void *);
extern void CallLayoutObjDebugResetFunc(void *);
extern void ResetCharacterObj(void *);
extern void UpdateCharacterClassGeometry(char *);
extern void charrootdyn_getRegularColFinderPosition(char *, char *, void *, void *);
extern void UpdateCharacterClassPastGeometry(char *);
extern void SetCharacterObjDemoCutFinishFlag(void *, int);
extern void UpdateLayoutClassSimpleGeometry(char *, float);
extern void GetClothDynamics(void *, float, int, int, float);
extern void UpdateLayoutClassPastSimpleGeometry(char *);
extern void SetLayoutClassRootQuaternion(char *, void *);

#define P(p, o) (*(char **)((char *)(p) + (o)))
#define I(p, o) (*(int *)((char *)(p) + (o)))
#define Q(p) (*(s128 *)(p))
#define FABS(x) ((x) < 0.0f ? -(x) : (x))

static inline void add3(void *d, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

static inline float lenSqXZ(void *a)
{
    float r;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a) : "$2");
    return r;
}

static inline float fsqrt(float x)
{
    float r;
    __asm__ __volatile__("sqrt.s %0, %1\n" : "=f"(r) : "f"(x));
    return r;
}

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

static inline void setGeo(void *obj, void *quat, Vec4 *pos)
{
    char *l;
    char *c;

    l = GetLayoutClass(obj);
    if (l == 0)
        return;
    Q(P(l, 0x134)) = Q(pos);
    Q(l + 0x40) = Q(pos);
    Q(l + 0x30) = ZeroVector;
    c = GetCharacterClass(obj);
    if (c != 0) {
        UpdateCharacterClassGeometry(c);
        charrootdyn_getRegularColFinderPosition(c + 0x4C0, c, P(l, 0x13C), P(l, 0x134));
        UpdateCharacterClassPastGeometry(c);
        SetCharacterObjDemoCutFinishFlag(obj, 1);
    } else {
        UpdateLayoutClassSimpleGeometry(l, 100.0f);
        GetClothDynamics(obj, 0.01f, 1, 0, 100.0f);
        UpdateLayoutClassPastSimpleGeometry(l);
    }
    SetLayoutClassRootQuaternion(l, quat);
}

/* Moves an object with the second controller's sticks. Nothing calls it. */
static void func_00000568(void *obj, void *camera, float dt)
{
    Vec4 mv;
    Vec4 pos;
    Vec4 a;
    Vec4 b;
    Vec4 t;
    char *lay = GetLayoutClass(obj);
    char *cam = GetLayoutClass(camera);
    float len;
    float size;

    {
        size = 0.0f;

        b.x = -((float)padManagerData.rx / 127.5f - 1.0f);
        b.y = size;
        b.z = (float)padManagerData.ry / 127.5f - 1.0f;
        b.w = size;
        a = b;
    }
    memset(&t, 0, 0x10);
    t.y = (padManagerData.now & 3) != 0 ? (float)padManagerData.ly / 127.5f - 1.0f : 0.0f;
    b = t;
    len = a.x * a.x + a.z * a.z;
    if (len < 0.15999997f) {
        a.x = a.z = 0.0f;
    } else {
        float m = fsqrt(len);
        float s = 1.0f / m;
        float nx;
        float nz;

        nx = a.x * s;
        nz = a.z * s;

        if (m > 1.0f) {
            a.x = nx;
            a.z = nz;
        } else {
            float lx = FABS(nx);
            float lz = FABS(nz);
            float dedx = lx * 0.4f;
            float dedz = lz * 0.4f;

            DEADZONE(a.x, lx, dedx)
            DEADZONE(a.z, lz, dedz)
        }
    }
    DEADZONE(b.y, 1.0f, 0.39999998f)
    size = lenSqXZ(&a);
    if (size > 0.63999988f || (b.y < 0.0f ? b.y < -0.8f : 0.8f < b.y))
        D_001798C4 += gcGlobalVar.speed;
    else
        D_001798C4 = 1.0f;
    if (cam != 0)
        GetMoveVectorOnWV(&mv, &a, &b, I(cam, 0x164), dt * 30.0f * D_001798C4);
    else
        Q(&mv) = Q(&ZUnitVector);
    Q(P(lay, 0x138)) = Q(P(lay, 0x134));
    DEBUG_update_position(&pos, P(lay, 0x134));
    add3(&pos, &pos, &mv);
    {
        char *quat = P(lay, 0x13C);

        ForceUnparentLayoutObj(obj);
        CallLayoutObjDebugResetFunc(obj);
        ResetCharacterObj(obj);
        setGeo(obj, quat, &pos);
    }
}
