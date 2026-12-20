#include "gamecore/life_gauge.h"

extern volatile int D_0017AFDC;
extern int D_0017AFE8;
extern int D_0017AFEC;
extern float D_0017AFF0;
extern int D_0017AFF4;
extern float D_0017AFF8;
extern float D_0017AFFC;
extern float D_0017B000;
extern float D_0017B004;
extern GripValues D_0017B008;
extern GripValues D_0017B018;
extern int D_0017B028;
extern int D_0017B02C;
extern LifeGauge D_0017B030;
extern unsigned int D_0017B040;
extern int D_0017B044;
extern int D_0017B048;
extern LifeGauge D_0017B050;
extern int D_0017B060;
extern float D_0017B064;
extern float D_0017B068;

extern GripSample B_0019CC50[16];
extern GaugeSlot B_0019CCD0[4];
extern LifebarWave B_0019CD10;
extern LifebarWave B_0019CD28;
extern float B_0019CD40;
extern float B_0019CD44;
extern WeaponSprite B_0019CD48[9];
extern GaugeUV RO_00180230;
extern char RO_00180240[];
extern GaugeGlobals gcGlobalVar;
extern GaugePad padManagerData;
extern int __gameMode;
extern int DldSysUndefSymbol;
extern GaugeWeaponList SH_WeaponListDEFAULT;
extern char rootPtn[];

extern GaugeMenu *GetSpriteMenuClass(unsigned char *);
extern char *GetSpriteClass(unsigned char *);
extern float getDemoBarFade(void);
extern float getFadeValue(void);
extern float getPlayerMaxGripRatio(void);
extern float getPlayerMaxHp(void);
extern float iosGetCosf(float);
extern float iosGetSinf(float);
extern int _omakeSelectFlagChk(int);
extern int bossStatBootChk(void);
extern int getDrawScreenHeight(void);
extern void *isysGetThisSubThread(void);
extern void *iosMallocAlign(void *, int, int);
extern void *texSearchMopByName(void *);
extern void *texTransRequest(void *, int, int);
extern void ScrSpriteParamSetup(GaugeScriptParam *, GaugeScriptParam *);
extern void SpriteMenuSetAnimParam(void *, int, int, int, float);
extern void SpriteMenuSetDispFlag(unsigned char *, int, int);
extern void SpriteMenuSetSpriteObjectParam(void *, void *);
extern void gsReg(long, long);
extern void gsRegBegin(void);
extern void gsRegEnd(void);
extern void iosDlPopLayer(void);
extern void iosDlPushLayer(int);
extern void iosFTOI4Vector(void *, void *);
extern void iosFree(void *);
extern void playerWeaponChangeIconMax(void);
extern void scrRun(void);
extern void spriteDrawSpriteST2(GaugeSprite *, float *, int, float, float);
extern void spriteDrawSpriteUV2(GaugeSprite *, float *, int, float, float);
extern void spriteSetColor(void *, int, int, int, int);
extern void spriteSetFade(void *, float);
extern void spriteSetTextureCoordinateSTFromUV(void *, float, float, float, float);
extern void spriteSetTextureCoordinateUV(void *, float, float, float, float);

void spritemenudisplaytriggerpad_group(void)
{
    GetSpriteMenuClass(isysGetThisSubThread());
    D_0017AFDC++;
    for (;;)
        scrRun();
}

/* Slot order is grip, player life, weapon, boss life. Passing 4 wakes all slots. */
static void func_000BC988(int sel)
{
    int i;

    if ((getDemoBarFade() == 1.0f && getFadeValue() == 0.0f) || D_0017AFEC != 0) {
        for (i = 0; i < 4; i++) {
            if (sel == i) {
                if (B_0019CCD0[i].state != 1) {
                    B_0019CCD0[i].state = 1;
                    B_0019CCD0[i].rate = 1.0f;
                }
            } else if ((unsigned)(B_0019CCD0[i].state - 1) >= 2U) {
                B_0019CCD0[i].state = 2;
                B_0019CCD0[i].rate = 0.05f;
            }
            if (B_0019CCD0[i].state != 0)
                B_0019CCD0[i].timer = 0.0f;
        }
    }
}

static void func_000BCA80(float dt)
{
    int aged = 0;
    GaugeSlot *s;
    int i;

    if (((padManagerData.buttons & (1 << gcGlobalVar.padA)) || (padManagerData.buttons & (1 << gcGlobalVar.padB))) &&
        !(__gameMode & 1)) {
        func_000BC988(4);
    }
    s = B_0019CCD0;
    for (i = 0; i < 4; i++, s++) {
        switch (s->state) {
        case 0:
            s->timer = s->timer + dt;
            if (s->timer >= 5.0f)
                aged++;
            break;
        case 1:
        case 2:
            s->alpha = s->alpha + s->rate * dt * 30.0f;
            if (s->alpha >= 1.0f) {
                s->alpha = 1.0f;
                goto reset;
            }
            break;
        case 3:
            s->alpha = s->alpha + s->rate * dt * 30.0f;
            if (s->alpha <= 0.0f) {
                s->alpha = 0.0f;
            reset:
                s->state = 0;
                s->rate = 0.0f;
                s->timer = 0.0f;
            }
            break;
        }
    }
    if (aged == 4) {
        for (i = 0; i < 4; i++) {
            B_0019CCD0[i].state = 3;
            B_0019CCD0[i].rate = -0.05f;
        }
    }
}

/* Clobbering $ra keeps the epilogue load in the branch delay slot. */
void setrollup(float v)
{
    float prev;
    float lim;

    if (!(B_0019CD28.out > 0.0f) && v != D_0017B018.cur) {
        D_0017B018.cur = v;
        lim = D_0017AFF0 - 0.001f;
        prev = D_0017B018.target;
        D_0017B018.target = v;
        D_0017B018.prev = prev;
        if (prev < lim && lim <= v) {
            float c1 = 0.6f;
            float c2 = 0.5f;
            __asm__("" ::: "$31");
            func_000BC988(4);
            /* Keep the period store grouped with the initial state and time. */
            do {
                B_0019CD10.active = 1;
                B_0019CD10.start = gcGlobalVar.time;
                B_0019CD10.period = c1;
            } while (0);
            B_0019CD10.amp = c2;
        }
    }
}

