#ifdef NONMATCHING
/* 32 diffs (49 before P, q and next were pinned to $v0/$v1/$v0; 60 before the sweep's empty asm and a pinned to $4) (was ~120), same length (162 words). Draft from the asm: state machine on o+0x258 (7 cases via a jump table), writing the next state to o+0x264. 0 -> 1 when o[0x280] > o[0x270]; 1 -> 2; 2/3/4 first run the minotaur-death check (o+0x30 set and GetCharacterClass(o[0x24])+0x750 == ControlMode_MINOTOUR_DEATH adds gcGlobalVar+0x190 to o+0x290 and goes to 5), then compare (q[0x48] - P[0]) against -P[1] / +P[1] with P = o[0x34], q = o[0x220]: below -P[1] -> 2, above P[1] -> 4 (case 4 only tests the first, case 3 sends the fall-through tail to 2, case 2 to 3); 5 -> 6 once q[0x44] < 10.0; default -> 2. Difference: the Original loads P into v0 and q into v1 in cases 2/3 (swapped in case 4) and reloads q[0x48], P[0], P[1] for the second compare (no CSE), while ours loads P/q the other way round and reuses the loaded floats, so the whole body after the first compare shifts.  checkDeath sets its result on each path (r = 0 when o+0x30 is clear and when the control mode differs) so the flag never lives across the call; an empty volatile asm with a memory clobber between the two range tests makes the second test reload q+0x48 and P[0..1] like the Original. Remaining: the second range test's flag lands in $a0 (the Original uses $v1), and case 4 is laid out differently (the Original branches out to the next = 5 store and loads P into $v1 and q into $v0). */
extern void *isysGetThisSubThread(void);
extern char *GetCharacterClass(void *);
extern int ControlMode_MINOTOUR_DEATH;
extern char gcGlobalVar[];

static inline int checkDeath(char *o)
{
    int r;

    if (*(int *)(o + 0x30) == 0)
        r = 0;
    else if (1) {
        if (*(int *)(GetCharacterClass(*(void **)(o + 0x24)) + 0x750) == ControlMode_MINOTOUR_DEATH) {
            *(float *)(o + 0x290) += *(float *)(gcGlobalVar + 0x190);
            r = 1;
        } else
            r = 0;
    }
    return r;
}

static void func_000AAF70(char *o)
{
    register float *P asm("$2");
    register char *q asm("$3");
    register int a asm("$4");
    register int next asm("$2");

    isysGetThisSubThread();
    switch (*(int *)(o + 0x258)) {
    case 0:
        if (*(float *)(o + 0x280) > *(float *)(o + 0x270)) {
            next = 1;
            break;
        }
        return;
    case 1:
        next = 2;
        break;
    case 2:
        if (checkDeath(o)) {
            next = 5;
            break;
        }
        P = *(float **)(o + 0x34);
        q = *(char **)(o + 0x220);
        a = *(float *)(q + 0x48) - P[0] < -P[1] ? 1 : 0;
        if (a) {
            next = 2;
            break;
        }
        __asm__ __volatile__("" ::: "memory");
        a = P[1] < *(float *)(q + 0x48) - P[0] ? 1 : 0;
        if (a) {
            next = 4;
            break;
        }
        if (*(float *)(o + 0x280) > *(float *)(o + 0x270)) {
            next = 3;
            break;
        }
        return;
    case 3:
        if (checkDeath(o)) {
            next = 5;
            break;
        }
        P = *(float **)(o + 0x34);
        q = *(char **)(o + 0x220);
        a = *(float *)(q + 0x48) - P[0] < -P[1] ? 1 : 0;
        if (a) {
            next = 2;
            break;
        }
        __asm__ __volatile__("" ::: "memory");
        a = P[1] < *(float *)(q + 0x48) - P[0] ? 1 : 0;
        if (a) {
            next = 4;
            break;
        }
    tail:
        if (*(float *)(o + 0x280) > *(float *)(o + 0x270)) {
            next = 2;
            break;
        }
        return;
    case 4:
        if (checkDeath(o)) {
            next = 5;
            __asm__ volatile("");
            break;
        }
        P = *(float **)(o + 0x34);
        q = *(char **)(o + 0x220);
        a = *(float *)(q + 0x48) - P[0] < -P[1] ? 1 : 0;
        if (!a)
            goto tail;
        next = 2;
        break;
    case 5:
        q = *(char **)(o + 0x220);
        if (*(float *)(q + 0x44) < 10.0f) {
            next = 6;
            __asm__ volatile("");
            break;
        }
        return;
    case 6:
        return;
    default:
        next = 2;
        break;
    }
    *(int *)(o + 0x264) = next;
}
#endif
