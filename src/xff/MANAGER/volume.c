/* Tests whether a point is inside a cube, ellipsoid or cylinder volume. */
#include "vu0_ext.h"
#ifdef TARGET_PC
#include "vu0_regs.h"
#endif

typedef int s128 __attribute__((mode(TI)));

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(8))) VecXYZW;

typedef struct { float x, y, z, w; } __attribute__((aligned(16))) Vec4s;

typedef float V4[4] __attribute__((aligned(16)));

typedef float M4[16] __attribute__((aligned(16)));

typedef union {
    struct { V4 s; M4 inv; V4 local; Vec4s rcp; Vec4s tmp; } e;
    struct { V4 pad; V4 cyl; M4 rot; V4 pad2[2]; M4 inv; V4 local; } c;
    struct { V4 pad[6]; V4 b; M4 inv; V4 local; } b;
} Locals;

extern float ZUnitVector[4];
extern void iosAbsVector(void *, void *);
extern float iosGetCosf(float);
extern void iosInverseMatrix(void *, void *);
extern void iosRotMatrixY(float *, float);
extern void iosRotMatrixZ(float *, float);

static inline void applyMatrix(float *m, float *v, float *out)
{
#ifdef TARGET_PC
    {
        vu0_load(8, (char *)(v));
        vu0_load(14, (char *)(m));
        vu0_load(15, (char *)(m) + 16);
        vu0_load(16, (char *)(m) + 32);
        vu0_load(17, (char *)(m) + 48);
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(17), vu0_bc(VF(8), 3));
        vu0_store((char *)(out), 10);
    }
#else
    __asm__ __volatile__(".set noreorder\n"
                         "lqc2 vf8, 0(%2)\n"
                         "lqc2 vf14, 0(%1)\n"
                         "lqc2 vf15, 16(%1)\n"
                         "lqc2 vf16, 32(%1)\n"
                         "lqc2 vf17, 48(%1)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0(%0)\n"
                         ".set reorder\n"
                         : : "r"(out), "r"(m), "r"(v) : "memory");
#endif
}

static inline void setTrans(float *m, float *t)
{
#ifdef TARGET_PC
    {
        vu0_load(4, (char *)(t));
        vu0_move(&VF(4), VU0_W, VF(0));
        vu0_store((char *)(m) + 0x30, 4);
    }
#else
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(m), "r"(t) : "memory");
#endif
}

static inline float lenSq(float *a)
{
    float d;

#ifdef TARGET_PC
    {
        int g2[4] = {0};
        vu0_load(7, (char *)(a));
        vu0_mul(&VF(7), VU0_XYZ, VF(7), VF(7));
        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 1));
        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 2));
        __builtin_memcpy(g2, &VF(7), 16);
        { int t_ = (int)(g2[0]);
        { __typeof__((d) + 0) d_; __builtin_memcpy(&d_, &t_, 4); d = d_; }
        }
    }
#else
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a) : "$2");
#endif
    return d;
}

static inline void makeMat(float *m, float *q, float *t)
{
    vu0_quatToRotation(m, q);
    setTrans(m, t);
}

static inline int ell(float *m, float *pos, Locals *u, float x, float y, float z)
{
    u->e.s[0] = x;
    u->e.s[1] = y;
    u->e.s[2] = z;
    u->e.s[3] = 1.0f;
    iosInverseMatrix(u->e.inv, m);
    u->e.tmp.w = 0.0f;
    u->e.tmp.x = 1.0f / u->e.s[0];
    u->e.tmp.y = 1.0f / u->e.s[1];
    u->e.tmp.z = 1.0f / u->e.s[2];
    u->e.rcp = u->e.tmp;
    applyMatrix(u->e.inv, pos, u->e.local);
    vu0_mul3(u->e.local, u->e.local, &u->e.rcp.x);
    return lenSq(u->e.local) <= 1.0f;
}

static inline int cyl(float *m, float *pos, Locals *u)
{
    int inY;

    iosInverseMatrix(u->c.inv, m);
    applyMatrix(u->c.inv, pos, u->c.local);
    inY = 0;
    if (u->c.cyl[1] <= u->c.local[1] && u->c.local[1] <= u->c.cyl[2])
        inY = 1;
    return vu0_lengthSqXZ(u->c.local) < u->c.cyl[0] * u->c.cyl[0] && inY;
}

static inline int cube(float *m, float *pos, Locals *u, float x, float y, float z)
{
    int r;

    u->b.b[0] = x;
    u->b.b[1] = y;
    u->b.b[2] = z;
    u->b.b[3] = 1.0f;
    iosInverseMatrix(u->b.inv, m);
    applyMatrix(u->b.inv, pos, u->b.local);
    iosAbsVector(u->b.local, u->b.local);
    r = 0;
    if (u->b.local[0] <= u->b.b[0] && u->b.local[1] <= u->b.b[1] && u->b.local[2] <= u->b.b[2])
        r = 1;
    return r;
}

/* Region test: sphere (0), ellipsoid (1), cylinder (2), box (3). The case locals share stack slots, so they
 * are laid out in one union. */
