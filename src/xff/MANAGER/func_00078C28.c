typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef Vec4 Matrix[4];

typedef struct {
    float radius;
    float unk4;
    short node;
    float position[3];
    float radius2;
    float unk1C;
    short node2;
    float position2[3];
    float amount;
} Trail;

typedef struct {
    char unk0[0x90];
    Vec4 scale;
    char unkA0[0xBC];
    Matrix *nodes;
    char unk160[0x8];
    Matrix *previousNodes;
} LayoutClass;

typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int count;
} DldModule;

extern char *DldSysUndefSymbol;
extern Matrix UnitMatrix;

extern void func_00078538(void);
extern void glEnable(int);
extern void glDisable(int);
extern void glLoadMatrixf(void *);
extern void glZOffset(float);
extern void glBegin(int);
extern void glEnd(void);
extern void glColor4f(float, float, float, float);
extern void glTexCoord2f(float, float);
extern void glVertex3fv(void *);
extern void iosDlPushLayer(int);
extern void iosDlPopLayer(void);
extern void iosgluGetViewCoordPosition(void *, void *);
extern int getDrawScreenWidth(void);
extern int getDrawScreenHeight(void);

static inline int dldCount(unsigned int *reference)
{
    unsigned int offset = *reference & 0x3FFFF;
    char *module = offset != 0 ? *(char **)((char *)reference - offset) : 0;

    return module != 0 && module != DldSysUndefSymbol ? *(int *)(module + 0xC) : 0;
}

static inline void *dldEntry(unsigned int *reference)
{
    unsigned int encoded = *reference;
    unsigned int offset = encoded & 0x3FFFF;
    char *module = offset != 0 ? *(char **)((char *)reference - offset) : 0;

    return module != 0 && module != DldSysUndefSymbol
               ? *(char **)(module + 0x10) +
                     ((encoded >> 18) & 0xFFF) * *(int *)(*(char **)(module + 8) + 0xC)
               : 0;
}

static inline void scale3(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vmul.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(a), "r"(b)
                         : "memory");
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
                         :
                         : "r"(dst), "r"(src)
                         : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
}

static inline void transform(void *out, void *matrix, void *in)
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
                         : "r"(out), "r"(matrix), "r"(in)
                         : "memory");
}

static inline float distanceSquared(void *a, void *b)
{
    float r;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r)
                         : "r"(a), "r"(b)
                         : "$2");
    return r;
}

static inline float squareRoot(float x)
{
    float r;

    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

static inline void lerp3(void *out, void *a, void *b, float t)
{
    __asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyz ACC, vf5, vf7x\n"
                         "vmaddw.xyz vf5, vf6, vf8w\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(a), "r"(b), "f"(t)
                         : "$8", "memory");
}

/* Projects a point to the copied screen texture. Returns 1 if it is outside. */
static inline int projectToTexture(Vec4 *uv, Vec4 *point)
{
    float x;
    float y;
    int outside;

    iosgluGetViewCoordPosition(uv, point);
    x = (uv->x + getDrawScreenWidth() / 2) * 256.0f / getDrawScreenWidth();
    uv->x = x;
    y = (uv->y + getDrawScreenHeight() / 2) * 256.0f / getDrawScreenHeight();
    uv->y = y;
    outside = 0;
    if (x < 0.0f || y < 0.0f)
        outside = 1;
    else if (x >= 256.0f || y >= 256.0f)
        outside = 1;
    return outside;
}

static inline void trailVertex(float alpha, float *u, float *v, Vec4 *point)
{
    glColor4f(0.5f, 0.5f, 0.5f, alpha);
    glTexCoord2f(*u, *v);
    glVertex3fv(point);
}

/* Draws the screen behind each moving segment again, stretched from where the segment is to where
 * it was. */
