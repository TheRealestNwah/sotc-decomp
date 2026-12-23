/* Stops the program where the port lacks something Game code needs. */
#include <stdio.h>
#include <stdlib.h>

__attribute__((noreturn)) void port_unimplemented(const char *name)
{
    fprintf(stderr, "port: %s is not implemented\n", name);
    abort();
}