int IsInsideOfRegion(int type, float *pos, float *center, float *quat, float x, float y, float z)
{
    M4 m;
    Locals u;
    int ret;

    ret = 0;
    if (type == 0) {
        if (vu0_distSq(pos, center) <= x * x)
            ret = 1;
        return ret;
    }
    makeMat(m, quat, center);
    if (type == 1) {
        if (ell(m, pos, &u, x, y, z) == 1)
            ret = 1;
    } else if (type == 2) {
        u.c.cyl[0] = y;
        u.c.cyl[1] = -z;
        u.c.cyl[2] = z;
        u.c.cyl[3] = 1.0f;
        if (x <= 1.0f) {
            iosRotMatrixZ(u.c.rot, 1.57079637f);
            vu0_mulMatrix(m, m, u.c.rot);
        } else if (x <= 2.0f) {
        } else if (x <= 3.0f) {
            iosRotMatrixY(u.c.rot, 1.57079637f);
            vu0_mulMatrix(m, m, u.c.rot);
        }
        if (cyl(m, pos, &u) == 1)
            ret = 1;
    } else if (type == 3) {
        if (cube(m, pos, &u, x, y, z) == 1)
            ret = 1;
    } else if (type == 4) {
        return 1;
    } else if (type == 5) {
        return 0;
    } else {
#ifdef TARGET_PC
        {
            __builtin_trap(); /* break 0 */
        }
#else
        __asm__ __volatile__("break 0");
#endif
    }
    return ret;
}

int CheckCubeVolumeWithInverseMatrix(float *matrix, float *point, float *bounds)
{
    float local[4] __attribute__((aligned(16)));
    int result;

    vu0_apply(local, matrix, point);
    iosAbsVector(local, local);
    result = 0;
    if (local[0] <= bounds[0] && local[1] <= bounds[1] && local[2] <= bounds[2])
        result = 1;
    return result;
}

int CheckCubeVolume(void *matrix, float *point, float *bounds)
{
    float inverse[16] __attribute__((aligned(16)));
    float local[4] __attribute__((aligned(16)));
    int result;

    iosInverseMatrix(inverse, matrix);

    vu0_apply(local, inverse, point);
    iosAbsVector(local, local);
    result = 0;
    if (local[0] <= bounds[0] && local[1] <= bounds[1] && local[2] <= bounds[2])
        result = 1;
    return result;
}

int CheckEllipticalSphereVolumeWithInverseMatrix(float *inv, float *point, float *radius)
{
    float local[4] __attribute__((aligned(16)));
    VecXYZW scale __attribute__((aligned(16)));

    {
        float one = 1.0f;
        scale = (VecXYZW){one / radius[0], one / radius[1], one / radius[2], 0.0f};
    }
    {
        float *p = local;
        vu0_apply(p, inv, point);
        vu0_mul3(p, p, &scale);
    }
    return vu0_lengthSq3(local) <= 1.0f;
}

