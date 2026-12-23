/* Constructs that shape the Matching build's code and have no place in the
 * Native port (TARGET_PC). Macros only, so any file can include it. */
#ifndef PORT_H
#define PORT_H

#ifdef TARGET_PC

/* The EE's 64-bit long, which is 32 bits on Windows. */
#define EE_LONG long long
/* A register pin: register int x REGPIN("$2"); */
#define REGPIN(name)
/* An empty asm that only steers the compiler. Its outputs, if any, stay as
 * they are. */
#define ASM_BARRIER(...) ((void)0)
/* An argument the Original leaves in its register instead of passing it. x86
 * has no such registers, so the port passes it: f(PS2_IMPLICIT(a)),
 * f(a PS2_IMPLICIT(, b)). Nothing on the PS2. */
#define PS2_IMPLICIT(...) __VA_ARGS__
/* void on the PS2; on the port the parameters or return type the Original's
 * code really uses. */
#define PS2_VOID(...) __VA_ARGS__
#define ASM_BARRIER_VOLATILE(...) ((void)0)
/* A copy the compiler must not see through (integer/pointer, float). */
#define ASM_COPY(dst, src) ((dst) = (src))
#define ASM_COPY_F(dst, src) ((dst) = (src))
/* ASM_COPY that also keeps other values live. */
#define ASM_COPY_LIVE(dst, src, ...) ((dst) = (src))
/* A loud stop for what the port doesn't do yet (port/runtime/port_stub.c). */
__attribute__((noreturn)) void port_unimplemented(const char *name);
#define PORT_UNIMPLEMENTED() port_unimplemented(__func__)

#else

#define EE_LONG long
#define REGPIN(name) __asm__(name)
#define ASM_BARRIER(...) __asm__(__VA_ARGS__)
#define PS2_IMPLICIT(...)
#define PS2_VOID(...) void
#define ASM_BARRIER_VOLATILE(...) __asm__ __volatile__(__VA_ARGS__)
#define ASM_COPY(dst, src) __asm__("" : "=r"(dst) : "0"(src))
#define ASM_COPY_F(dst, src) __asm__("" : "=f"(dst) : "0"(src))
#define ASM_COPY_LIVE(dst, src, ...) __asm__("" : "=r"(dst) : "0"(src), __VA_ARGS__)

#endif

#endif /* PORT_H */
