typedef struct { float f[4]; } __attribute__((aligned(16))) Vec4;
typedef struct { int pad[16]; } KPrintfContext;

extern int isysGetLinkNum(void);
extern int isysGetLinkMax(void);
extern char *GetLayoutClass(char *);
extern char *GetCharacterClass(char *);
extern char *nico_GetPlayerCharacterRidingHorseObject(char *);
extern char *GetLayoutClassObjectName(char *);
extern void iosSetKPrintfColorContext(void *, float, float, float, float, int);
extern void kprintfContext(void *, const char *, ...);
extern void kprintfContextCentering(void *, const char *, ...);
extern int iosInitKPrintfContext3D(void *, void *, float, float, float, float, int, int);
extern void iosSetKPrintfLocateContextRelativePosition(void *, float, float);
extern void iosSPrintf(char *, const char *, ...);
extern void GetStageCenter(Vec4 *, void *);
extern void GetStageName(char *);
extern int stagemanager_getSegmentVariation(void);
extern void glEnable(int);
extern void glDisable(int);
extern void glColor4f(float, float, float, float);
extern void DebugSetTurnFront(void *, float);
extern void DebugDispArc(float, float, float, float, float);
extern void DebugDispRadiusIndicator(void *, float, int);
extern void DebugDispArrow(void *, void *, float, int);
extern void DebugDispCollisionEdge(void *, int);
extern int GetMotionResourceFrames(char *);
extern const char *DEBUG_get_cur_using_anb_file_name(char *, const char *);
extern void GetGeometryPointerPosition(Vec4 *, void *);
extern void GetCharacterClassControlFrontDirection(Vec4 *, char *);
extern void GetCharacterClassMotionFrontDirection(Vec4 *, char *);
extern const char RO_0017C100[];
extern const char RO_0017C108[];
extern const char RO_0017C198[];
extern const char RO_0017C1A8[];
extern const char RO_0017C1B8[];
extern const char RO_0017C1C8[];
extern const char RO_0017C1D0[];
extern const char RO_0017C1D8[];
extern const char RO_0017C1E8[];
extern const char RO_0017C1F0[];
extern const char RO_0017C1F8[];
extern const char RO_0017C200[];
extern const char RO_0017C208[];
extern const char RO_0017C218[];
extern const char RO_0017C228[];
extern const char RO_0017C230[];
extern const char RO_0017C240[];
extern const char RO_0017C248[];
extern const char RO_0017C258[];
extern const char RO_0017C260[];
extern const char RO_0017C278[];
extern const char RO_0017C280[];
extern const char RO_0017C288[];
extern const char RO_0017C2A0[];
extern const char RO_0017C2C0[];
extern const char RO_0017C2E0[];
extern const char RO_0017C2F0[];
extern const char RO_0017C308[];
extern const char RO_0017C320[];
extern const char RO_0017C330[];
extern const char RO_0017C348[];
extern const char RO_0017C358[];
extern const char RO_0017C368[];
extern const char RO_0017C378[];
extern const char RO_0017C3A0[];
extern const char RO_0017C3D0[];
extern const char RO_0017C408[];
extern const char RO_0017C438[];
extern const char RO_0017C440[];
extern const char RO_0017C448[];
extern const char RO_0017C450[];
extern const char RO_0017C478[];
extern const char RO_0017C4A8[];
extern const char RO_0017C4D8[];
extern const char RO_0017C500[];
extern const char RO_0017C520[];
extern const char RO_0017C538[];
extern const char RO_0017C540[];
extern const char RO_0017C550[];
extern const char RO_0017C558[];
extern const char RO_0017C580[];
extern const char RO_0017C598[];

extern int *GetGlDebugSw(void);
extern void disphalfarc(void *color, float angle, float radius);
extern void glLoadMatrixf(void *);

/* Clamps s to [-lim, lim] into d; the first two arcs use it in place, the
   last two through clampAngle (register allocation differs). */
#define CL(d, s, lim)                                        do {                                                         if ((s) < 0.0f ? (s) <= -(lim) : (lim) <= (s)) {             d = (lim);                                               if ((s) < 0.0f)                                              d = -(lim);                                      } else                                                       d = (s);                                         } while (0)

