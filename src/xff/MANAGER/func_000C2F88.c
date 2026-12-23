/* Draws an emitter's particles as glowing quads: a solid quad, then a strip from it to the outer edge that fades
 * out. blend[0] is the solid part's share of the size. */
typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;
typedef struct { Vec4 v[4]; } Matrix;
typedef struct { float x, y; int z; float w; } __attribute__((aligned(16))) Vertex;

extern Matrix UnitMatrix;
extern void func_000C6FA0(char *);
extern float func_000C6DA0(char *);
extern void func_000C7048(Vec4 *, Vec4 *, char *, char *);
extern void glLoadMatrixf(Matrix *);
extern int glBegin(int); /* int: the result keeps $v0 busy after the call. */
extern void glEnd(void);
extern void glEnable(int);
extern void glColor4f(float, float, float, float);
extern void glTexCoord2fv(Vec4 *);
extern void glVertex4fv(Vec4 *);
extern void iosCopyMatrix(Matrix *, Matrix *);
extern void iosRotMatrixZ(Matrix *, float);
extern void *memset(void *, int, unsigned int);

static inline void clampColor(Vec4 *c)
{
    __asm__ __volatile__(
        "lqc2 vf7, 0x0(%0)\n"
        "vminiw.xyzw vf7, vf7, vf0w\n"
        "vmaxx.xyzw vf7, vf7, vf0x\n"
        "sqc2 vf7, 0x0(%0)"
        : : "r"(c) : "memory");
}

static inline void mulVec(Vec4 *out, Matrix *m, Vec4 *v)
{
    __asm__ __volatile__(
        "lqc2 vf8, 0x0(%2)\n"
        "lqc2 vf14, 0x0(%1)\n"
        "lqc2 vf15, 0x10(%1)\n"
        "lqc2 vf16, 0x20(%1)\n"
        "lqc2 vf17, 0x30(%1)\n"
        "vmulax.xyzw ACC, vf14, vf8x\n"
        "vmadday.xyzw ACC, vf15, vf8y\n"
        "vmaddaz.xyzw ACC, vf16, vf8z\n"
        "vmaddw.xyzw vf10, vf17, vf8w\n"
        "sqc2 vf10, 0x0(%0)"
        : : "r"(out), "r"(m), "r"(v) : "memory");
}

static inline void mulMatrix(Matrix *out, Matrix *m, Matrix *n)
{
    __asm__ __volatile__(
        "lqc2 vf14, 0x0(%1)\n"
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
        "sqc2 vf27, 0x30(%0)"
        : : "r"(out), "r"(m), "r"(n) : "memory");
}

static void func_000C2F88(char *e, char *p, char *b, float *blend, Matrix *m)
{
    char *src = *(char **)(e + 0x128);
    int i, j;

    func_000C6FA0(p);
    glLoadMatrixf(&UnitMatrix);
    for (i = 0; i < *(int *)(e + 0x124); i++) {
        if (*(float *)(src + 0x40) != 0.0f) {
            Vec4 pos;
            Vec4 col;
            Vec4 unused; /* The Original leaves this slot empty. */
            float w, h;

            pos.q = ((Vec4 *)src)->q;
            pos.f[3] = *(float *)(e + 0x144) * *(float *)(src + 0x4C);
            col.f[0] = *(float *)(e + 0x70) * *(float *)(src + 0x68);
            col.f[1] = *(float *)(e + 0x74) * *(float *)(src + 0x70);
            col.f[2] = *(float *)(e + 0x78) * *(float *)(src + 0x78);
            col.f[3] = *(float *)(e + 0x140) * *(float *)(src + 0x54) * func_000C6DA0(src);
            clampColor(&col);
            w = pos.f[3] * 0.5f;
            h = w * blend[0];
            {
            Vertex vtx[8] = {
                { -h, h, 0, 1.0f },
                { -w, w, 0, 1.0f },
                { h, h, 0, 1.0f },
                { w, w, 0, 1.0f },
                { h, -h, 0, 1.0f },
                { w, -w, 0, 1.0f },
                { -h, -h, 0, 1.0f },
                { -w, -w, 0, 1.0f },
            };
            Vec4 uv[8];
            Vec4 out[8];
            Matrix mt;
            Matrix rot;
            memset(uv, 0, sizeof(uv));
            iosCopyMatrix(&mt, m);
            mt.v[3].q = pos.q;
            mt.v[3].f[3] = 1.0f;
            for (j = 0; j < 8; j++)
                mulVec(&out[j], &mt, (Vec4 *)&vtx[j]);
            func_000C7048(uv, out, src, p);
            if (*(int *)(p + 0x170) != 0) {
                iosRotMatrixZ(&rot, *(float *)(src + 0x98));
                mulMatrix(&mt, m, &rot);
                mt.v[3].q = pos.q;
                mt.v[3].f[3] = 1.0f;
                for (j = 0; j < 8; j++)
                    mulVec(&out[j], &mt, (Vec4 *)&vtx[j]);
            }
            glBegin(5);
            {
                int order[4] = { 0, 2, 6, 4 };

                glColor4f(col.f[0], col.f[1], col.f[2], col.f[3]);
                for (j = 0; j < 4; j++) {
                    glTexCoord2fv(&uv[order[j]]);
                    glVertex4fv(&out[order[j]]);
                }
            }
            glEnd();
            glBegin(5);
            for (j = 0; j < 8; j++) {
                if ((j & 1) == 0)
                    glColor4f(col.f[0], col.f[1], col.f[2], col.f[3]);
                else
                    glColor4f(col.f[0], col.f[1], col.f[2], 0.0f);
                glTexCoord2fv(&uv[j]);
                glVertex4fv(&out[j]);
            }
            glColor4f(col.f[0], col.f[1], col.f[2], col.f[3]);
            glTexCoord2fv(&uv[0]);
            glVertex4fv(&out[0]);
            glColor4f(col.f[0], col.f[1], col.f[2], 0.0f);
            glTexCoord2fv(&uv[1]);
            glVertex4fv(&out[1]);
            glEnd();
            }
        }
        src = *(char **)(src + 0xA8);
    }
    glEnable(0x13);
}
