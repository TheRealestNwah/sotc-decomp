/* Parked: 6 diffs, same size (242 words). Option-node quaternion/position from a motion's direct resource: finds the option index, samples it, then walks the parent chain twice over a VLA of node frames (quaternion product, then rotate-and-add positions). The &qa operand of the final rotate pinned to $v0 gives the Original's extra copy; pp pinned to $a1; the opts and arr addresses written as base + shift / shift + (int)arr fix the addu operand orders (72 -> 6). Left: in the position loop the Original loads cls->nodes into $v0 for the pos address and $v1 for the parent link; here they are swapped (pins on either address 8-10). */
#ifdef NONMATCHING
typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;

typedef struct {
    char pad0[4];
    short frames;
    char pad6[0xE];
    int nnodes;
    int nopt;
    Vec4 *options;
    char pad20[8];
    unsigned char *optIds;
} Motion;

typedef struct { char pad0[0x10]; Vec4 pos; char pad20[0x18]; int parent; int pad3C; } Node;
typedef struct { char pad0[0x30]; int parent; char pad34[0xC]; } Opt;
typedef struct { char pad0[8]; Node *nodes; char padC[0x18]; Opt *opts; } Cls;

extern Vec4 ZeroPoint;
extern void func_00032E98(Vec4 *, Vec4 *, Vec4 *, Vec4 *, int, float);
extern void GetMotionFloatFrameNoCaribration(Vec4 *, Motion *, int, float);

#define quatMulInto(a, b) __asm__ __volatile__("lqc2 vf11, 0x0(%0)\n" "lqc2 vf12, 0x0(%1)\n" "vmul.xyzw vf13, vf11, vf12\n" "vaddy.x vf13, vf13, vf13y\n" "vaddz.x vf13, vf13, vf13z\n" "vsubx.w vf13, vf13, vf13x\n" "vmulw.xyz vf14, vf12, vf11w\n" "vmulw.xyz vf15, vf11, vf12w\n" "vopmula.xyz ACC, vf12, vf11\n" "vopmsub.xyz vf16, vf11, vf12\n" "vadd.xyz vf13, vf14, vf15\n" "vadd.xyz vf13, vf13, vf16\n" "sqc2 vf13, 0x0(%1)\n" : : "r"(a), "r"(b) : "memory")

#define QROT "vaddw.xyz vf12, vf0, vf0w\n" \
             "lqc2 vf11, 0x0(%1)\n" \
             "vmr32.w vf14, vf0\n" \
             "vmr32.w vf15, vf0\n" \
             "vmr32.w vf16, vf0\n" \
             "vopmula.xyz ACC, vf11, vf12\n" \
             "vmadd.xyz vf11, vf0, vf0\n" \
             "vmadd.xyz vf10, vf11, vf12\n" \
             "vmul.xyz vf13, vf11, vf10\n" \
             "vopmula.xyz ACC, vf11, vf10\n" \
             "vmaddw.xyz vf15, vf10, vf11w\n" \
             "vmsubw.xyz vf16, vf10, vf11w\n" \
             "vopmula.xyz ACC, vf13, vf12\n" \
             "vmadd.xyz vf17, vf13, vf12\n" \
             "vopmula.xyz ACC, vf15, vf12\n" \
             "vmadd.xyz vf15, vf0, vf0\n" \
             "vsub.xyz vf14, vf12, vf17\n" \
             "vmove.yz vf17, vf14\n" \
             "vmove.y vf14, vf16\n" \
             "vmove.y vf16, vf15\n" \
             "vmove.y vf15, vf17\n" \
             "vmove.z vf14, vf15\n" \
             "vmove.z vf15, vf16\n" \
             "vmove.z vf16, vf17\n" \
             "vmulax.xyzw ACC, vf14, vf8x\n" \
             "vmadday.xyzw ACC, vf15, vf8y\n" \
             "vmaddaz.xyzw ACC, vf16, vf8z\n"

#define quatRot(v, q) __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n" QROT "vmaddw.xyzw vf10, vf0, vf8w\n" "sqc2 vf10, 0x0(%0)\n" : : "r"(v), "r"(q) : "memory")

#define quatRotAdd(v, q, t) __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n" "lqc2 vf18, 0x0(%2)\n" "vmove.w vf18, vf0\n" QROT "vmaddw.xyzw vf10, vf18, vf8w\n" "sqc2 vf10, 0x0(%0)\n" : : "r"(v), "r"(q), "r"(t))

#define vecAddXYZ(d, a) __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n" "lqc2 vf6, 0x0(%1)\n" "vadd.xyz vf5, vf5, vf6\n" "sqc2 vf5, 0x0(%0)\n" : : "r"(d), "r"(a) : "memory")

static inline void getMotionFloatFrame(Vec4 *out, Motion *m, int sel, float frame)
{
    float orig = frame;
    if (m->frames == 1) {
        int i = (int)frame;
        frame -= (float)i;
    } else {
        int last = m->frames - 1;
        frame -= (float)(last * (int)(frame / (float)last));
    }
    if (frame == 0.0f && orig > 0.0f)
        frame = (float)(m->frames - 1);
    GetMotionFloatFrameNoCaribration(out, m, sel, frame);
}

static inline int findOpt(Motion *m, int id)
{
    int i;
    int n = m->nopt;
    unsigned char *p = m->optIds;
    for (i = 0; i < n; i++) {
        if (*p++ == id)
            return i;
    }
    return -1;
}

int GetMotionDirectResourceNodeQuaternionPosFloatFrame(Vec4 *q, Vec4 *pos, Cls *cls, Motion *m, int node, float frame)
{
    Vec4 buf;
    Vec4 qa;
    Vec4 pa;
    int parent;
    int i;
    int j;
    int k;
    Vec4 *pq;
    register Vec4 *pp asm("$5");

    if (node > 0 && (node & 0x10000)) {
        node &= ~0x10000;
        parent = ((Opt *)((char *)cls->opts + (node << 6)))->parent;
        i = findOpt(m, node);
        if (i >= 0) {
            func_00032E98(q, pos, &buf, &m->options[i], m->frames, frame);
            if (parent >= 0) {
                Vec4 arr[m->nnodes];
                getMotionFloatFrame(arr, m, m->nnodes, frame);
                pq = &qa;
                j = parent;
                __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(pq) : "memory");
                for (; j != -1; j = cls->nodes[j].parent)
                    quatMulInto((Vec4 *)((j << 4) + (int)arr), pq);
                k = parent;
                pa.q = ZeroPoint.q;
                pp = &pa;
                for (; k != -1; k = cls->nodes[k].parent) {
                    quatRot(pp, (Vec4 *)((k << 4) + (int)arr));
                    vecAddXYZ(pp, &cls->nodes[k].pos);
                }
                { register Vec4 *t asm("$2") = &qa; quatRotAdd(pos, t, pp); }
                quatMulInto(&qa, q);
                return 1;
            }
        }
    }
    return 0;
}
#endif
