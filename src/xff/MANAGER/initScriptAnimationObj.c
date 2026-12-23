/* The nesting is what the Original's store order shows: each part of the literal is its own group.
 */
typedef struct {
    struct {
        struct {
            int w0;
            int w4;
            int w8;
            int wC;
            int w10;
            int w14;
            int w18;
            int w1C;
            int w20;
            int w24;
            int w28;
            int w2C;
            int w30;
            int w34;
            int w38;
            int w3C;
            int w40;
            int w44;
            int w48;
            int w4C;
        } a;
        struct {
            float w50;
            int w54;
            int w58;
            int w5C;
            int w60;
            int w64;
            int w68;
            int w6C;
            int w70;
            int w74;
            int w78;
        } b;
    } head;
    struct {
        int w7C;
        int w80;
        int w84;
        int w88;
        int w8C;
        int w90;
        int w94;
        int w98;
        int w9C;
        int wA0;
        int wA4;
        int wA8;
        int wAC;
        int wB0;
        int wB4;
        int wB8;
        int wBC;
    } tail;
} SeqCreate;

typedef struct {
    int f0, f1, f2, f3, f4, f5;
    float f6;
    int f7, f8, f9, f10, f11, f12, f13;
} Info;

extern void *CreateScriptAnimationObj(int, int, SeqCreate);

/* Creates a script animation object from a definition and its info block. */
void *initScriptAnimationObj(int a0, int a1, int a2, int a3, int *t0, int t1, Info *t2, int t3,
                             int t4)
{
    SeqCreate c = {{{*t0,    1,      0,      0,      0,       0,           0,      0, 0, t2->f8,
                     t2->f0, t2->f1, t2->f2, t2->f3, t2->f11, t2->f13 | 7, t2->f4, 0, 0, t2->f5},
                    {t2->f6, t2->f9, 0, 0, 0, 0, 0, 0, 0, t2->f10, 0}},
                   {a2, 0, 0x1000, t3, 0, t4, 0, 0, 0, 0, a0, a1, (int)t0, 1, 0, t1, 1}};

    return CreateScriptAnimationObj(a3, 0, c);
}
