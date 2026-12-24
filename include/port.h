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
/* A call through a stored pointer that passes both integers and floats:
 * PS2_CALL(fn, a, b). x86 can't pass them by register class as the PS2 does, so
 * the port reorders them for whichever function fn points at. PS2_KINDS names
 * each argument's type, for port_ps2_call (port/runtime/ps2_call.h). */
int port_ps2_call(void (*fn)(void), const char *kinds, ...);
#define PS2_KIND(x) _Generic((x), float: 'f', double: 'd', long long: 'l', unsigned long long: 'l', default: 'i')
#define PS2_COUNT(...) PS2_COUNT_(__VA_ARGS__, 16, 15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1)
#define PS2_COUNT_(a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, count, ...) count
#define PS2_PASTE(a, b) PS2_PASTE_(a, b)
#define PS2_PASTE_(a, b) a##b
#define PS2_KINDS(...) ((const char[]){PS2_PASTE(PS2_KINDS, PS2_COUNT(__VA_ARGS__))(__VA_ARGS__), 0})
#define PS2_KINDS1(a) PS2_KIND(a)
#define PS2_KINDS2(a, ...) PS2_KIND(a), PS2_KINDS1(__VA_ARGS__)
#define PS2_KINDS3(a, ...) PS2_KIND(a), PS2_KINDS2(__VA_ARGS__)
#define PS2_KINDS4(a, ...) PS2_KIND(a), PS2_KINDS3(__VA_ARGS__)
#define PS2_KINDS5(a, ...) PS2_KIND(a), PS2_KINDS4(__VA_ARGS__)
#define PS2_KINDS6(a, ...) PS2_KIND(a), PS2_KINDS5(__VA_ARGS__)
#define PS2_KINDS7(a, ...) PS2_KIND(a), PS2_KINDS6(__VA_ARGS__)
#define PS2_KINDS8(a, ...) PS2_KIND(a), PS2_KINDS7(__VA_ARGS__)
#define PS2_KINDS9(a, ...) PS2_KIND(a), PS2_KINDS8(__VA_ARGS__)
#define PS2_KINDS10(a, ...) PS2_KIND(a), PS2_KINDS9(__VA_ARGS__)
#define PS2_KINDS11(a, ...) PS2_KIND(a), PS2_KINDS10(__VA_ARGS__)
#define PS2_KINDS12(a, ...) PS2_KIND(a), PS2_KINDS11(__VA_ARGS__)
#define PS2_KINDS13(a, ...) PS2_KIND(a), PS2_KINDS12(__VA_ARGS__)
#define PS2_KINDS14(a, ...) PS2_KIND(a), PS2_KINDS13(__VA_ARGS__)
#define PS2_KINDS15(a, ...) PS2_KIND(a), PS2_KINDS14(__VA_ARGS__)
#define PS2_KINDS16(a, ...) PS2_KIND(a), PS2_KINDS15(__VA_ARGS__)
#define PS2_CALL(fn, ...) port_ps2_call((void (*)(void))(fn), PS2_KINDS(__VA_ARGS__), __VA_ARGS__)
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
#define PS2_CALL(fn, ...) fn(__VA_ARGS__)
#define ASM_BARRIER_VOLATILE(...) __asm__ __volatile__(__VA_ARGS__)
#define ASM_COPY(dst, src) __asm__("" : "=r"(dst) : "0"(src))
#define ASM_COPY_F(dst, src) __asm__("" : "=f"(dst) : "0"(src))
#define ASM_COPY_LIVE(dst, src, ...) __asm__("" : "=r"(dst) : "0"(src), __VA_ARGS__)

#endif

/* fn(&var, arg) where fn stores 16 bytes and var is 8: the Original's frame has
 * room after it, the port's doesn't. */
#ifdef TARGET_PC
#define STORE_LOW64(fn, var, arg)        \
    do {                                 \
        long long wide_[2];              \
        fn((void *)wide_, arg);          \
        (var) = wide_[0];                \
    } while (0)
#else
#define STORE_LOW64(fn, var, arg) fn(&(var), arg)
#endif

/* The words of the PS2's largest floats. An all-ones exponent is NaN on x86, so
 * the port uses the largest it has. (Module data is fixed up as it loads.) */
#ifdef TARGET_PC
#define PS2_MAX_BITS 0x7F7FFFFF
#define PS2_MIN_BITS 0xFF7FFFFF
#else
#define PS2_MAX_BITS 0x7FFFFFFF
#define PS2_MIN_BITS 0xFFFFFFFF
#endif

#endif /* PORT_H */
