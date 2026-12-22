#include "vu0.h"

typedef int s128 __attribute__((mode(TI)));
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) Vec4;

typedef struct {
    char pad00[0x170];
    float dt;
    char pad174[0xC];
    float frame;
    char pad184[0xA8];
    int x22C;
} GcGlobal;

typedef struct {
    unsigned int trg;
    char pad04[0x52];
    unsigned char rx;
    unsigned char ry;
} PadData;

extern Vec4 D_00179A60;
extern Vec4 D_00179A70;
extern Vec4 D_00179A80;
extern Vec4 D_00179A90;
extern Vec4 D_00179AA0;
extern Vec4 D_00179AB0;
extern float D_00179AC0;
extern int D_00179AC4;
extern const char RO_0017C6E0[];
extern const char RO_0017C6F8[];
extern const char RO_0017C708[];
extern const char RO_0017C718[];
extern GcGlobal gcGlobalVar;
extern PadData padManagerData;
extern int MotRootDyn_XZ;
extern void *memset(void *, int, unsigned int);
extern void iosInitKPrintfContext(void *, int, int, float, float, float, float, float, float);
extern void kprintfContext(void *, const char *, ...);
extern char *GetLayoutClass(char *);
extern char *GetCharacterClass(char *);
extern char *GetGeometryPointerObject(void *);
extern void GetGeometryPointerPosition(void *, void *);
extern char *iosgluGetCameraContext(void);
extern void iosDlPushLayer(int);
extern void iosDlPopLayer(void);
extern void GAMEUTIL_get_direction_by_yaw_pitch(void *, float, float);
extern void GetRayVolumeUncollisionPointForCamera(void *, void *, void *, void *, void *, void *, float);
extern float iosGetATan2fExact2(float, float);
extern int ClipCollisionDirectCallBack(void *, void *, void *, int, int, int, int, int (*)(), int);
extern int func_00007E78();

#define F(p, o) (*(float *)((char *)(p) + (o)))
#define I(p, o) (*(int *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))
#define Q(p) (*(s128 *)(p))
#define FABS(x) ((x) < 0.0f ? -(x) : (x))

static inline void lerp3(void *d, void *a, void *b, float t)
{
    __asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyz ACC, vf5, vf7x\n"
                         "vmaddw.xyz vf5, vf6, vf8w\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b), "f"(t) : "$8", "memory");
}

static inline void add3(void *d, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

static inline void sub3(void *d, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

static inline void scale3(void *d, void *a, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(s) : "memory");
}

static inline void rotate(void *v, void *q)
{
    register void *r __asm__("$3") = q;

    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%1)\n"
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
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(v), "r"(r));
}

static inline float vlen(void *v)
{
    float d;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(v) : "$2", "memory");
    return d;
}

static inline float distSq(void *a, void *b)
{
    float r;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
    return r;
}

static inline float lenSq(void *a)
{
    float r;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a) : "$2");
    return r;
}

static inline float fsqrt(float x)
{
    float r;
    __asm__ __volatile__("sqrt.s %0, %1\n"
                         : "=f"(r) : "f"(x));
    return r;
}

static inline int clampZoom(int v)
{
    if (v < 0)
        v = 0;
    return v < 15 ? v : 14;
}

static inline float deadZone(float x, float lim, float dead)
{
    float r;

    if (!(FABS(x) < dead)) {
        float s = lim / (lim - dead);
        float sign = x < 0.0f ? -1.0f : 1.0f;

        r = sign * ((FABS(x) - dead) * s);
    } else {
        r = 0.0f;
    }
    return r;
}

static inline float absf(float x)
{
    if (x < 0.0f)
        x = -x;
    return x;
}

