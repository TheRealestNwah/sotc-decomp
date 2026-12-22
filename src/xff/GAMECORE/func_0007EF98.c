typedef struct { float f[4]; } Vec4;
#define ALIGNED __attribute__((aligned(16)))
typedef struct { Vec4 row[4]; } Matrix;
typedef struct { float length0, length, limit; } ClothLength;
typedef struct { int unk0; int rows; int cols; char padC[0x1C]; void *lengths; } ClothDesc;
typedef struct { int unk0[4]; Vec4 *points; int unk14; } ClothRow;
typedef struct { ClothDesc *desc; int unk4; int unk8; ClothRow *rows; } Cloth;
typedef struct { float f0, f4, f8, fC; short s10, s12, s14; } ClothParam;

extern int D_0017AEA0;
extern int D_0017AEA4;
extern int D_0017AEA8;
extern int D_0017AEAC;
extern Vec4 D_0017AEB0;
extern Vec4 XUnitVector;
extern Vec4 XUnitVectorInv;
extern void iosTransMatrixF(void *, void *, float, float, float);
extern void iosMulRotMatrixXInt16(void *, void *, int);
extern void GetQuaternionByAxisDirZY(void *, void *, void *);

static inline void mulMat4(void *dst, void *vec, void *mat)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n"
                         "lqc2 vf14, 0x0(%2)\n"
                         "lqc2 vf15, 0x10(%2)\n"
                         "lqc2 vf16, 0x20(%2)\n"
                         "lqc2 vf17, 0x30(%2)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(dst), "r"(vec), "r"(mat) : "memory");
}

static inline float len2xy(void *v)
{
    float d;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xy vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(v) : "$2");
    return d;
}

static inline void scaleXY(void *v, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "mfc1 $8, %1\n"
                         "qmtc2.ni $8, vf6\n"
                         "vmulx.xy vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v), "f"(s) : "$8", "memory");
}

static inline float fsqrt(float x)
{
    float r;
    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

static inline void matInverse(void *dst, void *src)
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

static inline void quatToMatrix(void *m, void *q)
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
                         "sqc2 vf14, 0x0(%1)\n"
                         "sqc2 vf15, 0x10(%1)\n"
                         "sqc2 vf16, 0x20(%1)\n"
                         :
                         : "r"(q), "r"(m));
}

static inline void placementMatrix(void *m, void *q, void *position)
{
    quatToMatrix(m, q);
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         :
                         : "r"(m), "r"(position)
                         : "memory");
}

static inline void crossV(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vopmula.xyz ACC, vf5, vf6\n"
                         "vopmsub.xyz vf7, vf6, vf5\n"
                         "vsub.w vf7, vf7, vf7\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void normalize3(void *v)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v) : "memory");
}

static inline float distXYZ(void *a, void *b)
{
    float d;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vsqrt Q, vf7w\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
    return d;
}

