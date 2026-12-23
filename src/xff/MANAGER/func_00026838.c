#include "port.h"

extern volatile int gsRegBegin(void);
extern void gsReg(int, EE_LONG);
extern void gsRegEnd(void);

typedef struct {
    float x;
    float y;
    float z;
} Vertex;

static inline EE_LONG xyz(float fx, float fy)
{
    int x = (int)fx;
    int y = (int)fy;

    x = (x << 4) + (int)((fx - x) * 16.0f);
    y = (y << 4) + (int)((fy - y) * 16.0f);
    return x | ((EE_LONG)y << 16);
}

static void func_00026838(Vertex *v)
{
    EE_LONG z = 0xFFFFFFFF00000000;

    gsRegBegin();
    gsReg(0, 0x82);
    gsReg(1, 0x3F800000808080FF);
    gsReg(4, xyz(v[0].x, v[0].y) | z);
    gsReg(4, xyz(v[1].x, v[1].y) | z);
    gsReg(4, xyz(v[3].x, v[3].y) | z);
    gsReg(4, xyz(v[2].x, v[2].y) | z);
    gsReg(4, xyz(v[0].x, v[0].y) | z);
    gsRegEnd();
}
