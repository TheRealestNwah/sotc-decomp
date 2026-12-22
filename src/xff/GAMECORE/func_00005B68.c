#include "vu0.h"

typedef int s128 __attribute__((mode(TI)));
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) Vec4;

extern int D_00179A58;
extern int D_00179A5C;
extern Vec4 ZUnitVector;
extern Vec4 YUnitVector;
extern Vec4 UnitMatrix[4];
extern char *get_main_cameraman(void);
extern char *get_main_cameraman_camera_obj(void);
extern char *get_camera_obj_layout_class(char *);
extern char *get_cur_camera_target(char *);
extern char *GetLayoutClass(char *);
extern void GetQuaternionByAxisDirZY(Vec4 *, Vec4 *, Vec4 *);
extern void glEnable(int);
extern void glDisable(int);
extern void glZOffset(float);
extern void glLoadMatrixf(void *);
extern void iosDlPushLayer(int);
extern void iosDlPopLayer(void);
extern void glBegin(int);
extern void glEnd(void);
extern void glBlendFunc(int, int);
extern void glColor4f(float, float, float, float);
extern void glVertex3fv(void *);
extern void scrRun(void);

#define P(p, o) (*(char **)((p) + (o)))

static inline void matMul(void *d, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "lqc2 vf24, 0x0(%2)\n"
                         "lqc2 vf25, 0x10(%2)\n"
                         "lqc2 vf26, 0x20(%2)\n"
                         "lqc2 vf27, 0x30(%2)\n"
                         "vmulax.xyzw ACC, vf14, vf24x\n"
                         "vmadday.xyzw ACC, vf15, vf24y\n"
                         "vmaddaz.xyzw ACC, vf16, vf24z\n"
                         "vmaddw.xyzw vf24, vf17, vf24w\n"
                         "vmulax.xyzw ACC, vf14, vf25x\n"
                         "vmadday.xyzw ACC, vf15, vf25y\n"
                         "vmaddaz.xyzw ACC, vf16, vf25z\n"
                         "vmaddw.xyzw vf25, vf17, vf25w\n"
                         "vmulax.xyzw ACC, vf14, vf26x\n"
                         "vmadday.xyzw ACC, vf15, vf26y\n"
                         "vmaddaz.xyzw ACC, vf16, vf26z\n"
                         "vmaddw.xyzw vf26, vf17, vf26w\n"
                         "vmulax.xyzw ACC, vf14, vf27x\n"
                         "vmadday.xyzw ACC, vf15, vf27y\n"
                         "vmaddaz.xyzw ACC, vf16, vf27z\n"
                         "vmaddw.xyzw vf27, vf17, vf27w\n"
                         "sqc2 vf24, 0x0(%0)\n"
                         "sqc2 vf25, 0x10(%0)\n"
                         "sqc2 vf26, 0x20(%0)\n"
                         "sqc2 vf27, 0x30(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

static inline float quatDot(void *a, void *b)
{
    float r;
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x0(%2)\n"
                         "vmul.xyzw vf15, vf14, vf15\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "qmfc2.ni $2, vf15\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
    return r;
}

static inline void lerp4(void *d, void *a, void *b, float t)
{
    __asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyzw ACC, vf5, vf7x\n"
                         "vmaddw.xyzw vf9, vf6, vf8w\n"
                         "sqc2 vf9, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b), "f"(t) : "$8", "memory");
}

static inline void lerp3(void *d, void *a, void *b, float t)
{
    __asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyz ACC, vf5, vf7x\n"
                         "vmaddw.xyz vf5, vf6, vf8w\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b), "f"(t) : "$8", "memory");
}

static inline void scale4i(void *d, void *a, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(s) : "memory");
}

static inline void add3(void *d, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

static inline void scale3(void *d, void *a, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(s) : "memory");
}

