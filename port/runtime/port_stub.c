/* Stops the program where the port lacks something Game code needs. */
#include <stdio.h>

__attribute__((noreturn)) void port_unimplemented(const char *name)
{
    fflush(stdout);
    fprintf(stderr, "port: %s is not implemented\n", name);
    __builtin_trap(); /* a debugger stops here; abort() would open a dialog */
}
