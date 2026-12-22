/* Particle display-list builder. buildPackets is the same helper as in func_000C3438, here with the mode 7 arm first, each arm with its own UV locals and its own ptclmanBuildEnvPacket call. Built with -fno-strict-aliasing (config/ee_cflags.json). */
typedef int s128 __attribute__((mode(TI)));
extern float func_000C6DA0(void *);
extern void iosGetSinCosf(void *, float);
extern void *ptclDisplayListGet(int);
extern void ptclDisplayListPut(int);
extern void ptclmanBegin(void);
extern void ptclmanBuildEnvPacket(void *, int, void *, void *, void *, float);
extern void ptclmanBuildMatPacket(int, float, float);
extern void ptclmanBuildVtxPacket(void *, int);
extern void ptclmanEnd(void);
extern void transMicroCode(int);
extern int D_001370E0;

typedef struct { float u, v; int a, b; } __attribute__((aligned(8))) UV;
static inline void buildPackets(char *a1, char *a2, void *a3, int type)
{
    if (type == 7) {
        UV t;
        UV uv;
        float u = *(float *)(a2 + 0x12C);
        float v = *(float *)(a2 + 0x130);
        uv = (UV){ u, v, 0, 0 };
        t = uv;
        ptclmanBuildMatPacket(*(int *)(a1 + 0x14), 1.0f, 1.0f);
        ptclmanBuildEnvPacket(&t, 7, a3, 0, 0, 1.0f - *(float *)(a2 + 0x24));
    } else {
        UV t;
        UV uv;
        float u = *(float *)(a2 + 0x58);
        float v = *(float *)(a2 + 0x5C);
        uv = (UV){ u, v, 0, 0 };
        t = uv;
        ptclmanBuildMatPacket(*(int *)(a1 + 0x14), u, v);
        ptclmanBuildEnvPacket(&t, type, a3, 0, 0, 1.0f - *(float *)(a2 + 0x24));
    }
}

static void func_000C2968(char *a0, char *a1, char *a2, unsigned a3, int a4)
{
    char *dl;
    char *p;
    char *src;
    char *p2;
    int n;
    unsigned i;

    dl = (char *)ptclDisplayListGet(*(int *)(a2 + 0x1C));
    if (dl != 0) {
        i = 0;
        src = *(char **)(a0 + 0x128);
        n = 0;
        if (*(unsigned *)(a0 + 0x124) != 0) {
            p2 = dl + 0x20;
            p = dl;
            do {
                if (*(float *)(src + 0x40) != 0.0f) {
                    *(s128 *)p = *(s128 *)src;
                    *(float *)(p + 0xC) = *(float *)(a0 + 0x144) * *(float *)(src + 0x4C);
                    *(float *)(p + 0x10) = *(float *)(a0 + 0x70) * *(float *)(src + 0x68);
                    *(float *)(p + 0x14) = *(float *)(a0 + 0x74) * *(float *)(src + 0x70);
                    *(float *)(p + 0x18) = *(float *)(a0 + 0x78) * *(float *)(src + 0x78);
                    *(float *)(p + 0x1C) = *(float *)(a0 + 0x140) * *(float *)(src + 0x54) * func_000C6DA0(src);
                    __asm__ __volatile__("lqc2 vf7, 0x0(%0)\n"
                                         "vminiw.xyzw vf7, vf7, vf0w\n"
                                         "vmaxx.xyzw vf7, vf7, vf0x\n"
                                         "sqc2 vf7, 0x0(%0)\n"
                                         : : "r"(p + 0x10) : "memory");
                    iosGetSinCosf(p2, *(float *)(src + 0x98) + 0.78539816f);
                    p += 0x30;
                    p2 += 0x30;
                    n++;
                }
                i++;
                src = *(char **)(src + 0xA8);
            } while (i < *(unsigned *)(a0 + 0x124));
        }
        if (n != 0 && D_001370E0 != 0) {
            ptclDisplayListPut(n);
            transMicroCode(7);
            ptclmanBegin();
            buildPackets(a1, a2, (void *)a4, a3);
            switch (a3) {
            case 1: case 2: case 3: case 4: case 5: case 7:
                ptclmanBuildVtxPacket(dl, n);
            }
            ptclmanEnd();
        }
    }
}
