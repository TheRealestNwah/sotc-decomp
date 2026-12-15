/* libpad2, libvib and libdbc over the pad mapping. */
#include "check.h"
#include "sdk_pad.h"

#include <string.h>

/* What the Loader's padsysInit and padSysTickProc do with the calls. */
struct game_pad {
    uint8_t profile[4];
    uint8_t data[0x14];
    int state, socket, phase;
};

static void game_init(struct game_pad pads[2])
{
    scePad2SocketParam param;

    CHECK_EQ(sceDbcInit(), 1);
    scePad2Init(0);
    for (int i = 0; i < 2; i++) {
        memset(&param, 0, sizeof param);
        param.ftype = 2;
        param.port = i != 0;
        param.slot = 0;
        memset(&pads[i], 0, sizeof pads[i]);
        pads[i].socket = scePad2CreateSocket(&param, pads[i].data);
    }
}

static void game_tick(struct game_pad pads[2])
{
    for (int i = 0; i < 2; i++) {
        struct game_pad *pad = &pads[i];
        pad->state = scePad2GetState(pad->socket);
        if (pad->state == 1) {
            if (pad->phase == 0) {
                scePad2GetButtonProfile(pad->socket, pad->profile);
                pad->data[0] = pad->data[1] = 0;
                pad->data[2] = pad->data[3] = pad->data[4] = pad->data[5] = 0x7F;
                pad->phase++;
            } else {
                scePad2Read(pad->socket, pad->data);
                pad->data[0] = pad->profile[0] & ~pad->data[0];
                pad->data[1] = pad->profile[1] & ~pad->data[1];
                if (pad->profile[2] == 0)
                    pad->data[2] = pad->data[3] = pad->data[4] = pad->data[5] = 0x7F;
            }
        } else {
            pad->phase = 0;
            pad->data[0] = pad->data[1] = 0;
            pad->data[2] = pad->data[3] = pad->data[4] = pad->data[5] = 0x7F;
        }
    }
}

static void test_game_flow(void)
{
    struct game_pad pads[2];
    Ps2PadState st;
    uint8_t raw[SDK_PAD_READ_SIZE];

    sdk_pad_reset();
    game_init(pads);
    CHECK_EQ(pads[0].socket, 0);
    CHECK_EQ(pads[1].socket, 1);

    /* No pad yet. */
    game_tick(pads);
    CHECK_EQ(pads[0].state, scePad2StateNoLink);
    CHECK_EQ(pads[0].data[2], 0x7F);
    CHECK_EQ(scePad2Read(pads[0].socket, raw), -1);
    CHECK_EQ(scePad2GetButtonProfile(pads[0].socket, raw), 0);

    pad_neutral(&st);
    st.buttons = PAD_CROSS | PAD_START | PAD_L1;
    st.lx = 0x10;
    st.ly = 0xF0;
    st.rx = 0x81;
    st.ry = 0x7E;
    st.pressure[PAD_PRESSURE_CROSS] = 0xC8;
    st.pressure[PAD_PRESSURE_L1] = 0xFF;
    sdk_pad_set(0, &st);

    /* First ready tick: the profile only. */
    game_tick(pads);
    CHECK_EQ(pads[0].state, scePad2StateStable);
    CHECK_EQ(pads[1].state, scePad2StateNoLink);
    for (int i = 0; i < 4; i++)
        CHECK_EQ(pads[0].profile[i], 0xFF);
    CHECK_EQ(pads[0].data[0], 0);

    /* Then the read: buttons active high after the game's masking, sticks
     * RX RY LX LY. */
    game_tick(pads);
    CHECK_EQ(pads[0].data[0] | (pads[0].data[1] << 8), PAD_CROSS | PAD_START | PAD_L1);
    CHECK_EQ(pads[0].data[2], 0x81);
    CHECK_EQ(pads[0].data[3], 0x7E);
    CHECK_EQ(pads[0].data[4], 0x10);
    CHECK_EQ(pads[0].data[5], 0xF0);
    CHECK_EQ(pads[0].data[6 + PAD_PRESSURE_CROSS], 0xC8);
    CHECK_EQ(pads[0].data[6 + PAD_PRESSURE_L1], 0xFF);
    CHECK_EQ(pads[0].data[6 + PAD_PRESSURE_SQUARE], 0);

    /* padSysReadForLoader: buttons active low in the raw read. */
    CHECK_EQ(scePad2Read(pads[0].socket, raw), SDK_PAD_READ_SIZE);
    CHECK_EQ(((raw[0] << 8) | raw[1]) ^ 0xFFFF, ((PAD_CROSS | PAD_START | PAD_L1) & 0xFF) << 8 |
                                                     ((PAD_CROSS | PAD_START | PAD_L1) >> 8));

    /* Unplugged: back to no link, sticks centred by the game. */
    sdk_pad_set(0, NULL);
    game_tick(pads);
    CHECK_EQ(pads[0].state, scePad2StateNoLink);
    CHECK_EQ(pads[0].phase, 0);
}

