#define MAX3(x, y, z) ((x) > (y) ? ((x) > (z) ? (x) : (z)) : ((z) < (y) ? (y) : (z)))
#define FIELD(p, type, offset) (*(type *)((char *)(p) + (offset)))

typedef int s128 __attribute__((mode(TI)));

typedef struct {
    s128 quat;
    s128 pos;
} QuatPos;

typedef union {
    s128 q;
    char *p[4];
} QU;

typedef void (*Callback)(void *);

extern char rootPtn[];
extern s128 ZeroVector;
extern s128 ZeroPoint;
extern s128 XUnitVector;
extern s128 All1Vector;

extern char *GetScriptLayoutClass(void *);
extern void *dynamic_cast_to_camera_obj(void *);
extern char *get_camera_obj_layout_class(void *);
extern char *GetLightClass(void *);
extern char *GetLayoutClass(void *);
extern long iosGetTCount(void);
extern char *iosMallocAlign(void *, int, int);
extern void iosGetScaleInverseVector(void *, void *);
extern void func_000746A0(void *, char *);
extern void func_000748C0(unsigned char *);
extern void InitSortObj(char *, void *);
extern int InitCollisionWork(void *, int, void *, int);
extern int GetCollisionWorkSize(int);
extern void EntryObjectManagerCollisionGroup(void *, int);
extern int createScriptObj(void *, void *, void *, int, int, int, int, int);
extern void InitGeometryPointer(void *);
extern void *GetGeometryPointerObject(void *);
extern void GetGeometryPointerQuatPos(void *, void *);
extern void CopyGeometryPointer(void *, void *);
extern void InitTwoWayLink(void *, void *);
extern int DeleteTwoWayLink(void *);
extern int AddTwoWayLinkNext(void *, void *);
extern void UpdateLayoutClassSimpleGeometry(char *, float);
extern void CopyMultiMatrix(int, int, short);
extern int InitClothWork(void *, void *, char *);

static inline char *layoutClass(unsigned char *o)
{
    switch (o[8]) {
    case 0xA:
        return (char *)o + 0x20;
    case 0xB:
        return GetScriptLayoutClass(o) + 0x70;
    case 0x11:
        return get_camera_obj_layout_class(dynamic_cast_to_camera_obj(o));
    case 0x13:
        return GetLightClass(o);
    case 9:
    case 0xD:
    case 0x16:
        return (char *)o + 0x90;
    default:
        return 0;
    }
}

#define VU_ADD_XYZ(dst, v)                          \
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"      \
                         "lqc2 vf6, 0x0(%1)\n"      \
                         "vadd.xyz vf5, vf5, vf6\n" \
                         "sqc2 vf5, 0x0(%0)\n"      \
                         :                          \
                         : "r"(dst), "r"(v)         \
                         : "memory")

#define VU_QUAT_MUL(dst, a, b)                            \
    __asm__ __volatile__("lqc2 vf11, 0x0(%1)\n"           \
                         "lqc2 vf12, 0x0(%2)\n"           \
                         "vmul.xyzw vf13, vf11, vf12\n"   \
                         "vaddy.x vf13, vf13, vf13y\n"    \
                         "vaddz.x vf13, vf13, vf13z\n"    \
                         "vsubx.w vf13, vf13, vf13x\n"    \
                         "vmulw.xyz vf14, vf12, vf11w\n"  \
                         "vmulw.xyz vf15, vf11, vf12w\n"  \
                         "vopmula.xyz ACC, vf12, vf11\n"  \
                         "vopmsub.xyz vf16, vf11, vf12\n" \
                         "vadd.xyz vf13, vf14, vf15\n"    \
                         "vadd.xyz vf13, vf13, vf16\n"    \
                         "sqc2 vf13, 0x0(%0)\n"           \
                         :                                \
                         : "r"(dst), "r"(a), "r"(b)       \
                         : "memory")

static inline void quatRotate(float *out, float *quat, float *v)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%2)\n"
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
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(quat), "r"(v));
}