static inline float clampAngle(float s, float lim)
{
    float d;

    if (s < 0.0f ? s <= -lim : lim <= s) {
        d = lim;
        if (s < 0.0f)
            d = -lim;
    } else
        d = s;
    return d;
}

/* Debug overlay: draws the angle arcs for o and prints them. */
static void func_00002DB8(char *o, void *ctx)
{
    float mtx[16] __attribute__((aligned(16)));
    typedef struct { float f[4]; } __attribute__((aligned(16))) Col;
    char **sub = (char **)(o + 0x1C0);
    float t, a, r;

    if (*GetGlDebugSw() != 0) {
    {
    register float *m asm("$2") = mtx;
    register void *q asm("$3") = *(void **)(o + 0x13C);
    register void *p asm("$4") = *(void **)(o + 0x134);
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%2)\n"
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
                         "sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         "lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         :
                         : "r"(m), "r"(p), "r"(q)
                         : "memory");
    }
    glLoadMatrixf(mtx);
    glEnable(3);
    glEnable(7);
    glDisable(8);
    if (*sub != 0) {
    t = *(int *)(*sub + 0x74);

    a = t < 0.0f ? 3.1415926f : t * 0.0174532933f;
    CL(r, a, 3.1415926f);
    {
    Col c0 = { { 0.099999996f, 0.29999999f, 0.19999999f, 0.099999996f } };
    disphalfarc(&c0, r, *(float *)(o + 0xE34));
    disphalfarc(&c0, -r, *(float *)(o + 0xE34));
    }

    a = t < 0.0f ? 3.1415926f : t * 0.0174532933f / 30.0f;
    CL(r, a, 3.1415926f);
    {
    Col c1 = { { 0.099999996f, 0.59999998f, 0.19999999f, 0.29999999f } };
    disphalfarc(&c1, r, *(float *)(o + 0xE34));
    disphalfarc(&c1, -r, *(float *)(o + 0xE34));
    }

    a = -(*(float *)(o + 0x72C) * 0.0174532933f);
    r = clampAngle(a, 6.2831852f);
    {
    Col c2 = { { 0.099999996f, 0.29999999f, 0.5f, 0.39999999f } };
    disphalfarc(&c2, r, *(float *)(o + 0xE34) * 0.7f);
    }

    a = -(*(float *)(o + 0x72C) * 0.0174532933f) / 30.0f;
    r = clampAngle(a, 6.2831852f);
    {
    Col c3 = { { 0.099999996f, 0.19999999f, 0.29999999f, 0.59999998f } };
    disphalfarc(&c3, r, *(float *)(o + 0xE34) * 0.7f);
    }

    if (t < 0.0f)
        kprintfContextCentering(ctx, "\xb2\xf3\xc5\xbe\xa5\xea\xa5\xdf\xa5\xc3\xa5\xc8: \xa1\xe7/ \xc9\xc3\n");
    else
        kprintfContextCentering(ctx, "\xb2\xf3\xc5\xbe\xa5\xea\xa5\xdf\xa5\xc3\xa5\xc8: %.2f\xa1\xeb/\xc9\xc3(%.2f)\n", t,
                                *(float *)(o + 0x72C));
    }
    }
}

#define F(p, o) (*(float *)((char *)(p) + (o)))
#define I(p, o) (*(int *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))
#define B(p, o) (*(signed char *)((char *)(p) + (o)))
#define WHITE(c) iosSetKPrintfColorContext(c, 1.0f, 1.0f, 1.0f, 1.0f, 0)
#define BLUE(c) iosSetKPrintfColorContext(c, 0.25f, 0.75f, 1.0f, 1.0f, 0)

static inline void scale3(void *d, void *a, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(s) : "memory");
}