static inline void quatToMatrix(void *out, void *quat, void *pos)
{
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%0)\n"
                         "vmr32.w vf14, vf0\n"
                         "vmr32.w vf15, vf0\n"
                         "vmr32.w vf16, vf0\n"
                         "vopmula.xyz ACC, vf11, vf12\n"
                         "vmadd.xyz vf11, vf0, vf0\n"
                         "vmadd.xyz vf10, vf11, vf12\n"
                         "vmul.xyz vf13, vf11, vf10\n"
                         "vopmula.xyz ACC, vf11, vf10\n"
                         "vmaddw.xyz vf15, vf10, vf11w\n"
                         "vmsubw.xyz vf16, vf10, vf11w\n"
                         "vopmula.xyz ACC, vf13, vf12\n"
                         "vmadd.xyz vf17, vf13, vf12\n"
                         "vopmula.xyz ACC, vf15, vf12\n"
                         "vmadd.xyz vf15, vf0, vf0\n"
                         "vsub.xyz vf14, vf12, vf17\n"
                         "vmove.yz vf17, vf14\n"
                         "vmove.y vf14, vf16\n"
                         "vmove.y vf16, vf15\n"
                         "vmove.y vf15, vf17\n"
                         "vmove.z vf14, vf15\n"
                         "vmove.z vf15, vf16\n"
                         "vmove.z vf16, vf17\n"
                         : : "r"(quat));
    __asm__ __volatile__("sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         : : "r"(out) : "memory");
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(out), "r"(pos) : "memory");
}

static inline void matInverse(float *dst, float *src)
{
    __asm__ __volatile__("lqc2 vf24, 0x30(%1)\n"
                         "vsubw.x vf25, vf0, vf0w\n"
                         "vmulx.xyz vf28, vf24, vf25x\n"
                         "vsub.w vf28, vf28, vf28\n"
                         "lq $8, 0x0(%1)\n"
                         "lq $9, 0x10(%1)\n"
                         "lq $10, 0x20(%1)\n"
                         "qmfc2.ni $11, vf0\n"
                         "pextlw $12, $9, $8\n"
                         "pextuw $13, $9, $8\n"
                         "pextlw $14, $11, $10\n"
                         "pextuw $15, $11, $10\n"
                         "pcpyld $8, $14, $12\n"
                         "pcpyud $9, $12, $14\n"
                         "pcpyld $10, $15, $13\n"
                         "pcpyud $11, $13, $15\n"
                         "qmtc2.ni $8, vf24\n"
                         "qmtc2.ni $9, vf25\n"
                         "qmtc2.ni $10, vf26\n"
                         "vmulax.xyzw ACC, vf24, vf28x\n"
                         "vmadday.xyzw ACC, vf25, vf28y\n"
                         "vmaddaz.xyzw ACC, vf26, vf28z\n"
                         "vmaddw.xyzw vf29, vf0, vf28w\n"
                         "vsub.w vf29, vf29, vf29\n"
                         "vadd.w vf29, vf29, vf0\n"
                         "sqc2 vf24, 0x0(%0)\n"
                         "sqc2 vf25, 0x10(%0)\n"
                         "sqc2 vf26, 0x20(%0)\n"
                         "sqc2 vf29, 0x30(%0)\n"
                         : : "r"(dst), "r"(src) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
}

static inline void matApply(float *out, float *m, float *v)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%2)\n"
                         : : "r"(v), "r"(m), "r"(out) : "memory");
}

static inline void norm4(void *d, void *a)
{
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "vmul.xyzw vf15, vf14, vf14\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "vrsqrt Q, vf0w, vf15x\n"
                         "vwaitq\n"
                         "vmulq.xyzw vf15, vf14, Q\n"
                         "sqc2 vf15, 0x0(%0)\n"
                         : : "r"(d), "r"(a) : "memory");
}

/* The two pointer copies are in the order the Original sets them up before the loop. The sign is tested on the float's bits. */
static inline void quatInterp(void *d, void *a, void *b, float t)
{
    Vec4 q;
    void *p = &q;
    void *e = a;
    union { float f; int i; } u;

    *(s128 *)&q = *(s128 *)b;
    u.f = quatDot(e, p);
    if (u.i < 0)
        scale4i(p, p, -1.0f);
    lerp4(d, e, p, t);
    vu0_normalize4(d);
}

