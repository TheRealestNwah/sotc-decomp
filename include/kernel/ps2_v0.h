/* A function the Original left void whose callers read $v0: the last callee's
 * result is still there on the PS2. The port has to return it. */
#ifndef KERNEL_PS2_V0_H
#define KERNEL_PS2_V0_H

#ifdef TARGET_PC
#define V0_RESULT int
#define V0_RETURN return
#else
#define V0_RESULT void
#define V0_RETURN
#endif

#endif /* KERNEL_PS2_V0_H */