static inline void add3(void *d, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

static inline void axisZ(void *d, void *q)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vmr32.xyzw vf6, vf6\n"
                         "vmul.xyzw vf8, vf6, vf4\n"
                         "vsubx.z vf6, vf0, vf5x\n"
                         "vsuby.z vf6, vf6, vf5y\n"
                         "vaddw.y vf6, vf7, vf7w\n"
                         "vsuby.x vf6, vf8, vf8y\n"
                         "vsub.w vf6, vf0, vf0\n"
                         "vadd.w vf5, vf0, vf0\n"
                         "vmulw.xyz vf6, vf6, vf5w\n"
                         "vaddw.z vf6, vf6, vf0w\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(d), "r"(q) : "memory");
}

static inline void axisY(void *d, void *q)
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
                         : : "r"(d), "r"(q) : "memory");
}

static inline float fsqrt(float x)
{
    __asm__ __volatile__("sqrt.s %0, %0\n" : "+f"(x));
    return x;
}

static inline void item(void *ctx, const char *title, const char *value)
{
    WHITE(ctx);
    kprintfContext(ctx, RO_0017C100, title);
    BLUE(ctx);
    kprintfContext(ctx, RO_0017C108, value);
}

static inline void axisName(void *ctx, int i)
{
    switch (i) {
    case 0:
        kprintfContext(ctx, RO_0017C1E8);
        break;
    case 1:
        kprintfContext(ctx, RO_0017C1F0);
        break;
    case 2:
        kprintfContext(ctx, RO_0017C1F8);
        break;
    }
}

static inline void ggp(Vec4 *out, void *gp)
{
    GetGeometryPointerPosition(out, gp);
}

#define MARK(p) \
    { \
        void *v = p; \
\
        DebugDispRadiusIndicator(v, 0.1f, 1); \
        DebugDispRadiusIndicator(v, 0.03f, 1); \
    }

static inline void geomMark(void *gp)
{
    Vec4 p;

    ggp(&p, gp);
    MARK(&p)
}

static inline void gpinfo(const char *name, void *gp, float r, float g, float b)
{
    Vec4 pos;
    KPrintfContext ctx;
    Vec4 p;

    GetGeometryPointerPosition(&pos, gp);
    if (iosInitKPrintfContext3D(&ctx, &pos, r, g, b, 1.0f, 0, 1) != 0)
        kprintfContextCentering(&ctx, RO_0017C108, name);
    glColor4f(r, g, b, 1.0f);
    ggp(&p, gp);
    MARK(&p)
}

#define TEXT3P(p, name, r, g, b) \
    { \
        KPrintfContext c3; \
\
        if (iosInitKPrintfContext3D(&c3, p, r, g, b, 1.0f, 0, 1) != 0) \
            kprintfContextCentering(&c3, name); \
    }

#define TEXT3D(p, name, r, g, b) \
    { \
        KPrintfContext c3; \
\
        if (iosInitKPrintfContext3D(&c3, p, r, g, b, 1.0f, 0, 1) != 0 && (kprintfContextCentering(&c3, name), 1)) \
            ; \
    }

static inline void printAxis(void *ctx, int i, float d)
{
    const char *fmt = RO_0017C200;

    if (i != 1)
        d = -d;
    kprintfContext(ctx, fmt, d);
}

#define TO_RADIUS(v) \
    { \
        scale3(v, v, F(chara, 0xE34)); \
        add3(v, P(lay, 0x134), v); \
    }

#define ARROW_A(l) \
    { \
        Vec4 a_; \
        Vec4 b_; \
        Vec4 t_; \
\
        GetGeometryPointerPosition(&a_, (l) + 0xC0); \
        scale3(&t_, P(l, 0x19C) + 0x30, 0.1f); \
        add3(&b_, &a_, &t_); \
        glColor4f(0.8f, 0.8f, 0.8f, 1.0f); \
        DebugDispArrow(&a_, &b_, 0.3f, 0); \
        glColor4f(0.0f, 0.3f, 1.0f, 1.0f); \
        DebugDispArrow(&a_, &b_, 0.3f, 1); \
    }

#define ARROW_B(l) \
    { \
        Vec4 a_; \
        Vec4 b_; \
\
        GetGeometryPointerPosition(&a_, (l) + 0xC0); \
        add3(&b_, &a_, P(l, 0x19C)); \
        glColor4f(0.8f, 0.8f, 0.8f, 1.0f); \
        DebugDispArrow(&a_, &b_, 0.3f, 0); \
        glColor4f(0.0f, 1.0f, 0.3f, 1.0f); \
        DebugDispArrow(&a_, &b_, 0.3f, 1); \
    }