/* The grip gauge uses 44 points in GS fixed-point coordinates. */
static inline void makeRing(int *p, float radius, float phase)
{
    float v[4];
    int i;
    float k = 0.022727272f;

    for (i = 0; i < 0x2C; i++) {
        float a = 2.0f * (float)i * 3.1415927f * k + phase;
        float c = iosGetCosf(a);
        float s = iosGetSinf(a);
        v[0] = radius * c + 160.0f;
        v[1] = radius * 1.166667f * s + 160.0f;
        ((int *)v)[2] = 0;
        v[3] = 1.0f;
        v[1] -= (float)((0x1C0 - getDrawScreenHeight()) >> 1);
        iosFTOI4Vector(&p[i * 4], v);
        p[i * 4] += 0x8000;
        p[i * 4 + 1] += 0x8000;
    }
}

/* Inlining each read keeps the address calculation local to the GS call. */
static inline float fadeAlpha(void)
{
    return B_0019CCD0[0].alpha * D_0017AFFC;
}

#define RGBAQ(r, g, b, a) ({ long q_ = (long)0x3F800000 << 32; (long)(r) | ((long)(g) << 8) | ((long)(b) << 16) | ((long)(a) << 24) | q_; })
#define XYZ(x, y) ((long)(x) | ((long)(y) << 16) | ((long)0xFFFE524F << 32))

static void func_000BCCF0(int *in, int *out, float t)
{
    int r = (int)(t * 35.0f);
    int g = (int)(t * 42.0f);
    int b = (int)(t * 50.0f);
    int w = (int)(t * 16.0f);
    int i;

    makeRing(in, D_0017AFF0 * 20.0f, 0.0f);
    makeRing(out, D_0017AFF0 * 20.0f + 2.0f, 0.0f);
    gsReg(0, (long)5 | ((long)1 << 3) | ((long)(fadeAlpha() != 1.0f) << 6) | ((long)(fadeAlpha() == 1.0f) << 7));
    gsReg(1, RGBAQ(r, g, b, (int)(fadeAlpha() * 64.0f)));
    gsReg(4, XYZ(0x8A00, (0x8A0 - ((0x1C0 - getDrawScreenHeight()) >> 1)) << 4));
    for (i = 0; i < 0x2C; i++)
        gsReg(4, XYZ(in[i * 4], in[i * 4 + 1]));
    gsReg(4, XYZ(in[0], in[1]));
    gsReg(0, 0x4C);
    for (i = 0; i < 0x2C; i++) {
        gsReg(1, RGBAQ(w, w, w, (int)(fadeAlpha() * 128.0f)));
        gsReg(4, XYZ(in[i * 4], in[i * 4 + 1]));
        gsReg(1, RGBAQ(w, w, w, (int)(fadeAlpha() * 64.0f)));
        gsReg(4, XYZ(out[i * 4], out[i * 4 + 1]));
    }
    gsReg(1, RGBAQ(w, w, w, (int)(fadeAlpha() * 128.0f)));
    gsReg(4, XYZ(in[0], in[1]));
    gsReg(1, RGBAQ(w, w, w, (int)(fadeAlpha() * 64.0f)));
    gsReg(4, XYZ(out[0], out[1]));
}

#undef RGBAQ
#undef XYZ

static void func_000BD348(int *buf)
{
    float blueScale;
    int i;
    long mode;
    float t;
    int *q;
    long z, z2;
    int *q2;
    int r, g, bb;

    blueScale = 42.0f;
    makeRing(buf, D_0017AFF0 * 20.0f * D_0017B008.target, 0.0f);
    gsReg(0, 0x4D);
    gsReg(1, ((long)(int)(B_0019CCD0[0].alpha * D_0017B000 * 128.0f) << 0x18) | (((long)0x3F800000 << 0x10 | 0xA3) << 0x10 | 0x93B9));
    gsReg(4, ((long)((0x8A0 - ((0x1C0 - getDrawScreenHeight()) >> 1)) * 0x10) << 0x10) | ((long)0xFFFE524F << 0x20) | 0x8A00);
    t = 1.0f - D_0017B008.target;
    {
        /* Keep the alpha factors live while every channel converts through $f0. */
        register float bv asm("$f7") = B_0019CCD0[0].alpha;
        register float dv asm("$f8") = D_0017B000;
        {
            register float gm asm("$f5") = t * 38.0f;
            register float bm asm("$f6") = t * blueScale;
            register float gf asm("$f4");
            register float bf asm("$f2");
            register float rf asm("$f3");

            rf = t * 46.0f + 139.0f;
            gf = gm + 109.0f;
            bf = bm + 121.0f;
            r = rf;
            g = gf;
            bb = bf;
        }
        gsReg(1, (long)r | ((long)g << 8) | ((long)bb << 0x10) |
                 ((long)(int)((t * 0.0f + 128.0f - 0.0f) * (bv * dv)) << 0x18) | ((long)0xFE00 << 0x2E));
    }
    z = (long)0xFFFE524F << 0x20;
    q = buf;
    for (i = 0; i < 0x2C; i++) {
        gsReg(4, (long)q[0] | ((long)q[1] << 0x10) | z);
        q += 4;
    }
    gsReg(4, (long)buf[0] | ((long)buf[1] << 0x10) | ((long)0xFFFE524F << 0x20));
    mode = B_0019CCD0[0].alpha * D_0017B000 != 1.0f ? 0x4A : 0xA;
    if (B_0019CCD0[0].alpha * D_0017B000 == 1.0f)
        mode |= 0x80;
    z2 = (long)0xFFFE524F << 0x20;
    gsReg(0, mode);
    q2 = buf;
    for (i = 0; i < 0x2C; i++) {
        gsReg(4, (long)q2[0] | ((long)q2[1] << 0x10) | z2);
        q2 += 4;
    }
    gsReg(4, (long)buf[0] | ((long)buf[1] << 0x10) | ((long)0xFFFE524F << 0x20));
}

