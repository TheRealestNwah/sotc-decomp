/* newlib's character table, which the Loader gives the modules. Entry 0 is EOF,
 * so a character c is at c + 1; bytes above 127 have no class. */
#define U 01  /* upper case */
#define L 02  /* lower case */
#define N 04  /* digit */
#define S 010 /* white space */
#define P 020 /* punctuation */
#define C 040 /* control */
#define X 0100 /* hex digit */
#define B 0200 /* blank */

#define C8 C, C, C, C, C, C, C, C
#define P8 P, P, P, P, P, P, P, P
#define U10 U, U, U, U, U, U, U, U, U, U
#define L10 L, L, L, L, L, L, L, L, L, L

const char _ctype_[1 + 256] = {
    0,
    C, C, C, C, C, C, C, C, C, C | S, C | S, C | S, C | S, C | S, C, C,          /* 0x00 */
    C8, C8,                                                                      /* 0x10 */
    (char)(S | B), P, P, P, P, P, P, P, P8,                                      /* ' ' to '/' */
    N, N, N, N, N, N, N, N, N, N, P, P, P, P, P, P,                              /* '0' to '?' */
    P, U | X, U | X, U | X, U | X, U | X, U | X, U10, U10,                       /* '@' to 'Z' */
    P, P, P, P, P,                                                               /* '[' to '_' */
    P, L | X, L | X, L | X, L | X, L | X, L | X, L10, L10,                       /* '`' to 'z' */
    P, P, P, P, C,                                                               /* '{' to DEL */
};