static void test_vibration(void)
{
    scePad2SocketParam param = {2, 0, 0, {0}};
    Ps2PadState st;
    uint8_t small, big, data[2], profile[1] = {3};
    const uint8_t param_on[2] = {1, 200};
    int s;

    sdk_pad_reset();
    s = scePad2CreateSocket(&param, NULL);
    CHECK(s >= 0);
    pad_neutral(&st);
    CHECK_EQ(sceVibSetActParam(s, 1, profile, 2, data), -1); /* no pad */
    sdk_pad_set(0, &st);

    /* padSysVibSetAcrParam's encoding. */
    data[0] = (uint8_t)((param_on[0] & 1) | ((param_on[1] & 0x7F) << 1));
    data[1] = (uint8_t)((param_on[1] & 0x80) >> 7);
    CHECK_EQ(sceVibSetActParam(s, 1, profile, 2, data), 1);
    CHECK_EQ(sdk_pad_motors(0, &small, &big), 0);
    CHECK_EQ(small, 1);
    CHECK_EQ(big, 200);

    /* Just the big motor: its 8 bits start at bit 0. */
    profile[0] = 2;
    data[0] = 0x40;
    CHECK_EQ(sceVibSetActParam(s, 1, profile, 1, data), 1);
    sdk_pad_motors(0, &small, &big);
    CHECK_EQ(small, 1);
    CHECK_EQ(big, 0x40);
    profile[0] = 3;
    CHECK_EQ(sceVibSetActParam(s, 1, profile, 1, data), -1); /* 9 bits needed */
    CHECK_EQ(sceVibSetActParam(s, 0, profile, 2, data), -1);
    CHECK_EQ(sceVibSetActParam(7, 1, profile, 2, data), -1);
    CHECK_EQ(sdk_pad_motors(2, &small, &big), -1);

    /* Unplugging stops the motors. */
    sdk_pad_set(0, NULL);
    sdk_pad_motors(0, &small, &big);
    CHECK_EQ(small, 0);
    CHECK_EQ(big, 0);
}

static void test_sockets(void)
{
    scePad2SocketParam param = {2, 1, 0, {0}};
    int s[SDK_PAD_MAX_SOCKETS];

    sdk_pad_reset();
    for (int i = 0; i < SDK_PAD_MAX_SOCKETS; i++)
        CHECK_EQ(s[i] = scePad2CreateSocket(&param, NULL), i);
    CHECK_EQ(scePad2CreateSocket(&param, NULL), -1);
    CHECK_EQ(scePad2DeleteSocket(s[2]), 1);
    CHECK_EQ(scePad2DeleteSocket(s[2]), -1);
    CHECK_EQ(scePad2GetState(s[2]), scePad2StateNoLink);
    CHECK_EQ(scePad2CreateSocket(&param, NULL), 2);
    param.port = 2;
    CHECK_EQ(scePad2CreateSocket(&param, NULL), -1);
    CHECK_EQ(scePad2CreateSocket(NULL, NULL), -1);
    CHECK_EQ(scePad2End(), 1);
    CHECK_EQ(scePad2GetState(0), scePad2StateNoLink);
    CHECK_EQ(scePad2GetState(-1), scePad2StateNoLink);
    sdk_pad_set(5, NULL); /* ignored */
}

int main(void)
{
    test_game_flow();
    test_vibration();
    test_sockets();
    return check_finish("test_sdk_pad");
}
