/* MANAGER Source group getFontBoard .. rotLightVector: the font board, the light set-up
   (three directional lights and the ambient light, their colours, directions and on switches)
   and the ambient colour lookup in the stage's ambient-light grids.

   getFontBoard           returns the font board (D_001359F8).
   func_00016710 (static) rotates the three light vectors, copies the default colours and on
                          switches into the current ones and passes them to the stage light colour
                          manager.
   setLightParam          copies a light parameter block into the default light vectors, colours,
                          switches and specularity, then applies them (func_00016710).
   setLight               builds the light colour and normal light matrices from the current
                          colours (vf0 when a light is off) and the normalized light vectors.
   getAmbientColorC       ambient colour at a position: looks up the stage cell of pos and
                          bilinearly blends the ambient-grid colours of the four surrounding cells
                          (RO_0013CF48 offsets), falling back to the neighbouring grid at the edges;
                          returns whether any grid cell was found. Matching notes: the in-grid and
                          neighbour-grid branches each do their own fetch/scale/add (gcc merges the
                          shared tail); getColor and weightB are inline helpers; wz doubles as the z
                          position temporary.
   getSpecularity         returns the specularity's address.
   setSpecularity         sets the specularity.
   getAmbientColor        getAmbientColorC scaled by 1/255.
   lightsw0..lightsw3     return the address of light n's on switch.
   getlcN_r/g/b           return the address of light n's colour component.
   getlvN_h/p/b           return the address of light n's direction angle (heading, pitch, bank).
   getamb_r/g/b           return the address of the ambient colour component.
   setLightParamDefault   applies the default light parameters (func_00016710).
   rotLightVector         rotates the unit light vector by the given angles into light index's
                          current vector.

   The light vectors and colours are one quadword union (Vec); the component getters keep their
   own Placeholder symbols, which the Original references by name.
   Needs -fno-strict-aliasing (config/ee_cflags.json), from getAmbientColorC. */
typedef int s128 __attribute__((mode(TI)));
typedef union {
    s128 q;
    float f[4];
} Vec;
typedef struct { float x, y, z, w; } Vec4;
typedef union { int i; float f; } IF;
typedef struct LightParam {
    char pad0[0x34];
    float amb;
    IF col0;
    float d0[3];
    float p0[3];
    IF col1;
    float d1[3];
    float p1[3];
    IF col2;
    float d2[3];
    float p2[3];
    IF col3;
    float d3[3];
} LightParam;

typedef struct {
    char pad0[0xC];
    unsigned char (*colors)[4];
} AmbPal;

typedef struct {
    char pad0[0xC];
    AmbPal *pal;
    char pad10[4];
    int offset;
    char pad18[4];
    union {
        unsigned int flags;
        struct {
            unsigned short lo;
            unsigned short w : 4;
            unsigned short rest : 12;
        } b;
    } f;
} AmbGrid;

typedef struct {
    char pad0[0x20];
    AmbGrid *grid;
} AmbRes;

typedef struct {
    AmbRes *res;
    int x;
    int z;
} AmbLight;


extern unsigned char D_001359F8[];
extern float D_00135B50;
extern Vec D_00135B60, D_00135B70, D_00135B80, D_00135B90;
extern Vec D_00135BA0, D_00135BB0, D_00135BC0, D_00135BD0;
extern IF D_00135BE0[4];
extern Vec B_001486B0, B_001486C0, B_001486D0;
extern Vec B_001486E0, B_001486F0, B_00148700, B_00148710;
extern int B_00148720[4];
extern unsigned char D_00135B64[], D_00135B68[];
extern unsigned char D_00135B74[], D_00135B78[];
extern unsigned char D_00135B84[], D_00135B88[];
extern unsigned char B_001486E4[], B_001486E8[];
extern unsigned char B_001486F4[], B_001486F8[];
extern unsigned char B_00148704[], B_00148708[];
extern unsigned char B_00148714[], B_00148718[];
extern unsigned char B_00148724[], B_00148728[], B_0014872C[];

extern void InitStageLightColMan(s128 *, s128 *, int);
extern void iosMakeLightColorMatrix(void *, Vec *, Vec *, Vec *, Vec *);
extern void iosMakeNormalLightMatrix(void *, Vec *, Vec *, Vec *, Vec *);
extern int GetAmbientLightObjGroup(void);
extern AmbLight *GetAmbientLightClass(int);
extern void getStageIDWithOffset(float *, int *, int *, float *, float *);
extern int *isysGroupForFirst(int, int);
extern int *isysGroupForNext(int *, int);
extern void isysGroupForExit(int, int);
extern float floorf(float);
extern void iosUnitCurrentMatrix(void);
extern void iosRotCurrentMatrixX(float);
extern void iosRotCurrentMatrixY(float);
extern void iosRotCurrentMatrixZ(float);
extern void iosApplyCurrentMatrix(void *, void *);

