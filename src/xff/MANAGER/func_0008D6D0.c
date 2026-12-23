typedef int s128 __attribute__((mode(TI)));
typedef union {
    float f[4];
    s128 q;
} Vec4;

#define FIELD(p, type, offset) (*(type *)((char *)(p) + (offset)))

/* What a node's frames are: the resource they play and how. */
typedef struct FrameKind {
    int pad0;
    int res;
    signed char mode;
    signed char pad9;
    signed char flag;
    signed char padB;
} FrameKind;

extern const Vec4 RO_00140330; /* {1, 1, 1, 1}, shared with update_camera_region_geometry */
extern Vec4 IdentityQuaternion;
extern Vec4 ZeroPoint;
extern Vec4 XUnitVector;
extern int *ScriptCtrlDef_SCRGflagOnStart;

extern char *GetLayoutClass(void *);
extern void GetMotionNodeQuaternionPosToolCoord(Vec4 *, Vec4 *, void *, int, int);
extern void SetQuaternionByAxisRotateVWithNoRegularize(Vec4 *, int, Vec4 *);
extern void SetGeometryPointerNodePosState(void *, void *, int, Vec4 *, Vec4 *);
extern int ForceParentLayoutObj(void *, void *);
extern int UpdateLayoutClassParentGeometry(char *, Vec4 *, Vec4 *);
extern void CharaCtrlSetOutsideScriptCtrlStatus(void *, int);
extern void SetLayoutClassScaleElem(char *, void *, int);
extern int SequenceKickCameraVibration(int, void *);
extern int KickParticleGetResourceId(void *);
extern int set_npe_blend_ratio_particle_emitter(int, int, float);
extern int IsEnvelopeFogType(void *);
extern int IsEnvelopeGlobalLightType(void *);
extern int IsEnvelopeDistantLightType(void *, void *);
extern int IsEnvelopeGameLightType(void *);
extern void UpdateFogCol(void *, void *);
extern void UpdateFogAnim(void *, void *);
extern void UpdateGlobalLightInRange(void *, void *);
extern void UpdateGlobalLightOutRange(void *, void *);
extern void UpdateGlobalLightAmbient(void *, void *);
extern void UpdateGlobalLightDistant(void *, void *);
extern void UpdateGameLight(void *, void *);
extern void UpdateClipGameLight(void *, void *);

extern void updateObjectGeo(void *, void *, int, char *, int, int, int, float);
extern void updateDamageGeo(void *, void *, int, char *, int, int, float);
extern void updateWindGeo(void *, void *, int, char *, int, int);
extern void updateWindBoxGeo(void *, void *, int, char *, int, int);
extern void updateVolumeShapePQSGeo(void *, void *, int, char *, int, int, void *);
extern void func_000895D8(void *, void *, int, char *, int);
extern void updateParticleGeo(int, void *, void *, void *, int, char *, int, void *, int, int,
                              void *, void *);
extern void updateSEGeo(int, void *, void *, void *, int, char *, int, int);
extern int func_000912A0(int, int, void *, void *, void *);
extern int func_000913D0(int, int, void *, void *, void *);
extern void func_00089910(int, int, void *, void *, void *, int, Vec4 *, Vec4 *, Vec4 *, float);
extern int kickLWS(int, void *, void *, int, int, void *);
extern void func_00091688();
extern void kickEffect();
extern void kickParticle();
extern void particleOnOff();

static inline void quatMatrix(void *dst0, void *q, void *t)
{
    void *dst = dst0;
    void *qq = q;
    void *tt = t;
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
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
                         "sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         :
                         : "r"(dst0), "r"(qq)
                         : "memory");
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         :
                         : "r"(dst), "r"(tt)
                         : "memory");
}

/* Listing qq twice gives it the Original's register. */
static inline void worldMatrix(void *dst0, void *q, void *t)
{
    void *dst = dst0;
    void *qq = q;
    void *tt = t;
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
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
                         "sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         :
                         : "r"(dst), "r"(qq), "r"(qq)
                         : "memory");
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         :
                         : "r"(dst), "r"(tt)
                         : "memory");
}

