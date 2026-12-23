#include "gamecore/game_camera_param.h"

/* Camera parameters: selects the parameter blocks that apply each frame and blends them. A call through a cast
   keeps the argument or return types the Original's call was compiled with. */

static void func_000ED5D8(Tables *t);
static void func_000ED678(CamParamCopy *dst, CamParamCopy *src);
static void func_000EDCA8(CamParam *dst, CamSrc *src);
static void func_000EEA28(char *p, int sel, CamParamList *l, int a3);
static void func_000EED00(char *out, char *a, char *b, int mode, int flags, float wa, float wb);
static void func_000EEEA0(char *o, float wa, char *a, float wb, char *b);
static void func_000EF8C8(char *out, float wa, char *a, float wb, char *b);
static void func_000EFD90(PoseWide *out, float wa, PoseWide *a, float wb, PoseWide *b, void *x);
static void func_000F01B8(PoseNarrow *out, float wa, PoseNarrow *a, float wb, PoseNarrow *b, Base *x, char *cam);
static void func_000F09E8(Pose *out, float wa, Pose *a, float wb, Pose *b, Base *x, char *cam);
static void func_000F1290(Pose *out, float wa, Pose *a, float wb, Pose *b, Base *x, char *cam);
static void func_000F1B38(float *d, float *a, float *b, float s, float t);
static void func_000F2610(PoseAngles *out, PoseAngles *a, PoseAngles *b, float wa, float wb);
static int func_000F2700(Obj *a, Obj *b);
static void func_000F27A0(char *m, char *cur, char *next, char *seg, int cam, float dt);
static void func_000F2970(int *outA, int *outB, CandidateList *list);
static void func_000F29C0(char *p);
static void func_000F2A40(int *a);
static void func_000F2A80(Slot *w0, Slot *p0, Slot *w1, Slot *p1, int idx, char *def, Slot *tbl, float scale);

/* Clears a camera parameter block. */
static void func_000ED5D8(Tables *t)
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
static void func_000ED678(CamParamCopy *dst, CamParamCopy *src)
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
static void func_000EDCA8(CamParam *dst, CamSrc *src)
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

/* Picks the best camera parameter segment and blends to it. To keep the match: func_000EED00 is called with its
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
    func_000F2970(m + 0x130C, &sp0, a1);
    func_000F27A0(m, *(char **)(m + 0x664), (char *)sp0, (char *)a2, a3, dt);
    off = 0x664;
    if (sp0 != *(int *)(m + off)) {
        func_000ED678((int *)(m + 0x10), (int *)(m + 0xCB8));
        *(int *)m = 1;
        *(int *)(m + 0x664) = sp0;
    } else {
        *(int *)m = 0;
    }
    cp = (int *)(m + 0x664);
    sel = cp;
    func_000EEA28(cp, sp0, a1, a3);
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
    func_000ED678((int *)(m + 0xCB8), cp);
    ((void (*)(int *, float, int *, float, int *, int, int))func_000EED00)((int *)(m + 0xCB8), inv, sel, r, cp,
        func_000F2700(cp, sel), a3);
    func_000F29C0(m);
    func_000F2A40(a1);
}

static inline float dotXYZ(void *a, void *b)
{
    float r;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
    return r;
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
        __asm__ __volatile__("break 0");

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
                __asm__("" : "+f"(z));
                if (*(int *)(prm + 0xA8) == 1)
                    pitch = z;
            }
            yaw = GAMEUTIL_increase_yaw(0, yaw, *(float *)(prm + 0xC8) * 0.0174532925f);
            pitch = GAMEUTIL_increase_pitch_limit_clip(0, 0, pitch, *(float *)(prm + 0xCC) * 0.0174532925f,
                                                       *(float *)(prm + 0xAC) * 0.0174532925f,
                                                       *(float *)(prm + 0xB0) * 0.0174532925f);
            GAMEUTIL_get_direction_by_yaw_pitch((void *)&dir, yaw, pitch);
            d = dotXYZ((void *)&dir, (void *)&ref);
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
   exits jump to the end of the variable-length-array block instead of returning, and the second func_000F2A80 call
   passes its float last (cast prototype). */
