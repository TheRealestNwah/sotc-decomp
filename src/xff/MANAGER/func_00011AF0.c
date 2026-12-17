typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u128 a, b, c, d;
} Vtx;

typedef struct {
    u128 p[24];
    u128 q[48];
    u128 r[24];
    u128 s[24];
    int count;
    char pad784[0xC];
} Prim;

typedef struct {
    char pad0[0x10];
    int mode;
    char pad14[0x1F0 - 0x14];
    Vtx v[256];
    int n;
    int pad41F4;
    char flag[0x108];
    Prim out[2];
} GlState;

extern GlState D_00130480;
extern void func_00011730(Prim *, Prim *);
extern void func_00010EF8(Prim *, Prim *);

static void func_00011AF0(void)
{
    int n = D_00130480.n;
    int i, j, k;

    switch (D_00130480.mode) {
    case 1:
    case 2:
        if (n < 2)
            return;
        for (i = 1; i < n; i++) {
            if (D_00130480.flag[i]) {
                Prim *o, *o1;
                int c;
                j = i - 1;
                c = 2;
                __asm__ volatile("");
                o = &D_00130480.out[0];
                o1 = &D_00130480.out[1];
                for (k = 0; j <= i; j++, k++) {
                    Vtx *src = &D_00130480.v[j];
                    o->p[k] = src->a;
                    o->q[k] = src->b;
                    o->r[k] = src->c;
                    o->s[k] = src->d;
                }
                o->count = c;
                o1->count = 0;
                func_00011730(&D_00130480.out[0], &D_00130480.out[1]);
            }
        }
        break;
    case 3:
    case 4:
        if (n < 3)
            return;
        for (i = 2; i < n; i++) {
            if (D_00130480.flag[i]) {
                Prim *o, *o1;
                int c;
                j = i - 2;
                c = 3;
                __asm__ volatile("");
                o = &D_00130480.out[0];
                o1 = &D_00130480.out[1];
                for (k = 0; j <= i; j++, k++) {
                    Vtx *src = &D_00130480.v[j];
                    o->p[k] = src->a;
                    o->q[k] = src->b;
                    o->r[k] = src->c;
                    o->s[k] = src->d;
                }
                o->count = c;
                o1->count = 0;
                func_00010EF8(&D_00130480.out[0], &D_00130480.out[1]);
            }
        }
        break;
    case 5:
        if (n < 3)
            return;
        for (i = 2; i < n; i++) {
            if (D_00130480.flag[i]) {
                Prim *o = &D_00130480.out[0];
                Prim *o1 = &D_00130480.out[1];
                Vtx *src = &D_00130480.v[0];
                o->p[0] = src->a;
                o->q[0] = D_00130480.v[0].b;
                o->r[0] = D_00130480.v[0].c;
                o->s[0] = D_00130480.v[0].d;
                for (j = i - 1, k = 1; j <= i; j++, k++) {
                    Vtx *src = &D_00130480.v[j];
                    o->p[k] = src->a;
                    o->q[k] = src->b;
                    o->r[k] = src->c;
                    o->s[k] = src->d;
                }
                o->count = 3;
                o1->count = 0;
                func_00010EF8(&D_00130480.out[0], &D_00130480.out[1]);
            }
        }
        break;
    }
}
