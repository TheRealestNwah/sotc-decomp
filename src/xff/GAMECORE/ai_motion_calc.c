/* AI math: velocity update, a random offset in a sphere and a circle intersection in the XZ plane. */
#include "vu0_ext.h"
#include "common.h"
#define MAX(a, b) ((b) < (a) ? (a) : (b))
#define MIN(a, b) ((b) < (a) ? (b) : (a))

typedef struct {
    char pad0[0x190];
    float speed;
} GlobalVar;

typedef union { s128 q; float f[4]; } Vec4;

extern float iosGetRandom(void);
extern float iosGetTableCos(short);
extern float iosGetTableSin(short);
extern void GetDifferencialQuaternionWithNoRegularize(Vec4 *, Vec4 *, Vec4 *, Vec4 *);
extern GlobalVar gcGlobalVar;
extern Vec4 XUnitVector, YUnitVector;

static inline void approach(float *v, float t, float a)
{
    float x = *v;

    if (x < t) {
        x += a * gcGlobalVar.speed;
        if (t < x)
            x = t;
    } else {
        x -= a * gcGlobalVar.speed;
        if (x < t)
            x = t;
    }
    *v = x;
}

void AI_UpdateVelocityXYZ(float *v, float *t, float *a)
{
    approach(&v[0], t[0], a[0]);
    approach(&v[1], t[1], a[1]);
    approach(&v[2], t[2], a[2]);
}

void AI_GetRandomSphereOfs(void *arg0, float fparg0, float fparg1)
{
    float temp_f20;
    float temp_f20_2;
    float temp_f20_3;
    float temp_f20_4;
    float temp_f21;
    float temp_f24;
    int temp_f0;
    int temp_f0_2;

    temp_f21 = 2.0f * iosGetRandom();
    temp_f20 = (2.0f * iosGetRandom()) - 1.0f;
    temp_f24 = fparg0 + ((fparg1 - fparg0) * iosGetRandom());
    temp_f0 = (int) ((temp_f20 * 3.14159265f * 32768.0f) / 3.14159265f);
    temp_f20_2 = iosGetTableSin((short) temp_f0);
    temp_f0_2 = (int) ((temp_f21 * 3.14159265f * 32768.0f) / 3.14159265f);
    (*(float *)((char *)(arg0) + 0)) = (float) (temp_f20_2 * iosGetTableSin((short) temp_f0_2) * temp_f24);
    (*(float *)((char *)(arg0) + 4)) = (float) (iosGetTableSin((short) temp_f0) * temp_f24);
    temp_f20_3 = iosGetTableSin((short) temp_f0);
    temp_f20_4 = temp_f20_3 * iosGetTableCos((short) temp_f0_2);
    (*(int *)((char *)(arg0) + 0xC)) = 0;
    (*(float *)((char *)(arg0) + 8)) = (float) (temp_f20_4 * temp_f24);
}

int AI_CalcIntersectionCircleXZ(Vec4 *p1, Vec4 *p2, Vec4 *c1, Vec4 *c2, float r1, float r2)
{
    Vec4 v;
    Vec4 q;
    Vec4 iq;
    Vec4 dir;
    float d;
    float sum;
    float r1sq;
    float x;
    float z;

    d = vu0_dist3(c1, c2);
    vu0_clear(p1);
    vu0_clear(p2);
    sum = r1 + r2;
    if (sum == d || MAX(r1, r2) - MIN(r1, r2) == d) {
        vu0_sub3(&v, c2, c1);
        vu0_scale4(&v, &v, r1 / vu0_length3(&v));
        vu0_add3(p1, c1, &v);
        p1->f[3] = 1.0f;
        return 1;
    }
    if (d < sum && MAX(r1, r2) - MIN(r1, r2) < d) {
        vu0_sub3(&dir, c2, c1);
        vu0_scale4(&dir, &dir, 1.0f / d);
        GetDifferencialQuaternionWithNoRegularize(&q, &XUnitVector, &dir, &YUnitVector);
        vu0_quatConj(&iq, &q);
        r1sq = r1 * r1;
        x = (r1sq - r2 * r2 + d * d) / (d + d);
        p1->f[0] = x;
        p2->f[0] = x;
        z = vu0_sqrt(r1sq - p1->f[0] * p1->f[0]);
        p1->f[2] = z;
        p2->f[2] = -z;
        vu0_quatRotate(p1, &iq, p1);
        vu0_quatRotate(p2, &iq, p2);
        vu0_add3(p1, p1, c1);
        vu0_add3(p2, p2, c1);
        p1->f[3] = 1.0f;
        p2->f[3] = 1.0f;
        return 2;
    }
    return 0;
}
