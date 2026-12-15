#ifdef NONMATCHING /* 8 diffs (was 41): no volatile; pr.state is read back through an int *pp, v[8] = 1 is stored early and pr.flag = 0 last, with an empty asm volatile (no clobber). func_00053F80 is a same-file static in the Original. */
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
    CharClass *cls;
    MotPredict pr;
    int r;
    int key;

    cls = GetCharacterClass(chr);
    pr.blk = cls->blk;
    pr.state = state;
     
     pr.blk.v[8] = 1; 
     __asm__ volatile("");
    key = pr.blk.v[0];
     
    {
        int *pp = &pr.state;
         res->state = pp[0]; res->a = 0; res->b = 0; 
    }
     pr.flag = 0; 
    r = func_00053F80(res, cls, &pr, key);
    if (r < 0) {
        return;
    }
    if (r != 0) {
        return;
    }
    func_00054F18(res, cls, &pr, key);
}
#endif