static void func_000EEA28(char *p, int sel, CamParamList *l, int a3)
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

        func_000EDCA8(p, sel);
        if (l->n < 2) {
            goto end;
        }
        i1 = 0;
        i2 = 0;
        for (i = 0; i < l->n; i++) {
            all[i] = l->items + i * 0x65C;
        }
        for (i = 0; i < l->n - 1; i++) {
            ((void (*)(float *, int *, float *, int *, float, int, char *, int *))func_000F2A80)(&w, &i1, &w2, &i2,
                1.0f, i, p, all);
            ((void (*)(char *, float, int, float, int, int, int))func_000EED00)(p, w, i1, w2, i2, 0, a3);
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
            ((void (*)(float *, int *, float *, int *, int, char *, int *, float))func_000F2A80)(&w, &i1, &w2, &i2,
                i, p, same, inv);
            func_000F2610(p + 0x4C, (char *)i1 + 0x4C, (char *)i2 + 0x4C, w, w2);
        }
end:;
    }
}

/* Blends two whole parameter blocks. */
static void func_000EED00(char *out, char *a, char *b, int mode, int flags, float wa, float wb)
{
    func_000EEEA0(out + 0x4C, wa, a + 0x4C, wb, b + 0x4C);
    func_000EF8C8(out + 0x1E0, wa, a + 0x1E0, wb, b + 0x1E0);
    func_000EFD90(out + 0x2AC, wa, a + 0x2AC, wb, b + 0x2AC, b + 0x4C);
    func_000F01B8(out + 0x330, wa, a + 0x330, wb, b + 0x330, b + 0x4C, flags);
    func_000F09E8(out + 0x400, wa, a + 0x400, wb, b + 0x400, b + 0x4C, flags);
    func_000F1290(out + 0x4E4, wa, a + 0x4E4, wb, b + 0x4E4, b + 0x4C, flags);
    func_000F1B38(out + 0x5C8, a + 0x5C8, b + 0x5C8, wa, wb);
    if (mode == 1)
        ((void (*)(char *, float, char *, float, char *))func_000F2610)(out + 0x4C, wa, a + 0x4C, wb, b + 0x4C);
}

#define F(p, o) (*(float *)((p) + (o)))

#define I(p, o) (*(int *)((p) + (o)))

