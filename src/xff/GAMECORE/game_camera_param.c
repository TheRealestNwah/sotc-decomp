#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
#include "port.h"
#include "object_class.h"
#include "vu0.h"
#include "gamecore/game_camera_param.h"

#ifdef TARGET_PC
#define PORT_blendCamParam_1(a0, a1, a2, a3, a4, a5, a6) \
    ((void (*)(int, int, int, int, int, float, float))blendCamParam)(a0, a2, a4, a5, a6, a1, a3)
#else
#define PORT_blendCamParam_1 ((void (*)(int *, float, int *, float, int *, int, int))blendCamParam)
#endif
#ifdef TARGET_PC
#define PORT_getBlendStep_2(a0, a1, a2, a3, a4, a5, a6, a7) \
    ((void (*)(int, int, int, int, int, int, int, float))getBlendStep)(a0, a1, a2, a3, a5, a6, a7, a4)
#else
#define PORT_getBlendStep_2 ((void (*)(float *, int *, float *, int *, float, int, char *, int *))getBlendStep)
#endif
#ifdef TARGET_PC
#define PORT_blendCamParam_3(a0, a1, a2, a3, a4, a5, a6) \
    ((void (*)(int, int, int, int, int, float, float))blendCamParam)(a0, a2, a4, a5, a6, a1, a3)
#else
#define PORT_blendCamParam_3 ((void (*)(char *, float, int, float, int, int, int))blendCamParam)
#endif
#ifdef TARGET_PC
#define PORT_blendYawPitch_4(a0, a1, a2, a3, a4) \
    ((void (*)(int, int, int, float, float))blendYawPitch)(a0, a2, a4, a1, a3)
#else
#define PORT_blendYawPitch_4 ((void (*)(char *, float, char *, float, char *))blendYawPitch)
#endif

/* Camera parameters: selects the parameter blocks that apply each frame and blends them. A call through a cast
   keeps the argument or return types the Original's call was compiled with. */

static void clearCamParam(Tables *t);
static void copyCamParam(CamParamCopy *dst, CamParamCopy *src);
static void loadCamParam(CamParam *dst, CamSrc *src);
static void blendCamParamList(char *p, int sel, CamParamList *l, int a3);
static void blendCamParam(char *out, char *a, char *b, int mode, int flags, float wa, float wb);
static void blendFollowParam(CameraFollowParam *o, float wa, CameraFollowParam *a, float wb, CameraFollowParam *b);
static void blendMode1Param(char *out, float wa, char *a, float wb, char *b);
static void blendMode2Param(PoseWide *out, float wa, PoseWide *a, float wb, PoseWide *b, void *x);
static void blendMode3Param(PoseNarrow *out, float wa, PoseNarrow *a, float wb, PoseNarrow *b, Base *x, char *cam);
static void blendMode4Param(Pose *out, float wa, Pose *a, float wb, Pose *b, Base *x, char *cam);
static void blendMode5Param(Pose *out, float wa, Pose *a, float wb, Pose *b, Base *x, char *cam);
static void blendMode6Param(float *d, float *a, float *b, float s, float t);
static void blendYawPitch(PoseAngles *out, PoseAngles *a, PoseAngles *b, float wa, float wb);
static int isSameSegmentKind(Obj *a, Obj *b);
static void updateCutoutRequest(char *m, char *cur, char *next, char *seg, int cam, float dt);
static void pickBestCandidate(int *outA, int *outB, CandidateList *list);
static void setEffectParamSheet(char *p);
static void freeCandidates(int *a);
static void getBlendStep(Slot *w0, Slot *p0, Slot *w1, Slot *p1, int idx, char *def, Slot *tbl, float scale);

/* Clears a camera parameter block. */
static void clearCamParam(Tables *t)
{
    t->count = 0;
    memset(t->a, 0, sizeof(t->a));
    memset(t->b, 0, sizeof(t->b));
    memset(t->c, 0, sizeof(t->c));
    memset(t->d, 0, sizeof(t->d));
    memset(t->e, 0, sizeof(t->e));
    memset(t->f, 0, sizeof(t->f));
    memset(t->g, 0, sizeof(t->g));
    memset(t->h, 0, sizeof(t->h));
}

/* Copies a camera parameter block. */
static void copyCamParam(CamParamCopy *dst, CamParamCopy *src)
{
    dst->head = src->head;
    dst->a = src->a;
    dst->b = src->b;
    dst->c = src->c;
    dst->d = src->d;
    dst->e = src->e;
    dst->f = src->f;
    dst->g = src->g;
    dst->h = src->h;
}

