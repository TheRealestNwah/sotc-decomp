#include "port.h"

extern volatile EE_LONG gpfinishctr;
extern void scrRun(void);

void st_WaitGPFinish(int n)
{
    EE_LONG start = gpfinishctr;

    if (gpfinishctr < start + n) {
        do {
            scrRun();
        } while (gpfinishctr < start + n);
    }
}
