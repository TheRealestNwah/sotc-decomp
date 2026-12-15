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
/* 12 diffs (was 15; obj is also pinned to $4 before the if and passed to GetLayoutClass, which fixes both delay slots; was 40 before that). The three quad globals are declared as a union with an int
 * array, so their stores alias the int loads of l->pos/l->rot. geom is copied
 * into a $a1-pinned local before the branch, so both calls reuse the a1 set
 * there like the Original. Remaining: the else-branch a0 = sp goes in the beqz
 * delay slot instead of the jal's, and the quad loads use $t1/$t2 instead of
 * $a2/$a3. */
void ExecEff(int a0, void *obj, int a2, int a3, void *geom)
{
    register void *g __asm__("$5") = geom;
    register void *o __asm__("$4") = obj;
    if (obj != 0) {
        LayoutClass *l = GetLayoutClass(o, g);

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

        GetGeometryPointerQuatPos(&qp, g);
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