void rotLightVector(int index, float *angle);

void *getFontBoard(void)
{
    return D_001359F8;
}

static void func_00016710(void)
{
    int i;

    rotLightVector(0, D_00135B60.f);
    rotLightVector(1, D_00135B70.f);
    rotLightVector(2, D_00135B80.f);
    B_001486E0.q = D_00135BA0.q;
    B_001486F0.q = D_00135BB0.q;
    B_00148700.q = D_00135BC0.q;
    B_00148710.q = D_00135BD0.q;
    for (i = 0; (unsigned int)i < 4; i++) {
        B_00148720[i] = D_00135BE0[i].i;
    }
    InitStageLightColMan(&D_00135B60.q, &B_00148710.q, 3);
    for (i = 0; i < 3; i++) {
        switch (i) {
        case 0:
            InitStageLightColMan(&D_00135B60.q, &B_001486E0.q, 0);
            break;
        case 1:
            InitStageLightColMan(&D_00135B70.q, &B_001486F0.q, 1);
            break;
        case 2:
            InitStageLightColMan(&D_00135B80.q, &B_00148700.q, 2);
            break;
        }
    }
}

void setLightParam(LightParam *p)
{
    Vec4 *d0 = (Vec4 *)&D_00135BA0, *p0 = (Vec4 *)&D_00135B60, *d1 = (Vec4 *)&D_00135BB0, *p1 = (Vec4 *)&D_00135B70;
    Vec4 *d2 = (Vec4 *)&D_00135BC0, *p2 = (Vec4 *)&D_00135B80, *d3 = (Vec4 *)&D_00135BD0;
    IF *c = D_00135BE0;
    c[0] = p->col0;
    d0->x = p->d0[0]; d0->y = p->d0[1]; d0->z = p->d0[2]; d0->w = 1.0f;
    p0->x = p->p0[0]; p0->y = p->p0[1]; p0->z = p->p0[2]; p0->w = 1.0f;
    c[1] = p->col1;
    d1->x = p->d1[0]; d1->y = p->d1[1]; d1->z = p->d1[2]; d1->w = 1.0f;
    p1->x = p->p1[0]; p1->y = p->p1[1]; p1->z = p->p1[2]; p1->w = 1.0f;
    c[2] = p->col2;
    d2->x = p->d2[0]; d2->y = p->d2[1]; d2->z = p->d2[2]; d2->w = 1.0f;
    p2->x = p->p2[0]; p2->y = p->p2[1]; p2->z = p->p2[2]; p2->w = 1.0f;
    c[3] = p->col3;
    d3->x = p->d3[0]; d3->y = p->d3[1]; d3->z = p->d3[2]; d3->w = 1.0f;
    D_00135B50 = p->amb;
    func_00016710();
}
static inline void vecUnitW(Vec *v)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(v) : "memory");
}

static inline void vecNormalize(Vec *dst, Vec *src)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(src) : "memory");
}

void setLight(void *colorMat, void *normalMat)
{
    Vec dir[3];
    Vec col[4];

    if (B_00148720[0])
        col[0].q = B_001486E0.q;
    else
        vecUnitW(&col[0]);
    if (B_00148720[1])
        col[1].q = B_001486F0.q;
    else
        vecUnitW(&col[1]);
    if (B_00148720[2])
        col[2].q = B_00148700.q;
    else
        vecUnitW(&col[2]);
    if (B_00148720[3])
        col[3].q = B_00148710.q;
    else
        vecUnitW(&col[3]);
    iosMakeLightColorMatrix(colorMat, &col[0], &col[1], &col[2], &col[3]);
    vecNormalize(&dir[0], &B_001486B0);
    vecNormalize(&dir[1], &B_001486C0);
    vecNormalize(&dir[2], &B_001486D0);
    iosMakeNormalLightMatrix(normalMat, &dir[0], &dir[1], &dir[2], &dir[0]);
}

static const float RO_0013CF48[4][2] = {
    { -0.5f, -0.5f },
    { 0.5f, -0.5f },
    { -0.5f, 0.5f },
    { 0.5f, 0.5f },
};

