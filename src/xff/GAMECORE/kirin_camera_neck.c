/* Script functions that set and reset the Kirin's camera neck-down id. */

extern char *GetLayoutClass(void *);

void SCRFuncKirinCameraNeckDownIdSet(void *actor)
{
    *(int *)(GetLayoutClass(actor) + 0x1AC) = 0xA;
}

void SCRFuncKirinCameraNeckDownIdReset(void *actor)
{
    *(int *)(GetLayoutClass(actor) + 0x1AC) = 0;
}