/* Blends the first parameter group; values only one side sets are kept. */
static void func_000EEEA0(char *o, float wa, char *a, float wb, char *b)
{
    if (0.0f < F(a, 0x1C) && 0.0f < F(b, 0x1C))
        F(o, 0x1C) = wa * F(a, 0x1C) + wb * F(b, 0x1C);
    if (0.0f < F(a, 0x20) && 0.0f < F(b, 0x20))
        F(o, 0x20) = wa * F(a, 0x20) + wb * F(b, 0x20);
    if (0.0f < F(a, 0x24) && 0.0f < F(b, 0x24))
        F(o, 0x24) = wa * F(a, 0x24) + wb * F(b, 0x24);
    F(o, 0x28) = wa * F(a, 0x28) + wb * F(b, 0x28);
    F(o, 0x34) = wa * F(a, 0x34) + wb * F(b, 0x34);
    F(o, 0x38) = wa * F(a, 0x38) + wb * F(b, 0x38);
    F(o, 0x3C) = wa * F(a, 0x3C) + wb * F(b, 0x3C);
    F(o, 0x40) = wa * F(a, 0x40) + wb * F(b, 0x40);
    if (0.0f < F(a, 0x44) && 0.0f < F(b, 0x44))
        F(o, 0x44) = wa * F(a, 0x44) + wb * F(b, 0x44);
    if (0.0f < F(a, 0x48) && 0.0f < F(b, 0x48))
        F(o, 0x48) = wa * F(a, 0x48) + wb * F(b, 0x48);
    F(o, 0x4C) = wa * F(a, 0x4C) + wb * F(b, 0x4C);
    F(o, 0x50) = wa * F(a, 0x50) + wb * F(b, 0x50);
    F(o, 0x54) = wa * F(a, 0x54) + wb * F(b, 0x54);
    F(o, 0x58) = wa * F(a, 0x58) + wb * F(b, 0x58);
    F(o, 0x5C) = wa * F(a, 0x5C) + wb * F(b, 0x5C);
    F(o, 0x60) = wa * F(a, 0x60) + wb * F(b, 0x60);
    F(o, 0x64) = wa * F(a, 0x64) + wb * F(b, 0x64);
    F(o, 0x68) = wa * F(a, 0x68) + wb * F(b, 0x68);
    F(o, 0x6C) = wa * F(a, 0x6C) + wb * F(b, 0x6C);
    if (0.0f < F(a, 0x70) && 0.0f < F(b, 0x70))
        F(o, 0x70) = wa * F(a, 0x70) + wb * F(b, 0x70);
    if (0.0f < F(a, 0x74) && 0.0f < F(b, 0x74))
        F(o, 0x74) = wa * F(a, 0x74) + wb * F(b, 0x74);
    F(o, 0x78) = wa * F(a, 0x78) + wb * F(b, 0x78);
    if (0.0f < F(a, 0x7C) && 0.0f < F(b, 0x7C))
        F(o, 0x7C) = wa * F(a, 0x7C) + wb * F(b, 0x7C);
    F(o, 0x80) = wa * F(a, 0x80) + wb * F(b, 0x80);
    F(o, 0x84) = wa * F(a, 0x84) + wb * F(b, 0x84);
    F(o, 0x88) = wa * F(a, 0x88) + wb * F(b, 0x88);
    F(o, 0xAC) = wa * F(a, 0xAC) + wb * F(b, 0xAC);
    F(o, 0xB0) = wa * F(a, 0xB0) + wb * F(b, 0xB0);
    if (0.0f < F(a, 0xB8) && 0.0f < F(b, 0xB8))
        F(o, 0xB8) = wa * F(a, 0xB8) + wb * F(b, 0xB8);
    if (0.0f < F(a, 0xBC) && 0.0f < F(b, 0xBC))
        F(o, 0xBC) = wa * F(a, 0xBC) + wb * F(b, 0xBC);
    if (0.0f < F(a, 0xC0) && 0.0f < F(b, 0xC0))
        F(o, 0xC0) = wa * F(a, 0xC0) + wb * F(b, 0xC0);
    if (0.0f < F(a, 0xC4) && 0.0f < F(b, 0xC4))
        F(o, 0xC4) = wa * F(a, 0xC4) + wb * F(b, 0xC4);
    if (0.0f < F(a, 0xD4) && 0.0f < F(b, 0xD4))
        F(o, 0xD4) = wa * F(a, 0xD4) + wb * F(b, 0xD4);
    if (0.0f < F(a, 0xD8) && 0.0f < F(b, 0xD8))
        F(o, 0xD8) = wa * F(a, 0xD8) + wb * F(b, 0xD8);
    if (0.0f < F(a, 0xDC) && 0.0f < F(b, 0xDC))
        F(o, 0xDC) = wa * F(a, 0xDC) + wb * F(b, 0xDC);
    F(o, 0xE0) = wa * F(a, 0xE0) + wb * F(b, 0xE0);
    F(o, 0xE4) = wa * F(a, 0xE4) + wb * F(b, 0xE4);
    F(o, 0xEC) = wa * F(a, 0xEC) + wb * F(b, 0xEC);
    F(o, 0xF0) = wa * F(a, 0xF0) + wb * F(b, 0xF0);
    F(o, 0xF4) = wa * F(a, 0xF4) + wb * F(b, 0xF4);
    F(o, 0xF8) = wa * F(a, 0xF8) + wb * F(b, 0xF8);
    F(o, 0x100) = wa * F(a, 0x100) + wb * F(b, 0x100);
    F(o, 0x104) = wa * F(a, 0x104) + wb * F(b, 0x104);
    F(o, 0x108) = wa * F(a, 0x108) + wb * F(b, 0x108);
    F(o, 0x10C) = wa * F(a, 0x10C) + wb * F(b, 0x10C);
    F(o, 0x110) = wa * F(a, 0x110) + wb * F(b, 0x110);
    if (0.0f < F(a, 0x11C) && 0.0f < F(b, 0x11C))
        F(o, 0x11C) = wa * F(a, 0x11C) + wb * F(b, 0x11C);
    if (0.0f < F(a, 0x120) && 0.0f < F(b, 0x120))
        F(o, 0x120) = wa * F(a, 0x120) + wb * F(b, 0x120);
    if (0.0f < F(a, 0x124) && 0.0f < F(b, 0x124))
        F(o, 0x124) = wa * F(a, 0x124) + wb * F(b, 0x124);
    F(o, 0x128) = wa * F(a, 0x128) + wb * F(b, 0x128);
    F(o, 0x12C) = wa * F(a, 0x12C) + wb * F(b, 0x12C);
    F(o, 0x130) = wa * F(a, 0x130) + wb * F(b, 0x130);
    F(o, 0x134) = wa * F(a, 0x134) + wb * F(b, 0x134);
    F(o, 0x138) = wa * F(a, 0x138) + wb * F(b, 0x138);
    F(o, 0x13C) = wa * F(a, 0x13C) + wb * F(b, 0x13C);
    if (0.0f < F(a, 0x144) && 0.0f < F(b, 0x144))
        F(o, 0x144) = wa * F(a, 0x144) + wb * F(b, 0x144);
    if (0.0f < F(a, 0x148) && 0.0f < F(b, 0x148))
        F(o, 0x148) = wa * F(a, 0x148) + wb * F(b, 0x148);
    if (0.0f < F(a, 0x14C) && 0.0f < F(b, 0x14C))
        F(o, 0x14C) = wa * F(a, 0x14C) + wb * F(b, 0x14C);
    if (I(b, 0x140) == 1)
        F(o, 0x150) = F(a, 0x150);
    else
        F(o, 0x150) = wa * F(a, 0x150) + wb * F(b, 0x150);
    if (0.0f < F(a, 0x154) && 0.0f < F(b, 0x154))
        F(o, 0x154) = wa * F(a, 0x154) + wb * F(b, 0x154);
    if (0.0f < F(a, 0x158) && 0.0f < F(b, 0x158))
        F(o, 0x158) = wa * F(a, 0x158) + wb * F(b, 0x158);
    if (0.0f < F(a, 0x15C) && 0.0f < F(b, 0x15C))
        F(o, 0x15C) = wa * F(a, 0x15C) + wb * F(b, 0x15C);
    F(o, 0x160) = wa * F(a, 0x160) + wb * F(b, 0x160);
    F(o, 0x164) = wa * F(a, 0x164) + wb * F(b, 0x164);
    F(o, 0x170) = wa * F(a, 0x170) + wb * F(b, 0x170);
    if (0.0f < F(a, 0x174) && 0.0f < F(b, 0x174))
        F(o, 0x174) = wa * F(a, 0x174) + wb * F(b, 0x174);
    if (0.0f < F(a, 0x178) && 0.0f < F(b, 0x178))
        F(o, 0x178) = wa * F(a, 0x178) + wb * F(b, 0x178);
    if (0.0f < F(a, 0x17C) && 0.0f < F(b, 0x17C))
        F(o, 0x17C) = wa * F(a, 0x17C) + wb * F(b, 0x17C);
    if (0.0f < F(a, 0x180) && 0.0f < F(b, 0x180))
        F(o, 0x180) = wa * F(a, 0x180) + wb * F(b, 0x180);
    if (0.0f < F(a, 0x184) && 0.0f < F(b, 0x184))
        F(o, 0x184) = wa * F(a, 0x184) + wb * F(b, 0x184);
    if (0.0f < F(a, 0x188) && 0.0f < F(b, 0x188))
        F(o, 0x188) = wa * F(a, 0x188) + wb * F(b, 0x188);
    F(o, 0x18C) = wa * F(a, 0x18C) + wb * F(b, 0x18C);
}

