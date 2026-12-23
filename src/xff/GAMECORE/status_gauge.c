/* The status gauge bar: drawing, its palette and its displayed value. */
#include "vu0.h"

typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;

typedef struct {
    float rect[4]; /* x, y, width, height */
    Vec4 col0;
    Vec4 col1;
    float shakeScale;
    float flashScale;
    float max;
    union { int i; float f; } vert; /* nonzero: vertical; the union keeps initbar's load order */
    float cur;
    float prev;
    float value;
    float shake;
    float speed;
    float flash;
} Bar;

typedef struct {
    char unk0[0x180];
    float dt;
} GcGlobalVar;

typedef struct {
    float f[4];
} __attribute__((aligned(16))) Float4;

extern GcGlobalVar gcGlobalVar;

extern void *memset(void *, int, unsigned int);
extern int texGetCSM1Idx(int);
extern void iosDlPushLayer(int);
extern void iosDlPopLayer(void);
extern void glEnable(int);
extern void glDisable(int);
extern void glBegin(int);
extern void glEnd(void);
extern void glBlendFunc(int, int);
extern void glColor4fv(void *);
extern void glVertex2f(float, float);

static const Float4 RO_0017D520 = { { 0.8f, 0.8f, 0.8f, 0.7f } };

void drawbar(Bar *p, float alpha)
{
    Vec4 c;
    Vec4 c0;
    Vec4 lerp;
    Vec4 frame;
    Vec4 hl;
    float cur;
    float value;
    float bw;
    float bh;
    float prev;
    float now;
    float t;

    *(Float4 *)&frame = RO_0017D520;
    memset(&hl, 0, 0x10);
    value = p->value;
    cur = p->cur;
    hl.f[3] = 0.3f;
    if (value < cur) {
        float n = cur - p->speed * gcGlobalVar.dt * 30.0f;
        p->cur = n;
        if (n <= value) {
            p->cur = value;
            p->prev = value;
            p->speed = 0;
        }
    }
    hl.f[3] *= alpha;
    if (p->vert.i == 0) {
        bw = (value + p->shake) * p->rect[2] / p->max;
        if (bw < 0.0f)
            bw = 0.0f;
        bh = p->rect[3];
    } else {
        bh = (value + p->shake) * p->rect[3] / p->max;
        bw = p->rect[2];
        if (bh < 0.0f)
            bh = 0.0f;
    }
    c.q = p->col1.q;
    c.f[3] *= alpha * 0.7f;
    iosDlPushLayer(0x19);
    prev = p->prev / p->max;
    t = p->value / p->max;
    now = p->cur / p->max;
    vu0_sub4(&lerp, &p->col1, &p->col0);
    vu0_scale4(&lerp, &lerp, t);
    vu0_add4(&lerp, &lerp, &p->col0);
    c0.q = p->col0.q;
    vu0_scale3(&c0, &c0, p->flash);
    vu0_scale3(&lerp, &lerp, p->flash);
    c0.f[3] *= alpha;
    lerp.f[3] *= alpha;
    glEnable(3);
    glBegin(7);
    glBlendFunc(5, 6);
    if (p->vert.i == 0) {
        glColor4fv(&c);
        glVertex2f(p->rect[0] + bw + 0.5f, p->rect[1] + 0.5f);
        glVertex2f(p->rect[0] + p->rect[2] * prev - 0.5f, p->rect[1] + bh - 0.5f);
        glBlendFunc(5, 1);
        glVertex2f(p->rect[0] + bw + 0.5f, p->rect[1] + 0.5f);
        glVertex2f(p->rect[0] + p->rect[2] * now - 0.5f, p->rect[1] + bh - 0.5f);
    } else {
        glColor4fv(&c);
        glVertex2f(p->rect[0] + 0.5f, p->rect[1] + p->rect[3] - p->rect[3] * prev + 0.5f);
        glVertex2f(p->rect[0] + p->rect[2] - 0.5f, p->rect[1] + p->rect[3] - bh - 0.5f);
        glBlendFunc(5, 1);
        glVertex2f(p->rect[0] + 0.5f, p->rect[1] + p->rect[3] - p->rect[3] * now + 0.5f);
        glVertex2f(p->rect[0] + p->rect[2] - 0.5f, p->rect[1] + p->rect[3] - bh - 0.5f);
    }
    glEnd();
    glBegin(5);
    glBlendFunc(5, 6);
    if (p->vert.i == 0) {
        glColor4fv(&c0);
        glVertex2f(p->rect[0] + 0.5f, p->rect[1] + 0.5f);
        glColor4fv(&lerp);
        glVertex2f(p->rect[0] + bw - 0.5f, p->rect[1] + 0.5f);
        glColor4fv(&c0);
        glVertex2f(p->rect[0] + 0.5f, p->rect[1] + bh - 0.5f);
        glColor4fv(&lerp);
        glVertex2f(p->rect[0] + bw - 0.5f, p->rect[1] + bh - 0.5f);
    } else {
        glColor4fv(&lerp);
        glVertex2f(p->rect[0] + 0.5f, p->rect[1] + p->rect[3] - bh + 0.5f);
        glColor4fv(&lerp);
        glVertex2f(p->rect[0] + bw - 0.5f, p->rect[1] + p->rect[3] - bh + 0.5f);
        glColor4fv(&c0);
        glVertex2f(p->rect[0] + 0.5f, p->rect[1] + p->rect[3] - 0.5f);
        glColor4fv(&c0);
        glVertex2f(p->rect[0] + bw - 0.5f, p->rect[1] + p->rect[3] - 0.5f);
    }
    glEnd();
    glBegin(7);
    glColor4fv(&hl);
    glVertex2f(p->rect[0] + bw + 0.5f, p->rect[1] + 0.5f);
    glVertex2f(p->rect[0] + p->rect[2] - 0.5f, p->rect[1] + p->rect[3] - 0.5f);
    glEnd();
    vu0_scale3(&frame, &frame, p->flash);
    c.q = frame.q;
    c.f[3] *= alpha;
    glBegin(2);
    glColor4fv(&c);
    glVertex2f(p->rect[0], p->rect[1]);
    glVertex2f(p->rect[0] + p->rect[2], p->rect[1]);
    glVertex2f(p->rect[0] + p->rect[2], p->rect[1] + p->rect[3]);
    glVertex2f(p->rect[0], p->rect[1] + p->rect[3]);
    glVertex2f(p->rect[0], p->rect[1]);
    glEnd();
    glDisable(3);
    if (0.5f < alpha) {
        glEnable(7);
        glBegin(2);
        glColor4fv(&c);
        if (p->vert.i == 0) {
            glVertex2f(p->rect[0] + bw, p->rect[1] + 0.5f);
            glVertex2f(p->rect[0] + bw, p->rect[1] + p->rect[3] - 0.5f);
        } else {
            glVertex2f(p->rect[0] + 0.5f, p->rect[1] + p->rect[3] - bh + 0.5f);
            glVertex2f(p->rect[0] + bw - 0.5f, p->rect[1] + p->rect[3] - bh - 0.5f);
        }
        glEnd();
        glDisable(7);
    }
    if (1.0f < p->flash)
        p->flash *= 0.98f;
    else
        p->flash = 1.0f;
    iosDlPopLayer();
    if (p->shake != 0.0f)
        p->shake *= -0.8f;
}