static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != DldSysUndefSymbol) ? (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

/* Fills a camera parameter block from its data. */
static void loadCamParam(CamParam *dst, CamSrc *src)
{
    dst->head = src;
    dst->a = *(A48 *)src;
    dst->b = *(A194 *)dldResolve(src->b);
    dst->c = *(ACC *)dldResolve(src->c);
    dst->d = *(A84 *)dldResolve(src->d);
    dst->e = *(AD0 *)dldResolve(src->e);
    dst->f = *(AE4 *)dldResolve(src->f);
    dst->g = *(AE4 *)dldResolve(src->g);
    dst->h = *(A8C *)dldResolve(src->h);
}

static inline char *dldElem(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    return (t != 0 && t != (char *)DldSysUndefSymbol)
        ? *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
}

/* Picks the best camera parameter segment and blends to it. To keep the match: blendCamParam is called with its
   float arguments interleaved, the `off` copy of 0x664 and the `m - -0x10` spelling stay, and cp is taken after the
   sp0 compare. */
void doit_game_camera_param_manager(char *m, int a1, int a2, int a3, float dt)
{
    int sp0;
    float r;
    int off;
    float inv;
    int *sel;
    int *cp;

    sp0 = 0;
    pickBestCandidate(m + 0x130C, &sp0, a1);
    updateCutoutRequest(m, *(char **)(m + 0x664), (char *)sp0, (char *)a2, a3, dt);
    off = 0x664;
    if (sp0 != *(int *)(m + off)) {
        copyCamParam((int *)(m + 0x10), (int *)(m + 0xCB8));
        *(int *)m = 1;
        *(int *)(m + 0x664) = sp0;
    } else {
        *(int *)m = 0;
    }
    cp = (int *)(m + 0x664);
    sel = cp;
    blendCamParamList(cp, sp0, a1, a3);
    if (is_reset_or_lws_movie_or_cutout_game_camera(a3) == 1) {
        *(float *)(m + 4) = get_interp_time_game_camera_param_manager(m);
    } else if (*(int *)m == 1) {
        *(float *)(m + 4) = 0.0f;
    } else {
        *(float *)(m + 4) = *(float *)(m + 4) + dt;
    }
    r = get_interp_ratio_game_camera_param_manager(m);
    inv = 1.0f - r;
    if (*(int *)(m - -0x10) != 0) sel = (int *)(m + 0x10);
    copyCamParam((int *)(m + 0xCB8), cp);
    PORT_blendCamParam_1((int *)(m + 0xCB8), inv, sel, r, cp,
        isSameSegmentKind(cp, sel), a3);
    setEffectParamSheet(m);
    freeCandidates(a1);
}

/* Finds the mode manager that best matches the collision under the look-at point. */
char *get_best_mode_manager(char *list, char *a1, char *a2)
{
    char *mgr[2];
    u_long128 ref[1];
    u_long128 dir[1];
    float yaw;
    float pitch;
    char *cur;
    int multi = 0;
    int n = 0;
    int i;
    char *best = 0;
    float max;

    for (i = 0; i < 2; i++) {
        mgr[i] = dldResolve((unsigned int *)(list + 0x3C) + i);
        if (mgr[i] != 0)
            n++;
    }
    if (n >= 2)
        multi = 1;
    else if (n <= 0)
#ifdef TARGET_PC
        {
            __builtin_trap();
        }
#else
        __asm__ __volatile__("break 0");
#endif

    if (multi == 1) {
        *(u_long128 *)&ref = *(u_long128 *)(a2 + 0xC0);
        cur = *(char **)(a1 + 0x664);
        max = -2.0f;
        for (i = 0; i < 2; i++) {
            char *m = mgr[i];
            char *prm;
            int r;
            float d;
            if (m == 0)
                continue;
            prm = dldResolve(*(unsigned int **)(m + 0x14));
            if (m == cur) {
                best = m;
                break;
            }
            r = get_base_default_direction((void *)&dir, 0, 0, 0, 0, 0, 0, prm, a2);
            if (best == 0)
                best = m;
            if (r != 1)
                continue;
            if (GAMEUTIL_get_yaw_pitch_by_direction(&yaw, &pitch, (void *)&dir) != r)
                continue;
            {
                float z = 0.0f;
                ASM_BARRIER("" : "+f"(z));
                if (*(int *)(prm + 0xA8) == 1)
                    pitch = z;
            }
            yaw = GAMEUTIL_increase_yaw(0, yaw, *(float *)(prm + 0xC8) * 0.0174532925f);
            pitch = GAMEUTIL_increase_pitch_limit_clip(0, 0, pitch, *(float *)(prm + 0xCC) * 0.0174532925f,
                                                       *(float *)(prm + 0xAC) * 0.0174532925f,
                                                       *(float *)(prm + 0xB0) * 0.0174532925f);
            GAMEUTIL_get_direction_by_yaw_pitch((void *)&dir, yaw, pitch);
            d = vu0_dot3((void *)&dir, (void *)&ref);
            if (max < d) {
                best = m;
                max = d;
            }
        }
    } else {
        for (i = 0; i < 2; i++) {
            if (mgr[i] != 0) {
                best = mgr[i];
                break;
            }
        }
    }
    return best;
}

static inline int isSameCamParam(char *a, char *b)
{
    char *x;
    char *y;
    int k;
    int v;

    if (b != 0) {
        x = a + 0x4C;
        y = b + 0x4C;
        k = *(int *)(x + 0x8C);
        if (k == *(int *)(y + 0x8C)) {
            if (*(int *)(x + 0xA8) == *(int *)(y + 0xA8)) {
                if (k == 1) {
                    return 1;
                }
                v = *(int *)(x + 0x90);
                if (v == *(int *)(y + 0x90)) {
                    if ((unsigned int)(v - 0x64) < 3) {
                        if (k == 0 || k == 4 || k == 5 || k == 6) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

/* Camera-param blend over a list: blends every entry into p, then blends again over the entries whose kind matches
   p's (isSameCamParam), weighted by 1/sum. To keep the match: the helper has one "return 0" at the end, the early
   exits jump to the end of the variable-length-array block instead of returning, and the second getBlendStep call
   passes its float last (cast prototype). */
static void blendCamParamList(char *p, int sel, CamParamList *l, int a3)
{
    int i;
    int cnt;
    int last;
    float sum;
    float w;
    int i1;
    float w2;
    int i2;
    float inv;

    cnt = 0;
    sum = 0.0f;
    {
        int all[l->n];
        int same[l->n];

        loadCamParam(p, sel);
        if (l->n < 2) {
            goto end;
        }
        i1 = 0;
        i2 = 0;
        for (i = 0; i < l->n; i++) {
            all[i] = l->items + i * 0x65C;
        }
        for (i = 0; i < l->n - 1; i++) {
            PORT_getBlendStep_2(&w, &i1, &w2, &i2,
                1.0f, i, p, all);
            PORT_blendCamParam_3(p, w, i1, w2, i2, 0, a3);
        }
        for (i = 0; i < l->n; i++) {
            char *e = (char *)(l->items + i * 0x65C);
            if (isSameCamParam(p, e + 8) == 1) {
                same[cnt++] = (int)e;
                sum += *(float *)e;
            }
        }
        if (cnt < 2) {
            goto end;
        }
        inv = 1.0f / sum;
        last = cnt - 1;
        for (i = 0; i < last; i++) {
            ((void (*)(float *, int *, float *, int *, int, char *, int *, float))getBlendStep)(&w, &i1, &w2, &i2,
                i, p, same, inv);
            blendYawPitch(p + 0x4C, (char *)i1 + 0x4C, (char *)i2 + 0x4C, w, w2);
        }
end:;
    }
}

/* Blends two whole parameter blocks. */
static void blendCamParam(char *out, char *a, char *b, int mode, int flags, float wa, float wb)
{
    blendFollowParam(out + 0x4C, wa, a + 0x4C, wb, b + 0x4C);
    blendMode1Param(out + 0x1E0, wa, a + 0x1E0, wb, b + 0x1E0);
    blendMode2Param(out + 0x2AC, wa, a + 0x2AC, wb, b + 0x2AC, b + 0x4C);
    blendMode3Param(out + 0x330, wa, a + 0x330, wb, b + 0x330, b + 0x4C, flags);
    blendMode4Param(out + 0x400, wa, a + 0x400, wb, b + 0x400, b + 0x4C, flags);
    blendMode5Param(out + 0x4E4, wa, a + 0x4E4, wb, b + 0x4E4, b + 0x4C, flags);
    blendMode6Param(out + 0x5C8, a + 0x5C8, b + 0x5C8, wa, wb);
    if (mode == 1)
        PORT_blendYawPitch_4(out + 0x4C, wa, a + 0x4C, wb, b + 0x4C);
}

#define F(p, o) (*(float *)((p) + (o)))

#define I(p, o) (*(int *)((p) + (o)))

/* Blends the first parameter group; values only one side sets are kept. */
static void blendFollowParam(CameraFollowParam *o, float wa, CameraFollowParam *a, float wb, CameraFollowParam *b)
{
    if (0.0f < a->x01C && 0.0f < b->x01C)
        o->x01C = wa * a->x01C + wb * b->x01C;
    if (0.0f < a->x020 && 0.0f < b->x020)
        o->x020 = wa * a->x020 + wb * b->x020;
    if (0.0f < a->x024 && 0.0f < b->x024)
        o->x024 = wa * a->x024 + wb * b->x024;
    o->x028 = wa * a->x028 + wb * b->x028;
    o->x034 = wa * a->x034 + wb * b->x034;
    o->x038 = wa * a->x038 + wb * b->x038;
    o->x03C = wa * a->x03C + wb * b->x03C;
    o->x040 = wa * a->x040 + wb * b->x040;
    if (0.0f < a->x044 && 0.0f < b->x044)
        o->x044 = wa * a->x044 + wb * b->x044;
    if (0.0f < a->x048 && 0.0f < b->x048)
        o->x048 = wa * a->x048 + wb * b->x048;
    o->x04C = wa * a->x04C + wb * b->x04C;
    o->x050 = wa * a->x050 + wb * b->x050;
    o->x054 = wa * a->x054 + wb * b->x054;
    o->x058 = wa * a->x058 + wb * b->x058;
    o->x05C = wa * a->x05C + wb * b->x05C;
    o->x060 = wa * a->x060 + wb * b->x060;
    o->x064 = wa * a->x064 + wb * b->x064;
    o->x068 = wa * a->x068 + wb * b->x068;
    o->x06C = wa * a->x06C + wb * b->x06C;
    if (0.0f < a->x070 && 0.0f < b->x070)
        o->x070 = wa * a->x070 + wb * b->x070;
    if (0.0f < a->x074 && 0.0f < b->x074)
        o->x074 = wa * a->x074 + wb * b->x074;
    o->x078 = wa * a->x078 + wb * b->x078;
    if (0.0f < a->x07C && 0.0f < b->x07C)
        o->x07C = wa * a->x07C + wb * b->x07C;
    o->x080 = wa * a->x080 + wb * b->x080;
    o->x084 = wa * a->x084 + wb * b->x084;
    o->x088 = wa * a->x088 + wb * b->x088;
    o->x0AC = wa * a->x0AC + wb * b->x0AC;
    o->x0B0 = wa * a->x0B0 + wb * b->x0B0;
    if (0.0f < a->x0B8 && 0.0f < b->x0B8)
        o->x0B8 = wa * a->x0B8 + wb * b->x0B8;
    if (0.0f < a->x0BC && 0.0f < b->x0BC)
        o->x0BC = wa * a->x0BC + wb * b->x0BC;
    if (0.0f < a->x0C0 && 0.0f < b->x0C0)
        o->x0C0 = wa * a->x0C0 + wb * b->x0C0;
    if (0.0f < a->x0C4 && 0.0f < b->x0C4)
        o->x0C4 = wa * a->x0C4 + wb * b->x0C4;
    if (0.0f < a->x0D4 && 0.0f < b->x0D4)
        o->x0D4 = wa * a->x0D4 + wb * b->x0D4;
    if (0.0f < a->x0D8 && 0.0f < b->x0D8)
        o->x0D8 = wa * a->x0D8 + wb * b->x0D8;
    if (0.0f < a->x0DC && 0.0f < b->x0DC)
        o->x0DC = wa * a->x0DC + wb * b->x0DC;
    o->x0E0 = wa * a->x0E0 + wb * b->x0E0;
    o->x0E4 = wa * a->x0E4 + wb * b->x0E4;
    o->x0EC = wa * a->x0EC + wb * b->x0EC;
    o->x0F0 = wa * a->x0F0 + wb * b->x0F0;
    o->x0F4 = wa * a->x0F4 + wb * b->x0F4;
    o->x0F8 = wa * a->x0F8 + wb * b->x0F8;
    o->x100 = wa * a->x100 + wb * b->x100;
    o->x104 = wa * a->x104 + wb * b->x104;
    o->x108 = wa * a->x108 + wb * b->x108;
    o->x10C = wa * a->x10C + wb * b->x10C;
    o->x110 = wa * a->x110 + wb * b->x110;
    if (0.0f < a->x11C && 0.0f < b->x11C)
        o->x11C = wa * a->x11C + wb * b->x11C;
    if (0.0f < a->x120 && 0.0f < b->x120)
        o->x120 = wa * a->x120 + wb * b->x120;
    if (0.0f < a->x124 && 0.0f < b->x124)
        o->x124 = wa * a->x124 + wb * b->x124;
    o->x128 = wa * a->x128 + wb * b->x128;
    o->x12C = wa * a->x12C + wb * b->x12C;
    o->x130 = wa * a->x130 + wb * b->x130;
    o->x134 = wa * a->x134 + wb * b->x134;
    o->x138 = wa * a->x138 + wb * b->x138;
    o->x13C = wa * a->x13C + wb * b->x13C;
    if (0.0f < a->x144 && 0.0f < b->x144)
        o->x144 = wa * a->x144 + wb * b->x144;
    if (0.0f < a->x148 && 0.0f < b->x148)
        o->x148 = wa * a->x148 + wb * b->x148;
    if (0.0f < a->x14C && 0.0f < b->x14C)
        o->x14C = wa * a->x14C + wb * b->x14C;
    if (b->x140 == 1)
        o->x150 = a->x150;
    else
        o->x150 = wa * a->x150 + wb * b->x150;
    if (0.0f < a->x154 && 0.0f < b->x154)
        o->x154 = wa * a->x154 + wb * b->x154;
    if (0.0f < a->x158 && 0.0f < b->x158)
        o->x158 = wa * a->x158 + wb * b->x158;
    if (0.0f < a->x15C && 0.0f < b->x15C)
        o->x15C = wa * a->x15C + wb * b->x15C;
    o->x160 = wa * a->x160 + wb * b->x160;
    o->x164 = wa * a->x164 + wb * b->x164;
    o->x170 = wa * a->x170 + wb * b->x170;
    if (0.0f < a->x174 && 0.0f < b->x174)
        o->x174 = wa * a->x174 + wb * b->x174;
    if (0.0f < a->x178 && 0.0f < b->x178)
        o->x178 = wa * a->x178 + wb * b->x178;
    if (0.0f < a->x17C && 0.0f < b->x17C)
        o->x17C = wa * a->x17C + wb * b->x17C;
    if (0.0f < a->x180 && 0.0f < b->x180)
        o->x180 = wa * a->x180 + wb * b->x180;
    if (0.0f < a->x184 && 0.0f < b->x184)
        o->x184 = wa * a->x184 + wb * b->x184;
    if (0.0f < a->x188 && 0.0f < b->x188)
        o->x188 = wa * a->x188 + wb * b->x188;
    o->x18C = wa * a->x18C + wb * b->x18C;
}

#define FP(p, o) (((U *)((char *)(p) + (o)))->f)

#define B(o) FP(out, o) = wa * FP(a, o) + wb * FP(b, o)

/* Blends the second parameter group. */
static void blendMode1Param(char *out, float wa, char *a, float wb, char *b)
{
    B(0xC);
    if (0.0f < FP(a, 0x14) && 0.0f < FP(b, 0x14) && FP(b, 0x14) != 0.001f) B(0x14);
    if (0.0f < FP(a, 0x18) && 0.0f < FP(b, 0x18) && FP(b, 0x18) != 0.001f) B(0x18);
    if (0.0f < FP(a, 0x1c) && 0.0f < FP(b, 0x1c)) B(0x1c);
    if (0.0f < FP(a, 0x28) && 0.0f < FP(b, 0x28)) B(0x28);
    B(0x2C);
    B(0x30);
    B(0x34);
    B(0x38);
    B(0x3C);
    B(0x40);
    B(0x44);
    if (0.0f < FP(a, 0x4C) && 0.0f < FP(b, 0x4C)) B(0x4C);
    B(0x50);
    B(0x54);
    B(0x58);
    B(0x5C);
    B(0x60);
    B(0x64);
    B(0x68);
    B(0x70);
    B(0x74);
    B(0x78);
    B(0x7C);
    B(0x80);
    B(0x84);
    B(0x88);
    B(0x8C);
    B(0x90);
    B(0x94);
    B(0x98);
    B(0x9C);
    B(0xA0);
    B(0xA4);
    if (((U *)(a + 0xA8))->i == 1) {
        B(0xAC);
        B(0xB0);
        B(0xB4);
        B(0xB8);
        B(0xBC);
        B(0xC0);
        B(0xC4);
        B(0xC8);
    }
}

static inline float angBlend(float wa, float wb, float pb, float pa)
{
    float x;
    float y;
    float d;
    float r;

    x = pb;
    y = pa;
    d = x - y;
    if ((d < 0.0f) ? (-180.0f <= d) : (d <= 180.0f)) {
        x = wa * pa + wb * pb;
    } else {
        if (pa < 0.0f)
            y = pa + 360.0f;
        else if (pb < 0.0f)
            x = pb + 360.0f;
        x = wa * y + wb * x;
        if (180.0f < x)
            x -= 360.0f;
    }
    return x;
}

/* Blends the third parameter group. */
static void blendMode2Param(PoseWide *out, float wa, PoseWide *a, float wb, PoseWide *b, void *x)
{
    out->a[0] = wa * a->a[0] + wb * b->a[0];
    out->a[1] = wa * a->a[1] + wb * b->a[1];
    out->a[2] = wa * a->a[2] + wb * b->a[2];
    out->a[3] = wa * a->a[3] + wb * b->a[3];
    out->a[4] = wa * a->a[4] + wb * b->a[4];
    out->a[5] = wa * a->a[5] + wb * b->a[5];
    out->a[6] = wa * a->a[6] + wb * b->a[6];
    out->a[7] = wa * a->a[7] + wb * b->a[7];
    out->a[8] = wa * a->a[8] + wb * b->a[8];
    out->a[9] = wa * a->a[9] + wb * b->a[9];
    out->a[10] = wa * a->a[10] + wb * b->a[10];
    out->a[11] = wa * a->a[11] + wb * b->a[11];
    out->a[12] = wa * a->a[12] + wb * b->a[12];
    out->a[13] = wa * a->a[13] + wb * b->a[13];
    out->a[14] = wa * a->a[14] + wb * b->a[14];
    out->ang = angBlend(wa, wb, b->ang, a->ang);
    out->b[0] = wa * a->b[0] + wb * b->b[0];
    out->b[1] = wa * a->b[1] + wb * b->b[1];
    out->b[2] = wa * a->b[2] + wb * b->b[2];
    out->b[3] = wa * a->b[3] + wb * b->b[3];
    out->b[4] = wa * a->b[4] + wb * b->b[4];
    out->b[5] = wa * a->b[5] + wb * b->b[5];
    out->b[6] = wa * a->b[6] + wb * b->b[6];
    out->b[7] = wa * a->b[7] + wb * b->b[7];
    out->b[8] = wa * a->b[8] + wb * b->b[8];
    out->b[9] = wa * a->b[9] + wb * b->b[9];
    out->b[10] = wa * a->b[10] + wb * b->b[10];
    out->b[11] = wa * a->b[11] + wb * b->b[11];
    out->b[12] = wa * a->b[12] + wb * b->b[12];
    out->b[13] = wa * a->b[13] + wb * b->b[13];
    if (0.0f < a->c && 0.0f < b->c && b->c != 0.001f)
        out->c = wa * a->c + wb * b->c;
    if (0.0f < a->d && 0.0f < b->d && b->d != 0.001f)
        out->d = wa * a->d + wb * b->d;
}

static inline int useOwn(int sel, GameCamera *cam)
{
    void *boss;

    if (sel == 0)
        return 0;
    if (sel == 1)
        return 1;
    if (cam->mode == 4) {
        boss = GAMEUTIL_get_boss_obj();
        if (boss == 0)
            return 0;
        return strcmp(((ObjLayout *)GetLayoutClass(boss))->name, RO_001812B8) != 0;
    }
    return 1;
}

/* Blends the fourth parameter group. */
static void blendMode3Param(PoseNarrow *out, float wa, PoseNarrow *a, float wb, PoseNarrow *b, Base *x, char *cam)
{
    int use;

    out->a[0] = wa * a->a[0] + wb * b->a[0];
    out->a[1] = wa * a->a[1] + wb * b->a[1];
    out->a[2] = wa * a->a[2] + wb * b->a[2];
    if (0.0f < a->p[0] && 0.0f < b->p[0])
        out->p[0] = wa * a->p[0] + wb * b->p[0];
    if (0.0f < a->p[1] && 0.0f < b->p[1])
        out->p[1] = wa * a->p[1] + wb * b->p[1];
    if (0.0f < a->p[2] && 0.0f < b->p[2])
        out->p[2] = wa * a->p[2] + wb * b->p[2];
    out->b[0] = wa * a->b[0] + wb * b->b[0];
    out->b[1] = wa * a->b[1] + wb * b->b[1];
    out->b[2] = wa * a->b[2] + wb * b->b[2];
    out->b[3] = wa * a->b[3] + wb * b->b[3];
    out->b[4] = wa * a->b[4] + wb * b->b[4];
    out->b[5] = wa * a->b[5] + wb * b->b[5];
    out->b[6] = wa * a->b[6] + wb * b->b[6];
    out->b[7] = wa * a->b[7] + wb * b->b[7];
    out->b[8] = wa * a->b[8] + wb * b->b[8];
    out->b[9] = wa * a->b[9] + wb * b->b[9];
    out->b[10] = wa * a->b[10] + wb * b->b[10];
    out->b[11] = wa * a->b[11] + wb * b->b[11];
    out->ang = angBlend(wa, wb, b->ang, a->ang);
    out->c[0] = wa * a->c[0] + wb * b->c[0];
    out->c[1] = wa * a->c[1] + wb * b->c[1];
    out->c[2] = wa * a->c[2] + wb * b->c[2];
    out->c[3] = wa * a->c[3] + wb * b->c[3];
    out->c[4] = wa * a->c[4] + wb * b->c[4];
    out->c[5] = wa * a->c[5] + wb * b->c[5];
    out->c[6] = wa * a->c[6] + wb * b->c[6];
    out->c[7] = wa * a->c[7] + wb * b->c[7];
    out->c[8] = wa * a->c[8] + wb * b->c[8];
    out->c[9] = wa * a->c[9] + wb * b->c[9];
    out->c[10] = wa * a->c[10] + wb * b->c[10];
    out->c[11] = wa * a->c[11] + wb * b->c[11];
    out->c[12] = wa * a->c[12] + wb * b->c[12];
    out->c[13] = wa * a->c[13] + wb * b->c[13];
    if (0.0f < a->d && 0.0f < b->d && b->d != 0.001f)
        out->d = wa * a->d + wb * b->d;
    if (0.0f < a->e && 0.0f < b->e && b->e != 0.001f)
        out->e = wa * a->e + wb * b->e;

    use = useOwn(b->sel.i, cam);

    if (use == 1) {
        out->g[0] = wa * a->g[0] + wb * b->g[0];
        out->g[1] = wa * a->g[1] + wb * b->g[1];
        out->g[2] = wa * a->g[2] + wb * b->g[2];
        out->g[3] = wa * a->g[3] + wb * b->g[3];
        out->g[4] = wa * a->g[4] + wb * b->g[4];
        out->g[5] = wa * a->g[5] + wb * b->g[5];
        out->g[6] = wa * a->g[6] + wb * b->g[6];
        out->g[7] = wa * a->g[7] + wb * b->g[7];
        out->g[8] = wa * a->g[8] + wb * b->g[8];
        out->g[9] = wa * a->g[9] + wb * b->g[9];
        out->g[10] = wa * a->g[10] + wb * b->g[10];
        out->g[11] = wa * a->g[11] + wb * b->g[11];
        out->g[12] = wa * a->g[12] + wb * b->g[12];
        out->g[13] = wa * a->g[13] + wb * b->g[13];
        out->h = wa * a->h + wb * b->h;
    } else {
        out->g[0] = wa * a->g[0] + wb * x->a[0];
        out->g[1] = wa * a->g[1] + wb * x->a[1];
        out->g[2] = wa * a->g[2] + wb * x->a[2];
        out->g[3] = wa * a->g[3] + wb * x->a[3];
        out->g[4] = wa * a->g[4] + wb * x->a[4];
        out->g[5] = wa * a->g[5] + wb * x->a[5];
        out->g[6] = wa * a->g[6] + wb * x->c;
        out->g[7] = wa * a->g[7] + wb * x->b[0];
        out->g[8] = wa * a->g[8] + wb * x->b[1];
        out->g[9] = wa * a->g[9] + wb * x->b[2];
        out->g[10] = wa * a->g[10] + wb * x->b[3];
        out->g[11] = wa * a->g[11] + wb * x->b[4];
        out->g[12] = wa * a->g[12] + wb * x->b[5];
        out->g[13] = wa * a->g[13] + wb * x->d;
        out->h = wa * a->h + wb * x->e;
    }
}

static inline int useOwn2(int sel, GameCamera *cam)
{
    void *boss;

    if (sel == 0)
        return 0;
    if (sel == 1)
        return 1;
    if (cam->mode != 4)
        return 1;
    boss = GAMEUTIL_get_boss_obj();
    if (boss != 0)
        return strcmp(((ObjLayout *)GetLayoutClass(boss))->name, RO_001812B8) != 0;
    return 0;
}

/* Blends the fifth parameter group. */
static void blendMode4Param(Pose *out, float wa, Pose *a, float wb, Pose *b, Base *x, char *cam)
{
    int use;

    out->a[0] = wa * a->a[0] + wb * b->a[0];
    out->a[1] = wa * a->a[1] + wb * b->a[1];
    out->a[2] = wa * a->a[2] + wb * b->a[2];
    if (0.0f < a->p[0] && 0.0f < b->p[0])
        out->p[0] = wa * a->p[0] + wb * b->p[0];
    if (0.0f < a->p[1] && 0.0f < b->p[1])
        out->p[1] = wa * a->p[1] + wb * b->p[1];
    if (0.0f < a->p[2] && 0.0f < b->p[2])
        out->p[2] = wa * a->p[2] + wb * b->p[2];
    out->b[0] = wa * a->b[0] + wb * b->b[0];
    out->b[1] = wa * a->b[1] + wb * b->b[1];
    out->b[2] = wa * a->b[2] + wb * b->b[2];
    out->b[3] = wa * a->b[3] + wb * b->b[3];
    out->b[4] = wa * a->b[4] + wb * b->b[4];
    out->b[5] = wa * a->b[5] + wb * b->b[5];
    out->b[6] = wa * a->b[6] + wb * b->b[6];
    out->b[7] = wa * a->b[7] + wb * b->b[7];
    out->b[8] = wa * a->b[8] + wb * b->b[8];
    out->b[9] = wa * a->b[9] + wb * b->b[9];
    out->b[10] = wa * a->b[10] + wb * b->b[10];
    out->b[11] = wa * a->b[11] + wb * b->b[11];
    out->b[12] = wa * a->b[12] + wb * b->b[12];
    out->ang = angBlend(wa, wb, b->ang, a->ang);
    out->c[0] = wa * a->c[0] + wb * b->c[0];
    out->c[1] = wa * a->c[1] + wb * b->c[1];
    out->c[2] = wa * a->c[2] + wb * b->c[2];
    out->c[3] = wa * a->c[3] + wb * b->c[3];
    out->c[4] = wa * a->c[4] + wb * b->c[4];
    out->c[5] = wa * a->c[5] + wb * b->c[5];
    out->c[6] = wa * a->c[6] + wb * b->c[6];
    out->c[7] = wa * a->c[7] + wb * b->c[7];
    out->c[8] = wa * a->c[8] + wb * b->c[8];
    out->c[9] = wa * a->c[9] + wb * b->c[9];
    out->c[10] = wa * a->c[10] + wb * b->c[10];
    out->c[11] = wa * a->c[11] + wb * b->c[11];
    out->c[12] = wa * a->c[12] + wb * b->c[12];
    out->c[13] = wa * a->c[13] + wb * b->c[13];
    if (0.0f < a->d && 0.0f < b->d && b->d != 0.001f)
        out->d = wa * a->d + wb * b->d;
    if (0.0f < a->e && 0.0f < b->e && b->e != 0.001f)
        out->e = wa * a->e + wb * b->e;
    out->f[0] = wa * a->f[0] + wb * b->f[0];
    out->f[1] = wa * a->f[1] + wb * b->f[1];
    out->f[2] = wa * a->f[2] + wb * b->f[2];
    out->f[3] = wa * a->f[3] + wb * b->f[3];

    use = useOwn2(b->sel.i, cam);

    if (use == 1) {
        out->g[0] = wa * a->g[0] + wb * b->g[0];
        out->g[1] = wa * a->g[1] + wb * b->g[1];
        out->g[2] = wa * a->g[2] + wb * b->g[2];
        out->g[3] = wa * a->g[3] + wb * b->g[3];
        out->g[4] = wa * a->g[4] + wb * b->g[4];
        out->g[5] = wa * a->g[5] + wb * b->g[5];
        out->g[6] = wa * a->g[6] + wb * b->g[6];
        out->g[7] = wa * a->g[7] + wb * b->g[7];
        out->g[8] = wa * a->g[8] + wb * b->g[8];
        out->g[9] = wa * a->g[9] + wb * b->g[9];
        out->g[10] = wa * a->g[10] + wb * b->g[10];
        out->g[11] = wa * a->g[11] + wb * b->g[11];
        out->g[12] = wa * a->g[12] + wb * b->g[12];
        out->g[13] = wa * a->g[13] + wb * b->g[13];
        out->h = wa * a->h + wb * b->h;
    } else {
        out->g[0] = wa * a->g[0] + wb * x->a[0];
        out->g[1] = wa * a->g[1] + wb * x->a[1];
        out->g[2] = wa * a->g[2] + wb * x->a[2];
        out->g[3] = wa * a->g[3] + wb * x->a[3];
        out->g[4] = wa * a->g[4] + wb * x->a[4];
        out->g[5] = wa * a->g[5] + wb * x->a[5];
        out->g[6] = wa * a->g[6] + wb * x->c;
        out->g[7] = wa * a->g[7] + wb * x->b[0];
        out->g[8] = wa * a->g[8] + wb * x->b[1];
        out->g[9] = wa * a->g[9] + wb * x->b[2];
        out->g[10] = wa * a->g[10] + wb * x->b[3];
        out->g[11] = wa * a->g[11] + wb * x->b[4];
        out->g[12] = wa * a->g[12] + wb * x->b[5];
        out->g[13] = wa * a->g[13] + wb * x->d;
        out->h = wa * a->h + wb * x->e;
    }
}

/* Blends the sixth parameter group. */
static void blendMode5Param(Pose *out, float wa, Pose *a, float wb, Pose *b, Base *x, char *cam)
{
    int use;

    out->a[0] = wa * a->a[0] + wb * b->a[0];
    out->a[1] = wa * a->a[1] + wb * b->a[1];
    out->a[2] = wa * a->a[2] + wb * b->a[2];
    if (0.0f < a->p[0] && 0.0f < b->p[0])
        out->p[0] = wa * a->p[0] + wb * b->p[0];
    if (0.0f < a->p[1] && 0.0f < b->p[1])
        out->p[1] = wa * a->p[1] + wb * b->p[1];
    if (0.0f < a->p[2] && 0.0f < b->p[2])
        out->p[2] = wa * a->p[2] + wb * b->p[2];
    out->b[0] = wa * a->b[0] + wb * b->b[0];
    out->b[1] = wa * a->b[1] + wb * b->b[1];
    out->b[2] = wa * a->b[2] + wb * b->b[2];
    out->b[3] = wa * a->b[3] + wb * b->b[3];
    out->b[4] = wa * a->b[4] + wb * b->b[4];
    out->b[5] = wa * a->b[5] + wb * b->b[5];
    out->b[6] = wa * a->b[6] + wb * b->b[6];
    out->b[7] = wa * a->b[7] + wb * b->b[7];
    out->b[8] = wa * a->b[8] + wb * b->b[8];
    out->b[9] = wa * a->b[9] + wb * b->b[9];
    out->b[10] = wa * a->b[10] + wb * b->b[10];
    out->b[11] = wa * a->b[11] + wb * b->b[11];
    out->b[12] = wa * a->b[12] + wb * b->b[12];
    out->ang = angBlend(wa, wb, b->ang, a->ang);
    out->c[0] = wa * a->c[0] + wb * b->c[0];
    out->c[1] = wa * a->c[1] + wb * b->c[1];
    out->c[2] = wa * a->c[2] + wb * b->c[2];
    out->c[3] = wa * a->c[3] + wb * b->c[3];
    out->c[4] = wa * a->c[4] + wb * b->c[4];
    out->c[5] = wa * a->c[5] + wb * b->c[5];
    out->c[6] = wa * a->c[6] + wb * b->c[6];
    out->c[7] = wa * a->c[7] + wb * b->c[7];
    out->c[8] = wa * a->c[8] + wb * b->c[8];
    out->c[9] = wa * a->c[9] + wb * b->c[9];
    out->c[10] = wa * a->c[10] + wb * b->c[10];
    out->c[11] = wa * a->c[11] + wb * b->c[11];
    out->c[12] = wa * a->c[12] + wb * b->c[12];
    out->c[13] = wa * a->c[13] + wb * b->c[13];
    if (0.0f < a->d && 0.0f < b->d && b->d != 0.001f)
        out->d = wa * a->d + wb * b->d;
    if (0.0f < a->e && 0.0f < b->e && b->e != 0.001f)
        out->e = wa * a->e + wb * b->e;
    out->f[0] = wa * a->f[0] + wb * b->f[0];
    out->f[1] = wa * a->f[1] + wb * b->f[1];
    out->f[2] = wa * a->f[2] + wb * b->f[2];
    out->f[3] = wa * a->f[3] + wb * b->f[3];

    use = useOwn2(b->sel.i, cam);

    if (use == 1) {
        out->g[0] = wa * a->g[0] + wb * b->g[0];
        out->g[1] = wa * a->g[1] + wb * b->g[1];
        out->g[2] = wa * a->g[2] + wb * b->g[2];
        out->g[3] = wa * a->g[3] + wb * b->g[3];
        out->g[4] = wa * a->g[4] + wb * b->g[4];
        out->g[5] = wa * a->g[5] + wb * b->g[5];
        out->g[6] = wa * a->g[6] + wb * b->g[6];
        out->g[7] = wa * a->g[7] + wb * b->g[7];
        out->g[8] = wa * a->g[8] + wb * b->g[8];
        out->g[9] = wa * a->g[9] + wb * b->g[9];
        out->g[10] = wa * a->g[10] + wb * b->g[10];
        out->g[11] = wa * a->g[11] + wb * b->g[11];
        out->g[12] = wa * a->g[12] + wb * b->g[12];
        out->g[13] = wa * a->g[13] + wb * b->g[13];
        out->h = wa * a->h + wb * b->h;
    } else {
        out->g[0] = wa * a->g[0] + wb * x->a[0];
        out->g[1] = wa * a->g[1] + wb * x->a[1];
        out->g[2] = wa * a->g[2] + wb * x->a[2];
        out->g[3] = wa * a->g[3] + wb * x->a[3];
        out->g[4] = wa * a->g[4] + wb * x->a[4];
        out->g[5] = wa * a->g[5] + wb * x->a[5];
        out->g[6] = wa * a->g[6] + wb * x->c;
        out->g[7] = wa * a->g[7] + wb * x->b[0];
        out->g[8] = wa * a->g[8] + wb * x->b[1];
        out->g[9] = wa * a->g[9] + wb * x->b[2];
        out->g[10] = wa * a->g[10] + wb * x->b[3];
        out->g[11] = wa * a->g[11] + wb * x->b[4];
        out->g[12] = wa * a->g[12] + wb * x->b[5];
        out->g[13] = wa * a->g[13] + wb * x->d;
        out->h = wa * a->h + wb * x->e;
    }
}

/* Blends the last parameter group. */
static void blendMode6Param(float *d, float *a, float *b, float s, float t)
{
    d[1] = s * a[1] + t * b[1];
    d[2] = s * a[2] + t * b[2];
    d[3] = s * a[3] + t * b[3];
    d[4] = s * a[4] + t * b[4];
    d[5] = s * a[5] + t * b[5];
    d[6] = s * a[6] + t * b[6];
    d[7] = s * a[7] + t * b[7];
    d[8] = s * a[8] + t * b[8];
    d[9] = s * a[9] + t * b[9];
    d[10] = s * a[10] + t * b[10];
    d[11] = s * a[11] + t * b[11];
    d[12] = s * a[12] + t * b[12];
    d[13] = s * a[13] + t * b[13];
    d[14] = s * a[14] + t * b[14];
    d[15] = s * a[15] + t * b[15];
    d[16] = s * a[16] + t * b[16];
    d[17] = s * a[17] + t * b[17];
    d[18] = s * a[18] + t * b[18];
    d[19] = s * a[19] + t * b[19];
    d[20] = s * a[20] + t * b[20];
    d[21] = s * a[21] + t * b[21];
    d[22] = s * a[22] + t * b[22];
    d[23] = s * a[23] + t * b[23];
    d[24] = s * a[24] + t * b[24];
    d[25] = s * a[25] + t * b[25];
    d[26] = s * a[26] + t * b[26];
    d[27] = s * a[27] + t * b[27];
    d[28] = s * a[28] + t * b[28];
    d[29] = s * a[29] + t * b[29];
    d[30] = s * a[30] + t * b[30];
    d[31] = s * a[31] + t * b[31];
    d[32] = s * a[32] + t * b[32];
    d[33] = s * a[33] + t * b[33];
    if (a[34] > 0.0f && b[34] > 0.0f && b[34] != 0.001f)
        d[34] = s * a[34] + t * b[34];
}

#define P(p, o) (*(char **)((char *)(p) + (o)))

/* Collects the current mode's local parameters. */
void get_game_camera_mode_local_parameter(ModeParam *d, GameCamera *g)
{
    int mode = g->mode;
    CameraFollowParam *cm = (CameraFollowParam *)P(g, 0x1370);

    d->f[0] = 0;
    d->f[1] = 0;
    d->f[2] = 0;
    d->f[3] = 0;
    d->f[4] = 0;
    d->f[5] = 0;
    d->f[6] = 0;
    d->f[7] = 4.5f;
    d->f[8] = 2.0f;
    d->f[9] = 2.0f;
    d->f[10] = 2.0f;
    d->f[11] = 0.5f;
    d->f[12] = 0.5f;
    d->f[13] = 0.5f;
    d->f[14] = 45.0f;
    d->f[15] = 1.0f;

    if (mode == 1) {
        d->f[0] = F(P(g, 0x2C44), 0xC);
        d->f[1] = cm->x04C;
        d->f[2] = cm->x050;
        d->f[3] = cm->x054;
        d->f[4] = cm->x058;
        d->f[5] = cm->x05C;
        d->f[6] = cm->x060;
        d->f[7] = cm->x150;
        d->f[8] = cm->x128;
        d->f[9] = cm->x12C;
        d->f[10] = cm->x130;
        d->f[11] = cm->x134;
        d->f[12] = cm->x138;
        d->f[13] = cm->x13C;
        d->f[14] = cm->x160;
        d->f[15] = cm->x164;
    } else if (mode == 2) {
        d->f[0] = F(P(g, 0x2D20), 0x4);
        d->f[1] = cm->x04C;
        d->f[2] = cm->x050;
        d->f[3] = cm->x054;
        d->f[4] = cm->x058;
        d->f[5] = cm->x05C;
        d->f[6] = cm->x060;
        d->f[7] = cm->x150;
        d->f[8] = cm->x128;
        d->f[9] = cm->x12C;
        d->f[10] = cm->x130;
        d->f[11] = cm->x134;
        d->f[12] = cm->x138;
        d->f[13] = cm->x13C;
        d->f[14] = cm->x160;
        d->f[15] = cm->x164;
    } else if (mode == 3) {
        CameraModeParam *p = (CameraModeParam *)P(g, 0x2DE0);
        d->f[0] = p->x004;
        d->f[1] = p->x094;
        d->f[2] = p->x098;
        d->f[3] = p->x09C;
        d->f[4] = p->x0A0;
        d->f[5] = p->x0A4;
        d->f[6] = p->x0A8;
        d->f[7] = p->x0AC;
        d->f[8] = p->x0B0;
        d->f[9] = p->x0B4;
        d->f[10] = p->x0B8;
        d->f[11] = p->x0BC;
        d->f[12] = p->x0C0;
        d->f[13] = p->x0C4;
        d->f[14] = p->x0C8;
        d->f[15] = p->x0CC;
    } else if (mode == 4) {
        CameraModeParam *p = (CameraModeParam *)P(g, 0x2ED0);
        d->f[0] = p->x004;
        d->f[1] = p->x0A8;
        d->f[2] = p->x0AC;
        d->f[3] = p->x0B0;
        d->f[4] = p->x0B4;
        d->f[5] = p->x0B8;
        d->f[6] = p->x0BC;
        d->f[7] = p->x0C0;
        d->f[8] = p->x0C4;
        d->f[9] = p->x0C8;
        d->f[10] = p->x0CC;
        d->f[11] = p->x0D0;
        d->f[12] = p->x0D4;
        d->f[13] = p->x0D8;
        d->f[14] = p->x0DC;
        d->f[15] = p->x0E0;
    } else if (mode == 5) {
        CameraModeParam *p = (CameraModeParam *)P(g, 0x2FF0);
        d->f[0] = p->x004;
        d->f[1] = p->x0A8;
        d->f[2] = p->x0AC;
        d->f[3] = p->x0B0;
        d->f[4] = p->x0B4;
        d->f[5] = p->x0B8;
        d->f[6] = p->x0BC;
        d->f[7] = p->x0C0;
        d->f[8] = p->x0C4;
        d->f[9] = p->x0C8;
        d->f[10] = p->x0CC;
        d->f[11] = p->x0D0;
        d->f[12] = p->x0D4;
        d->f[13] = p->x0D8;
        d->f[14] = p->x0DC;
        d->f[15] = p->x0E0;
    } else if (mode == 6) {
        d->f[0] = F(P(g, 0x3120), 0x4);
        d->f[1] = cm->x04C;
        d->f[2] = cm->x050;
        d->f[3] = cm->x054;
        d->f[4] = cm->x058;
        d->f[5] = cm->x05C;
        d->f[6] = cm->x060;
        d->f[14] = cm->x160;
        d->f[15] = cm->x164;
        if (((int (*)(int PS2_IMPLICIT(, void *)))is_boss_interest_mode_game_camera)(g->lastMode PS2_IMPLICIT(, g)) == 1) {
            CameraModeParam *p = (CameraModeParam *)P(g, 0x2ED0);
            d->f[7] = p->x0C0;
            d->f[8] = p->x0C4;
            d->f[9] = p->x0C8;
            d->f[10] = p->x0CC;
            d->f[11] = p->x0D0;
            d->f[12] = p->x0D4;
            d->f[13] = p->x0D8;
        } else {
            d->f[7] = cm->x150;
            d->f[8] = cm->x128;
            d->f[9] = cm->x12C;
            d->f[10] = cm->x130;
            d->f[11] = cm->x134;
            d->f[12] = cm->x138;
            d->f[13] = cm->x13C;
        }
    } else {
        d->f[0] = F(P(g, 0x2C44), 0xC);
        d->f[1] = cm->x04C;
        d->f[2] = cm->x050;
        d->f[3] = cm->x054;
        d->f[4] = cm->x058;
        d->f[5] = cm->x05C;
        d->f[6] = cm->x060;
        d->f[7] = cm->x150;
        d->f[8] = cm->x128;
        d->f[9] = cm->x12C;
        d->f[10] = cm->x130;
        d->f[11] = cm->x134;
        d->f[12] = cm->x138;
        d->f[13] = cm->x13C;
        d->f[14] = cm->x160;
        d->f[15] = cm->x164;
    }
}

/* Constructs the parameter manager. */
void constructor_game_camera_param_manager(void *arg0)
{
    (*(int *)((char *)(arg0) + 0)) = 0;
    (*(int *)((char *)(arg0) + 4)) = 0;
    (*(int *)((char *)(arg0) + 8)) = 0;
    (*(int *)((char *)(arg0) + 0xC)) = 0;
    clearCamParam(arg0 + 0x10);
    clearCamParam(arg0 + 0x664);
    clearCamParam(arg0 + 0xCB8);
    (*(int *)((char *)(arg0) + 0x130C)) = 0;
}

/* Base condition parameter. */
int get_cur_base_mode_condition_game_camera_param_manager(void *arg0)
{
    return (*(int *)((char *)(arg0) + 0x130C));
}

/* Base mode manager. */
int get_cur_base_mode_manager_game_camera_param_manager(void *arg0)
{
    return (*(int *)((char *)(arg0) + 0x664));
}

/* The base mode manager changed. */
int is_base_mode_manager_update_game_camera_param_manager(int *arg0)
{
    return *arg0;
}

/* The interpolated parameter block. */
int get_interp_game_camera_param_game_camera_param_manager(int arg0)
{
    return arg0 + 0xCB8;
}

/* Interpolation time, or the default. */
float get_interp_time_game_camera_param_manager(CameraParamManager *manager)
{
    if (manager->interpTime < 0.0f) {
        return manager->defaultInterpTime;
    }
    return manager->interpTime;
}

/* Interpolation ratio. */
float get_interp_ratio_game_camera_param_manager(char *m)
{
    float t = *(float *)(m + 0x20);

    return CAM_get_interp_ratio_by_time(1, t < 0.0f ? *(float *)(m + 0x66C) : 1.0f, *(float *)(m + 0x4),
                                        t < 0.0f ? *(float *)(m + 0x670) : t, 0.0f);
}

/* Reports whether the camera's base default direction attributes changed: 1 unless the current
 * (p + 0x6B0) and previous (p + 0x5C) attribute blocks agree. Every failed test in sameAttr leaves
 * through one shared `return 0` (goto zero): separate ones get their zero hoisted above the first
 * branch, which keeps the result out of $v1. */
static inline int sameAttr(char *a, char *b)
{
    int kind = *(int *)(a + 0x8C);
    if (kind != *(int *)(b + 0x8C)) goto zero;
    if (*(int *)(a + 0xA8) != *(int *)(b + 0xA8)) goto zero;
    if (kind == 1) return 1;
    { int v = *(int *)(a + 0x90);
    if (v != *(int *)(b + 0x90)) goto zero;
    if (!((unsigned int)(v - 0x64) < 3)) goto zero; }
    if (kind == 0 || kind == 4 || kind == 5 || kind == 6) return 1;
zero:
    return 0;
}

/* The default direction attributes changed. */
int is_base_default_dir_attr_change_game_camera_param_manager(int *p)
{
    if (*p != 0) {
        int same;
        int *q = p + 4;
        if (q != 0)
            same = sameAttr((char *)p + 0x6B0, (char *)p + 0x5C);
        else
            same = 0;
        if (same == 0) return 1;
    }
    return 0;
}

/* A cutout is requested for the current mode. */
int act_camera_cutout_game_camera_param_manager(int *param, GameCamera *camera)
{
    int mode = param[2];

    if (mode == 1 && camera->mode == mode) {
        return 1;
    }
    return 0;
}

/* Clears the cutout request. */
void drop_camera_cutout_flag_game_camera_param_manager(void *arg0)
{
    (*(int *)((char *)(arg0) + 8)) = 0;
}

/* Empty update data manager. */
void constructor_game_camera_param_update_data_manager(char *p)
{
    *(int *)(p + 0x0) = 0;
    *(int *)(p + 0x4) = 0;
}

/* Frees the entries and allocates n new ones. */
void reset_game_camera_param_update_data_manager(UpdManager *m, int n)
{
    int i;
    char *e;

    m->num = 0;
    if (m->ents != 0) {
        iosFree(m->ents);
        m->ents = 0;
    }
    m->num = n;
    m->ents = iosMallocAlign(rootPtn, n * 0x65C, 0x10);
    for (i = 0; i < n; i++) {
        e = (char *)(i * 0x65C + (int)m->ents);
        *(int *)(e + 0) = 0;
        *(int *)(e + 4) = 0;
        clearCamParam(e + 8);
    }
}

void set_update_data_game_camera_param_update_data_manager(CameraParamUpdateDataManager *mgr, int index, int mode,
    int a, int b, float value)
{
    mgr->data.data[index].value = value;
    mgr->data.data[index].mode = mode;
    loadCamParam(mgr->data.data[index].param, get_best_mode_manager(mode, a, b));
}

/* Entry mode of the given index. */
int is_already_set_game_camera_param_update_data_manager(void *arg0, int arg1)
{
    return (*(int *)((char *)(((arg1 * 0x65C) + (*(int *)((char *)(arg0) + 4)))) + 4)) != 0;
}

/* Default local parameters. */
void constructor_game_camera_mode_local_parameter(CameraModeLocal *p)
{
    p->unk0[0] = 0;
    p->unk0[1] = 0;
    p->unk0[2] = 0;
    p->unk0[3] = 0;
    p->unk0[4] = 0;
    p->unk0[5] = 0;
    p->unk0[6] = 0;
    p->dist = 4.5f;
    p->unk20 = 2.0f;
    p->unk24 = 2.0f;
    p->unk28 = 2.0f;
    p->unk2C = 0.5f;
    p->unk30 = 0.5f;
    p->unk34 = 0.5f;
    p->fov = 45.0f;
    p->unk3C = 1.0f;
}

/* Base look-at distance of the filter. */
float get_mode_common_data_filter_base_dist_to_look_at(CameraModeCommonData **mode)
{
    sceVu0FMATRIX unused;
    return (*mode)->filterBaseDist;
}

/* Blends two yaw/pitch pairs, taking the short way round for yaw. */
static void blendYawPitch(PoseAngles *out, PoseAngles *a, PoseAngles *b, float wa, float wb)
{
    float fb = b->yaw;
    float fa = a->yaw;
    register float x REGPIN("$f1") = fb;
    register float y REGPIN("$f4") = fa;
    register float d REGPIN("$f2") = x - y;
    float r;

    if (d < 0.0f ? d >= -180.0f : d <= 180.0f) {
        r = wa * fa + wb * fb;
    } else {
        if (fa < 0.0f) {
            { register float k REGPIN("$f0") = 360.0f; y = fa + k; }
        } else if (fb < 0.0f) {
            { register float k REGPIN("$f0") = 360.0f; x = fb + k; }
        }
        { register float p REGPIN("$f0") = wa * y; r = p + wb * x; }
        if (r > 180.0f) {
            r = r - 360.0f;
        }
    }
    out->yaw = r;
    out->pitch = wa * a->pitch + wb * b->pitch;
}

/* Whether two segments are of the same kind. */
static int isSameSegmentKind(Obj *a, Obj *b)
{
    int t;

    if (b != 0) {
        Sub *x = &a->sub;
        Sub *y = &b->sub;
        t = x->type;
        if (t == y->type && x->id == y->id) {
            if (t == 1) {
                return 1;
            }
            if (x->kind == y->kind && (unsigned)(x->kind - 100) < 3) {
                if (t == 0 || t == 4 || t == 5 || t == 6) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

/* Updates the cutout request. */
static void updateCutoutRequest(char *m, char *cur, char *next, char *seg, int cam, float dt)
{
    int n;
    unsigned int *list;
    int i;
    int j;
    unsigned int *e;

    n = 0;
    list = get_cutout_mode_manager_segment_camera_place_status(&n, seg + 0x1270);
    *(int *)(m + 8) = 0;
    if (list == 0 || is_reset_or_lws_movie_or_cutout_game_camera(cam) == 1) {
        *(float *)(m + 0xC) = 0.0f;
        return;
    }
    *(float *)(m + 0xC) += dt;
    if (*(float *)(m + 0xC) >= 1.0f && cur != next) {
        unsigned int *l;
        for (i = 0; i < n; i++) {
            l = list + i * 3;
            if (cur == dldElem(l)) {
                for (j = 0; j < 2; j++) {
                    e = l + 1 + j;
                    if (next == dldElem(e)) {
                        *(int *)(m + 8) = 1;
                        *(float *)(m + 0xC) = 0.0f;
                    }
                }
            }
        }
    }
}

/* Picks the highest scoring candidate. */
static void pickBestCandidate(int *outA, int *outB, CandidateList *list)
{
    int i;
    int a = 0;
    int b = 0;
    float best = -1.0f;
    Candidate *c;

    i = list->count;
    if (i > 0) {
        c = list->items;
        do {
            if (best < c->score) {
                a = c->a;
                best = c->score;
                b = c->b;
            }
            c++;
        } while (--i != 0);
    }
    *outA = a;
    *outB = b;
}

/* Sets the effect parameter sheet of the segment. */
static void setEffectParamSheet(char *p)
{
    fsEffectSetParamSheetSeg((unsigned int *)(dldResolve(*(unsigned int **)(*(char **)(p + 0x664) + 0x14)) + 0x190));
}

/* Frees the entries. */
static void freeCandidates(int *a)
{
    a[0] = 0;
    if (a[1] != 0) {
        iosFree((void *)a[1]);
        a[1] = 0;
    }
}

/* Fetches the two weights and parameters for one blend step. */
static void getBlendStep(Slot *w0, Slot *p0, Slot *w1, Slot *p1, int idx, char *def, Slot *tbl, float scale)
{
    Slot *next = (Slot *)(idx * 4 + (int)tbl) + 1;

    if (idx == 0) {
        w0->f = ((Slot *)tbl[0].p)->f * scale;
        p0->p = tbl[0].p + 8;
        w1->f = ((Slot *)tbl[1].p)->f * scale;
        p1->p = tbl[1].p + 8;
    } else {
        w0->f = 1.0f;
        p0->p = def;
        w1->f = ((Slot *)next->p)->f * scale;
        p1->p = next->p + 8;
    }
}