static void func_000BD7A0(int *buf)
{
    int i;

    makeRing(buf, D_0017AFF0 * 20.0f, D_0017B008.target * 4.0f * 3.1415927f);
    gsReg(0, (long)2 | ((long)(fadeAlpha() != 1.0f) << 6) | ((long)(fadeAlpha() == 1.0f) << 7));
    gsReg(1, ((long)(int)(fadeAlpha() * 128.0f) << 0x18) | (((long)0x3F800000 << 0x10 | 0xFF) << 0x10 | 0xFFFF));
    for (i = 0; i < 0x2C; i++)
        gsReg((i & 1) ? 0xC : 4, (long)buf[i * 4] | ((long)buf[i * 4 + 1] << 0x10) | ((long)0xFFFE524F << 0x20));
    gsReg(4, (long)buf[0] | ((long)buf[1] << 0x10) | ((long)0xFFFE524F << 0x20));
}

static void func_000BDA78(int *in, int *out)
{
    int i;
    long z;
    float zero = 0.0f;

    if (D_0017B018.target > zero) {
        if (D_0017B02C != 0) {
            D_0017B02C = 0;
            D_0017B028 = 0;
        }
        for (i = 15; i > 0; i--) {
            B_0019CC50[i].r = B_0019CC50[i - 1].r;
            B_0019CC50[i].a = B_0019CC50[i - 1].a - 0.0625f;
        }
        B_0019CC50[0].r = D_0017B018.target;
        B_0019CC50[0].a = 1.0f;
        D_0017B028++;
        if (D_0017B028 > 16)
            D_0017B028 = 16;
    } else if (D_0017B028 > 0) {
        D_0017B028--;
        D_0017B02C = 1;
        if (D_0017B028 == 0) {
            for (i = 0; i < 16; i++) {
                B_0019CC50[i].r = 0.0f;
                B_0019CC50[i].a = 0.0f;
            }
            D_0017B02C = 0;
        } else {
            for (i = 0; i < 16; i++)
                B_0019CC50[i].a -= 0.0625f;
        }
    } else {
        D_0017B02C = 0;
        for (i = 0; i < 16; i++) {
            B_0019CC50[i].r = 0.0f;
            B_0019CC50[i].a = 0.0f;
        }
        return;
    }
    makeRing(in, B_0019CC50[0].r * 20.0f, zero);
    if (B_0019CC50[0].r >= 7.0f)
        D_0017B004 = 0.0f;
    else if (B_0019CC50[0].r <= 1.0f)
        D_0017B004 = 1.0f;
    else
        D_0017B004 = -(B_0019CC50[0].r - 1.0f) / 6.0f + 1.0f;
    if (B_0019CC50[0].a > 0.0f) {
        makeRing(out, B_0019CC50[D_0017B028 - 1].r * 20.0f, zero);
        gsReg(0x42, ((long)0x80 << 0x20) | 0x48);
        gsReg(0, 0x4C);
        z = (long)0xFFFE524F << 0x20;
        for (i = 0; i < 0x2C; i++) {
            gsReg(1, 0x3F80000000FFFFFFLL);
            gsReg(4, (long)out[i * 4] | ((long)out[i * 4 + 1] << 0x10) | z);
            gsReg(1, ((long)(int)(B_0019CCD0[0].alpha * D_0017B004 * 64.0f * B_0019CC50[0].a) << 0x18) | 0x3F80000000FFFFFFLL);
            gsReg(4, (long)in[i * 4] | ((long)in[i * 4 + 1] << 0x10) | z);
        }
        gsReg(1, 0x3F80000000FFFFFFLL);
        gsReg(4, (long)out[0] | ((long)out[1] << 0x10) | ((long)0xFFFE524F << 0x20));
        gsReg(1, ((long)(int)(B_0019CCD0[0].alpha * D_0017B004 * 64.0f * B_0019CC50[0].a) << 0x18) | 0x3F80000000FFFFFFLL);
        gsReg(4, (long)in[0] | ((long)in[1] << 0x10) | ((long)0xFFFE524F << 0x20));
    }
}

static void func_000BE108(LifebarWave *obj, int *in, int *out)
{
    GaugeUV uv = RO_00180230;
    int i;
    int alpha;
    long z;

    alpha = (int)(obj->out * 128.0f * (B_0019CCD0[0].alpha * D_0017AFFC));
    makeRing(in, D_0017AFF0 * 20.0f, 0.0f);
    makeRing(out, D_0017AFF0 * 20.0f + 8.0f, 0.0f);
    gsReg(0x42, ((long)0x80 << 0x20) | 0x44);
    gsReg(0, 0x54);
    z = (long)0xFFFE524F << 0x20;
    gsReg(1, ((long)alpha << 0x18) | 0x3F80000000808080LL);
    for (i = 0; i < 0x2C; i++) {
        gsReg(2, (long)uv.u0 | ((long)uv.v0 << 0x20));
        gsReg(4, (long)in[i * 4] | ((long)in[i * 4 + 1] << 0x10) | z);
        gsReg(2, (long)uv.u1 | ((long)uv.v1 << 0x20));
        gsReg(4, (long)out[i * 4] | ((long)out[i * 4 + 1] << 0x10) | z);
    }
    gsReg(2, (long)uv.u0 | ((long)uv.v0 << 0x20));
    gsReg(4, (long)in[0] | ((long)in[1] << 0x10) | ((long)0xFFFE524F << 0x20));
    gsReg(2, (long)uv.u1 | ((long)uv.v1 << 0x20));
    gsReg(4, (long)out[0] | ((long)out[1] << 0x10) | ((long)0xFFFE524F << 0x20));
}

static void func_000BE550(LifebarWave *o, int *p)
{
    float alpha = B_0019CCD0[0].alpha * D_0017AFFC;
    int inner = (int)(o->out * 0.0f * alpha);
    int outer = (int)(o->out * 128.0f * alpha);
    long c;
    int i;

    makeRing(p, D_0017AFF0 * 20.0f * o->power, 0.0f);
    gsReg(0x42, ((long)0x80 << 0x20) | 0x48);
    gsReg(0, 0x4D);
    c = 0x3F80000000FFFFFFLL;
    gsReg(1, ((long)outer << 0x18) | c);
    gsReg(4, ((long)((0x8A0 - ((0x1C0 - getDrawScreenHeight()) >> 1)) << 4) << 0x10) | ((long)0xFFFE524F << 0x20) | 0x8A00);
    gsReg(1, ((long)inner << 0x18) | c);
    for (i = 0; i < 0x2C; i++) {
        gsReg(4, (long)p[i * 4] | ((long)p[i * 4 + 1] << 0x10) | ((long)0xFFFE524F << 0x20));
    }
    gsReg(4, (long)p[0] | ((long)p[1] << 0x10) | ((long)0xFFFE524F << 0x20));
}