static inline AmbGrid *findGrid(int grp, int x, int z)
{
    AmbGrid *g = 0;
    int obj = 0;
    int *it;

    for (it = isysGroupForFirst(grp, 0); it != 0; it = isysGroupForNext(it, 0)) {
        AmbLight *a;
        obj = *it;
        a = GetAmbientLightClass(obj);
        if (a->x == x && a->z == z) {
            g = a->res->grid;
            break;
        }
    }
    if (obj != 0)
        isysGroupForExit(obj, 0);
    return g;
}

static inline int ambCell(AmbGrid *g, int x, int z)
{
    unsigned char *p = (unsigned char *)g + (x >> 1) + ((z << (g->f.b.w - 1)) + g->offset);
    if (x & 1)
        return *p >> 4;
    return *p & 0xF;
}

static inline float weightB(float d)
{
    if (d < 0.0f)
        return d + 1.0f;
    return 1.0f - d;
}

static inline void getColor(float *dst, AmbGrid *g, int x, int z)
{
    unsigned char *pc = (unsigned char *)((ambCell(g, x, z) << 2) + (int)g->pal->colors);
    dst[0] = pc[0];
    dst[1] = pc[1];
    dst[2] = pc[2];
    dst[3] = pc[3];
}

static inline void vecScale(float *dst, float *src, float s)
{
    __asm__ __volatile__("lqc2 vf05, 0(%0)\n"
                         "qmtc2.ni %2, vf06\n"
                         "vmulx.xyzw vf05, vf05, vf06x\n"
                         "sqc2 vf05, 0(%1)\n"
                         : : "r"(src), "r"(dst), "r"(s) : "memory");
}

static inline void vecAdd(float *dst, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf05, 0(%1)\n"
                         "lqc2 vf06, 0(%2)\n"
                         "vadd.xyzw vf07, vf05, vf06\n"
                         "sqc2 vf07, 0(%0)\n"
                         : : "r"(dst), "r"(a), "r"(b) : "memory");
}

static inline void vecSub(float *dst, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf05, 0(%1)\n"
                         "lqc2 vf06, 0(%2)\n"
                         "vsub.xyzw vf07, vf05, vf06\n"
                         "sqc2 vf07, 0(%0)\n"
                         : : "r"(dst), "r"(a), "r"(b) : "memory");
}

int getAmbientColorC(float *col, float *pos)
{
    volatile int grp;
    float c0[4] __attribute__((aligned(16)));
    float c1[4] __attribute__((aligned(16)));
    int sx;
    int sz;
    float fx;
    float fz;
    int found;
    AmbGrid *g;
    int i;
    int ix;
    int iz;
    const float *off;

     grp = GetAmbientLightObjGroup(); 
     col[0] = col[1] = col[2] = col[3] = 0.0f; 
     g = 0; 
    getStageIDWithOffset(pos, &sx, &sz, &fx, &fz);
    {
        int x0 = sx;
        int z0 = sz;
        int obj = 0;
        int *it;

        for (it = isysGroupForFirst(grp, 0); it != 0; it = isysGroupForNext(it, 0)) {
            AmbLight *a;
            obj = *it;
            a = GetAmbientLightClass(obj);
            if (a->x == x0 && a->z == z0) {
                g = a->res->grid;
                break;
            }
        }
        if (obj != 0)
            isysGroupForExit(obj, 0);
    }
    if (g != 0) {
        float w;
        float h;
        unsigned char *pc;
         w = (float)(1 << ((g->f.flags >> 16) & 0xF)); h = (float)(1 << ((g->f.flags >> 20) & 0xF)); 

        found = 0;
         ix = (int)(w * fx); iz = (int)(h * fz); 
        vecSub(col, col, col);
        getColor(c0, g, ix, iz);
        for (i = 0; i < 4; i++) {
            int x;
            int z;
            float fxx;
            float fzz;
            float d;
            float wx;
            float wz;
             int cx; 
            int cz;

            {
            float ax =  w * fx + RO_0013CF48[i][0] ;
            wz =  h * fz + RO_0013CF48[i][1] ;
            x = (int)floorf(ax);
            z = (int)floorf(wz);
            }
            fxx = x;
             wx = weightB(fxx + 0.5f - w * fx);
            
            fzz = z;
             wz = weightB(fzz + 0.5f - h * fz);
            
            cx = sx;
            if (x != ix || z != iz) {
                AmbGrid *n;
                cz = sz;
                if (x < 0 || w <= fxx || z < 0 || h <= fzz) {
                    if (x < 0) {
                        cx--;
                        x += 1 << g->f.b.w;
                    } else if (w <= fxx) {
                        cx++;
                        x -= 1 << g->f.b.w;
                    }
                    if (z < 0) {
                        cz--;
                        z += 1 << ((g->f.flags >> 20) & 0xF);
                    } else if (w <= fzz) {
                        cz++;
                        z -= 1 << ((g->f.flags >> 20) & 0xF);
                    }
                    n = findGrid(grp, cx, cz);
                    if (n == 0)
                        goto next;
                    getColor(c1, n, x, z);
                    vecScale(c1, c1, wx * wz);
                    vecAdd(col, col, c1);
                    found = 1;
                } else {
                    getColor(c1, g, x, z);
                    vecScale(c1, c1, wx * wz);
                    vecAdd(col, col, c1);
                    found = 1;
                }
            } else {
                vecScale(c1, c0, wx * wz);
                vecAdd(col, col, c1);
                found = 1;
            }
        next:;
        }
        if (found == 0)
            *(s128 *)col = *(s128 *)c0;
    } else {
        found = 0;
        
        col[0] = D_00135BD0.f[0] * 128.0f;
        col[1] = D_00135BD0.f[1] * 128.0f;
        col[2] = D_00135BD0.f[2] * 128.0f;
        col[3] = 128.0f;
        
    }
    return found;
}

