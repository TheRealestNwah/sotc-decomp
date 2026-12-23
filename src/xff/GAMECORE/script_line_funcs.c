/* Script functions for the next route angle, the line commands and the DP group. */
extern void *getSCRDataCtrlWork(void *);
extern void setRouteMinAngle(void *, float);
extern void setEventLineAttr(void *, int, int);
extern void unsetEventLineAttr(void *, int, int);
extern void setEventLinePrio(void *, int, int);
extern void allResetLineAttr(char *);
extern int getDPGroupID(void *, int);
extern void setUserPathGroupID(char *, int, int);

void SCRFuncSetNextRouteMaxAngle(void *actor, float fparg0)
{
    setRouteMinAngle(getSCRDataCtrlWork(actor), (180.0f - fparg0) * 0.0174532925f);
}

void SCRFuncLineCut(void *actor, int line)
{
    setEventLineAttr(getSCRDataCtrlWork(actor), line, 4);
}

void SCRFuncLineConnect(void *actor, int line)
{
    unsetEventLineAttr(getSCRDataCtrlWork(actor), line, 4);
}

void SCRFuncLineSetRoute(void *actor, int line)
{
    setEventLineAttr(getSCRDataCtrlWork(actor), line, 2);
}

void SCRFuncLineUnsetRoute(void *actor, int line)
{
    unsetEventLineAttr(getSCRDataCtrlWork(actor), line, 2);
}

void SCRFuncLineSetForcePrio(void *actor, int line)
{
    setEventLinePrio(getSCRDataCtrlWork(actor), line, 0x81);
}

void SCRFuncLineAllReset(void *actor)
{
    allResetLineAttr(getSCRDataCtrlWork(actor));
}

void SCRFuncSetDPGroupID(void *a, int b, int c, int d, int e, int name)
{
    char *w = getSCRDataCtrlWork(a);
    int id = getDPGroupID(a, name);
    if (id != -1) {
        setUserPathGroupID(w, id, -1);
        w = 0;
    }
}