/* Grip gauge: updates the grip and stamina fade levels from the max grip ratio, pulses the
   gauge while stamina is low, and draws the gauge and the active roll-ups. */
static void func_000BE838(float dt)
{
    int buf[44 * 4];
    int buf2[44 * 4];
    float g;
    float t;
    float x;
    register float s asm("$f20"); /* the Original keeps the gauge scale in $f20 */

    s = 1.0f;
    g = getPlayerMaxGripRatio();
    D_0017AFF0 = g;
    if (7.0f <= g) {
        D_0017AFFC = 0.0f;
    } else if (g <= s) {
        D_0017AFFC = s;
    } else {
        D_0017AFFC = -(g - s) / 6.0f + s;
    }
    t = D_0017B008.target * D_0017AFF0;
    if (7.0f <= t) {
        D_0017B000 = 0.0f;
    } else if (t <= 1.0f) {
        D_0017B000 = 1.0f;
    } else {
        D_0017B000 = -(t - 1.0f) / 6.0f + 1.0f;
    }
    x = (0.5f - D_0017B008.target) * 2.0f;
    if (x <= 0.0f) {
        s = 1.0f;
    } else {
        s = 1.0f;
        x = dt * 3.1415926f * 30.0f / ((1.0f - x) * 10.0f + x * 3.0f);
        B_0019CD40 += x;
        s += (iosGetSinf(B_0019CD40) + s) * 0.5f * 1.5f;
    }
    iosDlPushLayer(0x19);
    texTransRequest(texSearchMopByName(RO_00180240), 0, 0);
    gsRegBegin();
    gsReg(0x47, 0x31001);
    gsReg(0x42, (0x80L << 32) | 0x44);
    func_000BCCF0(buf, buf2, s);
    func_000BD348(buf);
    func_000BDA78(buf, buf2);
    func_000BD7A0(buf);
    gsRegEnd();
    if (0.0f < B_0019CD10.out || 0.0f < B_0019CD28.out) {
        gsRegBegin();
        gsReg(8, 0);
        if (0.0f < B_0019CD10.out) {
            func_000BE108(&B_0019CD10, buf, buf2);
        }
        if (0.0f < B_0019CD28.out) {
            func_000BE550(&B_0019CD28, buf);
        }
        gsRegEnd();
    }
    iosDlPopLayer();
}

/* The memory barrier keeps the period load after the multiply. */
static inline float lifebarWaveCalc(LifebarWave *w)
{
    float out = 0.0f;
    float t;

    if (w->active != 0) {
        t = gcGlobalVar.time - w->start;
        if (w->period <= t) {
            w->active = 0;
        } else {
            func_000BC988(4);
            {
                float a = t * 3.14159265f;

                __asm__ __volatile__("" ::: "memory");
                out = w->amp * iosGetSinf(a / w->period);
            }
        }
    }
    return out;
}

static void func_000BEB28(float dt)
{
    B_0019CD10.out = lifebarWaveCalc(&B_0019CD10);
    B_0019CD28.out = lifebarWaveCalc(&B_0019CD28);
    func_000BE838(dt);
}

void playerlifebar_sethp(float hp)
{
    if (hp == D_0017B030.cur)
        return;
    D_0017B030.from = D_0017B030.pos;
    if (hp < D_0017B030.cur) {
        func_000BC988(4);
        D_0017B030.cur = hp;
        D_0017B040 |= 1;
    } else {
        D_0017B030.cur = hp;
        D_0017B030.pos = hp;
    }
    D_0017B030.speed = 0.1f;
    func_000BC988(1);
}

/* Keep the tables, the zero constant and the jump tables in Original order.
   func_000BED28 and func_000BFD78 draw the player and boss life bars: 11
   table-driven sprites each. The two index lists and the vertex buffer share
   one stack slot (union u). The second sign of the final compare is laid out
   with gotos, and the empty asm keeps gcc from turning it into a conditional
   move. In func_000BED28 the table address goes through `base` early, which
   is what puts rate in $f22.

   func_000BF880 is a GNU C nested function of func_000BFAE0: each call passes
   the static chain (sp) in v0, func_000BF880 stores it at sp+0, and gcc emits
   it before its parent as in the Original. In the nested body the three store
   blocks (animating, full, hidden) are the same statements in the same order,
   fed by the scale/c/rot variables; states 1 and 3 share one copy through
   goto. The sprite values are updated in place (+=, -=) and then read back
   into the variables, which keeps the Original's mov.s copies. */
static inline float sign(float v)
{
    if (v < 0.0f)
        return -1.0f;
    if (0.0f < v)
        return 1.0f;
    return 0.0f;
}

#define tbl t_.e
#define vv u.vf

static const GaugeTable RO_00180250 = { {
    { 0, 5, 1, spriteDrawSpriteST2, 1, 3, 1 },
    { 1, 4, 0, spriteDrawSpriteUV2, 1, 1, 1 },
    { 2, 4, 2, spriteDrawSpriteUV2, 1, 1, 1 },
    { 3, 5, 3, spriteDrawSpriteUV2, 0, 1, 0 },
    { 4, 5, 4, spriteDrawSpriteUV2, 0, 1, 0 },
    { 7, 5, 1, spriteDrawSpriteST2, 0, 3, 0 },
    { 6, 4, 0, spriteDrawSpriteUV2, 0, 1, 0 },
    { 5, 4, 2, spriteDrawSpriteUV2, 0, 1, 0 },
    { 10, 5, 1, spriteDrawSpriteST2, 0, 3, 0 },
    { 9, 4, 0, spriteDrawSpriteUV2, 0, 1, 0 },
    { 8, 4, 2, spriteDrawSpriteUV2, 0, 1, 0 },
} };
static const GaugeIndices3 RO_00180388 = { { 7, 0, 10 } };
static const GaugeIndices2 RO_00180398 = { { 3, 4 } };

