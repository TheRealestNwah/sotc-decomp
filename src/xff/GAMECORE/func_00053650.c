typedef int s128 __attribute__((mode(TI)));
extern int DldSysUndefSymbol;
typedef struct { long a[2]; } L2;
extern int ptclDisplayListGet(int);
extern void iosUnitMatrix(void *);
extern void iosRotMatrixX(void *, float);
extern void iosDlPushLayer(int);
extern void iosDlPopLayer(void);
extern void modelResetSurface(int);
extern void ptclDisplayListPut(int);
extern void texTransRequest(int, int, int);
extern void transMicroCode(int);
extern void ptclmanBegin(void);
extern void ptclmanBuildMatPacket(int, float, float);
extern void ptclmanBuildEnvPacket(void *, float, int, void *, int, int);
extern void ptclmanBuildVtxPacket(int, int);
extern void ptclmanEnd(void);

static inline char *dldRes(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    return (t != 0 && t != (char *)DldSysUndefSymbol) ? *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
}

typedef union { s128 q; float f[4]; } QF;
extern char *iosgluGetCameraContext(void);
extern float AI_GetInterRatio(float, float, float, float, float);
extern L2 RO_0017D3D0;

static void func_00053650(char *obj, char *w, char *tbl, s128 *colp)
{
    int n = *(int *)(w + 0xF8);
    int rem = *(int *)(w + 0xF4) % n;
    int per = n >= 0 ? *(int *)(w + 0xF4) / n : *(int *)(w + 0xF4);
    int i;
    char *tab;
    char *p;
    char *cur;
    char *cam;
    struct { L2 env; float m[16]; s128 eye; s128 col; } L;

    p = dldRes((unsigned int *)(*(char **)(obj + 0x1C) + 0x1C));
    {
        unsigned int *h = (unsigned int *)p;
        int off = *h & 0x3FFFF;
        char *t = off != 0 ? *(char **)((char *)h - off) : 0;
        if (t != 0 && t != (char *)DldSysUndefSymbol)
            tab = *(char **)(t + 0x10) + ((*h >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC);
        else
            tab = 0;
    }
    cur = tbl;
    L.env = RO_0017D3D0;
    cam = iosgluGetCameraContext();
    if (*(int *)(w + 0xF8) <= 0)
        return;
    iosUnitMatrix(L.m);
    iosRotMatrixX(L.m, 1.5707963f);
    L.eye = *(s128 *)(cam + 0x140);
    if (tab == 0)
        return;
    iosDlPushLayer(0x12);
    modelResetSurface(0x12);
    for (i = 0; i < n; i++) {
        char *e = cur;
        int cnt = 0;
        float r = *(float *)(*(char **)(w + 0x114) + 0x30);
        float r2 = r * r;
        float near = r2 * 0.8f;
        int m = per + (i < rem);
        int k;

        L.col = *colp;
        if (m > 0) {
            s128 *eye = &L.eye;

            k = m;
            do {
                float d;

                k--;
                asm("lqc2 vf5, 0x0(%1)\n"
                    "lqc2 vf6, 0x0(%2)\n"
                    "vsub.xyzw vf7, vf5, vf6\n"
                    "vmul.xyz vf7, vf7, vf7\n"
                    "vaddy.x vf7, vf7, vf7y\n"
                    "vaddz.x vf7, vf7, vf7z\n"
                    "qmfc2.ni $2, vf7\n"
                    "mtc1 $2, %0\n"
                    : "=f"(d) : "r"(eye), "r"(e + 0x20) : "$2");
                if (d < near) {
                    *(float *)(e + 0x10) = ((float *)&L.col)[3];
                    cnt++;
                } else if (d < r2) {
                    cnt++;
                    *(float *)(e + 0x10) = AI_GetInterRatio(d, near, r2, ((float *)&L.col)[3], 0.0f);
                } else {
                    *(float *)(e + 0x10) = -1.0f;
                }
                e += 0x80;
            } while (k != 0);
        }
        if (cnt > 0) {
            int dl = ptclDisplayListGet(cnt);
            if (dl != 0) {
                char *out = (char *)dl;
                char *tex = *(char **)(dldRes((unsigned int *)(tab + i * 4)) + 0xC);

                for (k = 0, e = cur; k < m; k++, e += 0x80) {
                    if (0.0f <= *(float *)(e + 0x10)) {
                        *(s128 *)out = *(s128 *)(e + 0x20);
                        *(s128 *)(out + 0x20) = *(s128 *)(e + 0x30);
                        *(float *)(out + 0xC) = AI_GetInterRatio(*(float *)(e + 4), 0.0f, 1.0f, *(float *)(w + 0xFC), *(float *)(w + 0x100));
                        *(s128 *)(out + 0x10) = L.col;
                        *(float *)(out + 0x1C) = *(float *)(e + 0x10);
                        out += 0x30;
                    }
                }
                ptclDisplayListPut(cnt);
                texTransRequest((int)tex, 0, 0);
                transMicroCode(7);
                ptclmanBegin();
                ptclmanBuildMatPacket(0, 1.0f, 1.0f);
                ptclmanBuildEnvPacket(&L.env, 1.0f, 2, L.m, 0, 0);
                ptclmanBuildVtxPacket(dl, cnt);
                ptclmanEnd();
            }
        }
        *(int *)(w + 0x118) += cnt;
        cur += m << 7;
    }
    iosDlPopLayer();
}