static inline void quatMul(void *dst, void *a, void *b)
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
                         : "r"(dst), "r"(a), "r"(b)
                         : "memory");
}

static inline void quatNormalize(void *dst, void *a)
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
                         :
                         : "r"(dst), "r"(a)
                         : "memory");
}

static inline void applyMatrix(void *dst, void *m, void *v)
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
                         : "r"(dst), "r"(m), "r"(v)
                         : "memory");
}

static inline void vecMul(void *dst, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vmul.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(dst), "r"(a), "r"(b)
                         : "memory");
}

/* out = v turned by q and moved by t. */
static inline void quatTransform(void *out, void *q, void *t, void *v)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n"
                         "lqc2 vf18, 0x0(%0)\n"
                         "vmove.w vf18, vf0\n"
                         :
                         : "r"(t), "r"(v));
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
                         :
                         : "r"(q));
    __asm__ __volatile__("vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf18, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         :
                         : "r"(out));
}

static inline float lengthSquared(void *v)
{
    float r;

    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r)
                         : "r"(v)
                         : "$2");
    return r;
}

/* Places something relative to a node of the target. */
static inline void placeOnNode(Vec4 *rot, Vec4 *pos, void *target, int node, void *offq, void *offv)
{
    Vec4 m[4];
    Vec4 q;
    Vec4 p;
    Vec4 *mtx;
    Vec4 *quat;
    char *l = GetLayoutClass(target);

    if (node >= 0 && (node <= 0 || !(node & 0x10000))) {
        quat = FIELD(l, Vec4 *, 0x154) + node;
        mtx = FIELD(l, Vec4 *, 0x15C) + node * 4;
    } else {
        quat = &q;
        GetMotionNodeQuaternionPosToolCoord(quat, &p, target, node, 1);
        mtx = m;
        quatMatrix(mtx, quat, &p);
    }
    quatMul(rot, quat, offq);
    quatNormalize(rot, rot);
    applyMatrix(pos, mtx, offv);
}

/* The same, but the matrix pointer is set before the call, as case 29 needs. */
static inline void findOnNode(Vec4 *rot, Vec4 *pos, void *target, int node, void *offq, void *offv)
{
    Vec4 m[4];
    Vec4 q;
    Vec4 p;
    Vec4 *mtx;
    Vec4 *quat;
    char *l = GetLayoutClass(target);

    if (node >= 0 && (node <= 0 || !(node & 0x10000))) {
        quat = FIELD(l, Vec4 *, 0x154) + node;
        mtx = FIELD(l, Vec4 *, 0x15C) + node * 4;
    } else {
        quat = &q;
        mtx = m;
        GetMotionNodeQuaternionPosToolCoord(quat, &p, target, node, 1);
        worldMatrix(mtx, quat, &p);
    }
    quatMul(rot, quat, offq);
    __asm__("" : : "r"(quat)); /* gives quat the saved register the Original uses */
    quatNormalize(rot, rot);
    applyMatrix(pos, mtx, offv);
}

static inline void updateCamVibGeo(void *obj, void *target, int node, char *geo, int res, int mode)
{
    char *lc = GetLayoutClass(obj);
    Vec4 *pos = FIELD(lc, Vec4 *, 0x134);
    char *l = GetLayoutClass(target);
    Vec4 *mtx;

    if (node > 0 && !(node & 0x10000)) {
        mtx = FIELD(l, Vec4 *, 0x15C) + node * 4;
    } else {
        Vec4 m[4];
        Vec4 p;
        Vec4 q;

        mtx = m;
        GetMotionNodeQuaternionPosToolCoord(&q, &p, target, node, 1);
        quatMatrix(mtx, &q, &p);
    }
    applyMatrix(pos, mtx, geo);
    worldMatrix(FIELD(lc, void *, 0x158), FIELD(lc, void *, 0x13C), FIELD(lc, void *, 0x134));
    if (mode == 0 && FIELD(geo, signed char, 0x20)) {
        int gp[16];

        SetGeometryPointerNodePosState(gp, obj, 0, &IdentityQuaternion, &ZeroPoint);
        SequenceKickCameraVibration(res, gp);
    }
}

