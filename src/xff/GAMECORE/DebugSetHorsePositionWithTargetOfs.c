/* Horse reposition debug: VU0 vadd.xyz of the root position and the target offset (one asm run), then per group object reset + position copy + geometry update. Tricks: a real do-while loop (its loop note gives the Original's alignment nop before the loop head), pos stored to both the root and +0x40 with the root pointer pinned to $a1 (it is GetCharacterClass's second argument) and the first pos copy pinned to $v1, and the charrootdyn/GetClothDynamics arguments set up through register pins (the Original sets them up last argument first). */
typedef int s128 __attribute__((mode(TI)));

extern char gcGlobalVar[];
extern s128 ZeroVector;
extern char IdentityQuaternion[];
extern char *GetLayoutClass(int);
extern int *isysGroupForFirst(void *, int);
extern int *isysGroupForNext(int *, int);
extern void isysGroupForExit(int, int);
extern void ForceUnparentLayoutObj(int);
extern void CallLayoutObjDebugResetFunc(int);
extern void ResetCharacterObj(int);
extern char *GetCharacterClass(int, void *);
extern void UpdateCharacterClassGeometry(char *, float);
extern void charrootdyn_getRegularColFinderPosition(char *, char *, int, int);
extern void UpdateCharacterClassPastGeometry(char *);
extern void SetCharacterObjDemoCutFinishFlag(int, int);
extern void UpdateLayoutClassSimpleGeometry(char *, float);
extern void GetClothDynamics(int, float, int, int, float);
extern void UpdateLayoutClassPastSimpleGeometry(char *);
extern void SetLayoutClassRootQuaternion(char *, void *);

void DebugSetHorsePositionWithTargetOfs(int obj, s128 *ofs)
{
    s128 pos;
    int *node;
    int cur;
    char *lay;
    char *chr;
    float k;
    char *iq;
    s128 *zv;

    lay = GetLayoutClass(obj);
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         :
                         : "r"(*(s128 **)(lay + 0x134)), "r"(ofs), "r"(&pos)
                         : "memory");
    cur = 0;
    node = isysGroupForFirst(gcGlobalVar + 0x2B4, 0);
    if (node != 0) {
        iq = IdentityQuaternion;
        zv = &ZeroVector;
        do {
            cur = *node;
            ForceUnparentLayoutObj(cur);
            CallLayoutObjDebugResetFunc(cur);
            ResetCharacterObj(cur);
            lay = GetLayoutClass(cur);
            if (lay != 0) {
                {
                    register s128 *rp __asm__("$5") = *(s128 **)(lay + 0x134);
                    {
                        register s128 x __asm__("$3") = pos;
                        *rp = x;
                    }
                    *(s128 *)(lay + 0x40) = pos;
                    *(s128 *)(lay + 0x30) = *zv;
                    chr = GetCharacterClass(cur, rp);
                }
                k = 100.0f;
                if (chr != 0) {
                    register int r2 __asm__("$6");
                    register int r3 __asm__("$7");

                    UpdateCharacterClassGeometry(chr, k);
                    r2 = *(int *)(lay + 0x13C);
                    r3 = *(int *)(lay + 0x134);
                    charrootdyn_getRegularColFinderPosition(chr + 0x4C0, chr, r2, r3);
                    UpdateCharacterClassPastGeometry(chr);
                    SetCharacterObjDemoCutFinishFlag(cur, 1);
                } else {
                    register int c1 __asm__("$4");
                    register float c5 __asm__("$f13");

                    UpdateLayoutClassSimpleGeometry(lay, k);
                    c1 = cur;
                    c5 = 100.0f;
                    GetClothDynamics(c1, 0.01f, 1, 0, c5);
                    UpdateLayoutClassPastSimpleGeometry(lay);
                }
                SetLayoutClassRootQuaternion(lay, iq);
            }
            node = isysGroupForNext(node, 0);
        } while (node != 0);
    }
    if (cur != 0)
        isysGroupForExit(cur, 0);
}