#define FP(p, o) (((U *)((char *)(p) + (o)))->f)

#define B(o) FP(out, o) = wa * FP(a, o) + wb * FP(b, o)

/* Blends the second parameter group. */
static void func_000EF8C8(char *out, float wa, char *a, float wb, char *b)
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
static void func_000EFD90(PoseWide *out, float wa, PoseWide *a, float wb, PoseWide *b, void *x)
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

static inline int useOwn(int sel, char *cam)
{
    void *boss;

    if (sel == 0)
        return 0;
    if (sel == 1)
        return 1;
    if (*(int *)(cam + 0x1360) == 4) {
        boss = GAMEUTIL_get_boss_obj();
        if (boss == 0)
            return 0;
        return strcmp(*(char **)(GetLayoutClass(boss) + 0x130), RO_001812B8) != 0;
    }
    return 1;
}

/* Blends the fourth parameter group. */
static void func_000F01B8(PoseNarrow *out, float wa, PoseNarrow *a, float wb, PoseNarrow *b, Base *x, char *cam)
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

static inline int useOwn2(int sel, char *cam)
{
    void *boss;

    if (sel == 0)
        return 0;
    if (sel == 1)
        return 1;
    if (*(int *)(cam + 0x1360) != 4)
        return 1;
    boss = GAMEUTIL_get_boss_obj();
    if (boss != 0)
        return strcmp(*(char **)(GetLayoutClass(boss) + 0x130), RO_001812B8) != 0;
    return 0;
}

