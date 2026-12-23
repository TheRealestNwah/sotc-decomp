/* Settings of the debug window: its type and category. */
#include "manager/deb_pc_win.h"

#define debPcWinType D_00139F34
#define debPcWinCategory D_00139F38
extern int D_00139F30;
extern int debPcWinType;
extern int debPcWinCategory;

int *getDebPcWinSw(void)
{
    return &D_00139F30;
}

int GetDebPcWinSw(void)
{
    return D_00139F30;
}

int *getDebPcWinType(void)
{
    return &debPcWinType;
}

int GetDebPcWinType(void)
{
    return debPcWinType;
}

int *getDebPcWinCategory(void)
{
    return &debPcWinCategory;
}

int GetDebPcWinCategory(void)
{
    return debPcWinCategory;
}
