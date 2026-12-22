/* Draws a half-arc pillar (or a wedge when in is 0) from angle 0 to ang: top and bottom faces in one colour, then the walls in the other. Each loop has its own t: with one shared variable gcc compares t instead of from at the loop entries. */
typedef float Vec4[4] __attribute__((aligned(16)));

extern void *memset(void *, int, unsigned int);
extern void iosGetSinCosf(float *, float);
extern void iosDlPushLayer(int);
extern void iosDlPopLayer(void);
extern void glBegin(int);
extern void glEnd(void);
extern void glBlendFunc(int, int);
extern void glColor4fv(const float *);
extern void glVertex3f(float, float, float);
extern void glVertex3fv(const float *);

#define FAN(v, r, y) v[0] = sc[1] * (r); v[1] = (y); v[2] = sc[0] * (r); glVertex3fv(v)
#define WALL(v, r) v[0] = sc[1] * (r); v[2] = sc[0] * (r); glVertex3f(v[0], h, v[2]); glVertex3f(v[0], -h, v[2])

void disphalfarcpillar(float ang, float out, float in, float h, float *line, float *side)
{
    Vec4 a;
    Vec4 b;
    float sc[2];
    float from = ang <= 0.0f ? ang : 0.0f;
    float to = 0.0f <= ang ? ang : 0.0f;

    memset(a, 0, 0x10);
    a[3] = 1.0f;
    memset(b, 0, 0x10);
    b[3] = 1.0f;
    iosGetSinCosf(sc, ang);
    iosDlPushLayer(0x17);
    glBegin(8);
    glBlendFunc(5, 6);
    glEnd();
    glColor4fv(side);
    if (in == 0.0f) {
        glBegin(6);
        glVertex3f(0.0f, h, 0.0f);
        {
            float t;

            for (t = from; t < to; t += 0.31415924f) {
                iosGetSinCosf(sc, t);
                FAN(b, out, h);
            }
        }
        iosGetSinCosf(sc, to);
        FAN(b, out, h);
        glEnd();
        glBegin(6);
        glVertex3f(0.0f, -h, 0.0f);
        {
            float t;

            for (t = from; t < to; t += 0.31415924f) {
                iosGetSinCosf(sc, t);
                FAN(b, out, -h);
            }
        }
        iosGetSinCosf(sc, to);
        FAN(b, out, -h);
        glEnd();
    } else {
        glBegin(5);
        {
            float t;

            for (t = from; t < to; t += 0.31415924f) {
                iosGetSinCosf(sc, t);
                FAN(a, in, h);
                FAN(b, out, h);
            }
        }
        iosGetSinCosf(sc, to);
        FAN(a, in, h);
        FAN(b, out, h);
        glEnd();
        glBegin(5);
        {
            float t;

            for (t = from; t < to; t += 0.31415924f) {
                iosGetSinCosf(sc, t);
                FAN(a, in, -h);
                FAN(b, out, -h);
            }
        }
        iosGetSinCosf(sc, to);
        FAN(a, in, -h);
        FAN(b, out, -h);
        glEnd();
    }
    glColor4fv(line);
    glBegin(5);
    if (ang < 0.0f ? ang > -3.1415927f : ang < 3.1415927f) {
        a[0] = sc[1] * in;
        a[2] = sc[0] * in;
        b[0] = sc[1] * out;
        b[2] = sc[0] * out;
        glVertex3f(a[0], h, a[2]);
        glVertex3f(b[0], h, b[2]);
        glVertex3f(a[0], -h, a[2]);
        glVertex3f(b[0], -h, b[2]);
    }
    glEnd();
    glBegin(5);
    {
        float t;

        for (t = from; t < to; t += 0.31415924f) {
            iosGetSinCosf(sc, t);
            WALL(b, out);
        }
    }
    iosGetSinCosf(sc, to);
    WALL(b, out);
    glEnd();
    if (in > 0.0f) {
        glBegin(5);
        {
            float t;

            for (t = from; t < to; t += 0.31415924f) {
                iosGetSinCosf(sc, t);
                WALL(a, in);
            }
        }
        iosGetSinCosf(sc, to);
        WALL(a, in);
        glEnd();
    }
    iosDlPopLayer();
}
