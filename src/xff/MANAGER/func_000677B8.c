typedef int s128 __attribute__((mode(TI)));

extern float YUnitVector[];
extern int DldSysUndefSymbol;
extern s128 *GetCollisionDBPlane(void *);
extern void GetCollisionEdgePointerVertexPoint(int *, void *);
extern void GetQuaternionByAxisDirZY(float *, float *, float *);
extern void SetQuaternionByAxisRotateVWithNoRegularize(float *, short, float *);
extern void func_00067068(float *, s128 *, void *, void *, char *, float, float, float, int, int, int);
extern void SetLayoutClassRootQuaternion(char *, float *);

typedef struct {
    char pad0[0xC];
    int size;
} DldType;

typedef struct {
    char pad0[0x8];
    DldType *type;
    int pad1;
    char *data;
} DldTable;

static inline void *dldElement(int *h)
{
    int off = *h & 0x3FFFF;
    DldTable *t = off != 0 ? *(DldTable **)((char *)h - off) : 0;
    return (t != 0 && t != (DldTable *)DldSysUndefSymbol) ? t->data + (((unsigned int)*h >> 18) & 0xFFF) * t->type->size : 0;
}

static inline void quatMul(float *d, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf11, 0x0(%0)\n"
                         "lqc2 vf12, 0x0(%1)\n"
                         "vmul.xyzw vf13, vf11, vf12\n"
                         "vaddy.x vf13, vf13, vf13y\n"
                         "vaddz.x vf13, vf13, vf13z\n"
                         "vsubx.w vf13, vf13, vf13x\n"
                         "vmulw.xyz vf14, vf12, vf11w\n"
                         "vmulw.xyz vf15, vf11, vf12w\n"
                         "vopmula.xyz ACC, vf12, vf11\n"
                         "vopmsub.xyz vf16, vf11, vf12\n"
                         "vadd.xyz vf13, vf14, vf15
"
                         "vadd.xyz vf13, vf13, vf16\n"
                         "sqc2 vf13, 0x0(%2)\n"
                         : : "r"(a), "r"(b), "r"(d) : "memory");
}

static inline int edgepointstab(float *q, s128 *plane, void *a2, void *a3, char *obj, float f0, float f1, float f2, int t1, int t2,
                                int useEdge, int exchange, int t3)
{
    float cross[4] __attribute__((aligned(16)));
    float dir[4] __attribute__((aligned(16)));
    int pts[2];
    char *edge = obj + 0xC0;

    if (*(int *)(edge + 0x30) != 4)
        return 0;
    if (plane != 0)
        *plane = *GetCollisionDBPlane(edge);
    if (useEdge != 0) {
        GetCollisionEdgePointerVertexPoint(pts, edge);
        __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                             "lqc2 vf6, 0x0(%2)\n"
                             "vsub.xyz vf5, vf5, vf6\n"
                             "sqc2 vf5, 0x0(%0)\n"
                             : : "r"(dir), "r"(pts[1]), "r"(pts[0]) : "memory");
        __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                             "lqc2 vf6, 0x0(%1)\n"
                             "vopmula.xyz ACC, vf5, vf6\n"
                             "vopmsub.xyz vf7, vf6, vf5\n"
                             "vsub.w vf7, vf7, vf7\n"
                             "sqc2 vf7, 0x0(%2)\n"
                             : : "r"(dir), "r"(YUnitVector), "r"(cross) : "memory");
        __asm__ __volatile__(".set noreorder\n"
                             "lqc2 vf5, 0x0(%1)\n"
                             "vmul.xyz vf7, vf5, vf5\n"
                             "vmulax.w ACC, vf0, vf7x\n"
                             "vmadday.w ACC, vf0, vf7y\n"
                             "vmaddz.w vf7, vf0, vf7z\n"
                             "vrsqrt Q, vf0w, vf7w\n"
                             "vwaitq\n"
                             "vmulq.xyz vf5, vf5, Q\n"
                             "sqc2 vf5, 0x0(%0)\n"
                             ".set reorder\n"
                             : : "r"(cross), "r"(cross) : "memory");
        GetQuaternionByAxisDirZY(q, cross, YUnitVector);
    } else {
        func_00067068(q, plane, a2, a3, obj, f0, f1, f2, t1, t2, t3);
    }
    if (exchange != 0) {
        SetQuaternionByAxisRotateVWithNoRegularize(cross, -0x8000, YUnitVector);
        quatMul(q, q, cross);
    }
    return 1;
}