static void func_000BED28(GaugeLayout *self, float t)
{
    GaugeTable t_ = RO_00180250;
    float ox;
    GaugeSprite *spr;
    unsigned int i;
    union { GaugeIndices3 l3; GaugeIndices2 l2; int list[4]; float vf[4]; } u;
    float ext;
    float rate;
    float pulse;
    float k;
    int base;

    i = 0;
    ox = self->parts[7].tex->w;
    spr = iosMallocAlign(rootPtn, 0x370, 0x10);

    for (; i < 11; i++) {
        GaugePart *p = &self->parts[tbl[i].idx];
        SpriteMenuSetSpriteObjectParam(&spr[tbl[i].idx], p);
        spriteSetFade(&spr[tbl[i].idx], p->fade);
    }
    rate = getPlayerMaxHp() / 100.0f;
    ext = (float)(int)(ox * (rate - 1.0f));
    base = (int)tbl;
    k = (0.5f - D_0017B030.pos) + (0.5f - D_0017B030.pos);
    rate = (ext + ox) / ox;
    if (k <= 0.0f) {
        pulse = 1.0f;
    } else {
        k = t * 3.1415927f * 30.0f / ((1.0f - k) * 10.0f + k * 3.0f);
        B_0019CD44 += k;
        pulse = (iosGetSinf(B_0019CD44) + 1.0f) * 0.5f * 5.0f + 1.0f;
    }
    self->f30 = 0;
    {
        u.l3 = RO_00180388;
        for (i = 0; i < 3; i++) {
            GaugeSprite *s = &spr[u.list[i]];
            GaugeTexture *o = self->parts[u.list[i]].tex;
            s->a = 0;
            s->b = 2;
            spriteSetTextureCoordinateSTFromUV(s, o->u, o->v, o->w * rate, o->h);
        }
    }
    {
        u.l2 = RO_00180398;
        {
            float len[2] = { D_0017B030.pos, D_0017B030.cur };

            for (i = 0; i < 2; i++) {
                GaugeSprite *s = &spr[u.list[i]];
                GaugeTexture *o = self->parts[u.list[i]].tex;
                float d = o->w * (1.0f - len[i]);
                spriteSetTextureCoordinateUV(s, o->u + d, o->v, o->w - d, o->h);
            }
        }
    }
    for (i = 0; i < 11; i++) {
        GaugeSprite *s = &spr[tbl[i].idx];
        GaugeTexture *o = self->parts[tbl[i].idx].tex;

        switch (tbl[i].kind) {
        case 0:
            vv[0] = s->f[12] - o->w * 0.5f;
            vv[1] = s->f[13] - o->h * 0.5f;
            vv[2] = s->f[12] + o->w * 0.5f;
            vv[3] = s->f[13] + o->h * 0.5f;
            break;
        case 1:
            vv[0] = s->f[12] - o->w * 0.5f - ext;
            vv[1] = s->f[13] - o->h * 0.5f;
            vv[2] = s->f[12] + o->w * 0.5f;
            vv[3] = s->f[13] + o->h * 0.5f;
            break;
        case 2:
            vv[0] = s->f[12] - o->w * 0.5f - ext;
            vv[1] = s->f[13] - o->h * 0.5f;
            vv[2] = s->f[12] + o->w * 0.5f - ext;
            vv[3] = s->f[13] + o->h * 0.5f;
            break;
        case 3: {
            float w;
            w = ext + o->w * o->sx;
            w -= w * D_0017B030.pos;
            vv[0] = s->f[12] - ext + w;
            vv[1] = s->f[13] - o->h * 0.5f * o->sy;
            vv[2] = s->f[12] + o->w * o->sx;
            vv[3] = s->f[13] + o->h * 0.5f * o->sy;
            break;
        }
        case 4: {
            float w;
            w = ext + o->w * o->sx;
            w -= w * D_0017B030.cur;
            vv[0] = s->f[12] - ext + w;
            vv[1] = s->f[13] - o->h * 0.5f * o->sy;
            vv[2] = s->f[12] + o->w * o->sx;
            vv[3] = s->f[13] + o->h * 0.5f * o->sy;
            break;
        }
        }
        vv[1] -= (float)((0x1C0 - getDrawScreenHeight()) >> 1);
        vv[3] -= (float)((0x1C0 - getDrawScreenHeight()) >> 1);
        {
            GaugeEntry *e = (GaugeEntry *)((int)(i * 28) + base);
            float p;

            s->a = tbl[i].mode;
            s->b = 1;
            p = tbl[i].pulse != 0 ? pulse : 1.0f;
            e->draw(s, vv, tbl[i].mode, p, self->alpha * B_0019CCD0[1].alpha);
        }
    }
    iosFree(spr);
    D_0017B030.pos += (D_0017B030.cur - D_0017B030.from) * D_0017B030.speed * t * 30.0f;
    {
        float a = sign(D_0017B030.cur - D_0017B030.pos);
        float d = D_0017B030.cur - D_0017B030.from;
        float b;

        if (d < 0.0f) {
            b = -1.0f;
            __asm__("");
            goto cmp;
        }
        if (!(0.0f < d))
            goto zero;
        b = 1.0f;
    cmp:
        if (a != b)
            goto set;
        return;
    zero:
        if (a == 0.0f)
            return;
    set:
        D_0017B030.speed = 0.0f;
        D_0017B030.pos = D_0017B030.cur;
        D_0017B030.from = D_0017B030.cur;
    }
}