/* Build the status palette between entries 0xFC and 0xFD. The alpha byte
 * at entry 0xFF gives the number of interpolation steps. */
void SpriteInitStatusClut(unsigned char *palette)
{
    int end0;
    int end1;
    int end2;
    int end3;
    int start0;
    int start1;
    int start2;
    int start3;
    int destination0;
    int destination1;
    int destination2;
    int destination3;
    int alphaNumerator;
    int entry;
    unsigned char steps;

    entry = 1;
    steps = palette[texGetCSM1Idx(0xFF) * 4 + 3];
    /* Keep the chained initialization: the original evaluates all four indices
     * before storing the channel bytes. */
    palette[texGetCSM1Idx(0) * 4] =
        palette[texGetCSM1Idx(0) * 4 + 1] =
        palette[texGetCSM1Idx(0) * 4 + 2] =
        palette[texGetCSM1Idx(0) * 4 + 3] = 0;
    if (steps != 0) {
        do {
            destination0 = texGetCSM1Idx(entry);
            start0 = texGetCSM1Idx(0xFC);
            end0 = texGetCSM1Idx(0xFD);
            palette[destination0 * 4] = palette[start0 * 4] +
                ((int) ((palette[end0 * 4] - palette[texGetCSM1Idx(0xFC) * 4]) * entry) / (int) steps);
            destination1 = texGetCSM1Idx(entry);
            start1 = texGetCSM1Idx(0xFC);
            end1 = texGetCSM1Idx(0xFD);
            palette[destination1 * 4 + 1] = (palette[start1 * 4 + 1] +
                ((int) ((palette[end1 * 4 + 1] - palette[texGetCSM1Idx(0xFC) * 4 + 1]) * entry) / (int) steps));
            destination2 = texGetCSM1Idx(entry);
            start2 = texGetCSM1Idx(0xFC);
            end2 = texGetCSM1Idx(0xFD);
            palette[destination2 * 4 + 2] = (palette[start2 * 4 + 2] +
                ((int) ((palette[end2 * 4 + 2] - palette[texGetCSM1Idx(0xFC) * 4 + 2]) * entry) / (int) steps));
            destination3 = texGetCSM1Idx(entry);
            start3 = texGetCSM1Idx(0xFC);
            end3 = texGetCSM1Idx(0xFD);
            alphaNumerator = (palette[end3 * 4 + 3] - palette[texGetCSM1Idx(0xFC) * 4 + 3]) * entry;
            entry += 1;
            palette[destination3 * 4 + 3] = (palette[start3 * 4 + 3] + (alphaNumerator / (int) steps));
        } while ((int) steps >= entry);
    }
}

