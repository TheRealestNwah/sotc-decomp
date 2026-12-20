/* Parked: 17 diffs with -fno-strict-aliasing (set for this file in config/ee_cflags.json; 187 without). The last unmatched function in its group. Draws the screen blur as rotated, scaled copies of the frame. BgVec compound literals build the rect and rgba, uv is written field by field (a compound literal stores it in a different order), the gsReg values are cast to unsigned long, the vertices are float v[4][4], and the angle uses (float)(count - i); the scalar locals are declared in stack-slot order. The w == 256 TEX0 operands are pinned, the TBP | 0x10000 value to $a1 and the constant to $v0, behind an empty asm. In the rotation path ox/oy are computed after the vertex setup (the Original divides there), and the vertices are built from four temps with z/w stored first and v[0][0] stored last. In the straight path fh/fw are pinned to $f5/$f4. Left: the w == 256 TEX0 lui register ($v1 in the Original), the r[2]/r[3] store order, f-register picks in the rotation path (float register pins there have no effect) and its vertex store order. The {0x80,0x80,0x80,0x80} literal must land at RO_0013C9C0. */
#ifdef NONMATCHING
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) Vec4f;
typedef struct { int v[4]; } __attribute__((aligned(16))) BgVec;

extern int getDrawScreenWidth(void);
extern int getDrawScreenHeight(void);
extern void iosDlPushLayer(int);
extern void iosDlPopLayer(void);
extern void gsRegBegin(void);
extern void gsRegEnd(void);
extern void gsReg(long, long);
extern int getFrameBufferSizeFBP(void);
extern int getFrameBufferSizeTBP(void);
extern int getDrawBufferAddressFBP(void);
extern int getDrawBufferAddressTBP(void);
extern void spriteTexFast(int x, int y, int w, int h, unsigned int z, int *uv, int *rgba, int abe);
extern void iosRotMatrixZ(void *, float);
extern void iosSetRootDC(void);

static inline void vu0ApplyMatrix(void *v, void *out, void *m)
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
                         : : "r"(out), "r"(m), "r"(v) : "memory");
}

#define TOFIX(f) (((int)(f) << 4) + (int)(((f) - (float)(int)(f)) * 16.0f) + 0x8000)
#define ABS(x) ((x) < 0 ? -(x) : (x))