static int func_000677B8(char *o, s128 *plane)
{
    float q[4] __attribute__((aligned(16)));
    char work[0xA0] __attribute__((aligned(16)));
    float aux[4] __attribute__((aligned(16)));
    unsigned int *flags;
    float s;
    int ok;

    flags = dldElement((int *)(*(char **)(o + 0x1C0) + 0xC));
    s = *(float *)(*(char **)(o + 0x1140) + 0xC4);
    if (flags != 0) {
        unsigned int v = *flags;
        ok = edgepointstab(q, plane, work, aux, o, s, s, -s, (v >> 1) & 1, v & 1, (v >> 2) & 1, (v >> 3) & 1, (v >> 4) & 1);
    } else {
        ok = edgepointstab(q, plane, work, aux, o, s, s, -s, 1, 0, 0, 0, 0);
    }
    if (ok != 0) {
        SetLayoutClassRootQuaternion(o, q);
        return 1;
    }
    return 0;
}

/* edgepoint: gp is set after the c copy and pinned to $22. The unused result
 * of charrootdyn_updateCharacterClassParentGeometry has its real int type:
 * the call then sets $v0, which changes how many later instructions depend
 * on the address add before charrootdyn_getCollisionDB and so the order the
 * scheduler picks for it and the parent argument. */
typedef struct {
    s128 q0;
    s128 q10;
    s128 q20;
    s128 q30;
    s128 q40;
    char pad50[0x30];
    int x80;
    int pad84[3];
} SlideResult;

extern s128 ZeroPoint;
extern s128 ZeroVector;
extern char *GetCharacterClass(void *);
extern int charrootdyn_updateCharacterClassParentGeometry(char *, s128 *, char *);
extern void charrootdyn_getRegularColFinderPosition(void *, void *, void *, void *);
extern void charrootdyn_getCollisionDB(void *, void *, void *, void *, void *, int, float);
extern void charrootdyn_getInterpVector(void *, void *, void *, float);
extern int charrootdyn_slidecollision(void *, void *, void *, void *, void *, int, int, float, float);
extern void charrootdyn_setkeepcolhitstatus(char *, void *, void *, void *, void *, float);
extern int *GetGeometryPointerCollisionDB(void *);
extern char *GetLayoutClass(int);
extern void ForceUnparentLayoutObj(void *);
extern void charrootdyn_getLocalOffsetFromParentGP(void *, void *, void *, void *);
extern void charrootdyn_getGPPlaneInfoWithVPlane(char *, void *, void *);
extern void GetGeometryPointerPosition(void *, void *);
extern int charrootdyn_detectCharClimbableWall(void *, float, float, float, void *, int, void *, void *, float, void *);
extern float iosGetACosfExact(float);
extern unsigned long *GetCollisionDBAttributeAdr(void *);
extern void GetCollisionDBSurfBoundary(void *, void *);
extern void GetPlaneFittingPoint(void *, void *, void *);
extern float GetPointDistanceFromPlane(void *, void *);
extern void charrootdyn_getParentedEdgeInfo(char *, void *);
extern int charrootdyn_checkZplane(void *, char *, float);
extern void charrootdyn_setHColFindStatus(char *, void *, float);
extern int charrootdyn_getLandingSurface(void *, void *, void *, void *, float);
extern void charrootdyn_getWaterStatus(char *, void *, void *, void *, void *, float);
extern void charrootdyn_getvelocity(void *, void *, void *, float);

static inline void rotatePoint(void *point, void *quaternion, void *out)
{
    /* Pinning the output pointer to $v1 gives the Original's register allocation. */
    void *oo = out;

    __asm__ __volatile__("lqc2 vf08, 0x0(%1)\n"
                         "vaddw.xyz vf12, vf00, vf00w\n"
                         "lqc2 vf11, 0x0(%2)\n"
                         "vmr32.w vf14, vf00\n"
                         "vmr32.w vf15, vf00\n"
                         "vmr32.w vf16, vf00\n"
                         "vopmula.xyz ACC, vf11, vf12\n"
                         "vmadd.xyz vf11, vf00, vf00\n"
                         "vmadd.xyz vf10, vf11, vf12\n"
                         "vmul.xyz vf13, vf11, vf10\n"
                         "vopmula.xyz ACC, vf11, vf10\n"
                         "vmaddw.xyz vf15, vf10, vf11w\n"
                         "vmsubw.xyz vf16, vf10, vf11w\n"
                         "vopmula.xyz ACC, vf13, vf12\n"
                         "vmadd.xyz vf17, vf13, vf12\n"
                         "vopmula.xyz ACC, vf15, vf12\n"
                         "vmadd.xyz vf15, vf00, vf00\n"
                         "vsub.xyz vf14, vf12, vf17\n"
                         "vmove.yz vf17, vf14\n"
                         "vmove.y vf14, vf16\n"
                         "vmove.y vf16, vf15\n"
                         "vmove.y vf15, vf17\n"
                         "vmove.z vf14, vf15\n"
                         "vmove.z vf15, vf16\n"
                         "vmove.z vf16, vf17\n"
                         "vmulax.xyzw ACC, vf14, vf08x\n"
                         "vmadday.xyzw ACC, vf15, vf08y\n"
                         "vmaddaz.xyzw ACC, vf16, vf08z\n"
                         "vmaddw.xyzw vf10, vf00, vf08w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         /* No "memory" clobber, so &L.off is formed afresh afterwards like the Original. */
                         : : "r"(oo), "r"(point), "r"(quaternion));
}

