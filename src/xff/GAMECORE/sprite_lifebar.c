/* GAMECORE sprite menu, weapon sprite and life bar Source group (spritemenudisplaytriggerpad_group ..
 * boss_life_anim), in Original address order. Four functions (drawGripGauge, setWeaponSpriteStatus,
 * SetPlayerStatusDispSw, spriteselweapon) stay in their own files. */

#include "port.h"
#include "gamecore/sprite_lifebar.h"

extern float getPlayerMaxGripRatio(void);
extern void iosDlPushLayer(int);
extern void iosDlPopLayer(void);
extern void *texSearchMopByName(char *);
extern void *texTransRequest(void *, int, int);
extern void gsRegBegin(void);
extern void gsRegEnd(void);
extern char RO_00180240[];
extern char *GetSpriteClass(void *);
extern float B_0019CD40_f __asm__("B_0019CD40"); /* gauge pulse phase */

static void showGauge(int sel);
static void updateGaugeFade(float dt);
static void drawGripGaugeBase(int *in, int *out, float t);
static void drawGripGaugeFill(int *buf);
static void drawGripGaugeMask(int *buf);
static void drawGripGaugeTrail(int *in, int *out);
static void drawGripGaugeWave(char *obj, int *in, int *out);
static void drawGripGaugeFlash(float *o, int *p);
static void drawGripGauge(float dt);
static void updateGripGauge(float dt);
static void drawWeaponSprites(Layout *self, float t);
static void updateWeaponIcons(SprList *spr);
static void drawWeaponSpritesB(Layout *self, float t);

void spritemenudisplaytriggerpad_group(void)
{
    GetSpriteMenuClass(isysGetThisSubThread());
    D_0017AFDC++;
    for (;;)
        scrRun();
}

static void showGauge(int sel)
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

