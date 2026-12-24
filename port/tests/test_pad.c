#include "check.h"
#include "pad.h"

#include <string.h>

/* SDL3 scancodes */
#define SC(c) (4 + ((c) - 'A'))
#define SC_SPACE 44
#define SC_UP 82
#define SC_LSHIFT 225
#define KEY_COUNT 512

static PadMapping map;
static bool keys[KEY_COUNT];
static HostGamepad gp;

static void reset_inputs(void)
{
    memset(keys, 0, sizeof(keys));
    memset(&gp, 0, sizeof(gp));
    gp.connected = true;
}

static void test_neutral(void)
{
    Ps2PadState s;
    uint8_t report[PAD_REPORT_SIZE];

    reset_inputs();
    pad_map(&map, &gp, keys, KEY_COUNT, &s);
    CHECK_EQ(s.buttons, 0);
    CHECK_EQ(s.lx, 0x80);
    CHECK_EQ(s.ly, 0x80);
    CHECK_EQ(s.rx, 0x80);
    CHECK_EQ(s.ry, 0x80);
    for (int i = 0; i < PAD_PRESSURE_COUNT; i++)
        CHECK_EQ(s.pressure[i], 0);

    /* No inputs at all is the same as neutral. */
    pad_map(&map, NULL, NULL, 0, &s);
    CHECK_EQ(s.buttons, 0);
    CHECK_EQ(s.lx, 0x80);

    pad_report(&s, report);
    CHECK_EQ(report[0], 0x00);
    CHECK_EQ(report[1], 0x79);
    CHECK_EQ(report[2], 0xFF); /* active-low: nothing held */
    CHECK_EQ(report[3], 0xFF);
    for (int i = 4; i < 8; i++)
        CHECK_EQ(report[i], 0x80);
}

static void test_gamepad_buttons(void)
{
    static const struct {
        int host;
        uint16_t pad;
        int pressure; /* -1: not pressure-sensitive */
    } cases[] = {
        {HOST_BUTTON_SOUTH, PAD_CROSS, PAD_PRESSURE_CROSS},
        {HOST_BUTTON_EAST, PAD_CIRCLE, PAD_PRESSURE_CIRCLE},
        {HOST_BUTTON_WEST, PAD_SQUARE, PAD_PRESSURE_SQUARE},
        {HOST_BUTTON_NORTH, PAD_TRIANGLE, PAD_PRESSURE_TRIANGLE},
        {HOST_BUTTON_BACK, PAD_SELECT, -1},
        {HOST_BUTTON_START, PAD_START, -1},
        {HOST_BUTTON_LEFT_STICK, PAD_L3, -1},
        {HOST_BUTTON_RIGHT_STICK, PAD_R3, -1},
        {HOST_BUTTON_LEFT_SHOULDER, PAD_L1, PAD_PRESSURE_L1},
        {HOST_BUTTON_RIGHT_SHOULDER, PAD_R1, PAD_PRESSURE_R1},
        {HOST_BUTTON_DPAD_UP, PAD_UP, PAD_PRESSURE_UP},
        {HOST_BUTTON_DPAD_DOWN, PAD_DOWN, PAD_PRESSURE_DOWN},
        {HOST_BUTTON_DPAD_LEFT, PAD_LEFT, PAD_PRESSURE_LEFT},
        {HOST_BUTTON_DPAD_RIGHT, PAD_RIGHT, PAD_PRESSURE_RIGHT},
        {HOST_BUTTON_GUIDE, 0, -1},
    };

    for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); i++) {
        Ps2PadState s;
        reset_inputs();
        gp.buttons[cases[i].host] = true;
        pad_map(&map, &gp, keys, KEY_COUNT, &s);
        CHECK_EQ(s.buttons, cases[i].pad);
        for (int p = 0; p < PAD_PRESSURE_COUNT; p++)
            CHECK_EQ(s.pressure[p], p == cases[i].pressure ? 0xFF : 0);
    }

    /* A disconnected gamepad is ignored. */
    {
        Ps2PadState s;
        reset_inputs();
        gp.buttons[HOST_BUTTON_SOUTH] = true;
        gp.axes[HOST_AXIS_LEFTX] = 32767;
        gp.connected = false;
        pad_map(&map, &gp, keys, KEY_COUNT, &s);
        CHECK_EQ(s.buttons, 0);
        CHECK_EQ(s.lx, 0x80);
    }
}

