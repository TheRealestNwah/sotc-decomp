#include "pad.h"

#include <string.h>

/* SDL3 scancodes (USB HID usage ids) used by the default mapping. */
#define SC_LETTER(c) (4 + ((c) - 'A'))
#define SC_RETURN 40
#define SC_BACKSPACE 42
#define SC_SPACE 44
#define SC_RIGHT 79
#define SC_LEFT 80
#define SC_DOWN 81
#define SC_UP 82
#define SC_LCTRL 224
#define SC_LSHIFT 225

/* The button behind each pressure slot, in PAD_PRESSURE_* order. */
static const uint16_t pressure_buttons[PAD_PRESSURE_COUNT] = {
    PAD_RIGHT, PAD_LEFT,   PAD_UP,    PAD_DOWN, PAD_TRIANGLE, PAD_CIRCLE,
    PAD_CROSS, PAD_SQUARE, PAD_L1,    PAD_R1,   PAD_L2,       PAD_R2,
};

void pad_neutral(Ps2PadState *state)
{
    memset(state, 0, sizeof(*state));
    state->rx = state->ry = state->lx = state->ly = PAD_STICK_CENTER;
}

void pad_report(const Ps2PadState *state, uint8_t out[PAD_REPORT_SIZE])
{
    uint16_t low = (uint16_t)~state->buttons;

    out[0] = 0x00; /* status: ok */
    out[1] = 0x79; /* DualShock 2, analog with pressure, 9 halfwords */
    out[2] = (uint8_t)(low & 0xFF);
    out[3] = (uint8_t)(low >> 8);
    out[4] = state->rx;
    out[5] = state->ry;
    out[6] = state->lx;
    out[7] = state->ly;
    memcpy(out + 8, state->pressure, PAD_PRESSURE_COUNT);
}

void pad_from_recording(const uint8_t port[PAD_RECORDING_PORT], Ps2PadState *out)
{
    out->buttons = (uint16_t)~(port[0] | port[1] << 8);
    out->rx = port[2];
    out->ry = port[3];
    out->lx = port[4];
    out->ly = port[5];
    memcpy(out->pressure, port + 6, PAD_PRESSURE_COUNT);
}

static void bind(PadMapping *map, int scancode, PadTargetKind kind, unsigned int target)
{
    if (map->key_count < PAD_MAX_KEY_BINDINGS) {
        PadKeyBinding *b = &map->keys[map->key_count++];
        b->scancode = scancode;
        b->kind = kind;
        b->target = target;
    }
}

void pad_mapping_default(PadMapping *map)
{
    memset(map, 0, sizeof(*map));
    map->gamepad_buttons[HOST_BUTTON_SOUTH] = PAD_CROSS;
    map->gamepad_buttons[HOST_BUTTON_EAST] = PAD_CIRCLE;
    map->gamepad_buttons[HOST_BUTTON_WEST] = PAD_SQUARE;
    map->gamepad_buttons[HOST_BUTTON_NORTH] = PAD_TRIANGLE;
    map->gamepad_buttons[HOST_BUTTON_BACK] = PAD_SELECT;
    map->gamepad_buttons[HOST_BUTTON_START] = PAD_START;
    map->gamepad_buttons[HOST_BUTTON_LEFT_STICK] = PAD_L3;
    map->gamepad_buttons[HOST_BUTTON_RIGHT_STICK] = PAD_R3;
    map->gamepad_buttons[HOST_BUTTON_LEFT_SHOULDER] = PAD_L1;
    map->gamepad_buttons[HOST_BUTTON_RIGHT_SHOULDER] = PAD_R1;
    map->gamepad_buttons[HOST_BUTTON_DPAD_UP] = PAD_UP;
    map->gamepad_buttons[HOST_BUTTON_DPAD_DOWN] = PAD_DOWN;
    map->gamepad_buttons[HOST_BUTTON_DPAD_LEFT] = PAD_LEFT;
    map->gamepad_buttons[HOST_BUTTON_DPAD_RIGHT] = PAD_RIGHT;

    bind(map, SC_LETTER('W'), PAD_TARGET_STICK, PAD_LSTICK_UP);
    bind(map, SC_LETTER('S'), PAD_TARGET_STICK, PAD_LSTICK_DOWN);
    bind(map, SC_LETTER('A'), PAD_TARGET_STICK, PAD_LSTICK_LEFT);
    bind(map, SC_LETTER('D'), PAD_TARGET_STICK, PAD_LSTICK_RIGHT);
    bind(map, SC_LETTER('I'), PAD_TARGET_STICK, PAD_RSTICK_UP);
    bind(map, SC_LETTER('K'), PAD_TARGET_STICK, PAD_RSTICK_DOWN);
    bind(map, SC_LETTER('J'), PAD_TARGET_STICK, PAD_RSTICK_LEFT);
    bind(map, SC_LETTER('L'), PAD_TARGET_STICK, PAD_RSTICK_RIGHT);
    bind(map, SC_UP, PAD_TARGET_BUTTON, PAD_UP);
    bind(map, SC_DOWN, PAD_TARGET_BUTTON, PAD_DOWN);
    bind(map, SC_LEFT, PAD_TARGET_BUTTON, PAD_LEFT);
    bind(map, SC_RIGHT, PAD_TARGET_BUTTON, PAD_RIGHT);
    bind(map, SC_SPACE, PAD_TARGET_BUTTON, PAD_CROSS);
    bind(map, SC_LETTER('E'), PAD_TARGET_BUTTON, PAD_CIRCLE);
    bind(map, SC_LETTER('Q'), PAD_TARGET_BUTTON, PAD_SQUARE);
    bind(map, SC_LETTER('F'), PAD_TARGET_BUTTON, PAD_TRIANGLE);
    bind(map, SC_LSHIFT, PAD_TARGET_BUTTON, PAD_R1);
    bind(map, SC_LCTRL, PAD_TARGET_BUTTON, PAD_L1);
    bind(map, SC_LETTER('Z'), PAD_TARGET_BUTTON, PAD_L2);
    bind(map, SC_LETTER('C'), PAD_TARGET_BUTTON, PAD_R2);
    bind(map, SC_LETTER('X'), PAD_TARGET_BUTTON, PAD_L3);
    bind(map, SC_LETTER('V'), PAD_TARGET_BUTTON, PAD_R3);
    bind(map, SC_RETURN, PAD_TARGET_BUTTON, PAD_START);
    bind(map, SC_BACKSPACE, PAD_TARGET_BUTTON, PAD_SELECT);
}

