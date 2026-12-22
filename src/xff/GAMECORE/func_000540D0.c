/* Keeps the layout object of entry idx of B_0018AD70 on o: turns it to o's yaw (+0x30 cosine, +0x34 its sign) and
 * places it so that the owner's offset lands on o's position. An entry whose layout is gone is cleared.
 * Needs -fno-strict-aliasing (config/ee_cflags.json). */
typedef int s128 __attribute__((mode(TI)));
typedef union {
    s128 q;
    float f[4];
} Vec4;
typedef struct {
    float x, y, z, w;
} V4h __attribute__((aligned(8)));
typedef struct {
    long lo;
    long hi;
} Pair;
typedef struct {
    int a;
    int b;
    int id;
    int c;
    int flag;
} Entry;

#define F(b, o) (*(float *)((char *)(b) + (o)))
#define P(b, o) (*(char **)((char *)(b) + (o)))

extern Entry B_0018AD70[25];
extern char *GetLayoutClass(int);
extern void *memset(void *, int, unsigned int);
extern void UpdateLayoutClassPastGeometry(char *);
extern void UpdateLayoutClassGeometry(char *);
extern void SetQuaternionByCosineAxisRotateVWithNoRegularize(void *, void *, float);

/* vf14-vf16 = the rotation matrix of the quaternion at %1 */
#define QUAT_MATRIX                                             \
    "vaddw.xyz vf12, vf0, vf0w\n"                               \
    "lqc2 vf11, 0x0(%1)\n"                                      \
    "vmr32.w vf14, vf0\n"                                       \
    "vmr32.w vf15, vf0\n"                                       \
    "vmr32.w vf16, vf0\n"                                       \
    "vopmula.xyz ACC, vf11, vf12\n"                             \
    "vmadd.xyz vf11, vf0, vf0\n"                                \
    "vmadd.xyz vf10, vf11, vf12\n"                              \
    "vmul.xyz vf13, vf11, vf10\n"                               \
    "vopmula.xyz ACC, vf11, vf10\n"                             \
    "vmaddw.xyz vf15, vf10, vf11w\n"                            \
    "vmsubw.xyz vf16, vf10, vf11w\n"                            \
    "vopmula.xyz ACC, vf13, vf12\n"                             \
    "vmadd.xyz vf17, vf13, vf12\n"                              \
    "vopmula.xyz ACC, vf15, vf12\n"                             \
    "vmadd.xyz vf15, vf0, vf0\n"                                \
    "vsub.xyz vf14, vf12, vf17\n"                               \
    "vmove.yz vf17, vf14\n"                                     \
    "vmove.y vf14, vf16\n"                                      \
    "vmove.y vf16, vf15\n"                                      \
    "vmove.y vf15, vf17\n"                                      \
    "vmove.z vf14, vf15\n"                                      \
    "vmove.z vf15, vf16\n"                                      \
    "vmove.z vf16, vf17\n"

static inline void rotate(void *v, void *quat)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n" QUAT_MATRIX
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(v), "r"(quat) : "memory");
}

static inline void subtract(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         : : "r"(a), "r"(b), "r"(out) : "memory");
}

static inline void quatPosToMatrix(void *m, void *quat, void *pos)
{
    __asm__ __volatile__(QUAT_MATRIX
                         "sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         : : "r"(m), "r"(quat) : "memory");
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(m), "r"(pos));
}

static inline void clearEntry(int id)
{
    int i;

    for (i = 0; i < 25; i++) {
        if (B_0018AD70[i].id == id) {
            B_0018AD70[i].a = 0;
            B_0018AD70[i].id = 0;
            B_0018AD70[i].c = 0;
            B_0018AD70[i].flag = 1;
            break;
        }
    }
}

static void func_000540D0(char *o, int idx)
{
    char *layout = GetLayoutClass(B_0018AD70[idx].id);

    if (layout != 0) {
        if (B_0018AD70[idx].flag != 0) {
            Vec4 axis;
            Vec4 quat;
            Vec4 offset;
            V4h t;
            Vec4 *v;
            long hi;
            float y;

            memset(&axis, 0, 0x10);
            axis.f[1] = 1.0f;
            UpdateLayoutClassPastGeometry(layout);
            y = axis.f[1];
            if (F(o, 0x34) < 0.0f)
                y = -y;
            axis.f[1] = y;
            SetQuaternionByCosineAxisRotateVWithNoRegularize(&quat, &axis, F(o, 0x30));
            /* The empty asms keep these stores ahead of the loads after them. */
            **(s128 **)(layout + 0x13C) = quat.q;
            __asm__("" : "+m"(quat));
            t.x = F(P(P(o, 0), 0x114), 0x70);
            t.y = 0.0f;
            t.z = F(P(P(o, 0), 0x114), 0x74);
            t.w = 0.0f;
            ((Pair *)&offset)->lo = ((Pair *)&t)->lo;
            hi = ((Pair *)&t)->hi;
            __asm__("" : "+r"(hi));
            ((Pair *)&offset)->hi = hi;
            v = &offset;
            __asm__("" : "+r"(v));
            rotate(v, P(layout, 0x13C));
            subtract(P(layout, 0x134), o + 0x20, &offset);
            quatPosToMatrix(P(layout, 0x158), P(layout, 0x13C), P(layout, 0x134));
            UpdateLayoutClassGeometry(layout);
        }
    } else {
        clearEntry(B_0018AD70[idx].id);
    }
}