static void updateGaugeFade(float dt)
{
    int aged = 0;
    Slot *s;
    int i;

    if (((padManagerData.buttons & (1 << gcGlobalVar.padA)) || (padManagerData.buttons & (1 << gcGlobalVar.padB))) &&
        !(__gameMode & 1)) {
        showGauge(4);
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
    if (aged == 4) { for (i = 0; i < 4; i++) { B_0019CCD0[i].state = 3; B_0019CCD0[i].rate = -0.05f; } }
}

/* The empty asm clobbering $31 at the start of the inner block tells reorg that $ra is dead there, so the branch over it stays a plain bc1f with the epilogue ld $ra in its delay slot, as in the Original. */
void setrollup(float v)
{
  float prev;
  float lim;
  if ((!(B_0019CD3C > 0.0f)) && (v != D_0017B018[0]))
  {
    D_0017B018[0] = v;
    lim = D_0017AFF0 - 0.001f;
    prev = D_0017B018[2];
    D_0017B018[2] = v;
    D_0017B018[1] = prev;
    if ((prev < lim) && (lim <= v))
    {
      float c1 = 0.6f;
      float c2 = 0.5f;
      ASM_BARRIER("" ::: "$31");
      showGauge(4);
 do { B_0019CD10.flag = 1; B_0019CD10.c = *((float *) (gcGlobalVar_v1 + 0x178)); B_0019CD10.a = c1; } while (0);
      B_0019CD10.b = c2;
    }
  }
}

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

static inline float fadeAlpha(void)
{
    return B_0019CCD0_v2.f4 * D_0017AFFC;
}

#define RGBAQ(r, g, b, a) ({ EE_LONG q_ = (EE_LONG)0x3F800000 << 32; (EE_LONG)(r) | ((EE_LONG)(g) << 8) | ((EE_LONG)(b) << 16) | ((EE_LONG)(a) << 24) | q_; })

#define XYZ(x, y) ((EE_LONG)(x) | ((EE_LONG)(y) << 16) | ((EE_LONG)0xFFFE524F << 32))

static void drawGripGaugeBase(int *in, int *out, float t)
{
    int r = (int)(t * 35.0f);
    int g = (int)(t * 42.0f);
    int b = (int)(t * 50.0f);
    int w = (int)(t * 16.0f);
    int i;

    makeRing(in, D_0017AFF0 * 20.0f, 0.0f);
    makeRing(out, D_0017AFF0 * 20.0f + 2.0f, 0.0f);
    gsReg(0, (EE_LONG)5 | ((EE_LONG)1 << 3) | ((EE_LONG)(fadeAlpha() != 1.0f) << 6) | ((EE_LONG)(fadeAlpha() == 1.0f) << 7));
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

static inline void makeRing_h4(int *p, float radius)
{
    float v[4];
    int i;
    float phase = 0.0f;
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
        iosFTOI4Vector(p, v);
        p[0] += 0x8000;
        p[1] += 0x8000;
        p += 4;
    }
}

static void drawGripGaugeFill(int *buf)
{
    float new_var;
    int i;
    EE_LONG mode;
    float t;
    int *q;
    EE_LONG z, z2;
    int *q2;
    int r, g, bb;

    new_var = 42.0f;
    makeRing_h4(buf, D_0017AFF0 * 20.0f * D_0017B008.f8);
    gsReg(0, 0x4D);
    gsReg(1, ((EE_LONG)(int)(B_0019CCD0_v3.f4 * D_0017B000 * 128.0f) << 0x18) | (((EE_LONG)0x3F800000 << 0x10 | 0xA3) << 0x10 | 0x93B9));
    gsReg(4, ((EE_LONG)((0x8A0 - ((0x1C0 - getDrawScreenHeight()) >> 1)) * 0x10) << 0x10) | ((EE_LONG)0xFFFE524F << 0x20) | 0x8A00);
    t = 1.0f - D_0017B008.f8;
    { register float bv REGPIN("$f7") = B_0019CCD0_v3.f4; register float dv REGPIN("$f8") = D_0017B000;
    { register float gm REGPIN("$f5") = t * 38.0f; register float bm REGPIN("$f6") = t * new_var;
    register float gf REGPIN("$f4"); register float bf REGPIN("$f2"); register float rf REGPIN("$f3");
    rf = t * 46.0f + 139.0f;
    gf = gm + 109.0f; bf = bm + 121.0f;
    r = rf; g = gf; bb = bf; }
    gsReg(1, (EE_LONG)r | ((EE_LONG)g << 8) | ((EE_LONG)bb << 0x10) |
             ((EE_LONG)(int)((t * 0.0f + 128.0f - 0.0f) * (bv * dv)) << 0x18) | ((EE_LONG)0xFE00 << 0x2E)); }
    z = (EE_LONG)0xFFFE524F << 0x20;
    q = buf;
    for (i = 0; i < 0x2C; i++) {
        gsReg(4, (EE_LONG)q[0] | ((EE_LONG)q[1] << 0x10) | z);
        q += 4;
    }
    gsReg(4, (EE_LONG)buf[0] | ((EE_LONG)buf[1] << 0x10) | ((EE_LONG)0xFFFE524F << 0x20));
    mode = B_0019CCD0_v3.f4 * D_0017B000 != 1.0f ? 0x4A : 0xA;
    if (B_0019CCD0_v3.f4 * D_0017B000 == 1.0f)
        mode |= 0x80;
    z2 = (EE_LONG)0xFFFE524F << 0x20;
    gsReg(0, mode);
    q2 = buf;
    for (i = 0; i < 0x2C; i++) {
        gsReg(4, (EE_LONG)q2[0] | ((EE_LONG)q2[1] << 0x10) | z2);
        q2 += 4;
    }
    gsReg(4, (EE_LONG)buf[0] | ((EE_LONG)buf[1] << 0x10) | ((EE_LONG)0xFFFE524F << 0x20));
}

static void drawGripGaugeMask(int *buf)
{
    int i;

    makeRing(buf, D_0017AFF0 * 20.0f, D_0017B010 * 4.0f * 3.1415927f);
    gsReg(0, (EE_LONG)2 | ((EE_LONG)(fadeAlpha() != 1.0f) << 6) | ((EE_LONG)(fadeAlpha() == 1.0f) << 7));
    gsReg(1, ((EE_LONG)(int)(fadeAlpha() * 128.0f) << 0x18) | (((EE_LONG)0x3F800000 << 0x10 | 0xFF) << 0x10 | 0xFFFF));
    for (i = 0; i < 0x2C; i++)
        gsReg((i & 1) ? 0xC : 4, (EE_LONG)buf[i * 4] | ((EE_LONG)buf[i * 4 + 1] << 0x10) | ((EE_LONG)0xFFFE524F << 0x20));
    gsReg(4, (EE_LONG)buf[0] | ((EE_LONG)buf[1] << 0x10) | ((EE_LONG)0xFFFE524F << 0x20));
}

static void drawGripGaugeTrail(int *in, int *out)
{
    int i;
    EE_LONG z;
    float zero = 0.0f;

    if (D_0017B018_v7.f8 > zero) {
        if (D_0017B02C != 0) {
            D_0017B02C = 0;
            D_0017B028 = 0;
        }
        for (i = 15; i > 0; i--) {
            B_0019CC50[i].r = B_0019CC50[i - 1].r;
            B_0019CC50[i].a = B_0019CC50[i - 1].a - 0.0625f;
        }
        B_0019CC50[0].r = D_0017B018_v7.f8;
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
        gsReg(0x42, ((EE_LONG)0x80 << 0x20) | 0x48);
        gsReg(0, 0x4C);
        z = (EE_LONG)0xFFFE524F << 0x20;
        for (i = 0; i < 0x2C; i++) {
            gsReg(1, 0x3F80000000FFFFFFLL);
            gsReg(4, (EE_LONG)out[i * 4] | ((EE_LONG)out[i * 4 + 1] << 0x10) | z);
            gsReg(1, ((EE_LONG)(int)(B_0019CCD0_v3.f4 * D_0017B004 * 64.0f * B_0019CC50[0].a) << 0x18) | 0x3F80000000FFFFFFLL);
            gsReg(4, (EE_LONG)in[i * 4] | ((EE_LONG)in[i * 4 + 1] << 0x10) | z);
        }
        gsReg(1, 0x3F80000000FFFFFFLL);
        gsReg(4, (EE_LONG)out[0] | ((EE_LONG)out[1] << 0x10) | ((EE_LONG)0xFFFE524F << 0x20));
        gsReg(1, ((EE_LONG)(int)(B_0019CCD0_v3.f4 * D_0017B004 * 64.0f * B_0019CC50[0].a) << 0x18) | 0x3F80000000FFFFFFLL);
        gsReg(4, (EE_LONG)in[0] | ((EE_LONG)in[1] << 0x10) | ((EE_LONG)0xFFFE524F << 0x20));
    }
}

static inline void makeRing_h8(int *p, float radius, float phase)
{
    float v[4];
    int i;
    float k = 0.022727272f;

    for (i = 0; i < 0x2C; i++) {
        float a = 2.0f * (float)i * 3.1415926f * k + phase;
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

static void drawGripGaugeWave(char *obj, int *in, int *out)
{
    UV uv = RO_00180230;
    int i;
    int alpha;
    EE_LONG z;

    alpha = (int)(*(float *)(obj + 0x14) * 128.0f * (B_0019CCD4 * D_0017AFFC));
    makeRing_h8(in, D_0017AFF0 * 20.0f, 0.0f);
    makeRing_h8(out, D_0017AFF0 * 20.0f + 8.0f, 0.0f);
    gsReg(0x42, ((EE_LONG)0x80 << 0x20) | 0x44);
    gsReg(0, 0x54);
    z = (EE_LONG)0xFFFE524F << 0x20;
    gsReg(1, ((EE_LONG)alpha << 0x18) | 0x3F80000000808080LL);
    for (i = 0; i < 0x2C; i++) {
        gsReg(2, (EE_LONG)uv.u0 | ((EE_LONG)uv.v0 << 0x20));
        gsReg(4, (EE_LONG)in[i * 4] | ((EE_LONG)in[i * 4 + 1] << 0x10) | z);
        gsReg(2, (EE_LONG)uv.u1 | ((EE_LONG)uv.v1 << 0x20));
        gsReg(4, (EE_LONG)out[i * 4] | ((EE_LONG)out[i * 4 + 1] << 0x10) | z);
    }
    gsReg(2, (EE_LONG)uv.u0 | ((EE_LONG)uv.v0 << 0x20));
    gsReg(4, (EE_LONG)in[0] | ((EE_LONG)in[1] << 0x10) | ((EE_LONG)0xFFFE524F << 0x20));
    gsReg(2, (EE_LONG)uv.u1 | ((EE_LONG)uv.v1 << 0x20));
    gsReg(4, (EE_LONG)out[0] | ((EE_LONG)out[1] << 0x10) | ((EE_LONG)0xFFFE524F << 0x20));
}

static inline void makeRing_h10(int *p, float radius, float phase)
{
    float v[4];
    int i;
    float k = 0.022727272f;

    for (i = 0; i < 0x2C; i++) {
        float a = 2.0f * (float)i * 3.1415926f * k + phase;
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

static void drawGripGaugeFlash(float *o, int *p)
{
    float alpha = B_0019CCD0_v3.f4 * D_0017AFFC;
    int inner = (int)(o[5] * 0.0f * alpha);
    int outer = (int)(o[5] * 128.0f * alpha);
    EE_LONG c;
    int i;

    makeRing_h10(p, D_0017AFF0 * 20.0f * o[3], 0.0f);
    gsReg(0x42, ((EE_LONG)0x80 << 0x20) | 0x48);
    gsReg(0, 0x4D);
    c = 0x3F80000000FFFFFFLL;
    gsReg(1, ((EE_LONG)outer << 0x18) | c);
    gsReg(4, ((EE_LONG)((0x8A0 - ((0x1C0 - getDrawScreenHeight()) >> 1)) << 4) << 0x10) | ((EE_LONG)0xFFFE524F << 0x20) | 0x8A00);
    gsReg(1, ((EE_LONG)inner << 0x18) | c);
    for (i = 0; i < 0x2C; i++) {
        gsReg(4, (EE_LONG)p[i * 4] | ((EE_LONG)p[i * 4 + 1] << 0x10) | ((EE_LONG)0xFFFE524F << 0x20));
    }
    gsReg(4, (EE_LONG)p[0] | ((EE_LONG)p[1] << 0x10) | ((EE_LONG)0xFFFE524F << 0x20));
}

static inline float lifebarWaveCalc(LifebarWave *w)
{
    float out = 0.0f;
    float t;

    if (w->active != 0) {
        t = *(float *)(gcGlobalVar_v12 + 0x178) - w->start;
        if (w->period <= t) {
            w->active = 0;
        } else {
            showGauge(4);
            {
                float a = t * 3.14159265f;

                ASM_BARRIER_VOLATILE("" ::: "memory");
                out = w->amp * iosGetSinf(a / w->period);
            }
        }
    }
    return out;
}

/* Grip gauge: updates the grip and stamina fade levels from the max grip ratio, pulses the
   gauge while stamina is low, and draws the gauge and the active roll-ups. */
static void drawGripGauge(float dt)
{
    int buf[0xB0];
    int buf2[0xB0];
    float g;
    float t;
    float x;
    register float s REGPIN("$f20"); /* the Original keeps the gauge scale in $f20 */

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
    t = D_0017B008.f8 * D_0017AFF0;
    if (7.0f <= t) {
        D_0017B000 = 0.0f;
    } else if (t <= 1.0f) {
        D_0017B000 = 1.0f;
    } else {
        D_0017B000 = -(t - 1.0f) / 6.0f + 1.0f;
    }
    x = (0.5f - D_0017B008.f8) * 2.0f;
    if (x <= 0.0f) {
        s = 1.0f;
    } else {
        s = 1.0f;
        x = dt * 3.1415926f * 30.0f / ((1.0f - x) * 10.0f + x * 3.0f);
        B_0019CD40_f += x;
        s += (iosGetSinf(B_0019CD40_f) + s) * 0.5f * 1.5f;
    }
    iosDlPushLayer(0x19);
    texTransRequest(texSearchMopByName(RO_00180240), 0, 0);
    gsRegBegin();
    gsReg(0x47, 0x31001);
    gsReg(0x42, (0x80LL << 32) | 0x44);
    drawGripGaugeBase(buf, buf2, s);
    drawGripGaugeFill(buf);
    drawGripGaugeTrail(buf, buf2);
    drawGripGaugeMask(buf);
    gsRegEnd();
    if (0.0f < B_0019CD10_v11.out || 0.0f < B_0019CD28.out) {
        gsRegBegin();
        gsReg(8, 0);
        if (0.0f < B_0019CD10_v11.out) {
            drawGripGaugeWave((char *)&B_0019CD10_v11, buf, buf2);
        }
        if (0.0f < B_0019CD28.out) {
            drawGripGaugeFlash((float *)&B_0019CD28, buf);
        }
        gsRegEnd();
    }
    iosDlPopLayer();
}

static void updateGripGauge(float dt)
{
    B_0019CD10_v11.out = lifebarWaveCalc(&B_0019CD10_v11);
    B_0019CD28.out = lifebarWaveCalc(&B_0019CD28);
    drawGripGauge(dt);
}

void playerlifebar_sethp(float hp)
{
    if (hp == D_0017B030.cur)
        return;
    D_0017B030.prev = D_0017B030.target;
    if (hp < D_0017B030.cur) {
        showGauge(4);
        D_0017B030.cur = hp;
        D_0017B040 |= 1;
    } else {
        D_0017B030.cur = hp;
        D_0017B030.target = hp;
    }
    D_0017B030.speed = 0.1f;
    showGauge(1);
}

void playerlifebar_script(SpriteParam *parameters)
{
    SpriteParam local;
    unsigned char *thread;
    SpriteMenu *menu;
    void *layout;
    GcGlobal_t13 *g;
    int i;

    thread = isysGetThisSubThread();
    menu = GetSpriteMenuClass(thread);
    layout = menu->layout;
    ScrSpriteParamSetup(&local, parameters);
    D_0017B030.target = 1.0f;
    D_0017B030.prev = 1.0f;
    D_0017B030.cur = 1.0f;
    D_0017B030.speed = 0.0f;
    B_0019CD10_v18 = 0;
    B_0019CD28_v17 = 0;
    B_0019CD40 = 0;
    B_0019CD44 = 0;
    while (*local.active) {
        if (!(getDemoBarFade() == 1.0f && getFadeValue() == 0.0f) && D_0017AFEC == 0) {
            for (i = 0; i < 4; i++) {
                B_0019CCD0_v16[i].b = 0;
                B_0019CCD0_v16[i].state = 0;
                B_0019CCD0_v16[i].c = 0;
                B_0019CCD0_v16[i].a = 0;
            }
        }
        g = &gcGlobalVar_v37;
        SpriteMenuSetDispFlag(thread, 0, D_0017AFE8);
        updateGaugeFade(g->dt);
        menu->exec(thread, g->dt, 1, 0, 0);
        D_0017B040 = 0;
        if (D_0017AFE8 != 0) {
            drawWeaponSprites(layout, g->dt);
            updateGripGauge(g->dt);
        }
        scrRun();
    }
}

void initWeaponSpriteStatus(void)
{
    int i;

    for (i = 0; i < 9; i++) {
        WeaponSprite *s = &B_0019CD48[i];

        s->active = 0;
        s->x = s->y = 0.0f;
        s->scale = 0.5f;
        s->size = 64.0f;
        s->rot = 0.0f;
        s->visible = 1;
        s->alpha = 0.0f;
    }
    D_0017B044 = -1;
    D_0017B048 = -1;
}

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

static const Tbl RO_00180250 = { {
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

static const L3 RO_00180388 = { { 7, 0, 10 } };

static const L2 RO_00180398 = { { 3, 4 } };

static void drawWeaponSprites(Layout *self, float t)
{
    Tbl t_ = RO_00180250;
    float ox;
    Spr *spr;
    unsigned int i;
    union { L3 l3; L2 l2; int list[4]; float vf[4]; } u;
    float ext;
    float rate;
    float pulse;
    float k;
    int base;

    i = 0;
    ox = self->parts[7].tex->w;
    spr = iosMallocAlign(rootPtn, 0x370, 0x10);

    for (; i < 11; i++) {
        Parts *p = &self->parts[tbl[i].idx];
        SpriteMenuSetSpriteObjectParam(&spr[tbl[i].idx], p);
        spriteSetFade(&spr[tbl[i].idx], p->fade);
    }
    rate = getPlayerMaxHp() / 100.0f;
    ext = (float)(int)(ox * (rate - 1.0f));
    base = (int)tbl;
    k = (0.5f - D_0017B030_v19.pos) + (0.5f - D_0017B030_v19.pos);
    rate = (ext + ox) / ox;
    if (k <= 0.0f) {
        pulse = 1.0f;
    } else {
        k = t * 3.1415927f * 30.0f / ((1.0f - k) * 10.0f + k * 3.0f);
        B_0019CD44_v20 += k;
        pulse = (iosGetSinf(B_0019CD44_v20) + 1.0f) * 0.5f * 5.0f + 1.0f;
    }
    self->f30 = 0;
    {
        u.l3 = RO_00180388;
        for (i = 0; i < 3; i++) {
            Spr *s = &spr[u.list[i]];
            Tex *o = self->parts[u.list[i]].tex;
            s->a = 0;
            s->b = 2;
            spriteSetTextureCoordinateSTFromUV(s, o->u, o->v, o->w * rate, o->h);
        }
    }
    {
        u.l2 = RO_00180398;
        {
            float len[2] = { D_0017B030_v19.pos, D_0017B030_v19.cur };

            for (i = 0; i < 2; i++) {
                Spr *s = &spr[u.list[i]];
                Tex *o = self->parts[u.list[i]].tex;
                float d = o->w * (1.0f - len[i]);
                spriteSetTextureCoordinateUV(s, o->u + d, o->v, o->w - d, o->h);
            }
        }
    }
    for (i = 0; i < 11; i++) {
        Spr *s = &spr[tbl[i].idx];
        Tex *o = self->parts[tbl[i].idx].tex;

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
            w -= w * D_0017B030_v19.pos;
            vv[0] = s->f[12] - ext + w;
            vv[1] = s->f[13] - o->h * 0.5f * o->sy;
            vv[2] = s->f[12] + o->w * o->sx;
            vv[3] = s->f[13] + o->h * 0.5f * o->sy;
            break;
        }
        case 4: {
            float w;
            w = ext + o->w * o->sx;
            w -= w * D_0017B030_v19.cur;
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
            Ent *e = (Ent *)((int)(i * 28) + base);
            float p;

            s->a = tbl[i].mode;
            s->b = 1;
            p = tbl[i].f18 != 0 ? pulse : 1.0f;
            e->draw(s, vv, tbl[i].mode, p, self->alpha * B_0019CCD0_v21.f14);
        }
    }
    iosFree(spr);
    D_0017B030_v19.pos += (D_0017B030_v19.cur - D_0017B030_v19.from) * D_0017B030_v19.speed * t * 30.0f;
    {
        float a = sign(D_0017B030_v19.cur - D_0017B030_v19.pos);
        float d = D_0017B030_v19.cur - D_0017B030_v19.from;
        float b;

        if (d < 0.0f) {
            b = -1.0f;
            ASM_BARRIER("");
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
        D_0017B030_v19.speed = 0.0f;
        D_0017B030_v19.pos = D_0017B030_v19.cur;
        D_0017B030_v19.from = D_0017B030_v19.cur;
    }
}

static const float RO_001803B4; /* defined after its users so gcc loads it instead of folding it */

#define GC_TIME (((struct { char pad[0x178]; float f; } *)gcGlobalVar_v1)->f)

static inline void setWeaponState(int i, int state)
{
    B_0019CD48[i].active = state;
    B_0019CD48[i].alpha = GC_TIME;
}

void setWeaponSpriteStatus(int cur, int next)
{
    int c = cur - 1;

    D_0017B044 = c;
    D_0017B048 = next - 1;
    if (B_0019CD48[c].active != 2)
        setWeaponState(c, 1);
    if (D_0017B048 != D_0017B044 && B_0019CD48[D_0017B048].active != 0)
        setWeaponState(D_0017B048, 3);
    showGauge(2);
}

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

static void updateWeaponIcons(SprList *spr)
{
    int idx;
    Weapon *list;
    int cur;
    int next;
    int prev;
    int i;
    float t;

    void func_000BF880(unsigned char *obj, int idx, int unused, int val, float t)
    {
        float x = B_0019CD48[idx].x;
        float y = B_0019CD48[idx].y;
        float dt = *(float *)(gcGlobalVar_v1 + 0x180) * 3.0f;
        float zero = RO_001803B4;
        int c;
        float scale, rot;

        if (B_0019CD48[idx].active == 1) {
            B_0019CD48[idx].scale += dt * 0.5f;
            scale = B_0019CD48[idx].scale;
            B_0019CD48[idx].size += dt * 128.0f;
            c = (int)B_0019CD48[idx].size;
            B_0019CD48[idx].rot += dt;
            rot = B_0019CD48[idx].rot;
            if (1.0f <= rot) {
                B_0019CD48[idx].active = 2;
                playerWeaponChangeIconMax(c);
                goto done;
            }
        } else if (B_0019CD48[idx].active == 3) {
            B_0019CD48[idx].scale -= dt * 0.5f;
            scale = B_0019CD48[idx].scale;
            B_0019CD48[idx].size -= dt * 128.0f;
            c = (int)B_0019CD48[idx].size;
            B_0019CD48[idx].rot -= dt;
            rot = B_0019CD48[idx].rot;
            if (rot <= zero) {
                B_0019CD48[idx].active = 0;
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
        if (B_0019CD48[idx].active == 2) {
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
        } else if (B_0019CD48[idx].active == 0) {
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
        t = GC_TIME - B_0019CD48[idx].alpha;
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

static const Tbl RO_001803B8 = { {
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

static const L3 RO_001804F0 = { { 7, 2, 10 } };

static const L2 RO_00180500 = { { 4, 3 } };

static void drawWeaponSpritesB(Layout *self, float t)
{
    Tbl t_ = RO_001803B8;
    float rate;
    float ox;
    Spr *spr;
    unsigned int i;
    union { L3 l3; L2 l2; int list[4]; float vf[4]; } u;

    i = 0;
    rate = D_0017B064;
    ox = self->parts[7].tex->w;
    spr = iosMallocAlign(rootPtn, 0x370, 0x10);

    for (; i < 11; i++) {
        Parts *p = &self->parts[tbl[i].idx];
        SpriteMenuSetSpriteObjectParam(&spr[tbl[i].idx], p);
        spriteSetFade(&spr[tbl[i].idx], p->fade);
    }
    self->f30 = 0;
    {
        u.l3 = RO_001804F0;
        for (i = 0; i < 3; i++) {
            Spr *s = &spr[u.list[i]];
            Tex *o = self->parts[u.list[i]].tex;
            s->a = 0;
            spriteSetTextureCoordinateSTFromUV(s, o->u, o->v, o->w * rate, o->h);
        }
    }
    {
        u.l2 = RO_00180500;
        {
            float len[2] = { D_0017B050.cur, D_0017B050.pos };

            for (i = 0; i < 2; i++) {
                Spr *s = &spr[u.list[i]];
                Tex *o = self->parts[u.list[i]].tex;
                spriteSetColor(s, 0x80, 0x80, 0x80, 0x80);
                spriteSetTextureCoordinateUV(s, o->u, o->v, o->w * len[i], o->h);
            }
        }
    }
    if (0.0f <= B_0019CCD0_v21.f34) {
        for (i = 0; i < 11; i++) {
            Spr *s = &spr[tbl[i].idx];
            Tex *o = self->parts[tbl[i].idx].tex;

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
            (tbl + i)->draw(s, vv, tbl[i].mode, 1.0f, self->alpha * B_0019CCD0_v21.f34);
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
            ASM_BARRIER("");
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

#undef GC_TIME

void bosslifebar_script(SpriteParam *parameters)
{
    SpriteParam local;
    unsigned char *thread;
    SpriteMenu *menu;
    void *layout;
    GcGlobal_t23 *g;
    int disp;
    int i;

    thread = isysGetThisSubThread();
    menu = GetSpriteMenuClass(thread);
    layout = menu->layout;
    ScrSpriteParamSetup(&local, parameters);
    while (*local.active) {
        if (!(getDemoBarFade() == 1.0f && getFadeValue() == 0.0f) && D_0017AFEC == 0) {
            for (i = 0; i < 4; i++) {
                B_0019CCD0_v16[i].b = 0;
                B_0019CCD0_v16[i].state = 0;
                B_0019CCD0_v16[i].c = 0;
                B_0019CCD0_v16[i].a = 0;
            }
        }
        disp = 0;
        if (D_0017AFE8 != 0 && 0.0f < D_0017B050_v27.hp_target) {
            disp = bossStatBootChk() == 1;
        }
        g = &gcGlobalVar_v38;
        SpriteMenuSetDispFlag(thread, 0, disp);
        menu->exec(thread, g->dt, 0, 0, 0);
        D_0017B060 = 0;
        if (bossStatBootChk() == 1 && D_0017AFE8 != 0) {
            drawWeaponSpritesB(layout, g->dt);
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

static inline void start_effect(float a, float b)
{
    do { showGauge(4); } while (0);
    B_0019CD10_v29.mode = 1;
    B_0019CD10_v29.time = *(float *)(gcGlobalVar_v1 + 0x178);
    B_0019CD10_v29.b = b;
    B_0019CD10_v29.a = a;
}

void SetPlayerStatusDispSw(int on)
{
    int i;

    if (on != 0) {
        showGauge(4);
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

void startGaugeMaxAddEffect(void) { start_effect(8.0f, 0.5f); }

void startAttackEffect(float power)
{
    AttackEffect *e = &B_0019CD28_v30;

    e->active = 1;
    e->scale_x = 0.5f;
    e->scale_y = 0.5f;
    e->time = *(float *)(gcGlobalVar_v12 + 0x178);
    e->power = power;
}

void setgrip(float g)
{
    if (g != D_0017B008_v33.cur) {
        if (g < D_0017B008_v33.cur) {
            if (D_0017AFF4 == 0)
                D_0017AFF8 = *(float *)(gcGlobalVar_v1 + 0x178);
            D_0017AFF4 = 1;
        } else {
            D_0017AFF4 = 0;
        }
        D_0017B008_v33.prev = D_0017B008_v33.target;
        D_0017B008_v33.cur = g;
        D_0017B008_v33.target = g;
        showGauge(0);
    } else {
        D_0017B008_v33.prev = D_0017B008_v33.target;
        D_0017AFF4 = 0;
    }
}

void playerlifebar_effect(int type)
{
    do {
        showGauge(4);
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
    unsigned int m = D_0017B040_v34;
    if (m != 0) {
        if (m & 1)
            SpriteMenuSetAnimParam(o[1], 3, 0, 1, 0.0f);
        else if (m & 2)
            SpriteMenuSetAnimParam(o[1], 4, 0, 1, 0.0f);
    }
    if ((((unsigned int *)o[1])[2] >> 27) & 0xF) {
        showGauge(4);
        o = 0;
    }
}

void spriteselweapon(void *arg)
{
    SpriteParam p;
    void *t = isysGetThisSubThread();
    char *spr = GetSpriteClass(t);

    ScrSpriteParamSetup(&p, arg);
    while (*p.active != 0) {
        updateWeaponIcons((SprList *)spr);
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
    if ((D_0017B068 > 0.0f) || (D_0017B058 > 0.0f)) {
        var_v1 = 1;
    }
    return var_v1;
}

void bosslifebar_resethp(float max_hp, float hp)
{
    BossLifeBar *bar = &D_0017B050_v27;
    float ratio = hp / max_hp;

    bar->timer = 0;
    D_0017B064 = max_hp * 0.01f;
    bar->hp_target = ratio;
    bar->hp_shown = ratio;
    bar->hp = ratio;
}

void bosslifebar_sethp(float hp)
{
    Bar *b = &D_0017B050_v36;
    if (hp == b->cur)
        return;
    if (hp < b->cur)
        D_0017B060 = 1;
    b->prev = b->last;
    b->cur = hp;
    b->step = 0.1f;
    showGauge(3);
}

/* Boss life bar animation. */
void boss_life_anim(int *p)
{
    if (D_0017B060 != 0)
        SpriteMenuSetAnimParam(p[1], 3, 0, 1, 0.0f);
}
