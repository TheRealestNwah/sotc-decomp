/* Ambient colour at a position: looks up the stage cell of pos and bilinearly blends the
   ambient-grid colours of the four surrounding cells (RO_0013CF48 offsets), falling back to the
   neighbouring grid at the edges; returns whether any grid cell was found. Matching notes: the
   in-grid and neighbour-grid branches each do their own fetch/scale/add (gcc merges the shared
   tail); getColor and weightB are inline helpers; wz doubles as the z position temporary.
   Needs -fno-strict-aliasing (config/ee_cflags.json). */
typedef int s128 __attribute__((mode(TI)));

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

extern int GetAmbientLightObjGroup(void);
extern AmbLight *GetAmbientLightClass(int);
extern void getStageIDWithOffset(float *, int *, int *, float *, float *);
extern int *isysGroupForFirst(int, int);
extern int *isysGroupForNext(int *, int);
extern void isysGroupForExit(int, int);
extern float floorf(float);
extern float D_00135BD0[3];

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
        
        col[0] = D_00135BD0[0] * 128.0f;
        col[1] = D_00135BD0[1] * 128.0f;
        col[2] = D_00135BD0[2] * 128.0f;
        col[3] = 128.0f;
        
    }
    return found;
}