/* Turns the layout half a revolution about X. */
static inline void turnAround(char *lc)
{
    Vec4 r;
    void *rot = FIELD(lc, void *, 0x13C);

    SetQuaternionByAxisRotateVWithNoRegularize(&r, -0x8000, &XUnitVector);
    quatMul(rot, rot, &r);
}

static inline void updateNodeGeoA(int work, int res, void *chr, void *obj, void *target, int node,
                                  char *geo)
{
    char *lc = GetLayoutClass(obj);

    placeOnNode(FIELD(lc, Vec4 *, 0x13C), FIELD(lc, Vec4 *, 0x134), target, node, geo + 0x10, geo);
    turnAround(lc);
    worldMatrix(FIELD(lc, void *, 0x158), FIELD(lc, void *, 0x13C), FIELD(lc, void *, 0x134));
    func_000912A0(work, res, chr, obj, target);
}

static inline void updateNodeGeoB(int work, int res, void *chr, void *obj, void *target, int node,
                                  char *geo)
{
    char *lc = GetLayoutClass(obj);

    placeOnNode(FIELD(lc, Vec4 *, 0x13C), FIELD(lc, Vec4 *, 0x134), target, node, geo + 0x10, geo);
    turnAround(lc);
    worldMatrix(FIELD(lc, void *, 0x158), FIELD(lc, void *, 0x13C), FIELD(lc, void *, 0x134));
    func_000913D0(work, res, chr, obj, target);
}

static inline void updateNodeGeoC(int work, int res, int flag, void *chr, void *obj, void *target,
                                  int node, char *geo)
{
    Vec4 pos;
    Vec4 tip;
    Vec4 rot;
    float size;

    findOnNode(&rot, &pos, target, node, geo + 0x10, geo);
    quatTransform(&tip, &rot, &pos, geo + 0x20);
    size = lengthSquared(geo + 0x20);
    func_00089910(work, res, chr, obj, target, flag, &pos, &rot, &tip, size);
}

static inline void updateLWSGeo(int work, int res, void *chr, void *obj, void *target, int node,
                                char *geo, int arg)
{
    char *lc = GetLayoutClass(obj);

    placeOnNode(FIELD(lc, Vec4 *, 0x13C), FIELD(lc, Vec4 *, 0x134), target, node, geo + 0x20,
                geo + 0x10);
    worldMatrix(FIELD(lc, void *, 0x158), FIELD(lc, void *, 0x13C), FIELD(lc, void *, 0x134));
    if (FIELD(geo, signed char, 0x30) && res) {
        int gp[16];

        SetGeometryPointerNodePosState(gp, obj, 0, &IdentityQuaternion, &ZeroPoint);
        kickLWS(res, chr, target, arg, work, gp);
    }
}

static inline void updateSimpleGeo(void *obj, void *target, int node, char *geo)
{
    char *lc = GetLayoutClass(obj);

    placeOnNode(FIELD(lc, Vec4 *, 0x13C), FIELD(lc, Vec4 *, 0x134), target, node, geo + 0x20,
                geo + 0x10);
}

static inline void updateChildGeo(void *obj, void *target, char *geo)
{
    char *offset = geo + 0x10;
    char *t = GetLayoutClass(target);
    char *lc = GetLayoutClass(obj);

    quatMul(FIELD(lc, void *, 0x13C), FIELD(t, void *, 0x13C), geo + 0x20);
    applyMatrix(FIELD(lc, void *, 0x134), FIELD(t, void *, 0x158), offset);
    SetLayoutClassScaleElem(lc, geo + 0x30, 1);
}