/* Blends the fifth parameter group. */
static void func_000F09E8(Pose *out, float wa, Pose *a, float wb, Pose *b, Base *x, char *cam)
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
static void func_000F1290(Pose *out, float wa, Pose *a, float wb, Pose *b, Base *x, char *cam)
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
static void func_000F1B38(float *d, float *a, float *b, float s, float t)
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
void get_game_camera_mode_local_parameter(ModeParam *d, char *g)
{
    int mode = I(g, 0x1360);
    char *cm = P(g, 0x1370);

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
        d->f[1] = F(cm, 0x4C);
        d->f[2] = F(cm, 0x50);
        d->f[3] = F(cm, 0x54);
        d->f[4] = F(cm, 0x58);
        d->f[5] = F(cm, 0x5C);
        d->f[6] = F(cm, 0x60);
        d->f[7] = F(cm, 0x150);
        d->f[8] = F(cm, 0x128);
        d->f[9] = F(cm, 0x12C);
        d->f[10] = F(cm, 0x130);
        d->f[11] = F(cm, 0x134);
        d->f[12] = F(cm, 0x138);
        d->f[13] = F(cm, 0x13C);
        d->f[14] = F(cm, 0x160);
        d->f[15] = F(cm, 0x164);
    } else if (mode == 2) {
        d->f[0] = F(P(g, 0x2D20), 0x4);
        d->f[1] = F(cm, 0x4C);
        d->f[2] = F(cm, 0x50);
        d->f[3] = F(cm, 0x54);
        d->f[4] = F(cm, 0x58);
        d->f[5] = F(cm, 0x5C);
        d->f[6] = F(cm, 0x60);
        d->f[7] = F(cm, 0x150);
        d->f[8] = F(cm, 0x128);
        d->f[9] = F(cm, 0x12C);
        d->f[10] = F(cm, 0x130);
        d->f[11] = F(cm, 0x134);
        d->f[12] = F(cm, 0x138);
        d->f[13] = F(cm, 0x13C);
        d->f[14] = F(cm, 0x160);
        d->f[15] = F(cm, 0x164);
    } else if (mode == 3) {
        char *p = P(g, 0x2DE0);
        d->f[0] = F(p, 0x4);
        d->f[1] = F(p, 0x94);
        d->f[2] = F(p, 0x98);
        d->f[3] = F(p, 0x9C);
        d->f[4] = F(p, 0xA0);
        d->f[5] = F(p, 0xA4);
        d->f[6] = F(p, 0xA8);
        d->f[7] = F(p, 0xAC);
        d->f[8] = F(p, 0xB0);
        d->f[9] = F(p, 0xB4);
        d->f[10] = F(p, 0xB8);
        d->f[11] = F(p, 0xBC);
        d->f[12] = F(p, 0xC0);
        d->f[13] = F(p, 0xC4);
        d->f[14] = F(p, 0xC8);
        d->f[15] = F(p, 0xCC);
    } else if (mode == 4) {
        char *p = P(g, 0x2ED0);
        d->f[0] = F(p, 0x4);
        d->f[1] = F(p, 0xA8);
        d->f[2] = F(p, 0xAC);
        d->f[3] = F(p, 0xB0);
        d->f[4] = F(p, 0xB4);
        d->f[5] = F(p, 0xB8);
        d->f[6] = F(p, 0xBC);
        d->f[7] = F(p, 0xC0);
        d->f[8] = F(p, 0xC4);
        d->f[9] = F(p, 0xC8);
        d->f[10] = F(p, 0xCC);
        d->f[11] = F(p, 0xD0);
        d->f[12] = F(p, 0xD4);
        d->f[13] = F(p, 0xD8);
        d->f[14] = F(p, 0xDC);
        d->f[15] = F(p, 0xE0);
    } else if (mode == 5) {
        char *p = P(g, 0x2FF0);
        d->f[0] = F(p, 0x4);
        d->f[1] = F(p, 0xA8);
        d->f[2] = F(p, 0xAC);
        d->f[3] = F(p, 0xB0);
        d->f[4] = F(p, 0xB4);
        d->f[5] = F(p, 0xB8);
        d->f[6] = F(p, 0xBC);
        d->f[7] = F(p, 0xC0);
        d->f[8] = F(p, 0xC4);
        d->f[9] = F(p, 0xC8);
        d->f[10] = F(p, 0xCC);
        d->f[11] = F(p, 0xD0);
        d->f[12] = F(p, 0xD4);
        d->f[13] = F(p, 0xD8);
        d->f[14] = F(p, 0xDC);
        d->f[15] = F(p, 0xE0);
    } else if (mode == 6) {
        d->f[0] = F(P(g, 0x3120), 0x4);
        d->f[1] = F(cm, 0x4C);
        d->f[2] = F(cm, 0x50);
        d->f[3] = F(cm, 0x54);
        d->f[4] = F(cm, 0x58);
        d->f[5] = F(cm, 0x5C);
        d->f[6] = F(cm, 0x60);
        d->f[14] = F(cm, 0x160);
        d->f[15] = F(cm, 0x164);
        if (((int (*)(int))is_boss_interest_mode_game_camera)(I(g, 0x1364)) == 1) {
            char *p = P(g, 0x2ED0);
            d->f[7] = F(p, 0xC0);
            d->f[8] = F(p, 0xC4);
            d->f[9] = F(p, 0xC8);
            d->f[10] = F(p, 0xCC);
            d->f[11] = F(p, 0xD0);
            d->f[12] = F(p, 0xD4);
            d->f[13] = F(p, 0xD8);
        } else {
            d->f[7] = F(cm, 0x150);
            d->f[8] = F(cm, 0x128);
            d->f[9] = F(cm, 0x12C);
            d->f[10] = F(cm, 0x130);
            d->f[11] = F(cm, 0x134);
            d->f[12] = F(cm, 0x138);
            d->f[13] = F(cm, 0x13C);
        }
    } else {
        d->f[0] = F(P(g, 0x2C44), 0xC);
        d->f[1] = F(cm, 0x4C);
        d->f[2] = F(cm, 0x50);
        d->f[3] = F(cm, 0x54);
        d->f[4] = F(cm, 0x58);
        d->f[5] = F(cm, 0x5C);
        d->f[6] = F(cm, 0x60);
        d->f[7] = F(cm, 0x150);
        d->f[8] = F(cm, 0x128);
        d->f[9] = F(cm, 0x12C);
        d->f[10] = F(cm, 0x130);
        d->f[11] = F(cm, 0x134);
        d->f[12] = F(cm, 0x138);
        d->f[13] = F(cm, 0x13C);
        d->f[14] = F(cm, 0x160);
        d->f[15] = F(cm, 0x164);
    }
}

