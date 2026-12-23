#include "port.h"

extern void iosDlPushLayer(int);
extern void iosDlPopLayer(void);
extern volatile int gsRegBegin(void);
extern void gsReg(int, EE_LONG);
extern void gsRegEnd(void);

typedef struct {
    float x0;
    float y0;
    float x1;
    float y1;
} Rect;

static inline EE_LONG xyz(float fx, float fy, int off)
{
    int x = (int)fx;
    int y = (int)fy;

    x = (x << 4) + (int)((fx - x) * 16.0f) + off;
    y = (y << 4) + (int)((fy - y) * 16.0f) + off;
    return x | ((EE_LONG)y << 16);
}

/* Draws the outline of a rectangle on the topmost layer. */
static void func_00026568(Rect *r)
{
    EE_LONG z = 0xFFFFFFFF00000000;
    int off = 0x8000;

    iosDlPushLayer(0x1A);
    gsRegBegin();
    gsReg(0, 0x82);
    gsReg(1, 0x3F80000080808080);
    gsReg(4, xyz(r->x0, r->y0, off) | z);
    gsReg(4, xyz(r->x1, r->y0, off) | z);
    gsReg(4, xyz(r->x1, r->y1, off) | z);
    gsReg(4, xyz(r->x0, r->y1, off) | z);
    gsReg(4, xyz(r->x0, r->y0, off) | z);
    gsRegEnd();
    iosDlPopLayer();
}