#define C(i) ((unsigned char *)(clut + texGetCSM1Idx(i) * 4))

int SpriteSetStatusClut(char *clut, float *st, int cnt)
{
    float cur;
    float tgt;
    unsigned char n;
    int a;
    int b;
    int i;
    int ret;

    n = C(0xFF)[3];
    ret = cnt + 1;
    cur = st[2];
    tgt = st[0];
    if (tgt < cur) {
        cur -= 0.01f;
        st[2] = cur;
        if (cur <= tgt) {
            st[2] = tgt;
            ret = 0;
            cur = tgt;
        }
    }
    if (cur < tgt) {
        cur += 0.01f;
        st[2] = cur;
        if (tgt <= cur) {
            st[2] = tgt;
            ret = 0;
            cur = tgt;
        }
    }
    a = cur * n + 1.5f;
    b = tgt * n + 1.5f;
    for (i = a; i <= n; i++) {
        C(i)[0] = C(0xFE)[0];
        C(i)[1] = C(0xFE)[1];
        C(i)[2] = C(0xFE)[2];
        C(i)[3] = C(0xFE)[3];
    }
    for (i = b; i < a; i++) {
        C(i)[0] = (C(0xFC)[0] + (C(0xFD)[0] - C(0xFC)[0]) * i / n) >> 1;
        C(i)[1] = (C(0xFC)[1] + (C(0xFD)[1] - C(0xFC)[1]) * i / n) >> 1;
        C(i)[2] = (C(0xFC)[2] + (C(0xFD)[2] - C(0xFC)[2]) * i / n) >> 1;
        C(i)[3] = C(0xFC)[3] + (C(0xFD)[3] - C(0xFC)[3]) * i / n;
    }
    for (i = 1; i < b; i++) {
        C(i)[0] = C(0xFC)[0] + (C(0xFD)[0] - C(0xFC)[0]) * i / n;
        C(i)[1] = C(0xFC)[1] + (C(0xFD)[1] - C(0xFC)[1]) * i / n;
        C(i)[2] = C(0xFC)[2] + (C(0xFD)[2] - C(0xFC)[2]) * i / n;
        C(i)[3] = C(0xFC)[3] + (C(0xFD)[3] - C(0xFC)[3]) * i / n;
    }
    return ret;
}

void initbar(Bar *bar, int vert, float *rect, Vec4 *col0, Vec4 *col1, float value, float shakeScale,
             float flashScale)
{
    bar->rect[0] = rect[0];
    bar->rect[1] = rect[1];
    bar->rect[2] = rect[2];
    bar->rect[3] = rect[3];
    bar->vert.i = vert;
    bar->col0.q = col0->q;
    bar->col1.q = col1->q;

    bar->shakeScale = shakeScale;
    bar->flashScale = flashScale;
    bar->value = bar->prev = bar->cur = bar->max = value;
    bar->flash = 1.0f;
    bar->shake = 0;
}

/* Changes the value; a drop shakes and flashes the bar. */
void setbar(Bar *b, float v)
{
    if (b->value == v)
        return;
    b->value = v;
    b->prev = b->cur;
    if (v < b->cur) {
        if (0.0f < v)
            b->shake = (b->cur - v) / b->max * b->shakeScale;
        b->flash = (b->prev - b->value) / b->max * b->flashScale + 1.0f;
    }
    b->speed = (b->prev - b->value) * 0.03f;
}

int SpriteSetStatus(void *arg0, int arg1)
{
    float temp_f0;
    float temp_f0_2;
    float temp_f1;
    float var_f2;
    int var_v0;

    var_f2 = (*(float *)((char *)(arg0) + 8));
    temp_f1 = (*(float *)((char *)(arg0) + 0));
    var_v0 = arg1 + 1;
    if (temp_f1 < var_f2) {
        temp_f0 = var_f2 - 0.01f;
        var_f2 = temp_f1;
        (*(float *)((char *)(arg0) + 8)) = temp_f0;
        if (temp_f0 <= temp_f1) {
            (*(float *)((char *)(arg0) + 8)) = temp_f1;
            var_v0 = 0;
        } else {
            var_f2 = temp_f0;
        }
    }
    if (var_f2 < temp_f1) {
        temp_f0_2 = var_f2 + 0.01f;
        (*(float *)((char *)(arg0) + 8)) = temp_f0_2;
        if (temp_f1 <= temp_f0_2) {
            (*(float *)((char *)(arg0) + 8)) = temp_f1;
            var_v0 = 0;
        }
    }
    return var_v0;
}
