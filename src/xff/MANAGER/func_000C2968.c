/* Parked: 96 diffs with -fno-strict-aliasing (set for this file in config/ee_cflags.json; 113 without). Particle display-list builder: copies each live particle (src+0x40 != 0) as a quadword, scales four words by the emitter factors, clamps the colour quad at p+0x10 with VU0 and adds the sin/cos of angle + pi/4. It then builds the matrix and env packets (a3 == 7 uses a2+0x12C/0x130 with unit scale, other modes use a2+0x58/0x5C) and the vertex packet for modes 1-5 and 7. Remaining: ptclmanBuildMatPacket gets the 16-byte {x, y, 0, 0} block as a stack copy at sp+0 in the Original, with no pointer register, and ptclmanBuildEnvPacket gets the address of that copy plus a zero in $t0. Declaring the argument as a struct by value, as s128, or through varargs passes a pointer or a register instead (113-133). */
#ifdef NONMATCHING
typedef int s128 __attribute__((mode(TI)));
typedef struct { float x, y; int z, w; } V4;
extern float func_000C6DA0(void *);
extern void iosGetSinCosf(void *, float);
extern void *ptclDisplayListGet(int);
extern void ptclDisplayListPut(int);
extern void ptclmanBegin(void);
extern void ptclmanBuildEnvPacket(V4, unsigned, int, int, float);
extern void ptclmanBuildMatPacket(int, float, float, V4);
extern void ptclmanBuildVtxPacket(void *, int);
extern void ptclmanEnd(void);
extern void transMicroCode(int);
extern int D_001370E0;

void func_000C2968(char *a0, char *a1, char *a2, unsigned a3, int a4)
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
        n = 0;
        src = *(char **)(a0 + 0x128);
        if (*(unsigned *)(a0 + 0x124) != 0) {
            p = dl;
            p2 = dl + 0x20;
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
                    iosGetSinCosf(p2, *(float *)(src + 0x98) + 0.7853981f);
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
            if (a3 == 7) {
                V4 v;
                v.x = *(float *)(a2 + 0x12C);
                v.y = *(float *)(a2 + 0x130);
                v.z = 0;
                v.w = 0;
                ptclmanBuildMatPacket(*(int *)(a1 + 0x14), 1.0f, 1.0f, v);
                ptclmanBuildEnvPacket(v, 7, a4, 0, 1.0f - *(float *)(a2 + 0x24));
            } else {
                V4 v;
                v.x = *(float *)(a2 + 0x58);
                v.y = *(float *)(a2 + 0x5C);
                v.z = 0;
                v.w = 0;
                ptclmanBuildMatPacket(*(int *)(a1 + 0x14), v.x, v.y, v);
                ptclmanBuildEnvPacket(v, a3, a4, 0, 1.0f - *(float *)(a2 + 0x24));
            }
            switch (a3) {
            case 1: case 2: case 3: case 4: case 5: case 7:
                ptclmanBuildVtxPacket(dl, n);
            }
            ptclmanEnd();
        }
    }
}
#endif
