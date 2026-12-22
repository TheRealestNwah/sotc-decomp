/* Draws the screen blur as count rotated, scaled copies of the frame, each fainter than the last.
 */
typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4f;
typedef struct {
    int x, y, w, h;
} __attribute__((aligned(16))) BgVec;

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
                         :
                         : "r"(out), "r"(m), "r"(v)
                         : "memory");
}

#define TOFIX(f) (((int)(f) << 4) + (int)(((f) - (float)(int)(f)) * 16.0f) + 0x8000)
#define ABS(x) ((x) < 0 ? -(x) : (x))

void screenBlur(int layer, int w, int h, int count, int dx, int dy, int alpha, float angle,
                float zoom)
{
    BgVec col;
    BgVec rgba;
    BgVec uv;
    int uvs[2][2];
    int xy[4];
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
    col = (BgVec){(-w / 2) << 4, (-h / 2) << 4, w << 4, h << 4};
    rgba = (BgVec){0x80, 0x80, 0x80, 0x80};
    uv = (BgVec){4, 4, sw << 4, sh << 4};
    gsReg(6, getDrawBufferAddressTBP() | ((unsigned long)(sw / 64) << 14) | tex0);
    spriteTexFast(col.x, col.y, col.w, col.h, 0xFFFFFF, &uv.x, &rgba.x, 0);
    gsReg(0x47, 0x31001);
    gsReg(0x3F, 0);
    if (w == 0x100)
        gsReg(6, getFrameBufferSizeTBP() | ((unsigned long)(w / 64) << 14) | (0xC402L << 19));
    else
        gsReg(6, getFrameBufferSizeTBP() | ((unsigned long)(w / 64) << 14) | tex0);
    gsReg(0x4C, getDrawBufferAddressFBP() | ((unsigned long)((sw >> 6) & 0x3F) << 16));
    div = 1;
    gsReg(0x18, ((0x800 - sw / 2) << 4) | ((unsigned long)((0x800 - sh / 2) << 4) << 32));
    gsReg(0x40, ((unsigned long)(sw - 1) << 16) | ((unsigned long)(sh - 1) << 48));
    gsReg(0x42, 0x44);
    col.x = 0x80;
    col.y = 0x80;
    col.w = 0x80;
    col.h = alpha;
    gsReg(8, 5);
    for (i = 0; i < count; i++) {
        div++;
        uvs[0][0] = 0;
        uvs[0][1] = 0;
        uvs[1][0] = w;
        uvs[1][1] = h;
        n = count - i;
        scale = (zoom - 1.0f) * (float)n / (float)count + 1.0f;
        col.h = 0x80 / div;
        if (col.h <= 0)
            continue;
        gsReg(1, col.x | ((unsigned long)col.y << 8) | ((unsigned long)col.w << 16) |
                     ((unsigned long)col.h << 24) | (0x3F800000L << 32));
        if (ABS(angle) < 0.015707961f) {
            float fw = (float)sw * scale;
            float fh = (float)sh * scale;
            float r[4] = {(float)(dx * n / count) - fw * 0.5f, (float)(dy * n / count) - fh * 0.5f,
                          (float)(dx * n / count) - fw * 0.5f + fw,
                          (float)(dy * n / count) - fh * 0.5f + fh};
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
            float mat[16] __attribute__((aligned(16)));
            float v[4][4] __attribute__((aligned(16))) = {
                {(float)-sw * scale * 0.5f, (float)-sh * scale * 0.5f, 0.0f, 1.0f},
                {(float)sw * scale * 0.5f, (float)-sh * scale * 0.5f, 0.0f, 1.0f},
                {(float)-sw * scale * 0.5f, (float)sh * scale * 0.5f, 0.0f, 1.0f},
                {(float)sw * scale * 0.5f, (float)sh * scale * 0.5f, 0.0f, 1.0f}};
            float ox;
            float oy;
            int k;
            ox = (float)(dx * n / count);
            oy = (float)(dy * n / count);
            gsReg(0, 0x154);
            iosRotMatrixZ(mat, ang);
            for (k = 0; k < 4; k++) {
                vu0ApplyMatrix(&v[k], &v[k], mat);
                v[k][0] += ox;
                v[k][1] += oy;
                gsReg(3, ((uvs[k % 2][0] << 4) + 8) |
                             ((unsigned long)((uvs[k / 2][1] << 4) + 8) << 16));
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
