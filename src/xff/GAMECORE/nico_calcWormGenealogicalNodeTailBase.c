/* Tail of a worm. The empty asm between the two matrix asm statements fills an issue slot,
 * which orders the address setup after them as in the Original. Needs -fno-strict-aliasing. */
typedef int s128 __attribute__((mode(TI)));
typedef struct { float x, y, z, w; } __attribute__((aligned(8))) F4;

typedef struct { char pad0[0x10]; s128 pos; s128 vel; char pad30[0x20]; } WormNode;
typedef struct {
    WormNode node[32];
    char padA00[0x20];
    s128 rot[32];
    s128 lastPos[32];
    char padE20[0x80];
    char xEA0[32];
    char xEC0[32];
    char xEE0[32];
    char padF00[0x1298 - 0xF00];
    signed char x1298;
    char pad1299[2];
    signed char x129B;
} WormWork;

extern int D_0017B8C8;
extern s128 ZeroVector;
extern s128 YUnitVector;
extern char *GetSCRCharaAIWorkPtr(int);
extern char *GetLayoutClass(int);
extern void nico_calcWormGenealogicalNodeNextBase(char *);
extern void GetQuaternionByAxisDirZY(void *, void *, void *);

static inline void quatPosToMatrix(float *out, float *quat, float *pos)
{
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
                         : : "r"(out), "r"(quat) : "memory");
    __asm__("");
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(out), "r"(pos));
}

static inline void applyMatrix(void *out, float *mtx, float *v)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n"
                         "lqc2 vf14, 0x0(%2)\n"
                         "lqc2 vf15, 0x10(%2)\n"
                         "lqc2 vf16, 0x20(%2)\n"
                         "lqc2 vf17, 0x30(%2)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(out), "r"(v), "r"(mtx) : "memory");
}

static inline WormWork *aiWork(int id)
{
    return (WormWork *)(((int)GetSCRCharaAIWorkPtr(id) + 0x41B3) & ~0xF);
}

void nico_calcWormGenealogicalNodeTailBase(char *m)
{
    int id = *(int *)m;
    WormWork *wk = aiWork(id);
    char *lay = GetLayoutClass(id);
    WormWork *wk2;

    {
        float mtx[16] __attribute__((aligned(16)));
        F4 v = { 0.0f, 0.0f, -1.0f, 1.0f };
        WormWork *p = wk;

        quatPosToMatrix(mtx, (float *)&p->rot[D_0017B8C8], (float *)&p->node[D_0017B8C8].pos);
        applyMatrix(&p->node[D_0017B8C8 + 1].pos, mtx, (float *)&v);
    }
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(D_0017B8C8 * 0x10 + (int)wk + 0xA30) : "memory");
    wk2 = aiWork(*(int *)m);
    nico_calcWormGenealogicalNodeNextBase(m);
    if (wk2->x129B != 0) {
        int i = D_0017B8C8;
        WormNode *n = (WormNode *)(i * (int)sizeof(WormNode) + (int)wk2);

        n->vel = ZeroVector;
        wk2->lastPos[i] = n->pos;
        wk2->xEA0[i] = 0;
        wk2->xEC0[i] = 0;
        wk2->xEE0[i] = 0;
    }
    D_0017B8C8++;
    if (wk->x1298 == 0) {
        float dir[4] __attribute__((aligned(16)));

        __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                             "lqc2 vf6, 0x0(%2)\n"
                             "vsub.xyzw vf7, vf5, vf6\n"
                             "sqc2 vf7, 0x0(%0)\n"
                             : : "r"(dir), "r"(&wk->node[0].pos), "r"(&wk->node[1].pos) : "memory");
        __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                             "vmul.xyz vf7, vf5, vf5\n"
                             "vmulax.w ACC, vf0, vf7x\n"
                             "vmadday.w ACC, vf0, vf7y\n"
                             "vmaddz.w vf7, vf0, vf7z\n"
                             "vrsqrt Q, vf0w, vf7w\n"
                             "vwaitq\n"
                             "vmulq.xyz vf5, vf5, Q\n"
                             "sqc2 vf5, 0x0(%0)\n"
                             : : "r"(dir) : "memory");
        dir[3] = 1.0f;
        GetQuaternionByAxisDirZY(*(void **)(lay + 0x13C), dir, &YUnitVector);
    }
    __asm__ __volatile__("lqc2 vf14, 0x0(%0)\n"
                         "vmul.xyzw vf15, vf14, vf14\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "vrsqrt Q, vf0w, vf15x\n"
                         "vwaitq\n"
                         "vmulq.xyzw vf15, vf14, Q\n"
                         "sqc2 vf15, 0x0(%0)\n"
                         : : "r"(*(void **)(lay + 0x13C)) : "memory");
}