static inline void updateFogColGeo(void *env, void *target, char *geo)
{
    char *lc = GetLayoutClass(target);

    if (env && (IsEnvelopeFogType(env) || FIELD(lc, int, 0x124)))
        UpdateFogCol(env, geo);
}

/* Turns a light's or fog's own place into world coordinates. */
static inline void toWorld(char *l, char *geo)
{
    quatMul(geo + 0x20, FIELD(l, void *, 0x13C), geo + 0x20);
    applyMatrix(geo + 0x10, FIELD(l, void *, 0x158), geo + 0x10);
}

static inline void placeScaled(Vec4 *rot, Vec4 *pos, Vec4 *out, void *target, int node, void *offq,
                               void *offv, Vec4 *size)
{
    placeOnNode(rot, pos, target, node, offq, offv);
    out->q = size->q;
}

static inline void updateScaledGeo(void *obj, void *target, int node, char *geo, int kind)
{
    Vec4 pos;
    Vec4 size;
    Vec4 scale = RO_00140330;
    char *lc = GetLayoutClass(obj);

    if (target != 0) {
        char *l = GetLayoutClass(target);

        if (l != 0)
            scale.q = FIELD(l, s128, 0x90);
    }
    switch (kind) {
    case 39:
    case 40:
    case 41:
    case 42:
        pos.q = FIELD(geo, s128, 0x10);
        vecMul(&size, geo + 0x30, &scale);
        placeScaled(FIELD(lc, Vec4 *, 0x13C), FIELD(lc, Vec4 *, 0x134), (Vec4 *)(lc + 0x90), target,
                    node, geo + 0x20, &pos, &size);
        break;
    }
}

/* Applies one frame of a layout animation node: moves, sounds, effects, fog or lights, by the
 * frame's type. env is the fog or light object of the types that have one. */
