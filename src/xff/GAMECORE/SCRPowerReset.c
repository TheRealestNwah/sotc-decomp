extern char B_00188608[];
extern void RequestCharacterMotionShiftFunc(void *character, void (*func)(void *character));

static void func_0001EA48(void);

void SCRPowerReset(void *character)
{
    RequestCharacterMotionShiftFunc(character, &func_0001EA48);
}

static void func_0001EA48(void)
{
    *(int *)(B_00188608) = 0;
}
