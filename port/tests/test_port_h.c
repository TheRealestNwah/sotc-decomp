/* include/port.h as Game code sees it on the port. */
#include "port.h"

#include "check.h"

_Static_assert(sizeof(PTR32(int)) == 4, "asset pointers are 4 bytes");
_Static_assert(sizeof(EE_LONG) == 8, "the EE's long is 8 bytes");

int main(void)
{
    static int value = 7;
    register int pinned REGPIN("$2") = 3;
    PTR32(int) p = &value;
    int copy = 0;

    ASM_BARRIER("" : "+r"(pinned));
    ASM_COPY(copy, pinned);
    CHECK_EQ(copy, 3);
    CHECK_EQ(*p, 7);
    return check_finish("test_port_h");
}
