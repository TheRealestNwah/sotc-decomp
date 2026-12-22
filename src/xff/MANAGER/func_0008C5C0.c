/* Draws an arc band: two line strips at heights y and -y over [-range, range], then the vertical lines between them. The second strip has its loop written out because the Original sets its vector's address before glBegin. Needs -fno-strict-aliasing. */
typedef int s128 __attribute__((mode(TI)));
typedef union { float f[4]; s128 q; } Vec4;

extern void glBegin(int);
extern void glEnd(void);
extern void glVertex3f(float, float, float);
extern void iosGetSinCosf(Vec4 *, float);

static inline void sincosTo(Vec4 *v, float a)
{
    iosGetSinCosf(v, a);
}

static inline void vscale(void *v, void *a, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%2)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v), "r"(s), "r"(a) : "memory");
}

/* One vertex of a circle of radius r about Y, at height y. */
static inline void vtx(float ang, float r, float y)
{
    Vec4 v;

    iosGetSinCosf(&v, ang);
    vscale(&v, &v, r);
    glVertex3f(v.f[1], y, v.f[0]);
}

static void func_0008C5C0(int n, float range, float r, float step, float y)
{
    float t1, t3;
    float dt;
    float lo;

    glBegin(2);
    for (t1 = -range; t1 < range; t1 += step)
        vtx(t1, r, y);
    vtx(range, r, y);
    glEnd();
    lo = -y;
    {
        Vec4 v;
        Vec4 *p = &v;

        glBegin(2);
        for (t1 = -range; t1 < range; t1 += step) {
            sincosTo(&v, t1);
            vscale(p, p, r);
            glVertex3f(v.f[1], lo, v.f[0]);
        }
    }
    vtx(range, r, lo);
    glEnd();
    dt = 3.1415926f / (float)n;
    glBegin(1);
    for (t3 = 0.0f; t3 < range; t3 += dt) {
        vtx(t3, r, y);
        vtx(t3, r, lo);
    }
    vtx(range, r, y);
    vtx(range, r, lo);
    for (t3 = 0.00001f; t3 < range; t3 += dt) {
        vtx(-t3, r, y);
        vtx(-t3, r, lo);
    }
    vtx(-range, r, y);
    vtx(-range, r, lo);
    glEnd();
}