static void test_report_bits(void)
{
    Ps2PadState s;
    uint8_t report[PAD_REPORT_SIZE];

    pad_neutral(&s);
    s.buttons = PAD_SELECT | PAD_LEFT | PAD_L2 | PAD_SQUARE;
    s.lx = 0x00;
    s.ly = 0xFF;
    s.rx = 0x12;
    s.ry = 0x34;
    s.pressure[PAD_PRESSURE_SQUARE] = 0xFF;
    s.pressure[PAD_PRESSURE_L2] = 0x99;
    pad_report(&s, report);
    CHECK_EQ(report[2], (uint8_t)~(0x01 | 0x80)); /* Select, Left */
    CHECK_EQ(report[3], (uint8_t)~(0x01 | 0x80)); /* L2, Square */
    CHECK_EQ(report[4], 0x12); /* RX RY LX LY */
    CHECK_EQ(report[5], 0x34);
    CHECK_EQ(report[6], 0x00);
    CHECK_EQ(report[7], 0xFF);
    CHECK_EQ(report[8 + PAD_PRESSURE_SQUARE], 0xFF);
    CHECK_EQ(report[8 + PAD_PRESSURE_L2], 0x99);
    CHECK_EQ(report[8 + PAD_PRESSURE_RIGHT], 0x00);
    CHECK_EQ(report[19], 0x00); /* R2 */
}

static void test_sticks_and_triggers(void)
{
    static const struct {
        int16_t in;
        uint8_t out;
    } axis[] = {
        {-32768, 0x00}, {-32767, 0x00}, {-256, 0x7F}, {-1, 0x7F}, {0, 0x80}, {255, 0x80}, {256, 0x81}, {32767, 0xFF},
    };
    Ps2PadState s;

    for (size_t i = 0; i < sizeof(axis) / sizeof(axis[0]); i++) {
        reset_inputs();
        gp.axes[HOST_AXIS_LEFTX] = axis[i].in;
        gp.axes[HOST_AXIS_LEFTY] = axis[i].in;
        gp.axes[HOST_AXIS_RIGHTX] = axis[i].in;
        gp.axes[HOST_AXIS_RIGHTY] = axis[i].in;
        pad_map(&map, &gp, keys, KEY_COUNT, &s);
        CHECK_EQ(s.lx, axis[i].out);
        CHECK_EQ(s.ly, axis[i].out);
        CHECK_EQ(s.rx, axis[i].out);
        CHECK_EQ(s.ry, axis[i].out);
    }

    /* Triggers: analog pressure always, digital from the threshold. */
    reset_inputs();
    gp.axes[HOST_AXIS_LEFT_TRIGGER] = 32767;
    gp.axes[HOST_AXIS_RIGHT_TRIGGER] = 4000; /* about 0x1F */
    pad_map(&map, &gp, keys, KEY_COUNT, &s);
    CHECK_EQ(s.buttons, PAD_L2);
    CHECK_EQ(s.pressure[PAD_PRESSURE_L2], 0xFF);
    CHECK_EQ(s.pressure[PAD_PRESSURE_R2], 0x1F);

    reset_inputs();
    gp.axes[HOST_AXIS_RIGHT_TRIGGER] = 16384;
    gp.axes[HOST_AXIS_LEFT_TRIGGER] = -5; /* noise below zero */
    pad_map(&map, &gp, keys, KEY_COUNT, &s);
    CHECK_EQ(s.buttons, PAD_R2);
    CHECK_EQ(s.pressure[PAD_PRESSURE_R2], 0x80);
    CHECK_EQ(s.pressure[PAD_PRESSURE_L2], 0);
}

