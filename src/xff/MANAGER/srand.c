#include "port.h"

extern void *_impure_ptr;

void srand(EE_LONG arg0)
{
    (*(unsigned EE_LONG *)((char *)(_impure_ptr) + 0xA8)) = (unsigned EE_LONG) ((unsigned EE_LONG) (arg0 << 0x20) >> 0x20);
}
