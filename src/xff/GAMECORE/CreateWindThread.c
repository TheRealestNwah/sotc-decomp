extern void *createScriptObj(void *, int, int, int, int, int, int, int);

static void windThread(void);

void *CreateWindThread(int a, int b)
{
    return createScriptObj(windThread, a, b, 0x1000, 0, 1, 0, 0);
}

static void windThread(void)
{
}
