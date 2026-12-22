/* Runs the cloth dynamics for the player's mantle. The first two cloths each get their own parameter
 * block. The helper's parameter and store orders give the Original's constant order (f8 and fC first,
 * s10 stored right after f0). The empty asm keeps i++ from counting as a dependent of the s10 store,
 * which would otherwise schedule that store before f0. */
typedef struct {
    float f0;
    float f4;
    float f8;
    float fC;
    short s10;
    short s12;
    short s14;
} ClothParam;

extern int D_0017AEA0;
extern int D_0017AEA8;
extern char *GetLayoutClass(void *);
extern char *GetCharacterClass(void *);
extern int getClothDynamics(char *, char *, float, float, int, int (*)(), ClothParam *);
extern int func_0007EF98();

static inline void execMantleCloth(char *cloth, char *lay, float x, float y, int arg, float f8, float fC,
                                   float f0, float f4, short s10, short s12, short s14)
{
    ClothParam param;

    param.f0 = f0;
    param.s10 = s10;
    param.f4 = f4;
    param.f8 = f8;
    param.fC = fC;
    param.s12 = s12;
    param.s14 = s14;
    getClothDynamics(cloth, lay, x, y, arg, func_0007EF98, &param);
}

void nico_execPlayerMantle(void *obj, int arg, float x, float y)
{
    char *lay = GetLayoutClass(obj);
    char *t = *(char **)(lay + 0x178);
    char *cloth = *(char **)t;
    int n = *(short *)(t + 4);
    char *cc;
    int i;

    if (*(void **)(lay + 0x194) != 0 && (cc = GetCharacterClass(*(void **)(lay + 0x194))) != 0 && *(int *)(cc + 0x1070) != 1) {
        D_0017AEA0 = D_0017AEA8 = 0;
    }
    for (i = 0; i < n; i++, cloth += 0x90) {
        if (i == 0) {
            execMantleCloth(cloth, lay, x, y, arg, -0.08f, -0.1f, -0.03f, -0.05f, -1, 0, -0x1000);
        } else if (i == 1) {
            execMantleCloth(cloth, lay, x, y, arg, 0.14f, 0.12f, 0.0f, -0.05f, 1, -0x800, 0xC00);
            __asm__("");
        }
    }
}
