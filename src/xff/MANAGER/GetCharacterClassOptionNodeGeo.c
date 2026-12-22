#include "vu0.h"

typedef int s128 __attribute__((mode(TI)));

typedef union {
    s128 q;
    float f[4];
} Vec4;

typedef struct {
    float m[4][4];
} Matrix;

extern Vec4 All1Vector;
extern int GetMotionOptionNodeParentId(void *, int);
extern int GetOptionNodePhysicalNodeId(void *, void *, int);
extern int GetMotionOptionNodeFloatFrame(void *, void *, void *, void *, int, float);
extern void GetMotionMatrix(void *, void *, void *, void *, void *, void *);
extern void AddCharacterClassOptionNodeSubGeometries(void *, void *, void *, int);
extern void AddCharacterClassOptionNodeSubGeometry(void *, void *, void *, void *, int);

static inline void applyGeometry(void *out, void *rot, void *pos, void *v)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%3)\n"
                         "lqc2 vf18, 0x0(%2)\n"
                         "vmove.w vf18, vf0\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%1)\n"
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
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf18, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(rot), "r"(pos), "r"(v));
}

static inline void applyMatrix(void *out, void *m, void *v)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%2)\n"
                         "lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(m), "r"(v)
                         : "memory");
}

/* Register pins and empty asm statements below only steer register choice and scheduling. */
static inline void mulVector(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vmul.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(a), "r"(b)
                         : "memory");
}

static inline void quatMul2(void *d, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf11, 0x0(%1)\n"
                         "lqc2 vf12, 0x0(%2)\n"
                         "vmul.xyzw vf13, vf11, vf12\n"
                         "vaddy.x vf13, vf13, vf13y\n"
                         "vaddz.x vf13, vf13, vf13z\n"
                         "vsubx.w vf13, vf13, vf13x\n"
                         "vmulw.xyz vf14, vf12, vf11w\n"
                         "vmulw.xyz vf15, vf11, vf12w\n"
                         "vopmula.xyz ACC, vf12, vf11\n"
                         "vopmsub.xyz vf16, vf11, vf12\n"
                         "vadd.xyz vf13, vf14, vf15\n"
                         "vadd.xyz vf13, vf13, vf16\n"
                         "sqc2 vf13, 0x0(%0)\n"
                         :
                         : "r"(d), "r"(a), "r"(b)
                         : "memory");
}

#define FIELD(p, type, offset) (*(type *)((char *)(p) + (offset)))

/* The rotation and matrix of a skeleton node, from the base pose or the current motion. The motion
 * matrices are built on first use. */
static inline Vec4 *getSkeletonNode(Matrix **matrix, char *character, int node, int base)
{
    register Vec4 *rot __asm__("$3");
    Vec4 *result;
    register Matrix **out __asm__("$16") = matrix;

    if (base) {
        rot = FIELD(character, Vec4 *, 0x154);
    } else {
        if (FIELD(character, char, 0x533) == 0) {
            GetMotionMatrix(FIELD(character, void *, 0x344), FIELD(character, void *, 0x348),
                            FIELD(character, void *, 0x358), FIELD(character, void *, 0x340),
                            character + 0x40, character + 0x90);
            FIELD(character, char, 0x533) = 1;
        }
        rot = FIELD(character, Vec4 *, 0x348);
    }
    result = rot + node;
    *out = (base ? FIELD(character, Matrix *, 0x158) : FIELD(character, Matrix *, 0x344)) + node;
    return result;
}

static inline void restGeometry(Vec4 *r, Vec4 *p, Vec4 *scale, Vec4 *rest)
{
    r->q = rest[2].q;
    scale->q = All1Vector.q;
    p->q = rest[1].q;
}

/* An option node's geometry at a motion frame, or its rest geometry when the motion lacks it. */
static inline void getLocalGeometry(Vec4 *r, Vec4 *p, Vec4 *scale, char *motion, int id,
                                    char **info, Vec4 *rest)
{
    if (id >= 0) {
        GetMotionOptionNodeFloatFrame(r, p, scale, motion + 0x50, id, FIELD(info, float, 0x8));
    } else {
        r->q = rest[2].q;
        p->q = rest[1].q;
        scale->q = All1Vector.q;
    }
}

static inline void addSubGeometries(Vec4 *r, Vec4 *p, char *character, int node)
{
    if (FIELD(character, char, 0x52E) != 0) {
        AddCharacterClassOptionNodeSubGeometries(r, p, character, node);
        if (FIELD(character, unsigned char, 0xD90) == 2 &&
            (FIELD(character, int, 0xD20) != 0 || FIELD(character, float, 0x734) < 1.0f)) {
            AddCharacterClassOptionNodeSubGeometry(r, p, character, character + 0xD20, node);
        }
    }
}

/* World geometry of an option node (a weapon, for example): its parent's geometry times its own. */
void GetCharacterClassOptionNodeGeo(Vec4 *rot, Vec4 *pos, Vec4 *scale, char *character, int node,
                                    int base)
{
    Vec4 localRot;
    Vec4 localPos;
    Vec4 r;
    Vec4 p;
    int parent = GetMotionOptionNodeParentId(FIELD(character, void *, 0x358), node);

    if (parent < 0) {
        if (base) {
            applyGeometry(pos, character + 0x80, character + 0x40,
                          &FIELD(character, Vec4 *, 0x34C)[node]);
            {
                register Vec4 *rest __asm__("$4") = FIELD(character, Vec4 *, 0x2E4);
                rot->q = rest[node].q;
            }
        } else {
            localPos.q = FIELD(character, Vec4 *, 0x2F0)[node].q;
            localRot.q = FIELD(character, Vec4 *, 0x2EC)[node].q;
            applyGeometry(pos, character + 0x80, character + 0x40, &localPos);
            vu0_quatMul(rot, character + 0x80, &localRot);
        }
    } else {
        localPos.q = FIELD(character, Vec4 *, 0x2F0)[node].q;
        localRot.q = FIELD(character, Vec4 *, 0x2EC)[node].q;
        if (parent > 0 && (parent & 0x10000)) {
            Vec4 *rr = &r;
            Vec4 *pp = &p;

            __asm__("" : "+r"(rr));

            GetCharacterClassOptionNodeGeo(rr, pp, scale, character, parent & ~0x10000, base);
            applyGeometry(pos, rr, pp, &localPos);
            {
                register Vec4 *qr __asm__("$2") = &r;
                __asm__("" : "+r"(qr));
                quatMul2(rot, qr, &localRot);
            }
        } else {
            struct {
                Matrix *m;
                Matrix *unused;
            } s;
            Vec4 *parentRot = getSkeletonNode(&s.m, character, parent, base);

            {
                register Matrix *m __asm__("$3") = s.m;
                __asm__ __volatile__("" : "+r"(m));
                applyMatrix(pos, m, &localPos);
            }
            vu0_quatMul(rot, parentRot, &localRot);
        }
    }
    if (scale != 0) {
        char *rest;
        char **motion = (char **)(character + 0x1C0);
        void *options = FIELD(character, void *, 0x358);
        Vec4 *pp = &p;
        char *m = *motion;
        int id = -1;

        rest = FIELD(options, char *, 0x24) + node * 0x40;

        if (m != 0) {
            char *res = m + 0x50;

            if (res != 0)
                id = GetOptionNodePhysicalNodeId(options, res, node);
        }
        getLocalGeometry(&r, &p, scale, m, id, motion, (Vec4 *)rest);
        addSubGeometries(&r, &p, character, node);
        mulVector(pp, pp, character + 0x90);
        mulVector(scale, scale, character + 0x90);
    }
}