/* -32768..32767 to 0..255, with 0 landing on the centre value 0x80. */
static uint8_t stick_value(int16_t v)
{
    return (uint8_t)(((int)v + 32768) >> 8);
}

/* 0..32767 to 0..255; negative readings count as released. */
static uint8_t trigger_value(int16_t v)
{
    if (v <= 0)
        return 0;
    return (uint8_t)(((int)v * 255 + 16383) / 32767);
}

/* A keyboard stick axis: -1, 0 or +1 from two opposing keys. */
static uint8_t key_axis(int negative, int positive)
{
    if (negative == positive)
        return PAD_STICK_CENTER;
    return negative ? 0x00 : 0xFF;
}

void pad_map(const PadMapping *map, const HostGamepad *gamepad, const bool *keys, size_t key_count,
             Ps2PadState *out)
{
    uint8_t analog[PAD_PRESSURE_COUNT] = {0};
    uint16_t digital = 0; /* buttons held on a digital input */
    int dir[8] = {0};
    int lstick_keys = 0, rstick_keys = 0;

    pad_neutral(out);

    if (gamepad && gamepad->connected) {
        for (int b = 0; b < HOST_BUTTON_COUNT; b++)
            if (gamepad->buttons[b])
                digital |= map->gamepad_buttons[b];
        out->lx = stick_value(gamepad->axes[HOST_AXIS_LEFTX]);
        out->ly = stick_value(gamepad->axes[HOST_AXIS_LEFTY]);
        out->rx = stick_value(gamepad->axes[HOST_AXIS_RIGHTX]);
        out->ry = stick_value(gamepad->axes[HOST_AXIS_RIGHTY]);
        analog[PAD_PRESSURE_L2] = trigger_value(gamepad->axes[HOST_AXIS_LEFT_TRIGGER]);
        analog[PAD_PRESSURE_R2] = trigger_value(gamepad->axes[HOST_AXIS_RIGHT_TRIGGER]);
        if (analog[PAD_PRESSURE_L2] >= PAD_TRIGGER_THRESHOLD)
            out->buttons |= PAD_L2;
        if (analog[PAD_PRESSURE_R2] >= PAD_TRIGGER_THRESHOLD)
            out->buttons |= PAD_R2;
    }

    if (keys) {
        for (size_t i = 0; i < map->key_count; i++) {
            const PadKeyBinding *b = &map->keys[i];
            if (b->scancode < 0 || (size_t)b->scancode >= key_count || !keys[b->scancode])
                continue;
            if (b->kind == PAD_TARGET_BUTTON) {
                digital |= (uint16_t)b->target;
            } else if (b->target < 8) {
                dir[b->target] = 1;
                if (b->target <= PAD_LSTICK_RIGHT)
                    lstick_keys = 1;
                else
                    rstick_keys = 1;
            }
        }
        if (lstick_keys) {
            out->lx = key_axis(dir[PAD_LSTICK_LEFT], dir[PAD_LSTICK_RIGHT]);
            out->ly = key_axis(dir[PAD_LSTICK_UP], dir[PAD_LSTICK_DOWN]);
        }
        if (rstick_keys) {
            out->rx = key_axis(dir[PAD_RSTICK_LEFT], dir[PAD_RSTICK_RIGHT]);
            out->ry = key_axis(dir[PAD_RSTICK_UP], dir[PAD_RSTICK_DOWN]);
        }
    }

    /* Digital presses read as full pressure; analog triggers keep theirs. */
    out->buttons |= digital;
    for (int i = 0; i < PAD_PRESSURE_COUNT; i++)
        out->pressure[i] = (digital & pressure_buttons[i]) ? 0xFF : analog[i];
}
