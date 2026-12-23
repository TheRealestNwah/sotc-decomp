/* include/port.h as Game code sees it on the port. */
#include "port.h"

#include "check.h"

_Static_assert(sizeof(void *) == 4, "Game structs hold 4-byte pointers");
_Static_assert(sizeof(EE_LONG) == 8, "the EE's long is 8 bytes");

int main(void)
{
    register int pinned REGPIN("$2") = 3;
    int copy = 0;

    ASM_BARRIER("" : "+r"(pinned));
    ASM_COPY(copy, pinned);
    CHECK_EQ(copy, 3);
    return check_finish("test_port_h");
}