static inline VecXYZW makeVec(float x, float y, float z, float w)
{
    VecXYZW v;

    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

int CheckEllipticalSphereVolume(float *matrix, float *point, float *radius)
{
    float inv[16] __attribute__((aligned(16)));
    float local[4] __attribute__((aligned(16)));
    VecXYZW scale __attribute__((aligned(16)));

    iosInverseMatrix(inv, matrix);
    {
        float one = 1.0f;
        scale = makeVec(one / radius[0], one / radius[1], one / radius[2], 0.0f);
    }
    {
        float *p = local;
        vu0_apply(p, inv, point);
        vu0_mul3(p, p, &scale);
    }
    return vu0_lengthSq3(local) <= 1.0f;
}

static inline int inCone(float *s, float *p, float angle)
{
    float c = iosGetCosf(angle * 0.5f);
    vu0_normalize3(s, p);
    return c < vu0_dot3(s, (float *)&ZUnitVector);
}

int CheckEllipticalSphereVolumeShapeWithInverseMatrix(float *inv, float *point, float *radius, float *shape)
{
    float local[4] __attribute__((aligned(16)));
    VecXYZW scale __attribute__((aligned(16)));
    float sq;
    float *s;
    int result;
    float cone;
    float one;

    {
        float one = 1.0f;
        scale = (VecXYZW){one / radius[0], one / radius[1], one / radius[2], 0.0f};
    }
    {
        float *p = local;
        vu0_apply(p, inv, point);
        s = (float *)&scale;
        vu0_mul3(p, p, s);
    }
    sq = vu0_lengthSq3(local);
    result = 0;
    cone = shape[1];
    one = 1.0f;
    if (sq <= one) {
        if (shape[1] * cone <= sq)
            result = inCone(s, local, shape[0]) != 0;
    }
    return result;
}

inline static int inCone2(float *s, float *p, float angle)
{
  float c = iosGetCosf(angle * 0.5f);
  vu0_normalize3(s, p);
  return c < vu0_dot3(s, (float *) (&ZUnitVector));
}

int CheckEllipticalSphereVolumeShape(void *mat, float *point, float *radius, float *shape)
{
  float new_var2;
  float inv[16] __attribute__((aligned(16)));
  float local[4] __attribute__((aligned(16)));
  float new_var;
  VecXYZW scale __attribute__((aligned(16)));
  float sq;
  float *s;
  int result;
  iosInverseMatrix(inv, mat);
  {
    float one = 1.0f;
    float z;
    float x = one / radius[0];
    float y = one / radius[1];
    VecXYZW tmp;

    tmp.z = one / radius[2];
    tmp.w = 0.0f;
    tmp.x = x;
    tmp.y = y;
    scale = tmp;
  }
  {
    float *p = local;
    vu0_apply(p, inv, point);
    s = (float *) (&scale);
    vu0_mul3(p, p, s);
  }
  sq = vu0_lengthSq3(local);
  result = 0;
  new_var2 = shape[1];
  new_var = 1.0f;
  if (sq <= new_var)
  {
    if ((shape[1] * new_var2) <= sq)
    {
      result = inCone2(s, local, shape[0]) != 0;
    }
  }
  return result;
}

int CheckEllipticalCylinderVolumeShapeWithInverseMatrix(float *inv, float *point, float *radius, float *shape)
{
    float local[4] __attribute__((aligned(16)));
    VecXYZW scale __attribute__((aligned(16)));
    float sq;
    int result;
    float cone;
    float one;
    float y;

    {
        float one = 1.0f;
        VecXYZW tmp;
        float x = one / radius[0];
        float yy = one / radius[1];
        float z = one / radius[2];
        tmp.w = 0.0f;
        tmp.x = x;
        tmp.z = z;
        tmp.y = yy;
        scale = tmp;
    }
    {
        float *p = local;
        vu0_apply(p, inv, point);
        vu0_mul3(p, p, (float *)&scale);
    }
    sq = vu0_lengthSqXZ(local);
    result = 0;
    cone = shape[1];
    one = 1.0f;
    if (sq <= one) {
        if (shape[1] * cone <= sq) {
            y = local[1];
            if (y < 0.0f ? y > -1.0f : y < 1.0f) {
                float c = iosGetCosf(shape[0] * 0.5f);
                *(s128 *)&scale = *(s128 *)local;
                scale.y = 0.0f;
                vu0_normalize3((float *)&scale, (float *)&scale);
                result = (c < vu0_dot3((float *)&scale, (float *)&ZUnitVector)) != 0;
            }
        }
    }
    return result;
}

int CheckEllipticalCylinderVolumeShape(void *mat, float *point, float *radius, float *shape)
{
  float new_var2;
  float inv[16] __attribute__((aligned(16)));
  float local[4] __attribute__((aligned(16)));
  float new_var;
  VecXYZW scale __attribute__((aligned(16)));
  float sq;
  float *s;
  float *lp;
  int result;
  float cone;
  float one2;
  float y;
  iosInverseMatrix(inv, mat);
  lp = local;
  {
    float one = 1.0f;
    float z;
    float x = one / radius[0];
    float y = one / radius[1];
    VecXYZW tmp;

    tmp.z = one / radius[2];
    tmp.w = 0.0f;
    tmp.x = x;
    tmp.y = y;
    scale = tmp;
  }
  {
    vu0_apply(lp, inv, point);
    s = (float *) (&scale);
    vu0_mul3(lp, lp, s);
  }
  sq = vu0_lengthSqXZ(lp);
    result = 0;
    cone = shape[1];
    one2 = 1.0f;
    if (sq <= one2) {
        if (shape[1] * cone <= sq) {
            y = lp[1];
            if (y < 0.0f ? y > -1.0f : y < 1.0f) {
                float c = iosGetCosf(shape[0] * 0.5f);
                *(s128 *)&scale = *(s128 *)lp;
                scale.y = 0.0f;
                vu0_normalize3((float *)&scale, (float *)&scale);
                result = (c < vu0_dot3((float *)&scale, (float *)&ZUnitVector)) != 0;
            }
        }
    }
    return result;
}

int CheckCylinderVolumeWithInverseMatrix(float *matrix, float *point, float *bounds)
{
    float local[4] __attribute__((aligned(16)));
    float radial;
    int inside;
    int result;

    vu0_apply(local, matrix, point);

    inside = 0;
    if (bounds[1] <= local[1] && local[1] <= bounds[2])
        inside = 1;
    result = 0;
    radial = vu0_lengthSqXZ(local);
    if (radial < bounds[0] * bounds[0])
        result = inside != 0;
    return result;
}

int CheckCylinderVolume(float *matrix, float *point, float *bounds)
{
    float inv[16] __attribute__((aligned(16)));
    float local[4] __attribute__((aligned(16)));
    float radial;
    int inside;
    int result;

    iosInverseMatrix(inv, matrix);
    vu0_apply(local, inv, point);

    inside = 0;
    if (bounds[1] <= local[1] && local[1] <= bounds[2])
        inside = 1;
    result = 0;
    radial = vu0_lengthSqXZ(local);
    if (radial < bounds[0] * bounds[0])
        result = inside != 0;
    return result;
}