void *getSpecularity(void)
{
    return &D_00135B50;
}

void setSpecularity(float fparg0)
{
    D_00135B50 = fparg0;
}

int getAmbientColor(float *c, float *pos)
{
    float s = 0.0039215684f;
    int r = getAmbientColorC(c, pos);
    __asm__ __volatile__("lqc2 vf05, 0(%0)\n"
                         "qmtc2 %1, vf06\n"
                         "vmulx.xyzw vf05, vf05, vf06x\n"
                         "sqc2 vf05, 0(%0)\n"
                         : : "r"(c), "r"(s) : "memory");
    return r;
}

void *lightsw0(void)
{
    return B_00148720;
}

void *getlc0_r(void)
{
    return &B_001486E0;
}

void *getlc0_g(void)
{
    return B_001486E4;
}

void *getlc0_b(void)
{
    return B_001486E8;
}

void *getlv0_h(void)
{
    return &D_00135B60;
}

void *getlv0_p(void)
{
    return D_00135B64;
}

void *getlv0_b(void)
{
    return D_00135B68;
}

void *lightsw1(void)
{
    return B_00148724;
}

void *getlc1_r(void)
{
    return &B_001486F0;
}

void *getlc1_g(void)
{
    return B_001486F4;
}

void *getlc1_b(void)
{
    return B_001486F8;
}

void *getlv1_h(void)
{
    return &D_00135B70;
}

void *getlv1_p(void)
{
    return D_00135B74;
}

void *getlv1_b(void)
{
    return D_00135B78;
}

void *lightsw2(void)
{
    return B_00148728;
}

void *getlc2_r(void)
{
    return &B_00148700;
}

void *getlc2_g(void)
{
    return B_00148704;
}

void *getlc2_b(void)
{
    return B_00148708;
}

void *getlv2_h(void)
{
    return &D_00135B80;
}

void *getlv2_p(void)
{
    return D_00135B84;
}

void *getlv2_b(void)
{
    return D_00135B88;
}

void *lightsw3(void)
{
    return B_0014872C;
}

void *getamb_r(void)
{
    return &B_00148710;
}

void *getamb_g(void)
{
    return B_00148714;
}

void *getamb_b(void)
{
    return B_00148718;
}

void setLightParamDefault(void)
{
    func_00016710();
}

void rotLightVector(int index, float *angle)
{
    float deg = 0.017453293f;

    iosUnitCurrentMatrix();
    iosRotCurrentMatrixY(angle[0] * deg);
    iosRotCurrentMatrixX(-angle[1] * deg);
    iosRotCurrentMatrixZ(angle[2] * deg);
    switch (index) {
    case 0:
        iosApplyCurrentMatrix(&B_001486B0, &D_00135B90);
        break;
    case 1:
        iosApplyCurrentMatrix(&B_001486C0, &D_00135B90);
        break;
    case 2:
        iosApplyCurrentMatrix(&B_001486D0, &D_00135B90);
        break;
    }
}
