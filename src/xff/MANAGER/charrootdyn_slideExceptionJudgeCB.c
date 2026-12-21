/* Slide exception judge callback on a collision's attribute bits. The mask test sits inside
   the else arm, entered through lot from the p[0] == 0 path, and both arms share one return 0:
   that gives the Original's layout and puts the else arm's constant in $v0. The empty asms keep
   each compare constant inside its branch. */
extern unsigned long *GetCollisionDBAttributeAdr(void *);

int charrootdyn_slideExceptionJudgeCB(void *gp, int *p)
{
    unsigned long attr = *GetCollisionDBAttributeAdr(gp);
    unsigned long lo = attr & 0x7C000000;
    unsigned long hi = attr & 0xF80000000;
    if (p != 0) {
        if (p[1] == 0) { __asm__ __volatile__(""); if (hi == 0x480000000) return 0; }
        if (p[0] == 0) goto lot;
    } else {  if (hi == 0x480000000) goto zero;
lot:
        if (lo == 0x14000000) { __asm__ __volatile__("");
zero:
            return 0; }
    }
    return 1;
}