/* UpdateLayoutClassParentGeometry, inlined. */
static inline int updateParentGeometry(char *l, float *offset, float *local)
{
    QuatPos qp;
    s128 tmp;
    int ok;
    void *obj;
    char *lay;

    if (*(char **)(l + 0x19C) != 0)
        *(char *)(*(char **)(l + 0x19C) + 0x8C) = 0;
    if (*(int *)(l + 0x124) != 0) {
        GetGeometryPointerQuatPos(&qp, l + 0xC0);
        (*(QU **)(l + 0x134))->q = qp.pos;
        if (offset != 0)
            VU_ADD_XYZ(*(char **)(l + 0x134), offset);
        VU_QUAT_MUL(*(char **)(l + 0x13C), &qp.quat, l + 0x60);
        if (local != 0) {
            quatRotate((float *)&tmp, *(float **)(l + 0x13C), local);
            {
                register char *d asm("$2") = *(char **)(l + 0x134);
                register s128 *t asm("$3") = &tmp;
                VU_ADD_XYZ(d, t);
            }
        }
        obj = GetGeometryPointerObject(l + 0xC0);
        if (obj != 0) {
            lay = GetLayoutClass(obj);
            if (lay != 0) {
                char *st = *(char **)(lay + 0x19C);
                if (st != 0) {
                    if (*(char *)(st + 0x8C) != 0) {
                        **(s128 **)(l + 0x138) = **(s128 **)(l + 0x134);
                        ok = 1;
                    } else
                        ok = 0;
                } else
                    ok = 0;
            } else
                ok = 0;
        } else
            ok = 0;
        if (ok != 0) {
            if (*(char **)(l + 0x19C) != 0)
                *(char *)(*(char **)(l + 0x19C) + 0x8C) = 1;
            return 1;
        }
        return 0;
    }
    return 0;
}

/* ForceParentLayoutObj, inlined. */
static inline int forceParent(void *object, void *geometry)
{
    char *layout = GetLayoutClass(object);
    void *newParent = GetGeometryPointerObject(geometry);
    char *storedGeometry = layout + 0xC0;
    void *oldParent = GetGeometryPointerObject(storedGeometry);

    CopyGeometryPointer(storedGeometry, geometry);
    if (FIELD(layout, int, 0x124) == 0) {
        FIELD(layout, int, 0x124) = 1;
    } else {
        if (oldParent == newParent)
            return 0;
        DeleteTwoWayLink(layout + 0x100);
    }
    __asm__("" : : "r"(object)); /* Raises the allocation priority of object. */
    if (newParent != 0) {
        char *parentLayout = GetLayoutClass(newParent);

        AddTwoWayLinkNext(parentLayout + 0x10C, layout + 0x100);
    }
    return 0;
}

static inline void initSort(unsigned char *object, char *definition)
{
    char *layout = layoutClass(object);
    void *heap = *(void **)object;

    int sorts = 0;

    if (FIELD(definition, int, 0x78) != 0 || FIELD(definition, int, 0xC) != 0 ||
        FIELD(definition, int, 0x10) != 0 || FIELD(definition, int, 8) != 0)
        sorts = 1;
    if (sorts) {
        char *sort = iosMallocAlign(heap, 0xF0, 0x10);

        FIELD(layout, char *, 0x140) = sort;
        InitSortObj(sort, object);
        FIELD(sort, int, 0xD0) = FIELD(definition, int, 0x60);
        FIELD(sort, int, 0xD4) = FIELD(definition, int, 0x64);
        FIELD(sort, int, 0xD8) = FIELD(definition, int, 0x68);
        FIELD(sort, int, 0xDC) = 0;
        FIELD(sort, int, 0xE0) = FIELD(definition, int, 0x6C);
    } else {
        FIELD(layout, int, 0x140) = 0xDEADFACE;
    }
}

static inline void setCollisionWork(unsigned char *object, int work)
{
    char *layout = layoutClass(object);

    FIELD(layout, int, 0x174) = work;
    FIELD(layout, char, 0x1BB) = 1;
    FIELD(layout, int, 0x148) =
        GetCollisionWorkSize(FIELD(FIELD(layout, char *, 0x184), int, 0x20));
    EntryObjectManagerCollisionGroup(object, FIELD(layout, int, 0x17C));
}

static inline void waitCollisionWork(unsigned char *object)
{
    char *layout = layoutClass(object);

    FIELD(layout, int, 0x174) =
        createScriptObj(func_000748C0, object, rootPtn, 0x1000, 0, 1, 0, 0) | 0x80000000;
}

static inline int hasSwitch(char *definition)
{
    if (FIELD(definition, int, 0x40) == 0 && FIELD(definition, int, 0x44) == 0 &&
        FIELD(definition, int, 0x48) == 0)
        return 0;
    return 1;
}