static void func_00078C28(char *camera, char *c, LayoutClass *layout)
{
    unsigned int *reference = (unsigned int *)(*(char **)(c + 0x1140) + 0x10);
    int count = dldCount(reference);
    Trail *trail = dldEntry(reference);
    void *view = *(void **)(camera + 0x16C);
    Vec4 *scale = &layout->scale;
    Matrix *nodes;
    Matrix *previousNodes;

    glEnable(0);
    glEnable(0x14);
    glDisable(2);
    glEnable(3);
    glDisable(8);
    glLoadMatrixf(UnitMatrix);
    iosDlPushLayer(0x17);
    func_00078538();
    glZOffset(1.05f);
    nodes = layout->nodes;
    previousNodes = layout->previousNodes;
    for (; count-- != 0; trail++) {
        int node = trail->node;
        int node2 = trail->node2;
        Matrix inverse;
        Matrix inverse2;
        Vec4 local = (Vec4){trail->position[0], trail->position[1], trail->position[2], 1.0f};
        Vec4 local2 = (Vec4){trail->position2[0], trail->position2[1], trail->position2[2], 1.0f};
        Vec4 now;
        Vec4 now2;
        Vec4 old;
        Vec4 old2;
        Vec4 uv;
        Vec4 uv2;
        Vec4 middle;
        Vec4 middle2;
        Vec4 half;
        Vec4 half2;
        float moved;
        float moved2;
        float ratio;
        float ratio2;
        float amount;
        float alpha;
        float alpha2;
        float inverseAmount;
        Vec4 *start;
        Vec4 *end;
        Vec4 *screen;

        scale3(&old, &local, scale);
        scale3(&old2, &local2, scale);
        matInverse(inverse, previousNodes[node]);
        transform(&old, inverse, &old);
        transform(&old, view, &old);
        matInverse(inverse2, previousNodes[node2]);
        transform(&old2, inverse2, &old2);
        transform(&old2, view, &old2);
        transform(&now, nodes[node], &local);
        transform(&now2, nodes[node2], &local2);
        moved = distanceSquared(&now, &old);
        ratio = trail->radius * trail->radius / moved;
        moved2 = distanceSquared(&now2, &old2);
        ratio2 = trail->radius2 * trail->radius2 / moved2;
        if ((ratio < 0.001f && ratio2 < 0.001f) || (moved < 0.001f && moved2 < 0.001f))
            continue;
        amount = trail->amount;
        screen = &uv;
        start = &now;
        end = &now2;
        if (projectToTexture(screen, start))
            continue;
        if (projectToTexture(&uv2, &now2))
            continue;
        inverseAmount = 1.0f / amount;
        alpha = squareRoot(ratio) * inverseAmount;
        alpha2 = squareRoot(ratio2) * inverseAmount;
        lerp3(&middle, start, &old, amount);
        lerp3(&middle2, end, &old2, amount);
        lerp3(&half, start, &middle, 0.5f);
        lerp3(&half2, end, &middle2, 0.5f);
        __asm__("");
        __asm__("");
        __asm__("");
        alpha = alpha <= 1.0f ? alpha : 1.0f;
        alpha2 = alpha2 <= 1.0f ? alpha2 : 1.0f;
        glBegin(5);
        trailVertex(alpha, &screen->x, &uv.y, &now);
        trailVertex(alpha2, &uv2.x, &uv2.y, &now2);
        trailVertex(alpha, &screen->x, &uv.y, &half);
        trailVertex(alpha2, &uv2.x, &uv2.y, &half2);
        glEnd();
        glBegin(5);
        trailVertex(alpha, &screen->x, &uv.y, &half);
        trailVertex(alpha2, &uv2.x, &uv2.y, &half2);
        trailVertex(alpha * 0.0f, &screen->x, &uv.y, &middle);
        trailVertex(alpha2 * 0.0f, &uv2.x, &uv2.y, &middle2);
        glEnd();
    }
    glZOffset(1.0f);
    glDisable(0);
    glDisable(0x14);
    glEnable(2);
    glEnable(3);
    glDisable(8);
    iosDlPopLayer();
}