void playerlifebar_script(GaugeScriptParam *parameters)
{
    GaugeScriptParam local;
    unsigned char *thread;
    GaugeMenu *menu;
    GaugeLayout *layout;
    GaugeGlobals *g;
    int i;

    thread = isysGetThisSubThread();
    menu = GetSpriteMenuClass(thread);
    layout = menu->layout;
    ScrSpriteParamSetup(&local, parameters);
    D_0017B030.pos = 1.0f;
    D_0017B030.from = 1.0f;
    D_0017B030.cur = 1.0f;
    D_0017B030.speed = 0.0f;
    B_0019CD10.active = 0;
    B_0019CD28.active = 0;
    B_0019CD40 = 0;
    B_0019CD44 = 0;
    while (*local.active) {
        if (!(getDemoBarFade() == 1.0f && getFadeValue() == 0.0f) && D_0017AFEC == 0) {
            for (i = 0; i < 4; i++) {
                B_0019CCD0[i].alpha = 0;
                B_0019CCD0[i].state = 0;
                B_0019CCD0[i].rate = 0;
                B_0019CCD0[i].timer = 0;
            }
        }
        g = &gcGlobalVar;
        SpriteMenuSetDispFlag(thread, 0, D_0017AFE8);
        func_000BCA80(g->dt);
        menu->exec(thread, g->dt, 1, 0, 0);
        D_0017B040 = 0;
        if (D_0017AFE8 != 0) {
            func_000BED28(layout, g->dt);
            func_000BEB28(g->dt);
        }
        scrRun();
    }
}

void initWeaponSpriteStatus(void)
{
    int i;

    for (i = 0; i < 9; i++) {
        WeaponSprite *s = &B_0019CD48[i];

        s->state = 0;
        s->x = s->y = 0.0f;
        s->scale = 0.5f;
        s->size = 64.0f;
        s->rot = 0.0f;
        s->visible = 1;
        s->time = 0.0f;
    }
    D_0017B044 = -1;
    D_0017B048 = -1;
}

static inline void setState(int i, int st)
{
    B_0019CD48[i].state = st;
    B_0019CD48[i].time = gcGlobalVar.time;
}

void setWeaponSpriteStatus(int cur, int next)
{
    int c = cur - 1;

    D_0017B044 = c;
    D_0017B048 = next - 1;
    if (B_0019CD48[c].state != 2)
        setState(c, 1);
    if (D_0017B048 != D_0017B044 && B_0019CD48[D_0017B048].state != 0)
        setState(D_0017B048, 3);
    func_000BC988(2);
}

static const float RO_001803B4; /* defined after its users so gcc loads it instead of folding it */

static inline int *dldTable(int *h)
{
    int off = *h & 0x3FFFF;
    return off != 0 ? *(int **)((char *)h - off) : 0;
}