static inline void resetDynamics(char *layout)
{
    if (FIELD(layout, char *, 0x19C) != 0) {
        FIELD(FIELD(layout, char *, 0x19C), char, 0x8D) = 0;
        FIELD(FIELD(layout, char *, 0x19C), char, 0x8E) = 0;
        FIELD(FIELD(layout, char *, 0x19C), int, 0x88) = 0;
        FIELD(FIELD(layout, char *, 0x19C), s128, 0) = ZeroVector;
        FIELD(FIELD(layout, char *, 0x19C), s128, 0x10) = ZeroVector;
        FIELD(FIELD(layout, char *, 0x19C), s128, 0x20) = ZeroPoint;
        FIELD(FIELD(layout, char *, 0x19C), s128, 0x30) = ZeroVector;
        FIELD(FIELD(layout, char *, 0x19C), s128, 0x60) = ZeroVector;
        FIELD(FIELD(layout, char *, 0x19C), s128, 0x70) = ZeroVector;
        FIELD(FIELD(layout, char *, 0x19C), int, 0x80) = 0;
        FIELD(FIELD(layout, char *, 0x19C), int, 0x84) = 0;
        FIELD(FIELD(layout, char *, 0x19C), int, 0x50) = 0;
        FIELD(FIELD(layout, char *, 0x19C), s128, 0x40) = XUnitVector;
        FIELD(FIELD(layout, char *, 0x19C), char, 0x8C) = 0;
    }
}

/* Takes over the parent's cloth movement. */
static inline void inheritMovement(unsigned char *object)
{
    char *layout = layoutClass(object);

    if (FIELD(layout, int, 0x180) != 0) {
        char *parent = layoutClass(FIELD(layout, unsigned char *, 0x194));

        if (FIELD(parent, char *, 0x19C) != 0) {
            FIELD(FIELD(layout, char *, 0x19C), float, 0x80) =
                FIELD(FIELD(parent, char *, 0x19C), float, 0x80);
            FIELD(FIELD(layout, char *, 0x19C), float, 0x84) =
                FIELD(FIELD(parent, char *, 0x19C), float, 0x84);
            FIELD(FIELD(layout, char *, 0x19C), s128, 0x60) =
                FIELD(FIELD(parent, char *, 0x19C), s128, 0x60);
            FIELD(FIELD(layout, char *, 0x19C), s128, 0x70) =
                FIELD(FIELD(parent, char *, 0x19C), s128, 0x70);
        } else {
            FIELD(FIELD(layout, char *, 0x19C), int, 0x80) = 0;
            FIELD(FIELD(layout, char *, 0x19C), int, 0x84) = 0;
            FIELD(FIELD(layout, char *, 0x19C), s128, 0x60) = ZeroVector;
            FIELD(FIELD(layout, char *, 0x19C), s128, 0x70) = ZeroVector;
        }
    }
}

/* Initializes a layout object's layout class from its definition: model, sorting, collision, parent
 * link, movement state and cloth. */
