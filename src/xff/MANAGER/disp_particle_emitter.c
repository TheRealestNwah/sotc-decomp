typedef struct {
    char *name;
    int users;
    int tex;
} PT;
extern PT g_ainParticleTextureStore[];
extern void texTransRequest(int, int, int);
extern void get_particle_parameter_blend_disp(float *, void *, void *, int, float);
extern void get_world_matrixSR(void *, void *, char *, int);
extern void func_000C36B0(char *, char *, char *);
extern void func_000C3438(char *, char *, char *, void *);
extern int func_000C6BF0(char *);
extern void func_000C2968(char *, char *, char *, int, void *);
extern void func_000C6A90(char *, char *, char *, void *);
extern void func_000C39B0(char *, char *, char *);
extern void func_000C2C10(char *, char *, char *);
extern void func_000C2F88(char *, char *, char *, float *, void *);

/* spimdisasm splits this at func_000C2930; this function covers both. */
void disp_particle_emitter(char *e, char *b, void *c)
{
    float m[16];
    char *base;
    char *p;
    int type;

    if (*(int *)(e + 0x198) != 1)
        return;
    base = *(char **)(b + 0xD4);
    p = base + *(int *)(e + 0x118) * 0x1BC;
    type = *(int *)(p + 0xC);
    if (type != 4) {
        texTransRequest(g_ainParticleTextureStore[*(int *)(base + 8)].tex, 0, 0);
        type = *(int *)(p + 0xC);
    }
    if (type == 0) {
        __asm__ __volatile__("break 0");
        return;
    }
    if (type == 1) {
        if (*(int *)(p + 0x18C) == 0) {
            if (*(int *)(b + 0xB0) == 1) {
                func_000C36B0(e, p, b);
            } else {
                int k = *(int *)(b + 0x120) < 2;
                /* keeps k opaque so == 0 is sltiu, not xori */
                __asm__("" : "+r"(k));
                if ((k == 0) == type) {
                get_world_matrixSR(m, e + 0x30, b, 1);
                func_000C3438(e, p, b, m);
            } else {
                int r = func_000C6BF0(b);
                if (r == 1)
                    get_world_matrixSR(m, e + 0x30, b, 0);
                else
                    get_world_matrixSR(m, e + 0x30, b, 1);
                func_000C2968(e, p, b, r, m);
            }
            }
        } else {
            get_world_matrixSR(m, e + 0x30, b, 0);
            func_000C6A90(e, p, b, m);
        }
    } else if (type == 2) {
        if (*(int *)(b + 0xB0) == 1)
            func_000C39B0(e, p, b);
        else
            func_000C2C10(e, p, b);
    } else if (type == 3) {
    } else if (type == 4) {
        float blend[4];
{ float *bq = blend; __asm__("" : "+r"(bq)); ((void (*)(float *, void *, void *, float, int))get_particle_parameter_blend_disp)(bq, b, c, *(float *)(e + 0x16C), *(int *)(e + 0x118)); }
        get_world_matrixSR(m, e + 0x30, b, 1);
        func_000C2F88(e, p, b, blend, m);
    }
}
