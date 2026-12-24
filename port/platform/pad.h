/*
 * Host gamepad and keyboard input mapped to a PS2 DualShock 2 (ADR 0009).
 *
 * This part has no SDL dependency so it can be tested without a window: the
 * SDL layer (sdl_platform.c) copies SDL's gamepad and keyboard state into a
 * HostGamepad and a key array, and pad_map turns them into a Ps2PadState.
 * Host buttons, axes and keys use SDL3's numbering (SDL_GamepadButton,
 * SDL_GamepadAxis and SDL_Scancode, the last being USB HID usage ids).
 *
 * Gamepad buttons map by position (south face button = Cross, and so on).
 * Keyboard and gamepad input combine: buttons are ORed, pressures take the
 * larger value, and a stick follows the keyboard while any of its keys is
 * held, the gamepad otherwise.
 */
#ifndef SOTC_PORT_PAD_H
#define SOTC_PORT_PAD_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* DualShock 2 buttons, active-high, at their bit in the pad report's
 * button halfword (bytes 2 and 3, little-endian). */
#define PAD_SELECT 0x0001u
#define PAD_L3 0x0002u
#define PAD_R3 0x0004u
#define PAD_START 0x0008u
#define PAD_UP 0x0010u
#define PAD_RIGHT 0x0020u
#define PAD_DOWN 0x0040u
#define PAD_LEFT 0x0080u
#define PAD_L2 0x0100u
#define PAD_R2 0x0200u
#define PAD_L1 0x0400u
#define PAD_R1 0x0800u
#define PAD_TRIANGLE 0x1000u
#define PAD_CIRCLE 0x2000u
#define PAD_CROSS 0x4000u
#define PAD_SQUARE 0x8000u

/* Pressure-sensitive buttons, in the pad report's order. */
enum {
    PAD_PRESSURE_RIGHT,
    PAD_PRESSURE_LEFT,
    PAD_PRESSURE_UP,
    PAD_PRESSURE_DOWN,
    PAD_PRESSURE_TRIANGLE,
    PAD_PRESSURE_CIRCLE,
    PAD_PRESSURE_CROSS,
    PAD_PRESSURE_SQUARE,
    PAD_PRESSURE_L1,
    PAD_PRESSURE_R1,
    PAD_PRESSURE_L2,
    PAD_PRESSURE_R2,
    PAD_PRESSURE_COUNT
};

#define PAD_STICK_CENTER 0x80u

typedef struct Ps2PadState {
    uint16_t buttons; /* PAD_* bits, set while held */
    /* Sticks: 0 is fully left or up, 0xFF fully right or down. */
    uint8_t rx, ry, lx, ly;
    uint8_t pressure[PAD_PRESSURE_COUNT]; /* 0 released .. 0xFF fully pressed */
} Ps2PadState;

/* Length of a DualShock 2 report in analog pressure mode. */
#define PAD_REPORT_SIZE 20

/* Writes the 20-byte report a DualShock 2 sends in analog pressure mode
 * (status 0x00, id 0x79, buttons active-low, sticks RX RY LX LY, then the
 * pressures). The libpad2 stand-in serves Game code from this. */
void pad_report(const Ps2PadState *state, uint8_t out[PAD_REPORT_SIZE]);

/* The state of a pad with nothing held. */
void pad_neutral(Ps2PadState *state);

/* A PCSX2 Input Recording (.p2m2, version 1; tools/p2m2.py): a header, then
 * one frame per vsync of two ports. A port is the report's bytes without its
 * status and id: buttons (active-low), sticks, pressures. */
#define PAD_RECORDING_HEADER 570
#define PAD_RECORDING_PORT 18
#define PAD_RECORDING_FRAME (2 * PAD_RECORDING_PORT)

void pad_from_recording(const uint8_t port[PAD_RECORDING_PORT], Ps2PadState *out);

/* Host gamepad, in SDL3's numbering. */
enum {
    HOST_BUTTON_SOUTH,
    HOST_BUTTON_EAST,
    HOST_BUTTON_WEST,
    HOST_BUTTON_NORTH,
    HOST_BUTTON_BACK,
    HOST_BUTTON_GUIDE,
    HOST_BUTTON_START,
    HOST_BUTTON_LEFT_STICK,
    HOST_BUTTON_RIGHT_STICK,
    HOST_BUTTON_LEFT_SHOULDER,
    HOST_BUTTON_RIGHT_SHOULDER,
    HOST_BUTTON_DPAD_UP,
    HOST_BUTTON_DPAD_DOWN,
    HOST_BUTTON_DPAD_LEFT,
    HOST_BUTTON_DPAD_RIGHT,
    HOST_BUTTON_COUNT
};

enum {
    HOST_AXIS_LEFTX,
    HOST_AXIS_LEFTY,
    HOST_AXIS_RIGHTX,
    HOST_AXIS_RIGHTY,
    HOST_AXIS_LEFT_TRIGGER,
    HOST_AXIS_RIGHT_TRIGGER,
    HOST_AXIS_COUNT
};

typedef struct HostGamepad {
    bool connected;
    bool buttons[HOST_BUTTON_COUNT];
    /* Sticks -32768..32767 (negative is left or up); triggers 0..32767. */
    int16_t axes[HOST_AXIS_COUNT];
} HostGamepad;

/* What a key drives: a button (PAD_* bit), or a full stick deflection. */
typedef enum PadTargetKind { PAD_TARGET_BUTTON, PAD_TARGET_STICK } PadTargetKind;

typedef enum PadStickDir {
    PAD_LSTICK_UP,
    PAD_LSTICK_DOWN,
    PAD_LSTICK_LEFT,
    PAD_LSTICK_RIGHT,
    PAD_RSTICK_UP,
    PAD_RSTICK_DOWN,
    PAD_RSTICK_LEFT,
    PAD_RSTICK_RIGHT
} PadStickDir;

typedef struct PadKeyBinding {
    int scancode;
    PadTargetKind kind;
    unsigned int target; /* PAD_* bit or PadStickDir */
} PadKeyBinding;

#define PAD_MAX_KEY_BINDINGS 64

/* A trigger counts as a digital L2/R2 press at this pressure or above. */
#define PAD_TRIGGER_THRESHOLD 0x40u

typedef struct PadMapping {
    uint16_t gamepad_buttons[HOST_BUTTON_COUNT]; /* PAD_* bits per host button */
    size_t key_count;
    PadKeyBinding keys[PAD_MAX_KEY_BINDINGS];
} PadMapping;

/* Fills the default mapping:
 *   gamepad: face buttons by position, Back = Select, Start, stick clicks =
 *            L3/R3, shoulders = L1/R1, triggers = L2/R2, D-pad; Guide unused
 *   keyboard: WASD left stick, IJKL right stick, arrows D-pad,
 *            Space Cross, E Circle, Q Square, F Triangle,
 *            Left Shift R1, Left Ctrl L1, Z L2, C R2, X L3, V R3,
 *            Return Start, Backspace Select */
void pad_mapping_default(PadMapping *map);

/* Combines a gamepad (NULL or not connected for none) and a keyboard
 * (keys[scancode] true while held; NULL for none) into a pad state. */
void pad_map(const PadMapping *map, const HostGamepad *gamepad, const bool *keys, size_t key_count,
             Ps2PadState *out);

#ifdef __cplusplus
}
#endif

#endif