static void func_000064B0(Vec4 *eye, Vec4 *at, char *obj, float *yaw, float *pitch)
{
    Vec4 tmp;
    char ctx[0x40] __attribute__((aligned(16)));
    Vec4 pos;
    Vec4 v;
    Vec4 w;
    Vec4 d;
    Vec4 scr;
    Vec4 view;
    int locked = 0;
    float dx = 0.0f;
    float dy;
    float dist = 5.0f;
    float len;
    char *chara;
    char *lay;
    char *base;
    char *target;

    iosInitKPrintfContext(ctx, 0, 1, 100.0f, 0.0f, 0.5f, 1.0f, 0.5f, 1.0f);
    kprintfContext(ctx, RO_0017C6E0, D_00179AC4 * 5);
    if ((padManagerData.trg & 0x1000) != 0)
        D_00179AC4++;
    if ((padManagerData.trg & 0x4000) != 0)
        D_00179AC4--;
    D_00179AC4 = clampZoom(D_00179AC4);
    if ((padManagerData.trg & 1) == 0)
        dx = (float)padManagerData.ry / 127.5f - 1.0f;
    dy = -((float)padManagerData.rx / 127.5f - 1.0f);
    len = dy * dy + dx * dx;
    if (len < 0.15999997f) {
        dx = 0.0f;
        dy = 0.0f;
    } else {
        float m = fsqrt(len);
        float s = 1.0f / m;
        float nx;
        float ny;

        ny = dy * s;
        nx = dx * s;
        if (m > 1.0f) {
            dy = ny;
            dx = nx;
        } else {
            float ly = FABS(ny);
            float lx = FABS(nx);
            float dedy = ly * 0.4f;
            float dedx = lx * 0.4f;

            dy = deadZone(dy, ly, dedy);
            dx = deadZone(dx, lx, dedx);
        }
    }
    {
        float sy = dy * FABS(dy);
        float sx = dx * FABS(dx);

        dx = sx * 1.5f;
        dy = sy * 1.5f;
    }
    if (F(P(GetLayoutClass(obj), 0x1A8), 0xC) > 0.0f)
        dist = F(P(GetLayoutClass(obj), 0x1A8), 0xC);
    {
        char *c = GetCharacterClass(obj);

        lay = GetLayoutClass(obj);
        chara = c;
        target = obj;
    }
    base = lay;
    if (P(lay, 0x124) != 0) {
        char *c = GetCharacterClass(GetGeometryPointerObject(lay + 0xC0));

        if (c != 0)
            locked = *(short *)(c + 0x370) == 4;
    }
    if (lay != 0) {
        lerp3(&D_00179A60, &D_00179A60, lay + 0x30, 0.95f);
        if (P(lay, 0x124) != 0) {
            char *o = GetGeometryPointerObject(lay + 0xC0);
            char *c = GetCharacterClass(o);

            if (c != 0 && *(short *)(c + 0x370) == 3) {
                chara = c;
                target = o;
                base = chara;
            }
            if (P(base, 0x124) != 0) {
                Vec4 *p = &pos;

                GetGeometryPointerPosition(p, base + 0xC0);
                if (chara != 0) {
                    if (I(chara, 0x438) == MotRootDyn_XZ) {
                        memset(&w, 0, 0x10);
                        w.y = F(P(chara, 0x358), 0x14);
                        v = w;
                        rotate(&v, P(base, 0x13C));
                        add3(p, p, &v);
                    } else {
                        Q(&pos) = Q(P(lay, 0x134));
                    }
                }
            } else {
                Q(&pos) = Q(P(base, 0x134));
            }
        } else {
            Q(&pos) = Q(P(lay, 0x134));
        }
        {
        char *cam;
        float l;
        float x;
        float y;
        float speed;
        int out;
        int moving;

        if (distSq(&D_00179A70, &pos) > 25.0f) {
            Q(&D_00179AB0) = Q(&pos);
            D_00179AC0 = 1.0f;
            Q(&D_00179A70) = Q(&pos);
        }
        scale3(&w, &D_00179A60, gcGlobalVar.frame);
        add3(&v, &D_00179A70, &w);
        sub3(&d, &v, &pos);
        l = vlen(&d);
        lerp3(&v, &pos, &v, l > 1.0f ? 0.3f : l * 0.3f);
        Q(&D_00179A70) = Q(&v);
        D_00179A70.w = 1.0f;
        cam = iosgluGetCameraContext();
        vu0_apply(&view, cam + 0x1A0, &pos);
        vu0_apply(&scr, cam + 0xC0, &view);
        x = absf(scr.x / scr.w - 2048.0f);
        y = absf(scr.y / scr.w - 2048.0f);
        x = x * x + y * y;
        x = fsqrt(x);
        lerp3(&D_00179A80, &D_00179A70, &D_00179A80, D_00179AC0);
        out = 0;
        if (x > 30.0f || view.z > dist * 1.1f || view.z < dist * 0.1f)
            out = 1;
        speed = lenSq(&D_00179A60);
        moving = speed > 0.25f ? 1 : 0;
        iosDlPushLayer(0x17);
        kprintfContext(ctx, RO_0017C6F8, D_00179AC0);
        if (out)
            kprintfContext(ctx, RO_0017C708);
        if (moving)
            kprintfContext(ctx, RO_0017C718, fsqrt(speed));
        iosDlPopLayer();
        if (out || moving) {
            D_00179AC0 += gcGlobalVar.frame;
            if (D_00179AC0 > 1.0f)
                D_00179AC0 = 1.0f;
        } else {
            D_00179AC0 -= gcGlobalVar.frame;
            if (D_00179AC0 < 0.0f)
                D_00179AC0 = 0.0f;
        }
        }
    }
    Q(at) = Q(&D_00179A80);
    {
        if (locked != 0) {
            GAMEUTIL_get_direction_by_yaw_pitch(&v, *yaw, *pitch);
            scale3(&v, &v, -dist);
            add3(&D_00179AA0, at, &v);
        }
        GetRayVolumeUncollisionPointForCamera(&w, &D_00179AA0, &pos, &D_00179A90, &gcGlobalVar.x22C, target, 0.2f);
        sub3(&d, at, &w);
        *yaw = iosGetATan2fExact2(d.x, d.z);
        *pitch = iosGetATan2fExact2(d.y, fsqrt(d.x * d.x + d.z * d.z));
        *yaw += dy * gcGlobalVar.dt;
        *pitch += dx * gcGlobalVar.dt;
        if (FABS(*pitch) >= 1.5550882f)
            *pitch = *pitch < 0.0f ? -1.5550882f : 1.5550882f;
        GAMEUTIL_get_direction_by_yaw_pitch(&d, *yaw, *pitch);
        vu0_normalize3(&d, &d);
        scale3(&d, &d, -dist);
        add3(&tmp, at, &d);
    }
    if (chara != 0) {
        /* The hit buffer covers v, w, d, scr and view; the hit position lands in view. */
        if (ClipCollisionDirectCallBack(&v, at, &tmp, I(chara, 0xE38) + *(short *)(chara + 0x370) * 4, 0, 0, 0, func_00007E78, 0))
            Q(&tmp) = Q(&view);
        Q(&D_00179A90) = Q(&pos);
        Q(&D_00179AA0) = Q(&tmp);
        lerp3(&D_00179AB0, &D_00179AB0, &tmp, (float)D_00179AC4 * 0.05f);
        Q(eye) = Q(&D_00179AB0);
    }
}
