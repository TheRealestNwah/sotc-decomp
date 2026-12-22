extern void *isysGetThisSubThread(void);
extern float iosGetRandom(void);
extern void CharaCtrlSetScriptCtrlStatus(void *, int);
extern void SCRCharaTurnDirectInput(void *, float);
extern int *ScriptCtrlDef_SCRGoR;
extern int *ScriptCtrlDef_SCRGoL;
extern void func_000B0160(char *, char *, int, float);
#define F(p, off) (*(float *)((char *)(p) + (off)))
#define I(p, off) (*(int *)((char *)(p) + (off)))

static inline int inRange(char *o)
{
    if (F(o, 0xF4) < F(o, 0x30) && F(o, 0xF8) < F(o, 0x34) && -F(o, 0x34) < F(o, 0xF8))
        return 1;
    return 0;
}

static void func_000B0A90(char *o)
{
    void *th = isysGetThisSubThread();

    I(o, 0x1A0) = 0x29;
    if (!inRange(o) && F(o, 0xFC) < 0.0f) {
        float t, h, r;
        char *target = *(char **)(o + 0x40);

        t = iosGetRandom();
        h = F(target, 8);
        r = iosGetRandom();
        if (F(o, 0x12C) < F(o, 0x130)) {
            if (r < h) I(o, 0x19C) = 6; else if (r < h + h) I(o, 0x19C) = 7; else I(o, 0x19C) = 5;
            F(o, 0x12C) = t;
            I(o, 0x130) = 0;
        }
        if ((unsigned)(I(o, 0x19C) - 6) < 2)
            func_000B0160(o, o + 0xD0, 12, 0.25f);
    } else {
        float t, r;

        t = iosGetRandom() * 0.5f;
        r = iosGetRandom();
        if (F(o, 0x12C) < F(o, 0x130)) {
            if (r < 0.2f) I(o, 0x19C) = 6; else if (r < 0.4f) I(o, 0x19C) = 7; else I(o, 0x19C) = 5;
            F(o, 0x12C) = t;
            I(o, 0x130) = 0;
        }
        switch (I(o, 0x19C)) {
        case 5:
            I(o, 0x204) = 0;
            break;
        case 7:
            F(o, 0x204) = F(o, 0x1A4) * 0.25f;
            CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRGoR[1]);
            SCRCharaTurnDirectInput(th, F(o, 0x204));
            break;
        case 6:
            F(o, 0x204) = F(o, 0x1A4) * -0.25f;
            CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRGoL[1]);
            {
                float f = -F(o, 0x204);
                SCRCharaTurnDirectInput(th, f);
            }
            break;
        }
    }
}
