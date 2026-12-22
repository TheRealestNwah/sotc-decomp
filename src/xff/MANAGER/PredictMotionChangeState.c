/* Predicts what changing chr's motion to state would do. The pins, the asm that keeps one and s live and
   the volatile reread of pr.state reproduce the Original's store order, and
   the argument locals interleave the call's arguments with the stores. */
typedef struct {
    int v[16];
} MotBlk;
typedef struct {
    char pad[0x1C0];
    MotBlk blk;
} CharClass;
typedef struct {
    MotBlk blk;
    int state;
    int flag;
} MotPredict;
typedef struct {
    int state;
    int a;
    int b;
} MotResult;
extern CharClass *GetCharacterClass(int);
extern int func_00053F80(MotResult *, CharClass *, MotPredict *, int);
extern void func_00054F18(MotResult *, CharClass *, MotPredict *, int);

void PredictMotionChangeState(MotResult *res, int chr, int state)
{
    CharClass *cls = GetCharacterClass(chr);
    MotPredict pr;
    int r;
    int key;
    register int one asm("$2") = 1;
    register int s asm("$8");

    __asm__ volatile("" : "+r"(one));
    pr.blk = cls->blk;
    {
        MotResult *a0;
        CharClass *a1;
        MotPredict *a2;
        int a3;

        a0 = res;
        pr.state = state;
        a1 = cls;
        key = pr.blk.v[0];
        a2 = &pr;
        s = *(volatile int *)&pr.state;
        pr.blk.v[8] = one;
        a3 = key;
        res->b = 0;
        res->state = s;
        res->a = 0;
        __asm__("" : : "r"(one), "r"(s));
        pr.flag = 0;
        r = func_00053F80(a0, a1, a2, a3);
    }
    if (r < 0)
        return;
    if (r != 0)
        return;
    func_00054F18(res, cls, &pr, key);
}
