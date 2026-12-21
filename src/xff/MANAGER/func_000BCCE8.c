/* Parked attempt: 24 diffs (same size, 218 words).
 * Draws one cloth: computes each point's normal from its neighbours along and
 * across the strands, writes points and normalized normals into the mesh's
 * current vertex buffer, then draws the mesh on the model's layer with the
 * camera matrix.
 * Remaining: in the vertex-buffer loop the Original keeps j * 64 in $s1 and
 * the first GetMeshClass result in $s2, where ours swaps them, and it adds
 * j * 64 to the buffer before the strip offset. Operand order, an address
 * helper and declaration order don't change it, and a 30-minute permuter
 * run found nothing better. */
#ifdef NONMATCHING
typedef int s128 __attribute__((mode(TI)));

typedef struct {
    short type;
    char pad2[2];
    int count;
    int n;
    char padC[0x20];
    int surface;
} ClothHeader;

typedef struct {
    char pad0[0xC];
    s128 *nrm;
    s128 *pts;
    char pad14[4];
} ClothStrand;

typedef struct {
    ClothHeader *header;
    char pad4[8];
    ClothStrand *strands;
    char pad10[0x14];
    void *mesh;
    char *lc;
} Cloth;

typedef struct {
    char *buf[3];
    int verts;
    int cur;
} MeshClass;

extern MeshClass *GetMeshClass(void *);
extern int modelGetDlLayerIndex(void *, int, int);
extern void iosDlPushLayer(int);
extern void iosDlPopLayer(void);
extern void transMicroCode(int);
extern void modelSetSurface(void *, int, int);
extern char *iosgluGetCameraContext(void);
extern void iosCopyMatrix(void *, void *);
extern void meshDisp(void *);
extern void meshFlip(void *);

static inline void normalize(void *dst, s128 *src)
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

static void func_000BCCE8(Cloth *c)
{
    ClothHeader *h = c->header;
    ClothStrand *s = c->strands;
    char *lc = c->lc;
    int i;
    int j;

    if (h->type != 0)
        return;
    for (i = 0; i < h->count; i++) {
        for (j = 0; j < h->n; j++) {
            __asm__ __volatile__("lqc2 vf2, 0x0(%0)" : : "r"(&s[i].pts[j]));
            if (i != 0)
                __asm__ __volatile__("lqc2 vf3, 0x0(%0)\n"
                                     "vsub.xyz vf10, vf2, vf3\n"
                                     : : "r"(&s[i - 1].pts[j]));
            else
                __asm__ __volatile__("lqc2 vf3, 0x0(%0)\n"
                                     "vsub.xyz vf10, vf3, vf2\n"
                                     : : "r"(&s[i + 1].pts[j]));
            if (j != 0)
                __asm__ __volatile__("lqc2 vf3, 0x0(%0)\n"
                                     "vsub.xyz vf11, vf2, vf3\n"
                                     : : "r"(&s[i].pts[j - 1]));
            else
                __asm__ __volatile__("lqc2 vf3, 0x0(%0)\n"
                                     "vsub.xyz vf11, vf3, vf2\n"
                                     : : "r"(&s[i].pts[j + 1]));
            __asm__ __volatile__("vopmula.xyz ACC, vf10, vf11\n"
                                 "vopmsub.xyz vf7, vf11, vf10\n"
                                 "vsub.w vf7, vf7, vf7\n"
                                 "sqc2 vf7, 0x0(%0)\n"
                                 : : "r"(&s[i].nrm[j]) : "memory");
        }
    }
    for (i = 0; i < h->count; i++) {
        for (j = 0; j < h->n; j++) {
            *(s128 *)(GetMeshClass(c->mesh)->buf[GetMeshClass(c->mesh)->cur] + j * 64
                      + i * (GetMeshClass(c->mesh)->verts * 64 + 16) + 0xB0) = s[i].pts[j];
            {
                char *d = GetMeshClass(c->mesh)->buf[GetMeshClass(c->mesh)->cur] + j * 64
                          + i * (GetMeshClass(c->mesh)->verts * 64 + 16) + 0xC0;

                normalize(d, &s[i].nrm[j]);
            }
        }
    }
    {
        char **m = *(char ***)(lc + 0x144);

        iosDlPushLayer(modelGetDlLayerIndex(*(void **)(m[0] + 0x20), h->surface,
                                            0.0f < *(float *)(m[3] + 0xDC)));
    }
    transMicroCode(0);
    modelSetSurface(*(void **)(**(char ***)(lc + 0x144) + 0x20), h->surface, 0);
    transMicroCode(10);
    iosCopyMatrix(GetMeshClass(c->mesh)->buf[GetMeshClass(c->mesh)->cur] + 0x40, iosgluGetCameraContext() + 0x1A0);
    meshDisp(c->mesh);
    meshFlip(c->mesh);
    iosDlPopLayer();
}
#endif