static inline void addXYZ(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void subXYZ(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline float vecDot(void *a, void *b)
{
    float dot;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                         : "=f"(dot) : "r"(a), "r"(b) : "$2");
    return dot;
}

void edgepoint(void *id, float *vel, float t, float unused, float dt)
{
    struct {
        SlideResult r;
        s128 a;
        s128 b;
        s128 off;
    } L;
    char *c;
    s128 *pos;
    char *finder;
    s128 *quat;
    float radius;
    int parent;
    char *db;
    s128 *prev;
    char *geom;
    register char *gp asm("$22");
    char *c2;
    char *wall;

    c = GetCharacterClass(id);
    pos = *(s128 **)(c + 0x134);
    finder = c + 0x4C0;
    quat = *(s128 **)(c + 0x13C);
    radius = *(float *)(c + 0xE34);
    parent = *(int *)(c + 0x1C0);
    db = c + 0xE20;
    prev = *(s128 **)(c + 0x138);
    charrootdyn_getRegularColFinderPosition(finder, c, quat, pos);
    charrootdyn_getCollisionDB(db, *(char **)(c + 0xE38) + *(short *)(c + 0x370) * 4, id, finder, c + 0x4D0, parent, radius);
    geom = c + 0x6D0;
    charrootdyn_getInterpVector(geom, vel, geom, t);
    c2 = c;
    gp = c + 0xC0;
    charrootdyn_updateCharacterClassParentGeometry(c, &ZeroPoint, geom);
    rotatePoint(c + 0xE00, quat, &L.off);
    addXYZ(&L.a, prev, &L.off);
    addXYZ(&L.b, pos, &L.off);
    if (charrootdyn_slidecollision(&L.r, &L.a, &L.b, &ZeroVector, db, 0, parent, *(float *)(c2 + 0xE0C), 0.01f) != 0) {
        charrootdyn_setkeepcolhitstatus(c, &L.r.q20, &L.r, &L.r.q30, &L.r.q40, *(float *)(c + 0x3E4));
        subXYZ(prev, &L.r.q10, &L.off);
        subXYZ(pos, &L.r, &L.off);
        if (*(int *)(c + 0x124) != 0 &&
            *(int *)(*(char **)(GetLayoutClass(*GetGeometryPointerCollisionDB(gp)) + 0x174) + 0x20) < L.r.x80) {
            ForceUnparentLayoutObj(id);
            goto unparent;
        }
    }
    charrootdyn_getLocalOffsetFromParentGP(geom, *(void **)(c + 0x13C), *(void **)(c + 0x134), gp);
    if (*(int *)(c + 0x124) != 0) {
        if (func_000677B8(c, &L.r.q0) != 0) {
        wall = c + 0x5F0;

        charrootdyn_getGPPlaneInfoWithVPlane(c, gp, &L.r);
        GetGeometryPointerPosition(&L.r.q10, gp);
        if (charrootdyn_detectCharClimbableWall(wall, 100.0f, radius, 0.5f, gp, 1, &L.r.q10, pos, 0.0f, db) != 0 &&
            *(int *)(wall + 0x80) != 0) {
            float *ang = (float *)(c + 0x67C);
            void *pl = GetCollisionDBPlane(c + 0x674);

            *ang = iosGetACosfExact(vecDot(&L.r, pl)) * 57.29578f;
            *(unsigned long *)(wall + 0x90) = *GetCollisionDBAttributeAdr(c + 0x674);
            GetCollisionDBSurfBoundary(&L.r.q20, GetGeometryPointerCollisionDB(gp));
            GetPlaneFittingPoint(&L.r.q20, &L.r, &L.r.q20);
            if (0.0f <= GetPointDistanceFromPlane(pl, &L.r.q20))
                *ang = 6.2831853f - *ang;
            *ang = -(*ang - 90.0f);
        }
        charrootdyn_getParentedEdgeInfo(c, &L.r);
        } else {
            *(char *)(c + 0x35F) = 1;
        }
    } else {
    unparent:
        *(char *)(c + 0x35F) = 1;
        *(char *)(c + 0x531) = 1;
    }
    if (charrootdyn_checkZplane(&L.r, c, 0.0f) != 0)
        charrootdyn_setHColFindStatus(c, &L.r, 0.0f);
    if (charrootdyn_getLandingSurface(&L.r, db, prev, pos, -vel[2] - *(float *)(c + 0x3E4)) != 0)
        charrootdyn_setHColFindStatus(c, &L.r, 0.0f);
    if (*(char *)(*(char **)(c + 0x1C0) + 0x6B) & 1)
        charrootdyn_getWaterStatus(c, &L.r, *(char **)(c + 0xE38) + *(short *)(c + 0x370) * 4, db, pos, -*(float *)(c + 0x3DC));
    charrootdyn_getvelocity(c + 0x30, pos, prev, dt);
}
