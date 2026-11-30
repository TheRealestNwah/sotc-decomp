typedef int s128 __attribute__((mode(TI)));

typedef struct LayoutClass {
    char pad0[0x90];
    s128 color;
    char padA0[0x94];
    int pos;
    char pad138[4];
    int rot;
} LayoutClass;

typedef struct QuatPos {
    s128 rot;
    s128 pos;
} QuatPos;

extern s128 All1Vector;
extern int D_00139F78;
extern int D_00139F7C;
extern int D_00139F80;
extern int D_00139F84;
extern int D_00139F88;
typedef union { s128 q; int i[4]; } Q;
extern Q B_0015E420;
extern Q B_0015E430;
extern Q B_0015E440;
extern LayoutClass *GetLayoutClass(void *, void *);
extern int GetCharacterClass(void *);
extern void GetGeometryPointerQuatPos(QuatPos *, void *);
extern void func_000ED618(int, int);

#ifdef NONMATCHING
/* 40 diffs. The three quad globals are declared as a union with an int
 * array, so their stores alias the int loads of l->pos/l->rot and the
 * then-branch matches. Remaining: the else-branch reloads a1 = geom before
 * GetGeometryPointerQuatPos, where the Original reuses the a1 set before the
 * branch; that one extra word shifts the rest. Declaring the call with one
 * argument (not its real signature) gives 12, register allocation only. */
void ExecEff(int a0, void *obj, int a2, int a3, void *geom)
{
    if (obj != 0) {
        LayoutClass *l = GetLayoutClass(obj, geom);

        D_00139F78 = (int)obj;
        D_00139F7C = GetCharacterClass(obj);
        B_0015E430.q = *(s128 *)l->pos;
        B_0015E440.q = *(s128 *)l->rot;
        B_0015E420.q = l->color;
        D_00139F84 = a2;
        D_00139F88 = a3;
        D_00139F80 = (int)geom;
    } else {
        QuatPos qp;

        GetGeometryPointerQuatPos(&qp, geom);
        B_0015E430.q = qp.pos;
        B_0015E440.q = qp.rot;
        B_0015E420.q = All1Vector;
        D_00139F84 = a2;
        D_00139F88 = a3;
        D_00139F80 = (int)geom;
        D_00139F78 = 0;
        D_00139F7C = 0;
    }
    func_000ED618(a0, 0);
}
#endif