/* Debug thread: while D_00179A58 is set, draws a grid of D_00179A5C-sized cells around the camera target, each point as a line strip from its place in the world through two interpolated camera frames to the camera's own frame. The two draws and the two blend factors have their own variables, as the register use of the Original shows. */
static void func_00005B68(void)
{
    for (;;) {
        char *man = get_main_cameraman();

        if (man != 0 && D_00179A58 != 0) {
            char *lay = get_camera_obj_layout_class(get_main_cameraman_camera_obj());
            char *target = get_cur_camera_target(man);

            if (target != 0) {
                Vec4 full[4];
                Vec4 mats[2][4];
                Vec4 dir;
                Vec4 up;
                Vec4 q1;
                Vec4 dir2;
                Vec4 up2;
                Vec4 q2;
                Vec4 inv[4];
                Vec4 q;
                Vec4 pos;
                Vec4 m[4];
                int i;

                matMul(full, P(lay, 0x158), P(lay, 0x168));
                vu0_apply(&dir, P(lay, 0x158), &ZUnitVector);
                vu0_apply(&up, P(lay, 0x158), &YUnitVector);
                GetQuaternionByAxisDirZY(&q1, &dir, &up);
                matInverse((float *)inv, (float *)P(lay, 0x168));
                vu0_apply(&dir2, inv, &ZUnitVector);
                vu0_apply(&up2, inv, &YUnitVector);
                GetQuaternionByAxisDirZY(&q2, &dir2, &up2);
                for (i = 0; i < 2; i++) {
                    float t = ((float)i + 1.0f) / 3.0f;
                    float u = ((float)i + 1.0f) / 3.0f;

                    quatInterp(&q, &q1, &q2, t);
                    norm4(&q, &q);
                    lerp3(&pos, P(lay, 0x158) + 0x30, &inv[3], u);
                    quatToMatrix(m, &q, &pos);
                    matInverse((float *)m, (float *)m);
                    matMul(mats[i], P(lay, 0x158), m);
                }
                {
                    Vec4 base;
                    int x, y, z, n;
                    int x2, y2, z2, n2;

                    *(s128 *)&base = *(s128 *)P(GetLayoutClass(target), 0x134);
                    {
                        int step = D_00179A5C;
                        float r = 1.0f / (float)step;

                        base.x = (float)((int)(base.x * r) * step);
                        base.y = (float)((int)(base.y * r) * step);
                        base.z = (float)((int)(base.z * r) * step);
                    }
                    glEnable(3);
                    glDisable(8);
                    glZOffset(1.0f);
                    glLoadMatrixf(UnitMatrix);
                    iosDlPushLayer(0x17);
                    glBegin(8);
                    glBlendFunc(6, 1);
                    glEnd();
                    for (x = -3; x < 3; x++) {
                        for (y = -3; y < 3; y++) {
                            for (z = -3; z < 3; z++) {
                                Vec4 v = { x, y, z, 0.0f };
                                Vec4 p;
                                Vec4 end;
                                Vec4 mid;

                                scale3(&v, &v, (float)D_00179A5C);
                                add3(&p, &base, &v);
                                vu0_apply(&end, full, &p);
                                glBegin(2);
                                glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
                                glVertex3fv(&p);
                                for (n = 0; n < 2; n++) {
                                    vu0_apply(&mid, mats[n], &p);
                                    glVertex3fv(&mid);
                                }
                                glVertex3fv(&end);
                                glEnd();
                            }
                        }
                    }
                    glBegin(8);
                    glBlendFunc(5, 1);
                    glEnd();
                    for (x2 = -3; x2 < 3; x2++) {
                        for (y2 = -3; y2 < 3; y2++) {
                            for (z2 = -3; z2 < 3; z2++) {
                                Vec4 v = { x2, y2, z2, 0.0f };
                                Vec4 p;
                                Vec4 end;
                                Vec4 mid;

                                scale3(&v, &v, (float)D_00179A5C);
                                v.y += 0.01f;
                                add3(&p, &base, &v);
                                vu0_apply(&end, full, &p);
                                glBegin(2);
                                glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
                                glVertex3fv(&p);
                                for (n2 = 0; n2 < 2; n2++) {
                                    vu0_apply(&mid, mats[n2], &p);
                                    glVertex3fv(&mid);
                                }
                                glVertex3fv(&end);
                                glEnd();
                            }
                        }
                    }
                }
                iosDlPopLayer();
            }
        }
        scrRun();
    }
}