/* Constructs the parameter manager. */
void constructor_game_camera_param_manager(void *arg0)
{
    (*(int *)((char *)(arg0) + 0)) = 0;
    (*(int *)((char *)(arg0) + 4)) = 0;
    (*(int *)((char *)(arg0) + 8)) = 0;
    (*(int *)((char *)(arg0) + 0xC)) = 0;
    func_000ED5D8(arg0 + 0x10);
    func_000ED5D8(arg0 + 0x664);
    func_000ED5D8(arg0 + 0xCB8);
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
int act_camera_cutout_game_camera_param_manager(int *param, char *camera)
{
    int mode = param[2];

    if (mode == 1 && *(int *)(camera + 0x1360) == mode) {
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
        func_000ED5D8(e + 8);
    }
}

void set_update_data_game_camera_param_update_data_manager(CameraParamUpdateDataManager *mgr, int index, int mode,
    int a, int b, float value)
{
    mgr->data.data[index].value = value;
    mgr->data.data[index].mode = mode;
    func_000EDCA8(mgr->data.data[index].param, get_best_mode_manager(mode, a, b));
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
static void func_000F2610(PoseAngles *out, PoseAngles *a, PoseAngles *b, float wa, float wb)
{
    float fb = b->yaw;
    float fa = a->yaw;
    register float x __asm__("$f1") = fb;
    register float y __asm__("$f4") = fa;
    register float d __asm__("$f2") = x - y;
    float r;

    if (d < 0.0f ? d >= -180.0f : d <= 180.0f) {
        r = wa * fa + wb * fb;
    } else {
        if (fa < 0.0f) {
            { register float k __asm__("$f0") = 360.0f; y = fa + k; }
        } else if (fb < 0.0f) {
            { register float k __asm__("$f0") = 360.0f; x = fb + k; }
        }
        { register float p __asm__("$f0") = wa * y; r = p + wb * x; }
        if (r > 180.0f) {
            r = r - 360.0f;
        }
    }
    out->yaw = r;
    out->pitch = wa * a->pitch + wb * b->pitch;
}

/* Whether two segments are of the same kind. */
static int func_000F2700(Obj *a, Obj *b)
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
static void func_000F27A0(char *m, char *cur, char *next, char *seg, int cam, float dt)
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
static void func_000F2970(int *outA, int *outB, CandidateList *list)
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
static void func_000F29C0(char *p)
{
    fsEffectSetParamSheetSeg((unsigned int *)(dldResolve(*(unsigned int **)(*(char **)(p + 0x664) + 0x14)) + 0x190));
}

/* Frees the entries. */
static void func_000F2A40(int *a)
{
    a[0] = 0;
    if (a[1] != 0) {
        iosFree((void *)a[1]);
        a[1] = 0;
    }
}

/* Fetches the two weights and parameters for one blend step. */
static void func_000F2A80(Slot *w0, Slot *p0, Slot *w1, Slot *p1, int idx, char *def, Slot *tbl, float scale)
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
