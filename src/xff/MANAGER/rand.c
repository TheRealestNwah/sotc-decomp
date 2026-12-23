#include "port.h"

typedef struct { char pad[0xA8]; unsigned EE_LONG next; } Reent;
extern Reent *_impure_ptr;

int rand(void)
{
    Reent *r = _impure_ptr;
    r->next = r->next * 0x5851F42D4C957F2DULL + 1;
    return (int)((r->next >> 32) & 0x7FFFFFFF);
}