static inline int dldElem(int *h)
{
    int *t = dldTable(h);
    return t != 0 && t != (int *)DldSysUndefSymbol ? t[4] + ((*(unsigned *)h >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

static inline void setRGBA(unsigned char *o, int r, int g, int b, int a)
{
    o[4] = r;
    o[5] = g;
    o[6] = b;
    o[7] = a;
}

static void func_000BFAE0(WeaponSpriteList *spr)
{
    int idx;
    GaugeWeapon *list;
    int cur;
    int next;
    int prev;
    int i;
    float t;

    void func_000BF880(unsigned char *obj, int idx, int unused, int val, float t)
    {
        float x = B_0019CD48[idx].x;
        float y = B_0019CD48[idx].y;
        float dt = gcGlobalVar.dt * 3.0f;
        float zero = RO_001803B4;
        int c;
        float scale, rot;

        if (B_0019CD48[idx].state == 1) {
            B_0019CD48[idx].scale += dt * 0.5f;
            scale = B_0019CD48[idx].scale;
            B_0019CD48[idx].size += dt * 128.0f;
            c = (int)B_0019CD48[idx].size;
            B_0019CD48[idx].rot += dt;
            rot = B_0019CD48[idx].rot;
            if (1.0f <= rot) {
                B_0019CD48[idx].state = 2;
                playerWeaponChangeIconMax();
                goto done;
            }
        } else if (B_0019CD48[idx].state == 3) {
            B_0019CD48[idx].scale -= dt * 0.5f;
            scale = B_0019CD48[idx].scale;
            B_0019CD48[idx].size -= dt * 128.0f;
            c = (int)B_0019CD48[idx].size;
            B_0019CD48[idx].rot -= dt;
            rot = B_0019CD48[idx].rot;
            if (rot <= zero) {
                B_0019CD48[idx].state = 0;
                goto done;
            }
        } else
            goto done;
        *(float *)(obj + 0x30) = x;
        *(float *)(obj + 0x34) = y;
        *(float *)(obj + 0x40) = scale;
        *(float *)(obj + 0x44) = scale;
        setRGBA(obj, c, c, c, 0x80);
        *(float *)(obj + 8) = rot;
        *(obj + 0x4C) = val;
    done:
        if (B_0019CD48[idx].state == 2) {
            c = 0x80;
            rot = 1.0f;
            scale = 1.0f;
            *(float *)(obj + 0x30) = x;
            *(float *)(obj + 0x34) = y;
            *(float *)(obj + 0x40) = scale;
            *(float *)(obj + 0x44) = scale;
            setRGBA(obj, c, c, c, 0x80);
            *(float *)(obj + 8) = rot;
            *(obj + 0x4C) = val;
        } else if (B_0019CD48[idx].state == 0) {
            scale = 0.5f;
            rot = RO_001803B4;
            c = 0;
            *(float *)(obj + 0x30) = x;
            *(float *)(obj + 0x34) = y;
            *(float *)(obj + 0x40) = scale;
            *(float *)(obj + 0x44) = scale;
            setRGBA(obj, c, c, c, 0x80);
            *(float *)(obj + 8) = rot;
            *(obj + 0x4C) = val;
        }
    }

    cur = D_0017B044 + 1;
    list = (DldSysUndefSymbol != (int)&SH_WeaponListDEFAULT ? &SH_WeaponListDEFAULT : 0)->list;
    for (i = 0; i < spr->n; i++)
        spr->items[i]->u.p = 0;
    spr->items[0]->u.f = 1.0f;
    if ((unsigned)(cur - 1) >= 9)
        return;

    next = cur;
    for (;;) {
        next++;
        if (next >= 10)
            next = 1;
        if (next == cur)
            break;
        if (_omakeSelectFlagChk(list[next].flag))
            break;
    }
    if (next == cur)
        next = -1;

    prev = cur;
    for (;;) {
        prev--;
        if (prev <= 0)
            prev = 9;
        if (prev == cur || prev == next)
            break;
        if (_omakeSelectFlagChk(list[prev].flag))
            break;
    }
    if (prev == cur || prev == next)
        prev = -1;

    for (i = 1; i < 10; i++) {
        int *o = (int *)dldElem(&list[i].h);
        void *p;
        idx = i - 1;
        p = (void *)o[0x14];
        t = gcGlobalVar.time - B_0019CD48[idx].time;
        if (t > 1.0f)
            t = 1.0f;
        if (i == cur)
            func_000BF880((unsigned char *)p, idx, 1, 3, t);
        else if (i == prev)
            func_000BF880((unsigned char *)p, idx, 0, i == D_0017B048 ? 2 : 1, t);
        else if (i == next)
            func_000BF880((unsigned char *)p, idx, 2, i == D_0017B048 ? 2 : 1, t);
        else
            func_000BF880((unsigned char *)p, idx, 3, 1, t);
    }
}

static const float RO_001803B4 = 0.0f;
static const GaugeTable RO_001803B8 = { {
    { 0, 4, 0, spriteDrawSpriteUV2, 1, 1, 0 },
    { 1, 4, 2, spriteDrawSpriteUV2, 1, 1, 0 },
    { 2, 3, 1, spriteDrawSpriteST2, 1, 3, 0 },
    { 3, 3, 3, spriteDrawSpriteUV2, 0, 1, 0 },
    { 4, 3, 4, spriteDrawSpriteUV2, 0, 1, 0 },
    { 5, 4, 0, spriteDrawSpriteUV2, 0, 1, 0 },
    { 6, 4, 2, spriteDrawSpriteUV2, 0, 1, 0 },
    { 7, 3, 1, spriteDrawSpriteST2, 0, 3, 0 },
    { 9, 4, 0, spriteDrawSpriteUV2, 0, 1, 0 },
    { 8, 4, 2, spriteDrawSpriteUV2, 0, 1, 0 },
    { 10, 3, 1, spriteDrawSpriteST2, 0, 3, 0 },
} };
static const GaugeIndices3 RO_001804F0 = { { 7, 2, 10 } };
static const GaugeIndices2 RO_00180500 = { { 4, 3 } };

static void func_000BFD78(GaugeLayout *self, float t)
{
    GaugeTable t_ = RO_001803B8;
    float rate;
    float ox;
    GaugeSprite *spr;
    unsigned int i;
    union { GaugeIndices3 l3; GaugeIndices2 l2; int list[4]; float vf[4]; } u;

    i = 0;
    rate = D_0017B064;
    ox = self->parts[7].tex->w;
    spr = iosMallocAlign(rootPtn, 0x370, 0x10);

    for (; i < 11; i++) {
        GaugePart *p = &self->parts[tbl[i].idx];
        SpriteMenuSetSpriteObjectParam(&spr[tbl[i].idx], p);
        spriteSetFade(&spr[tbl[i].idx], p->fade);
    }
    self->f30 = 0;
    {
        u.l3 = RO_001804F0;
        for (i = 0; i < 3; i++) {
            GaugeSprite *s = &spr[u.list[i]];
            GaugeTexture *o = self->parts[u.list[i]].tex;
            s->a = 0;
            spriteSetTextureCoordinateSTFromUV(s, o->u, o->v, o->w * rate, o->h);
        }
    }
    {
        u.l2 = RO_00180500;
        {
            float len[2] = { D_0017B050.cur, D_0017B050.pos };

            for (i = 0; i < 2; i++) {
                GaugeSprite *s = &spr[u.list[i]];
                GaugeTexture *o = self->parts[u.list[i]].tex;
                spriteSetColor(s, 0x80, 0x80, 0x80, 0x80);
                spriteSetTextureCoordinateUV(s, o->u, o->v, o->w * len[i], o->h);
            }
        }
    }
    if (0.0f <= B_0019CCD0[3].alpha) {
        for (i = 0; i < 11; i++) {
            GaugeSprite *s = &spr[tbl[i].idx];
            GaugeTexture *o = self->parts[tbl[i].idx].tex;

            switch (tbl[i].kind) {
            case 0:
                vv[0] = s->f[12] - o->w * o->sx * 0.5f + ox;
                vv[1] = s->f[13] - o->h * o->sy * 0.5f;
                vv[2] = s->f[12] + o->w * o->sx * 0.5f + ox;
                vv[3] = s->f[13] + o->h * o->sy * 0.5f;
                break;
            case 1:
                vv[0] = s->f[12] - o->w * o->sx * 0.5f;
                vv[1] = s->f[13] - o->h * o->sy * 0.5f;
                vv[2] = s->f[12] + o->w * o->sx * 0.5f + ox;
                vv[3] = s->f[13] + o->h * o->sy * 0.5f;
                break;
            case 2:
                vv[0] = s->f[12] - o->w * o->sx * 0.5f;
                vv[1] = s->f[13] - o->h * o->sy * 0.5f;
                vv[2] = s->f[12] + o->w * o->sx * 0.5f;
                vv[3] = s->f[13] + o->h * o->sy * 0.5f;
                break;
            case 3: {
                float w;
                w = ox + o->w * o->sx;
                vv[0] = s->f[12];
                vv[1] = s->f[13] - o->h * 0.5f * o->sy;
                w -= w * D_0017B050.pos;
                vv[2] = s->f[12] + ox + o->w * o->sx - w;
                vv[3] = s->f[13] + o->h * 0.5f * o->sy;
                break;
            }
            case 4: {
                float w;
                w = ox + o->w * o->sx;
                vv[0] = s->f[12];
                vv[1] = s->f[13] - o->h * 0.5f * o->sy;
                w -= w * D_0017B050.cur;
                vv[2] = s->f[12] + ox + o->w * o->sx - w;
                vv[3] = s->f[13] + o->h * 0.5f * o->sy;
                break;
            }
            }
            vv[1] += (float)((0x1C0 - getDrawScreenHeight()) >> 1);
            vv[3] += (float)((0x1C0 - getDrawScreenHeight()) >> 1);
            s->a = tbl[i].mode;
            s->b = 1;
            (tbl + i)->draw(s, vv, tbl[i].mode, 1.0f, self->alpha * B_0019CCD0[3].alpha);
        }
    }
    iosFree(spr);
    D_0017B050.pos += (D_0017B050.cur - D_0017B050.from) * D_0017B050.speed * t * 30.0f;
    {
        float a = sign(D_0017B050.cur - D_0017B050.pos);
        float d = D_0017B050.cur - D_0017B050.from;
        float b;

        if (d < 0.0f) {
            b = -1.0f;
            __asm__("");
            goto cmp;
        }
        if (!(0.0f < d))
            goto zero;
        b = 1.0f;
    cmp:
        if (a != b)
            goto set;
        return;
    zero:
        if (a == 0.0f)
            return;
    set:
        D_0017B050.speed = 0.0f;
        D_0017B050.pos = D_0017B050.cur;
        D_0017B050.from = D_0017B050.cur;
    }
}

#undef tbl
#undef vv

void bosslifebar_script(GaugeScriptParam *parameters)
{
    GaugeScriptParam local;
    unsigned char *thread;
    GaugeMenu *menu;
    GaugeLayout *layout;
    GaugeGlobals *g;
    int disp;
    int i;

    thread = isysGetThisSubThread();
    menu = GetSpriteMenuClass(thread);
    layout = menu->layout;
    ScrSpriteParamSetup(&local, parameters);
    while (*local.active) {
        if (!(getDemoBarFade() == 1.0f && getFadeValue() == 0.0f) && D_0017AFEC == 0) {
            for (i = 0; i < 4; i++) {
                B_0019CCD0[i].alpha = 0;
                B_0019CCD0[i].state = 0;
                B_0019CCD0[i].rate = 0;
                B_0019CCD0[i].timer = 0;
            }
        }
        disp = 0;
        if (D_0017AFE8 != 0 && 0.0f < D_0017B050.pos) {
            disp = bossStatBootChk() == 1;
        }
        g = &gcGlobalVar;
        SpriteMenuSetDispFlag(thread, 0, disp);
        menu->exec(thread, g->dt, 0, 0, 0);
        D_0017B060 = 0;
        if (bossStatBootChk() == 1 && D_0017AFE8 != 0) {
            func_000BFD78(layout, g->dt);
        }
        scrRun();
    }
}

void setPlayerStatusSwitch(int arg0)
{
    D_0017AFE8 = arg0;
}

void setPlayerStatusDisableFadeCompareSwitch(int arg0)
{
    D_0017AFEC = arg0;
}

void SetPlayerStatusDispSw(int on)
{
    int i;
    if (on != 0) {
        func_000BC988(4);
        return;
    }
    for (i = 0; i < 4; i++) {
        if (B_0019CCD0[i].state != 3) {
            B_0019CCD0[i].state = 3;
            B_0019CCD0[i].rate = -0.05f;
            B_0019CCD0[i].timer = 5.0f;
        }
    }
}

static inline void start_effect(float a, float b)
{
    do {
        func_000BC988(4);
    } while (0);
    B_0019CD10.active = 1;
    B_0019CD10.start = gcGlobalVar.time;
    B_0019CD10.amp = b;
    B_0019CD10.period = a;
}

void startGaugeMaxAddEffect(void)
{
    start_effect(8.0f, 0.5f);
}

void startAttackEffect(float power)
{
    LifebarWave *e = &B_0019CD28;

    e->active = 1;
    e->period = 0.5f;
    e->amp = 0.5f;
    e->start = gcGlobalVar.time;
    e->power = power;
}

void setgrip(float g)
{
    if (g != D_0017B008.cur) {
        if (g < D_0017B008.cur) {
            if (D_0017AFF4 == 0)
                D_0017AFF8 = gcGlobalVar.time;
            D_0017AFF4 = 1;
        } else {
            D_0017AFF4 = 0;
        }
        D_0017B008.prev = D_0017B008.target;
        D_0017B008.cur = g;
        D_0017B008.target = g;
        func_000BC988(0);
    } else {
        D_0017B008.prev = D_0017B008.target;
        D_0017AFF4 = 0;
    }
}

void playerlifebar_effect(int type)
{
    do {
        func_000BC988(4);
    } while (0);
    switch (type) {
    case 0:
        D_0017B040 |= 1;
        break;
    case 1:
        D_0017B040 |= 2;
        break;
    }
}

void player_life_anim(int *o)
{
    unsigned int m = D_0017B040;
    if (m != 0) {
        if (m & 1)
            SpriteMenuSetAnimParam((void *)o[1], 3, 0, 1, 0.0f);
        else if (m & 2)
            SpriteMenuSetAnimParam((void *)o[1], 4, 0, 1, 0.0f);
    }
    if ((((unsigned int *)o[1])[2] >> 27) & 0xF) {
        func_000BC988(4);
        o = 0; /* Keeps the Original call and return sequence. */
    }
}

void spriteselweapon(void *arg)
{
    GaugeScriptParam p;
    void *t = isysGetThisSubThread();
    char *spr = GetSpriteClass(t);

    ScrSpriteParamSetup(&p, arg);
    while (*p.active != 0) {
        func_000BFAE0((WeaponSpriteList *)spr);
        *(float *)(spr + 0x30) = B_0019CCD0[2].alpha;
        if (((getDemoBarFade() == 1.0f && getFadeValue() == 0.0f) || D_0017AFEC != 0) && D_0017AFE8 != 0) {
            *(float *)(spr + 0x18) = -((0x1C0 - getDrawScreenHeight()) >> 1);
            (*(void (**)(void *))(spr + 0x54))(t);
        }
        scrRun();
    }
}

int bosslifebar_display(void)
{
    int var_v1;

    var_v1 = 0;
    if ((D_0017B068 > 0.0f) || (D_0017B050.pos > 0.0f)) {
        var_v1 = 1;
    }
    return var_v1;
}

void bosslifebar_resethp(float max_hp, float hp)
{
    LifeGauge *bar = &D_0017B050;
    float ratio = hp / max_hp;

    bar->speed = 0;
    D_0017B064 = max_hp * 0.01f;
    bar->pos = ratio;
    bar->from = ratio;
    bar->cur = ratio;
}

void bosslifebar_sethp(float hp)
{
    LifeGauge *b = &D_0017B050;
    if (hp == b->cur)
        return;
    if (hp < b->cur)
        D_0017B060 = 1;
    b->from = b->pos;
    b->cur = hp;
    b->speed = 0.1f;
    func_000BC988(3);
}