static inline void add3(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void sub3(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline float inverseLength(void *delta, void *a, void *b)
{
    float r;
    int bits;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf8, vf5, vf6\n"
                         "vmul.xyz vf7, vf8, vf8\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "vrsqrt Q, vf0w, vf7x\n"
                         "sqc2 vf8, 0x0(%3)\n"
                         "vwaitq\n"
                         "cfc2.ni %0, $vi22\n"
                         : "=r"(bits) : "r"(a), "r"(b), "r"(delta) : "memory");
    __asm__("mtc1 %1, %0" : "=f"(r) : "r"(bits));
    return r;
}

static inline void addScaled(void *out, void *base, void *delta, float s)
{
    __asm__ __volatile__("lqc2 vf7, 0x0(%0)\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "mfc1 $8, %2\n"
                         "qmtc2.ni $8, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "vadd.xyz vf7, vf7, vf5\n"
                         "sqc2 vf7, 0x0(%3)\n"
                         : : "r"(base), "r"(delta), "f"(s), "r"(out) : "$8", "memory");
}

/* Pulls a cloth point back to its rest distance from the previous one when it has stretched. */
static inline void clampLength(Vec4 *out, Vec4 *p, Vec4 *prev, float length, float limit)
{
    Vec4 delta ALIGNED;
    float q = inverseLength(&delta, p, prev);

    if (q < limit)
        addScaled(out, prev, &delta, length * q);
}

/* The same block as mulMat4, as a macro: pointers set before the vector's stores keep their place. */
#define XFORM(dst_, vec_, mat_) \
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n" \
                         "lqc2 vf14, 0x0(%2)\n" \
                         "lqc2 vf15, 0x10(%2)\n" \
                         "lqc2 vf16, 0x20(%2)\n" \
                         "lqc2 vf17, 0x30(%2)\n" \
                         "vmulax.xyzw ACC, vf14, vf8x\n" \
                         "vmadday.xyzw ACC, vf15, vf8y\n" \
                         "vmaddaz.xyzw ACC, vf16, vf8z\n" \
                         "vmaddw.xyzw vf10, vf17, vf8w\n" \
                         "sqc2 vf10, 0x0(%0)\n" \
                         : : "r"(dst_), "r"(vec_), "r"(mat_) : "memory")

/* Pushes the point p out of a cylinder of radius 0.2 around the z axis of world; local is p in its space. */
#define PUSH_OUT(world)                                              \
    {                                                                \
        float d = len2xy(&local);                                    \
                                                                     \
        if (d < 0.2f * 0.2f) {                                       \
            Vec4 *point;                                             \
                                                                     \
            scaleXY(&local, 0.2f / fsqrt(d));                        \
            mulMat4(p, &local, &(world));                            \
            point = p;                                               \
            clampLength(point, point, prev, length, limit);          \
        }                                                            \
    }

/* Mantle cloth callback: keeps neighbouring points together, then pushes them out of the cylinders around the
   player's two legs and the one between them. */
static void func_0007EF98(Cloth *cloth, char *layout, ClothParam *param)
{
    {
        ClothDesc *desc = cloth->desc;
        ClothRow *rows = cloth->rows;
        int n = desc->rows;
        int last = desc->cols - 1;
        int i;

        for (i = 1; i < n; i++) {
            int j = i - 1;
            int k = n - 1 - i;
            Vec4 *prev = rows[j].points + 1;
            Vec4 *cur = rows[i].points + 1;
            Vec4 *prev2 = rows[n - i].points + 1;
            Vec4 *cur2 = rows[k].points + 1;
            float *up = *(float **)((char *)desc->lengths + j * 0x24);
            float *down = *(float **)((char *)desc->lengths + k * 0x24);
            float length = up[0], length2 = down[0];
            float limit = up[1], limit2 = down[1];
            int c = last;

            while (--c != -1) {
                Vec4 *point = cur;
                Vec4 *point2 = cur2;

                clampLength(point, point, prev, length, limit);
                /* These two weigh the point pointers and the loop counter as the Original does. */
                __asm__("" : : "r"(cur));
                __asm__("" : : "r"(cur));
                clampLength(point2, point2, prev2, length2, limit2);
                prev++;
                cur++;
                prev2++;
                cur2++;
            }
        }
    }
    {
        Vec4 posB ALIGNED;
        Vec4 posA ALIGNED;
        Matrix mid ALIGNED;
        Matrix invMid ALIGNED;
        Matrix a ALIGNED;
        Matrix b ALIGNED;
        float dist;
        float w, heightA, heightB;
        void (*callback)(Vec4 *, int, Vec4 *);
        int arg;

        dist = 0.0f;
        w = param->s10 * 0.2f;
        heightA = param->f8;
        heightB = param->fC;
        iosTransMatrixF(&a, *(char **)(layout + 0x158) + 0x280, dist, dist, param->f0);
        iosTransMatrixF(&b, *(char **)(layout + 0x158), dist, dist, param->f4);
        iosMulRotMatrixXInt16(&a, &a, param->s12);
        iosMulRotMatrixXInt16(&b, &b, param->s14);
        D_0017AEB0.f[1] = heightA;
        mulMat4(&posA, &D_0017AEB0, &a);
        D_0017AEB0.f[1] = heightB;
        mulMat4(&posB, &D_0017AEB0, &b);
        {
            Matrix inv ALIGNED;
            Vec4 local ALIGNED;
            Vec4 dir ALIGNED, axis ALIGNED, sideB ALIGNED, sideA ALIGNED, quat ALIGNED;

            { matInverse(&inv, &a); }
            { mulMat4(&local, &posB, &inv); }
            if (!(local.f[2] < dist)) {
                mulMat4(&sideB, &XUnitVectorInv, &b);
                mulMat4(&sideA, &XUnitVector, &a);
                add3(&sideB, &sideB, &sideA);
                sub3(&dir, &posA, &posB);
                crossV(&axis, &sideB, &dir);
                crossV(&dir, &sideB, &axis);
                normalize3(&dir);
                normalize3(&axis);
                dist = distXYZ(&posB, &posA);
                GetQuaternionByAxisDirZY(&quat, &dir, &axis);
                placementMatrix(&mid, &quat, &posA);
                D_0017AEB0.f[1] = -w;
                mulMat4(&mid.row[3], &D_0017AEB0, &mid);
            }
        }
        {
            Vec4 offsetA ALIGNED, offsetB ALIGNED;
            Matrix invA ALIGNED, invB ALIGNED;

            offsetA.f[0] = 0.0f;
            offsetA.f[1] = -(w - heightA);
            offsetA.f[2] = 0.0f;
            offsetA.f[3] = 1.0f;
            mulMat4(&a.row[3], &offsetA, &a);
            {
                float drop = w - heightB;
                Vec4 *end = &b.row[3];
                Vec4 *offset;

                offsetB.f[3] = 1.0f;
                __asm__("");
                offsetB.f[0] = 0.0f;
                offset = &offsetB;
                __asm__("" : "+f"(drop) : "m"(offsetB.f[0]), "r"(offset), "r"(cloth));
                offsetB.f[2] = 0.0f;
                offsetB.f[1] = -drop;
                XFORM(end, offset, &b);
            }
            matInverse(&invA, &a);
            matInverse(&invB, &b);
            matInverse(&invMid, &mid);
            callback = 0;
            arg = 0;
            if (D_0017AEA0 != 0 && param->s10 > 0) {
                callback = (void (*)(Vec4 *, int, Vec4 *))D_0017AEA0;
                arg = D_0017AEA4;
            }
            if (D_0017AEA8 != 0 && param->s10 < 0) {
                callback = (void (*)(Vec4 *, int, Vec4 *))D_0017AEA8;
                arg = D_0017AEAC;
            }
            if (callback != 0) {
                ClothDesc *desc = cloth->desc;
                ClothRow *row = cloth->rows;
                int r = desc->rows;
                int cols = desc->cols;
                ClothLength *lengths = desc->lengths;
                float length = lengths->length;
                float limit = lengths->limit;

                while (--r != -1) {
                    Vec4 *prev = row->points;
                    int c = cols - 1;

                    while (--c != -1) {
                        Vec4 *p = prev + 1;

                        clampLength(p, p, prev, length, limit);
                        {
                            Vec4 local ALIGNED;

                            mulMat4(&local, p, &invA);
                            if (local.f[2] < 0.0f || dist == 0.0f) {
                                PUSH_OUT(a)
                                mulMat4(&local, p, &invB);
                                if (local.f[2] < 0.0f || dist == 0.0f) {
                                    PUSH_OUT(b)
                                }
                            } else {
                                mulMat4(&local, p, &invB);
                                if (local.f[2] < 0.0f) {
                                    PUSH_OUT(b)
                                } else {
                                    mulMat4(&local, p, &invMid);
                                    PUSH_OUT(mid)
                                }
                            }
                        }
                        callback(p, arg, prev);
                        prev = p;
                    }
                    row++;
                }
            } else {
                ClothDesc *desc = cloth->desc;
                ClothRow *row = cloth->rows;
                register int r __asm__("$13") = desc->rows;
                int cols = desc->cols;
                ClothLength *lengths = desc->lengths;
                float length = lengths->length;
                float limit = lengths->limit;

                while (--r != -1) {
                    Vec4 *prev = row->points;
                    int c = cols - 1;

                    while (--c != -1) {
                        Vec4 *p = prev + 1;

                        clampLength(p, p, prev, length, limit);
                        {
                            Vec4 local ALIGNED;

                            mulMat4(&local, p, &invA);
                            if (local.f[2] < 0.0f || dist == 0.0f) {
                                PUSH_OUT(a)
                                mulMat4(&local, p, &invB);
                                if (local.f[2] < 0.0f || dist == 0.0f) {
                                    PUSH_OUT(b)
                                }
                            } else {
                                mulMat4(&local, p, &invB);
                                if (local.f[2] < 0.0f) {
                                    PUSH_OUT(b)
                                } else {
                                    mulMat4(&local, p, &invMid);
                                    PUSH_OUT(mid)
                                }
                            }
                        }
                        prev = p;
                    }
                    row++;
                }
            }
        }
    }
}
