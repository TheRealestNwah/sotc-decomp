#ifndef SOTC_PORT_DRIVE_H
#define SOTC_PORT_DRIVE_H

#include "pad.h"

#include <stddef.h>

/* Prints the game state the controller steers by. */
void drive_state(unsigned long frame);
/* Reads the controller's pad for this frame; 0 when it is done. */
int drive_read(Ps2PadState *pad, int *draw, char *shot, size_t shot_size);

#endif