static void func_00074A78(unsigned char *object, char *definition, int followParent)
{
    void *heap = *(void **)object;
    char *layout = layoutClass(object);

    iosGetTCount();
    if (FIELD(definition, int, 0x38) != 0 || FIELD(definition, int, 0xC) != 0)
        FIELD(layout, char *, 0x19C) = iosMallocAlign(heap, 0x90, 0x10);
    else
        FIELD(layout, char *, 0x19C) = 0;
    if (hasSwitch(definition) == 1)
        FIELD(layout, char *, 0x1A8) = iosMallocAlign(heap, 0x10, 0x10);
    else
        FIELD(layout, char *, 0x1A8) = 0;
    FIELD(layout, int, 0x130) = FIELD(definition, int, 0);
    func_000746A0(object, definition);
    initSort(object, definition);
    FIELD(layout, s128, 0x70) = *FIELD(layout, s128 *, 0x134);
    FIELD(layout, s128, 0x30) = ZeroVector;
    FIELD(layout, s128, 0x60) = *FIELD(layout, s128 *, 0x13C);
    {
        s128 *scale = FIELD(definition, s128 *, 0x34);

        if (scale == 0)
            scale = &All1Vector;
        FIELD(layout, s128, 0x90) = *scale;
    }
    FIELD(layout, float, 0x9C) =
        MAX3(FIELD(layout, float, 0x90), FIELD(layout, float, 0x94), FIELD(layout, float, 0x98));
    iosGetScaleInverseVector(layout + 0xA0, layout + 0x90);
    FIELD(layout, int, 0x148) = 0;
    FIELD(layout, int, 0x14C) = 0;
    FIELD(layout, int, 0x1A0) = FIELD(definition, int, 0x20);
    FIELD(layout, char *, 0x17C) = FIELD(definition, char *, 0x14);
    FIELD(layout, char, 0x1BB) = 0;
    FIELD(layout, int, 0x174) = 0;
    FIELD(layout, int, 0x184) = 0;
    iosGetTCount();
    if (FIELD(definition, char *, 0x14) != 0) {
        FIELD(layout, char *, 0x184) = FIELD(FIELD(definition, char *, 0x14), char *, 8);
        if (FIELD(FIELD(definition, char *, 0x14), char, 0xE) != 0) {
            int work = InitCollisionWork(rootPtn, FIELD(FIELD(layout, char *, 0x184), int, 0x20),
                                         layout, 1);

            if (work != 0)
                setCollisionWork(object, work);
            else
                waitCollisionWork(object);
        } else {
            int work = InitCollisionWork(rootPtn, FIELD(FIELD(layout, char *, 0x184), int, 0x20),
                                         layout, 0);

            if (work != 0)
                setCollisionWork(object, work);
        }
    }
    FIELD(layout, char, 0x1BA) = 0;
    FIELD(layout, int, 0x124) = 0;
    InitGeometryPointer(layout + 0xC0);
    InitTwoWayLink(layout + 0x100, object);
    InitTwoWayLink(layout + 0x10C, object);
    if (FIELD(definition, void *, 0x24) != 0)
        forceParent(object, FIELD(definition, void *, 0x24));
    InitTwoWayLink(layout + 0x118, object);
    FIELD(layout, s128, 0x40) = *FIELD(layout, s128 *, 0x134);
    FIELD(layout, s128, 0x80) = *FIELD(layout, s128 *, 0x13C);
    FIELD(layout, char, 0x1B6) = 0;
    FIELD(layout, char, 0x1B7) = 0;
    if (FIELD(definition, Callback, 0x58) != 0)
        FIELD(definition, Callback, 0x58)(object);
    FIELD(layout, int, 0x188) = FIELD(definition, int, 0x5C);
    FIELD(layout, int, 0x18C) = FIELD(definition, int, 0x70);
    FIELD(layout, char, 0x1B8) = 1;
    FIELD(layout, short, 0x1B4) = FIELD(definition, int, 4);
    resetDynamics(layout);
    if (FIELD(layout, char *, 0x1A8) != 0) {
        FIELD(FIELD(layout, char *, 0x1A8), int, 0) = FIELD(definition, int, 0x44);
        FIELD(FIELD(layout, char *, 0x1A8), int, 4) = FIELD(definition, int, 0x48);
        FIELD(FIELD(layout, char *, 0x1A8), int, 8) = FIELD(definition, int, 0x4C);
        FIELD(FIELD(layout, char *, 0x1A8), float, 0xC) = FIELD(definition, float, 0x50);
    }
    FIELD(layout, int, 0x1AC) = 0;
    if (followParent && FIELD(layout, int, 0x124) != 0)
        updateParentGeometry(layout, (float *)&ZeroVector, (float *)&ZeroVector);
    UpdateLayoutClassSimpleGeometry(layout, 0.0f);
    *FIELD(layout, s128 *, 0x138) = *FIELD(layout, s128 *, 0x134);
    FIELD(layout, s128, 0xB0) = FIELD(layout, s128, 0xA0);
    if (FIELD(layout, unsigned char, 0x1BC) & 0x20)
        CopyMultiMatrix(FIELD(layout, int, 0x168), FIELD(layout, int, 0x164),
                        FIELD(layout, short, 0x1B4));
    UpdateLayoutClassSimpleGeometry(layout, 0.0f);
    FIELD(layout, int, 0x180) = 0;
    if (FIELD(definition, char *, 0xC) != 0) {
        FIELD(layout, int, 0x180) =
            FIELD(FIELD(FIELD(definition, char *, 0xC), char *, 8), int, 0x20);
        if (FIELD(layout, void *, 0x194) != 0)
            inheritMovement(object);
        FIELD(layout, int, 0x178) = InitClothWork(heap, object, FIELD(definition, char *, 0xC));
    }
    FIELD(layout, int, 0x1A4) = FIELD(definition, int, 0x54);
    FIELD(layout, int, 0x190) = FIELD(definition, int, 0x74);
    FIELD(layout, char, 0x150) = 0;
    FIELD(layout, char, 0x151) = 0;
}
