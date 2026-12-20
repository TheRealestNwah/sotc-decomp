/* Biquad IIR filter coefficients for the Sg2 PCM auto filter: low-pass,
 * high-pass, peaking and the two shelving designs at 48 kHz, func_0002FA10
 * through IirParam (one Original source file, by the section-relative calls
 * from IirParam). type picks the design: 1 low-pass, 2 high-pass, 3 and 4 the
 * shelves, 5 peaking. */

#include "kernel/iir.h"

extern float sinf(float);
extern float cosf(float);
extern float powf(float, float);
extern double sqrt(double);

static void func_0002FA10(Iir *p)
{
    float w = p->freq / 48000.0f * 2.0f * 3.14159265358979f;
    float alpha;

    alpha = sinf(w) / 6.0f;
    p->b0 = (1.0f - cosf(w)) * 0.5f;
    p->b1 = 1.0f - cosf(w);
    p->b2 = (1.0f - cosf(w)) * 0.5f;
    p->a0 = alpha + 1.0f;
    p->a1 = cosf(w) * -2.0f;
    p->a2 = 1.0f - alpha;
}

static void func_0002FB10(Iir *p)
{
    float w = p->freq / 48000.0f * 2.0f * 3.14159265358979f;
    float alpha;

    alpha = sinf(w) / 6.0f;
    p->b0 = (cosf(w) + 1.0f) * 0.5f;
    p->b1 = -(cosf(w) + 1.0f);
    p->b2 = (cosf(w) + 1.0f) * 0.5f;
    p->a0 = alpha + 1.0f;
    p->a1 = cosf(w) * -2.0f;
    p->a2 = 1.0f - alpha;
}

static void func_0002FC10(Iir *p)
{
    float a = powf(10.0f, p->gain / 40.0f);
    float w = p->freq / 48000.0f * 2.0f * 3.14159265358979f;
    float alpha = sinf(w) / 6.0f;

    p->b0 = 1.0f + alpha * a;
    p->b1 = cosf(w) * -2.0f;
    p->b2 = 1.0f - alpha * a;
    p->a0 = 1.0f + alpha / a;
    p->a1 = cosf(w) * -2.0f;
    p->a2 = 1.0f - alpha / a;
}

static void func_0002FD38(Iir *s)
{
    float A, w, beta;
    A = powf(10.0f, s->gain / 40.0f);
    w = 2.0f * (s->freq / 48000.0f) * 3.1415926f;
    beta = sqrt((A * A + 1.0f) - (A - 1.0f) * (A - 1.0f));
    s->b0 = A * (((A + 1.0f) - (A - 1.0f) * cosf(w)) + beta * sinf(w));
    s->b1 = 2.0f * A * ((A - 1.0f) - (A + 1.0f) * cosf(w));
    s->b2 = A * (((A + 1.0f) - (A - 1.0f) * cosf(w)) - beta * sinf(w));
    s->a0 = ((A + 1.0f) + (A - 1.0f) * cosf(w)) + beta * sinf(w);
    s->a1 = -2.0f * ((A - 1.0f) + (A + 1.0f) * cosf(w));
    s->a2 = ((A + 1.0f) + (A - 1.0f) * cosf(w)) - beta * sinf(w);
}

static void func_0002FF00(Iir *s)
{
    float A, w, beta;
    A = powf(10.0f, s->gain / 40.0f);
    w = 2.0f * (s->freq / 48000.0f) * 3.1415926f;
    beta = sqrt((A * A + 1.0f) - (A - 1.0f) * (A - 1.0f));
    s->b0 = A * (((A + 1.0f) + (A - 1.0f) * cosf(w)) + beta * sinf(w));
    s->b1 = -2.0f * A * ((A - 1.0f) + (A + 1.0f) * cosf(w));
    s->b2 = A * (((A + 1.0f) + (A - 1.0f) * cosf(w)) - beta * sinf(w));
    s->a0 = ((A + 1.0f) - (A - 1.0f) * cosf(w)) + beta * sinf(w);
    s->a1 = 2.0f * ((A - 1.0f) - (A + 1.0f) * cosf(w));
    s->a2 = ((A + 1.0f) - (A - 1.0f) * cosf(w)) - beta * sinf(w);
}

void IirInit(Iir *p)
{
    p->x2 = 0.0f;
    p->x1 = 0.0f;
    p->y2 = 0.0f;
    p->y1 = 0.0f;
    p->freq = 0.0f;
    p->gain = 0.0f;
}

void IirParam(Iir *p, int type, float freq, float gain)
{
    float a0;

    p->freq = freq;
    p->gain = gain;
    p->type = type;
    switch (type) {
    case 5:
        func_0002FC10(p);
        break;
    case 3:
        func_0002FD38(p);
        break;
    case 4:
        func_0002FF00(p);
        break;
    case 1:
        func_0002FA10(p);
        break;
    case 2:
        func_0002FB10(p);
        break;
    }
    a0 = p->a0;
    p->nb0 = p->b0 / a0;
    p->nb1 = p->b1 / a0;
    p->nb2 = p->b2 / a0;
    p->na1 = p->a1 / a0;
    p->na2 = p->a2 / a0;
}