static void test_keyboard(void)
{
    Ps2PadState s;

    /* Buttons */
    reset_inputs();
    keys[SC_SPACE] = true;
    keys[SC_LSHIFT] = true;
    keys[SC_UP] = true;
    keys[SC('Z')] = true;
    pad_map(&map, NULL, keys, KEY_COUNT, &s);
    CHECK_EQ(s.buttons, PAD_CROSS | PAD_R1 | PAD_UP | PAD_L2);
    CHECK_EQ(s.pressure[PAD_PRESSURE_CROSS], 0xFF);
    CHECK_EQ(s.pressure[PAD_PRESSURE_L2], 0xFF);
    CHECK_EQ(s.pressure[PAD_PRESSURE_UP], 0xFF);

    /* Sticks deflect fully; opposing keys cancel. */
    reset_inputs();
    keys[SC('W')] = true;
    keys[SC('D')] = true;
    keys[SC('J')] = true;
    keys[SC('L')] = true;
    pad_map(&map, NULL, keys, KEY_COUNT, &s);
    CHECK_EQ(s.lx, 0xFF);
    CHECK_EQ(s.ly, 0x00);
    CHECK_EQ(s.rx, 0x80);
    CHECK_EQ(s.ry, 0x80);
    CHECK_EQ(s.buttons, 0);

    /* A short key array leaves out keys past its end. */
    reset_inputs();
    keys[SC_LSHIFT] = true;
    pad_map(&map, NULL, keys, 100, &s);
    CHECK_EQ(s.buttons, 0);
}

static void test_combined(void)
{
    Ps2PadState s;

    /* Buttons OR together; a stick follows the keyboard only while one of
     * its keys is held. */
    reset_inputs();
    gp.buttons[HOST_BUTTON_EAST] = true;
    gp.axes[HOST_AXIS_LEFTX] = -32768;
    gp.axes[HOST_AXIS_RIGHTX] = 32767;
    gp.axes[HOST_AXIS_LEFT_TRIGGER] = 16384;
    keys[SC_SPACE] = true;
    keys[SC('S')] = true;
    keys[SC('Z')] = true;
    pad_map(&map, &gp, keys, KEY_COUNT, &s);
    CHECK_EQ(s.buttons, PAD_CIRCLE | PAD_CROSS | PAD_L2);
    CHECK_EQ(s.lx, 0x80); /* keyboard owns the left stick */
    CHECK_EQ(s.ly, 0xFF);
    CHECK_EQ(s.rx, 0xFF); /* gamepad keeps the right one */
    CHECK_EQ(s.pressure[PAD_PRESSURE_L2], 0xFF); /* the key wins over the half-pulled trigger */
}

static void test_custom_mapping(void)
{
    PadMapping custom;
    Ps2PadState s;

    pad_mapping_default(&custom);
    custom.gamepad_buttons[HOST_BUTTON_SOUTH] = PAD_CIRCLE; /* Japanese layout */
    custom.gamepad_buttons[HOST_BUTTON_EAST] = PAD_CROSS;
    custom.key_count = 1;
    custom.keys[0].scancode = SC('K');
    custom.keys[0].kind = PAD_TARGET_BUTTON;
    custom.keys[0].target = PAD_START;

    reset_inputs();
    gp.buttons[HOST_BUTTON_SOUTH] = true;
    keys[SC('K')] = true;
    keys[SC_SPACE] = true; /* no longer bound */
    pad_map(&custom, &gp, keys, KEY_COUNT, &s);
    CHECK_EQ(s.buttons, PAD_CIRCLE | PAD_START);
    CHECK_EQ(s.ry, 0x80);
}

/* A recorded port is the report from its third byte on. */
static void test_recording(void)
{
    Ps2PadState in, out;
    uint8_t report[PAD_REPORT_SIZE];

    pad_neutral(&in);
    in.buttons = PAD_DOWN | PAD_CROSS;
    in.rx = 1;
    in.ry = 2;
    in.lx = 3;
    in.ly = 4;
    in.pressure[PAD_PRESSURE_CROSS] = 0xFF;
    pad_report(&in, report);
    pad_from_recording(report + 2, &out);
    CHECK_EQ(out.buttons, in.buttons);
    CHECK(out.rx == 1 && out.ry == 2 && out.lx == 3 && out.ly == 4);
    CHECK(!memcmp(out.pressure, in.pressure, sizeof(in.pressure)));
}

int main(void)
{
    test_recording();
    pad_mapping_default(&map);
    test_neutral();
    test_gamepad_buttons();
    test_report_bits();
    test_sticks_and_triggers();
    test_keyboard();
    test_combined();
    test_custom_mapping();
    return check_finish("test_pad");
}