static void func_0008D6D0(char *cls, void *obj, void *chr, void *target, int node, char *geo,
                          int arg, FrameKind *kind, void *env, float t, float dt)
{
    int type = *(int *)geo;
    char *lc;

    switch (type) {
    case 1:
        updateObjectGeo(obj, target, node, geo, arg, kind->res, 0, dt);
        break;
    case 3:
    case 10:
    case 13:
        updateDamageGeo(obj, target, node, geo, kind->res, type, dt);
        break;
    case 11: {
        unsigned int link = FIELD(kind, unsigned int, 8);

        if (link & 0x10000) {
            void *source = *(void **)(FIELD(cls, char *, 0x338) + (link >> 17) * 8);
            int shown = FIELD(GetLayoutClass(source), float, 0x90) == 1.0f;

            updateParticleGeo(FIELD(cls, int, 0x360), obj, shown ? source : 0, target, node,
                              geo + 0x10, arg, 0, kind->res, kind->mode, kickEffect, 0);
        } else {
            updateParticleGeo(FIELD(cls, int, 0x360), obj, chr, target, node, geo + 0x10, arg, 0,
                              kind->res, kind->mode, kickEffect, 0);
        }
        break;
    }
    case 5:
        updateObjectGeo(obj, target, node, geo, arg, kind->res, 0, dt);
        if (kind->res < 0 && 0.5f < FIELD(geo, float, 0x40)) {
            void *rider = FIELD(GetLayoutClass(obj), void *, 0x17C);

            if (rider) {
                int gp[16];

                SetGeometryPointerNodePosState(gp, obj, 0, &IdentityQuaternion, &ZeroPoint);
                ForceParentLayoutObj(rider, gp);
                UpdateLayoutClassParentGeometry(GetLayoutClass(rider), &ZeroPoint, &ZeroPoint);
                CharaCtrlSetOutsideScriptCtrlStatus(rider, ScriptCtrlDef_SCRGflagOnStart[1]);
            }
        }
        break;
    case 43:
        updateVolumeShapePQSGeo(obj, target, node, geo, kind->res, kind->mode, func_00091688);
        break;
    case 46:
        func_000895D8(obj, target, node, geo, kind->res);
        break;
    case 4:
        updateWindGeo(obj, target, node, geo, kind->res, kind->mode);
        break;
    case 48:
        updateWindBoxGeo(obj, target, node, geo, kind->res, kind->mode);
        break;
    case 44:
    case 47:
        updateVolumeShapePQSGeo(obj, target, node, geo, kind->res, kind->mode, 0);
        break;
    case 7:
        updateCamVibGeo(obj, target, node, geo + 0x10, kind->res, kind->mode);
        break;
    case 12:
        updateSEGeo(FIELD(cls, int, 0x360), obj, chr, target, node, geo + 0x10, kind->res,
                    kind->mode);
        break;
    case 2:
        updateParticleGeo(0, obj, chr, target, node, geo + 0x10, arg, env, kind->res, kind->mode,
                          kickParticle, particleOnOff);
        break;
    case 45: {
        char *place = geo + 0x10;
        int mode = kind->mode;
        int res = kind->res;

        updateParticleGeo(0, obj, chr, target, node, place, arg, env, res, mode, kickParticle,
                          particleOnOff);
        if (env)
            set_npe_blend_ratio_particle_emitter(res, KickParticleGetResourceId(env),
                                                 FIELD(place, float, 0x40));
        break;
    }
    case 30:
        updateNodeGeoA(FIELD(cls, int, 0x360), kind->res, chr, obj, target, node, geo + 0x10);
        break;
    case 31:
        updateNodeGeoB(FIELD(cls, int, 0x360), kind->res, chr, obj, target, node, geo + 0x10);
        break;
    case 29:
        updateNodeGeoC(FIELD(cls, int, 0x360), kind->res, kind->flag, chr, obj, target, node,
                       geo + 0x10);
        break;
    case 9:
        updateLWSGeo(FIELD(cls, int, 0x360), kind->res, chr, obj, target, node, geo, arg);
        break;
    case 6:
        updateSimpleGeo(obj, target, node, geo);
        break;
    case 14:
        updateChildGeo(obj, target, geo);
        break;
    case 15:
    case 16:
    case 18:
    case 19:
    case 20:
    case 21:
        updateFogColGeo(env, target, geo + 0x10);
        break;
    case 17:
        lc = GetLayoutClass(target);
        if (env && IsEnvelopeFogType(env)) {
            toWorld(lc, geo);
            UpdateFogAnim(env, geo);
        }
        break;
    case 22:
    case 23:
        lc = GetLayoutClass(target);
        if (env && (IsEnvelopeGlobalLightType(env) || FIELD(lc, int, 0x124)))
            UpdateGlobalLightInRange(env, geo);
        break;
    case 24:
        lc = GetLayoutClass(target);
        if (env && (IsEnvelopeGlobalLightType(env) || FIELD(lc, int, 0x124))) {
            toWorld(lc, geo);
            UpdateGlobalLightOutRange(env, geo);
        }
        break;
    case 25:
        lc = GetLayoutClass(target);
        if (env && (IsEnvelopeGlobalLightType(env) || FIELD(lc, int, 0x124)))
            UpdateGlobalLightAmbient(env, geo);
        break;
    case 26:
        lc = GetLayoutClass(target);
        if (env && (IsEnvelopeDistantLightType(env, geo) || FIELD(lc, int, 0x124)))
            UpdateGlobalLightDistant(env, geo);
        break;
    case 27:
    case 28:
        lc = GetLayoutClass(target);
        if (env && (IsEnvelopeGameLightType(env) || FIELD(lc, int, 0x124))) {
            toWorld(lc, geo);
            UpdateGameLight(env, geo);
        }
        break;
    case 33:
    case 34:
    case 35:
        lc = GetLayoutClass(target);
        if (env && (IsEnvelopeGameLightType(env) || FIELD(lc, int, 0x124))) {
            toWorld(lc, geo);
            UpdateClipGameLight(env, geo);
        }
        break;
    case 39:
    case 40:
    case 41:
    case 42:
        updateScaledGeo(obj, target, node, geo, type);
        break;
    case 8:
    case 32:
        break;
    }
}