void screenBlur(int layer, int w, int h, int count, int dx, int dy, int alpha, float angle, float zoom)
{
    BgVec col;
    BgVec rgba;
    BgVec uv;
    int uvs[2][2];
    int xy[4];
    float r[4];
    float mat[16] __attribute__((aligned(16)));
    float v[4][4] __attribute__((aligned(16)));
    int i;
    float scale;
    long tex0;
    int sw;
    int sh;
    int div;
    int n;

    sw = getDrawScreenWidth();
    sh = getDrawScreenHeight();
    tex0 = 0xCC82L << 19;
    iosDlPushLayer(layer);
    gsRegBegin();
    gsReg(0x4C, getFrameBufferSizeFBP() | ((unsigned long)((w >> 6) & 0x3F) << 16) | 0x1000000);
    gsReg(0x18, ((0x800 - w / 2) << 4) | ((unsigned long)((0x800 - h / 2) << 4) << 32));
    gsReg(0x40, ((unsigned long)(w - 1) << 16) | ((unsigned long)(h - 1) << 48));
    gsReg(0x4A, 0);
    gsReg(0x3B, (0x80L << 32) | 0x80);
    gsReg(0x47, 0x31001);
    gsReg(0x42, 0x44);
    gsReg(0x3F, 0);
    gsReg(8, 5);
    gsReg(0x14, 0x60);
    col = (BgVec){ { (-w / 2) << 4, (-h / 2) << 4, w << 4, h << 4 } };
    rgba = (BgVec){ { 0x80, 0x80, 0x80, 0x80 } };
    uv.v[0] = 4; uv.v[1] = 4; uv.v[2] = sw << 4; uv.v[3] = sh << 4;
    gsReg(6, getDrawBufferAddressTBP() | ((unsigned long)(sw / 64) << 14) | tex0);
    spriteTexFast(col.v[0], col.v[1], col.v[2], col.v[3], 0xFFFFFF, uv.v, rgba.v, 0);
    gsReg(0x47, 0x31001);
    gsReg(0x3F, 0);
    if (w == 0x100)
        { register long t asm("$5"); register long k asm("$2"); t = getFrameBufferSizeTBP() | 0x10000; k = 0xC402L << 19; __asm__("" : "+r"(t), "+r"(k)); gsReg(6, t | k); }
    else
        gsReg(6, getFrameBufferSizeTBP() | ((unsigned long)(w / 64) << 14) | tex0);
    gsReg(0x4C, getDrawBufferAddressFBP() | ((unsigned long)((sw >> 6) & 0x3F) << 16));
    div = 1;
    gsReg(0x18, ((0x800 - sw / 2) << 4) | ((unsigned long)((0x800 - sh / 2) << 4) << 32));
    gsReg(0x40, ((unsigned long)(sw - 1) << 16) | ((unsigned long)(sh - 1) << 48));
    gsReg(0x42, 0x44);
    col.v[0] = 0x80;
    col.v[1] = 0x80;
    col.v[2] = 0x80;
    col.v[3] = alpha;
    gsReg(8, 5);
    for (i = 0; i < count; i++) {
        div++;
        uvs[0][0] = 0;
        uvs[0][1] = 0;
        uvs[1][0] = w;
        uvs[1][1] = h;
        n = count - i;
        scale = (zoom - 1.0f) * (float)n / (float)count + 1.0f;
        col.v[3] = 0x80 / div;
        if (col.v[3] <= 0)
            continue;
        gsReg(1, col.v[0] | ((unsigned long)col.v[1] << 8) | ((unsigned long)col.v[2] << 16) | ((unsigned long)col.v[3] << 24) | (0x3F800000L << 32));
        if (ABS(angle) < 0.015707961f) {
            register float fh asm("$f5") = (float)sh * scale;
            register float fw asm("$f4") = (float)sw * scale;
            r[0] = (float)(dx * n / count) - fw * 0.5f;
            r[1] = (float)(dy * n / count) - fh * 0.5f;
            r[2] = r[0] + fw;
            r[3] = r[1] + fh;
            gsReg(0, 0x156);
            xy[0] = TOFIX(r[0]);
            xy[1] = TOFIX(r[1]);
            xy[2] = TOFIX(r[2]);
            xy[3] = TOFIX(r[3]);
            gsReg(3, ((uvs[0][0] << 4) + 8) | ((unsigned long)((uvs[0][1] << 4) + 8) << 16));
            gsReg(4, xy[0] | ((unsigned long)xy[1] << 16) | (-1L << 32));
            gsReg(3, ((uvs[1][0] << 4) + 8) | ((unsigned long)((uvs[1][1] << 4) + 8) << 16));
            gsReg(4, xy[2] | ((unsigned long)xy[3] << 16) | (-1L << 32));
        } else {
            float ang = -angle * (float)(count - i) / (float)count;
            float ox;
            float oy;
            int k;
            {
            float x0 = (float)-sw * scale * 0.5f;
            float x1 = (float)sw * scale * 0.5f;
            float y0 = (float)-sh * scale * 0.5f;
            float y1 = (float)sh * scale * 0.5f;
            v[0][2] = 0.0f;
            v[0][3] = 1.0f;
            v[1][2] = 0.0f;
            v[1][3] = 1.0f;
            v[2][2] = 0.0f;
            v[2][3] = 1.0f;
            v[3][2] = 0.0f;
            v[3][3] = 1.0f;
            v[0][1] = y0;
            v[1][1] = y0;
            v[1][0] = x1;
            v[2][0] = x0;
            v[2][1] = y1;
            v[3][0] = x1;
            v[3][1] = y1;
            v[0][0] = x0;
            }
            ox = (float)(dx * n / count);
            oy = (float)(dy * n / count);
            gsReg(0, 0x154);
            iosRotMatrixZ(mat, ang);
            for (k = 0; k < 4; k++) {
                vu0ApplyMatrix(&v[k], &v[k], mat);
                v[k][0] += ox;
                v[k][1] += oy;
                gsReg(3, ((uvs[k % 2][0] << 4) + 8) | ((unsigned long)((uvs[k / 2][1] << 4) + 8) << 16));
                xy[0] = TOFIX(v[k][0]);
                xy[1] = TOFIX(v[k][1]);
                gsReg(4, xy[0] | ((unsigned long)xy[1] << 16) | (-1L << 32));
            }
        }
    }
    gsReg(0x47, 0x5000D);
    gsRegEnd();
    iosSetRootDC();
    iosDlPopLayer();
}
#endif