static inline int resFrames(char *mot, char *res)
{
    int frames = -1;

    if (res != 0)
        frames = (int)((float)GetMotionResourceFrames(res) * F(mot, 0x2C));
    return frames;
}

static void func_000032A0(void *ctx, char *obj, int mode, float time, float frame)
{
    Vec4 center;
    char name[16];
    Vec4 pos;
    char *lay;
    char *chara;
    char *horse;
    char *sub;
    int i;

    lay = GetLayoutClass(obj);
    chara = GetCharacterClass(obj);
    horse = nico_GetPlayerCharacterRidingHorseObject(obj);
    if (horse != 0) {
        lay = GetLayoutClass(horse);
        chara = GetCharacterClass(horse);
    }
    kprintfContext(ctx, RO_0017C198, isysGetLinkNum(), isysGetLinkMax());
    item(ctx, RO_0017C1A8, P(lay, 0x130));
    item(ctx, RO_0017C1B8, GetLayoutClassObjectName(lay));
    glEnable(7);
    GetStageCenter(&center, P(lay, 0x134));
    GetStageName(name);
    item(ctx, RO_0017C1C8, name);
    iosSPrintf(name, RO_0017C1D0, stagemanager_getSegmentVariation());
    item(ctx, RO_0017C1D8, name);
    for (i = 0; i < 3; i++) {
        WHITE(ctx);
        axisName(ctx, i);
        BLUE(ctx);
        printAxis(ctx, i, ((float *)P(lay, 0x134))[i] - center.f[i]);
    }
    kprintfContext(ctx, RO_0017C208);
    for (i = 0; i < 3; i++) {
        WHITE(ctx);
        axisName(ctx, i);
        BLUE(ctx);
        printAxis(ctx, i, ((float *)P(lay, 0x134))[i]);
    }
    if (chara != 0) {
        WHITE(ctx);
        kprintfContext(ctx, RO_0017C218);
        BLUE(ctx);
        kprintfContext(ctx, RO_0017C228, I(chara, 0xE20), I(chara, 0xE3C));
        WHITE(ctx);
        kprintfContext(ctx, RO_0017C230);
        BLUE(ctx);
        kprintfContext(ctx, RO_0017C240, F(chara, 0xE34));
        GetCharacterClass(obj);
    }
    if (mode == 10)
        return;
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    if (iosInitKPrintfContext3D(ctx, P(lay, 0x134), 1.0f, 1.0f, 1.0f, 1.0f, 0, 1) == 0)
        return;
    {
        float y = 64.0f;

        if (mode == 0)
            y = 0.0f;
        iosSetKPrintfLocateContextRelativePosition(ctx, 0.0f, y);
    }
    if (mode != 0 && B(lay, 0x150) != 0) {
        if (((int)(time * 4.0f) & 3) != 0)
            kprintfContextCentering(ctx, RO_0017C248);
        else
            kprintfContextCentering(ctx, RO_0017C258);
    }
    if (chara != 0) {
        glColor4f(0.3f, 0.1f, 0.0f, 1.0f);
        glDisable(8);
        DebugSetTurnFront(P(lay, 0x134), F(chara, 0xE34));
        DebugDispArc((float)I(chara, 0xE20) / (float)I(chara, 0xE3C), 0.0f, 0.02f, 0.8f, 0.95f);
    }
    sub = chara + 0x200;
    {
        char *mot = chara + 0x1C0;

        if (chara != 0 && mot != 0) {
            char *res = P(mot, 0) ? P(mot, 0) + 0x50 : 0;
            int frames = resFrames(mot, res);
            const char *anb;

            __asm__("" : "+r"(res));
            if (res != 0)
                anb = DEBUG_get_cur_using_anb_file_name(obj, RO_0017C260);
            else
                anb = RO_0017C278;
            glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
            DebugDispRadiusIndicator(P(lay, 0x134), F(chara, 0xE34), 1);
            if (mode != 0) {
                kprintfContextCentering(ctx, RO_0017C108, P(chara, 0x750) ? P(P(chara, 0x750), 8) : RO_0017C280);
                kprintfContextCentering(ctx, RO_0017C288, B(chara, 0xC40) ? P(P(chara, 0xC44), 8) : RO_0017C280);
                iosSetKPrintfColorContext(ctx, 0.5f, 0.8f, 1.0f, 1.0f, 0);
                kprintfContextCentering(ctx, RO_0017C108, P(mot, 0) ? P(P(mot, 0), 0) : RO_0017C278);
                kprintfContextCentering(ctx, RO_0017C108, anb);
                WHITE(ctx);
                kprintfContextCentering(ctx, RO_0017C2A0, F(mot, 8), frames, frames + 1, F(mot, 0x18));
                WHITE(ctx);
                if (B(chara, 0x5E2) != 0) {
                    iosSetKPrintfColorContext(ctx, 0.0f, 1.0f, 1.0f, 1.0f, 0);
                    kprintfContextCentering(ctx, RO_0017C2C0, F(mot, 0x1C), F(chara, 0x5D0));
                } else {
                    kprintfContextCentering(ctx, RO_0017C2E0);
                }
                if (F(chara, 0x574) != 1.0f) {
                    WHITE(ctx);
                    kprintfContextCentering(ctx, RO_0017C2F0);
                } else {
                    iosSetKPrintfColorContext(ctx, 0.0f, 1.0f, 1.0f, 1.0f, 0);
                    kprintfContextCentering(ctx, RO_0017C308, F(chara, 0x574));
                }
                WHITE(ctx);
                if (F(chara, 0x724) < 0.0f || F(chara, 0x724) >= 1.0f) {
                    kprintfContextCentering(ctx, RO_0017C320);
                } else {
                    float len;
                    float cur;

                    iosSetKPrintfColorContext(ctx, 1.0f, 1.0f, 0.0f, 1.0f, 0);
                    len = F(chara, 0x720);
                    cur = len * F(chara, 0x724);
                    if (P(mot, 0) != 0)
                        cur *= F(mot, 0x2C);
                    kprintfContextCentering(ctx, RO_0017C330, cur, len);
                }
                WHITE(ctx);
                kprintfContextCentering(ctx, RO_0017C348, P(chara, 0x438) ? P(P(chara, 0x438), 4) : RO_0017C278);
                kprintfContextCentering(ctx, RO_0017C358, F(chara, 0x6D0), F(chara, 0x6D4), F(chara, 0x6D8));
            }
            if (P(lay, 0x124) != 0) {
                glColor4f(0.0f, 0.0f, 1.0f, 1.0f);
                kprintfContextCentering(ctx, RO_0017C368);
                if (mode != 0) {
                    kprintfContextCentering(ctx, RO_0017C378, F(chara, 0x6B4), F(chara, 0x6B8));
                    kprintfContextCentering(ctx, RO_0017C3A0, F(chara, 0x6BC), F(chara, 0x6C0));
                    if (I(chara, 0x610) != 0)
                        kprintfContextCentering(ctx, RO_0017C3D0, F(chara, 0x624));
                    if (I(chara, 0x670) != 0)
                        kprintfContextCentering(ctx, RO_0017C408, F(chara, 0x67C));
                }
                GetGeometryPointerPosition(&pos, lay + 0xC0);
                TEXT3D(&pos, RO_0017C438, 1.0f, 1.0f, 1.0f)
                geomMark(lay + 0xC0);
                ARROW_A(lay)
                ARROW_B(lay)
            }
            {
                Vec4 front;
                Vec4 axis;
                Vec4 motion;
                char *quat;

                GetCharacterClassControlFrontDirection(&front, chara);
                TO_RADIUS(&front)
                glColor4f(0.4f, 0.4f, 0.4f, 1.0f);
                DebugDispArrow(P(lay, 0x134), &front, F(chara, 0xE34) * 0.2f, 0);
                glColor4f(0.07f, 0.07f, 0.0f, 1.0f);
                DebugDispArrow(P(lay, 0x134), &front, F(chara, 0xE34) * 0.2f, 1);
                quat = chara + 0x470;
                axisZ(&axis, quat);
                TO_RADIUS(&axis)
                glColor4f(0.4f, 0.4f, 0.4f, 1.0f);
                DebugDispArrow(P(lay, 0x134), &axis, F(chara, 0xE34) * 0.2f, 0);
                glColor4f(0.0f, 0.07f, 0.07f, 1.0f);
                DebugDispArrow(P(lay, 0x134), &axis, F(chara, 0xE34) * 0.2f, 1);
                axisY(&axis, quat);
                TO_RADIUS(&axis)
                glColor4f(0.4f, 0.4f, 0.4f, 1.0f);
                DebugDispArrow(P(lay, 0x134), &axis, F(chara, 0xE34) * 0.2f, 0);
                glColor4f(0.0f, 0.07f, 0.07f, 1.0f);
                DebugDispArrow(P(lay, 0x134), &axis, F(chara, 0xE34) * 0.2f, 1);
                GetCharacterClassMotionFrontDirection(&motion, chara);
                TO_RADIUS(&motion)
                glColor4f(0.4f, 0.4f, 0.4f, 1.0f);
                DebugDispArrow(P(lay, 0x134), &motion, F(chara, 0xE34) * 0.2f, 0);
                glColor4f(0.15f, 0.03f, 0.0f, 1.0f);
                DebugDispArrow(P(lay, 0x134), &motion, F(chara, 0xE34) * 0.2f, 1);

                if (I(chara, 0xF3C) != 0)
                    {
                        gpinfo(RO_0017C440, chara + 0xEF0, 0.0f, 1.0f, 1.0f);
                    }
                if (I(chara, 0xE70) != 0) {
                    gpinfo(RO_0017C448, chara + 0xE90, 1.0f, 0.7f, 1.0f);
                    if (mode != 0) {
                        if (I(chara, 0xED0) != 0) {
                            kprintfContextCentering(ctx, RO_0017C450);
                            kprintfContextCentering(ctx, RO_0017C478, F(chara, 0xE88), F(chara, 0xF48), F(chara, 0xEE8));
                            kprintfContextCentering(ctx, RO_0017C4A8, F(chara, 0xF4C), F(chara, 0xE84), F(chara, 0xEDC));
                        } else {
                            kprintfContextCentering(ctx, RO_0017C4D8);
                            kprintfContextCentering(ctx, RO_0017C478, F(chara, 0xE88), F(chara, 0xF48), F(chara, 0xEE8));
                            kprintfContextCentering(ctx, RO_0017C500, F(chara, 0xF4C), F(chara, 0xE84));
                        }
                        DebugDispCollisionEdge(chara + 0xE74, 1);
                    }
                } else if (I(chara, 0xF3C) != 0) {
                    if (mode != 0)
                        kprintfContextCentering(ctx, RO_0017C520, F(chara, 0xF48));
                }
                if (I(chara, 0xFBC) != 0) {
                    Vec4 fp;

                    GetGeometryPointerPosition(&fp, chara + 0xF70);
                    TEXT3P(&fp, RO_0017C538, 1.0f, 1.0f, 0.0f)
                    geomMark(chara + 0xF70);
                    if (mode != 0)
                        kprintfContextCentering(ctx, RO_0017C540);
                }
                if (I(chara, 0xFD0) != 0) {
                    char *g = chara + 0xFD0;

                    TEXT3P(chara + 0xFE0, RO_0017C550, 0.0f, 1.0f, 0.0f)
                    MARK(chara + 0xFE0)
                    if (mode != 0)
                        kprintfContextCentering(ctx, RO_0017C558, fsqrt(F(g, 4)), F(g, 8));
                }
                if (I(sub, 0x54) >= 0)
                    kprintfContextCentering(ctx, RO_0017C580, F(sub, 0x58));
                if (B(chara, 0x362) != 0)
                    kprintfContextCentering(ctx, RO_0017C598, F(chara, 0x10C4), F(chara, 0x10CC));
                func_00002DB8(chara, ctx);
            }
        }
    }
}
