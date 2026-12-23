/* Calls through stored pointers, passing each callee the arguments it takes.
 *
 * On the PS2 the k-th integer argument of a call reaches the k-th integer
 * parameter and the k-th float the k-th float parameter, however the two are
 * interleaved. x86 cdecl passes them in the order written, so a dispatcher
 * with one fixed order (the script function table) can't call a callee that
 * orders them differently. PS2_CALL (include/port.h) rebuilds the argument
 * list from the callee's signature. */
#ifndef PS2_CALL_H
#define PS2_CALL_H

typedef struct {
    void (*fn)(void);
    /* "r:params", with i int or pointer, f float, l 64-bit, d double, v void. */
    const char *signature;
} PortSignature;

/* Defined by tools/port_link.py's stubs.c, or by a test. Sorted on first use. */
extern PortSignature port_signatures[];
extern const int port_signature_count;

/* kinds has one of i, f, l, d for each argument that follows. A callee with no
 * signature is called with the arguments as written. A float result is popped
 * and dropped: no dispatcher reads one. */
int port_ps2_call(void (*fn)(void), const char *kinds, ...);

#endif /* PS2_CALL_H */
