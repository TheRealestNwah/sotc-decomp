#include "sdl_platform.h"

#include <SDL3/SDL.h>

#include <stdlib.h>
#include <string.h>

struct Platform {
    SDL_Window *window;
    SDL_Gamepad *gamepad;
    SDL_Renderer *renderer; /* made by the first platform_present */
    SDL_Texture *texture;
    int texture_width, texture_height;
    SDL_GPUDevice *device; /* claimed by the first platform_present_texture */
    PadMapping mapping;
    int quit;
};

/* SDL3's numbering is what pad.h mirrors. */
_Static_assert(HOST_BUTTON_DPAD_RIGHT == SDL_GAMEPAD_BUTTON_DPAD_RIGHT, "pad.h button order");
_Static_assert(HOST_AXIS_RIGHT_TRIGGER == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, "pad.h axis order");
_Static_assert(sizeof(bool) == 1, "SDL key state is a bool array");

Platform *platform_open(const char *title, int width, int height)
{
    Platform *platform;

    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD))
        return NULL;
    platform = calloc(1, sizeof(*platform));
    if (!platform) {
        SDL_SetError("out of memory");
        SDL_Quit();
        return NULL;
    }
    platform->window = SDL_CreateWindow(title, width, height, SDL_WINDOW_RESIZABLE);
    if (!platform->window) {
        free(platform);
        SDL_Quit();
        return NULL;
    }
    pad_mapping_default(&platform->mapping);
    return platform;
}

void platform_close(Platform *platform)
{
    if (!platform)
        return;
    if (platform->gamepad)
        SDL_CloseGamepad(platform->gamepad);
    SDL_DestroyRenderer(platform->renderer); /* and its textures */
    if (platform->device)
        SDL_ReleaseWindowFromGPUDevice(platform->device, platform->window);
    SDL_DestroyWindow(platform->window);
    free(platform);
    SDL_Quit();
}

const char *platform_error(void)
{
    return SDL_GetError();
}

SDL_Window *platform_window(Platform *platform)
{
    return platform->window;
}

int platform_present(Platform *platform, const uint8_t *rgba, int width, int height)
{
    if (!platform->renderer) {
        platform->renderer = SDL_CreateRenderer(platform->window, NULL);
        if (!platform->renderer ||
            !SDL_SetRenderLogicalPresentation(platform->renderer, 640, 480, SDL_LOGICAL_PRESENTATION_LETTERBOX))
            return -1;
    }
    if (!platform->texture || width != platform->texture_width || height != platform->texture_height) {
        SDL_DestroyTexture(platform->texture);
        platform->texture = SDL_CreateTexture(platform->renderer, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_STREAMING,
                                              width, height);
        if (!platform->texture || !SDL_SetTextureBlendMode(platform->texture, SDL_BLENDMODE_NONE))
            return -1;
        platform->texture_width = width;
        platform->texture_height = height;
    }
    if (!SDL_UpdateTexture(platform->texture, NULL, rgba, width * 4) ||
        !SDL_SetRenderDrawColor(platform->renderer, 0, 0, 0, 255) || !SDL_RenderClear(platform->renderer) ||
        !SDL_RenderTexture(platform->renderer, platform->texture, NULL, NULL) ||
        !SDL_RenderPresent(platform->renderer))
        return -1;
    return 0;
}

int platform_present_texture(Platform *platform, SDL_GPUDevice *device, SDL_GPUTexture *frame, int width, int height)
{
    SDL_GPUCommandBuffer *cmd;
    SDL_GPUTexture *screen = NULL;
    Uint32 screen_width = 0, screen_height = 0;

    if (!platform->device) {
        if (!SDL_ClaimWindowForGPUDevice(device, platform->window))
            return -1;
        platform->device = device;
    }
    cmd = SDL_AcquireGPUCommandBuffer(device);
    if (!cmd)
        return -1;
    if (!SDL_WaitAndAcquireGPUSwapchainTexture(cmd, platform->window, &screen, &screen_width, &screen_height)) {
        SDL_SubmitGPUCommandBuffer(cmd);
        return -1;
    }
    if (screen) { /* NULL while minimized */
        Uint32 w = screen_width, h = screen_width * 3 / 4;
        SDL_GPUBlitInfo blit;

        if (h > screen_height) {
            h = screen_height;
            w = screen_height * 4 / 3;
        }
        SDL_zero(blit);
        blit.source.texture = frame;
        blit.source.w = (Uint32)width;
        blit.source.h = (Uint32)height;
        blit.destination.texture = screen;
        blit.destination.x = (screen_width - w) / 2;
        blit.destination.y = (screen_height - h) / 2;
        blit.destination.w = w;
        blit.destination.h = h;
        blit.load_op = SDL_GPU_LOADOP_CLEAR; /* black bars */
        blit.clear_color.a = 1.0f;
        blit.filter = SDL_GPU_FILTER_LINEAR;
        SDL_BlitGPUTexture(cmd, &blit);
    }
    return SDL_SubmitGPUCommandBuffer(cmd) ? 0 : -1;
}

PadMapping *platform_pad_mapping(Platform *platform)
{
    return &platform->mapping;
}

/* Opens the first gamepad SDL knows of, if none is open. */
static void open_first_gamepad(Platform *platform)
{
    SDL_JoystickID *ids;
    int count = 0;

    if (platform->gamepad)
        return;
    ids = SDL_GetGamepads(&count);
    if (ids && count > 0)
        platform->gamepad = SDL_OpenGamepad(ids[0]);
    SDL_free(ids);
}

int platform_poll(Platform *platform, Ps2PadState *pad)
{
    SDL_Event event;
    HostGamepad host;
    const bool *keys;
    int key_count = 0;

    while (SDL_PollEvent(&event)) {
        switch (event.type) {
        case SDL_EVENT_QUIT:
        case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
            platform->quit = 1;
            break;
        case SDL_EVENT_GAMEPAD_ADDED:
            open_first_gamepad(platform);
            break;
        case SDL_EVENT_GAMEPAD_REMOVED:
            if (platform->gamepad && SDL_GetGamepadID(platform->gamepad) == event.gdevice.which) {
                SDL_CloseGamepad(platform->gamepad);
                platform->gamepad = NULL;
                open_first_gamepad(platform);
            }
            break;
        default:
            break;
        }
    }

    SDL_zero(host);
    if (platform->gamepad) {
        host.connected = true;
        for (int b = 0; b < HOST_BUTTON_COUNT; b++)
            host.buttons[b] = SDL_GetGamepadButton(platform->gamepad, (SDL_GamepadButton)b);
        for (int a = 0; a < HOST_AXIS_COUNT; a++)
            host.axes[a] = SDL_GetGamepadAxis(platform->gamepad, (SDL_GamepadAxis)a);
    }
    keys = SDL_GetKeyboardState(&key_count);
    pad_map(&platform->mapping, &host, keys, (size_t)key_count, pad);
    return !platform->quit;
}

void platform_run(Platform *platform, int (*frame)(void *user, const Ps2PadState *pad), void *user)
{
    Uint64 next = SDL_GetTicksNS();

    for (;;) {
        Ps2PadState pad;
        Uint64 now;

        if (!platform_poll(platform, &pad) || !frame(user, &pad))
            break;
        next += PLATFORM_FRAME_NS;
        now = SDL_GetTicksNS();
        if (now < next)
            SDL_DelayPrecise(next - now);
        else if (now - next > 4 * PLATFORM_FRAME_NS)
            next = now; /* fell far behind (a breakpoint, a drag): don't race */
    }
}

int platform_save_root(char *path, size_t size)
{
    char *pref = SDL_GetPrefPath("", "sotc");
    size_t n;

    if (!pref)
        return -1;
    n = strlen(pref);
    while (n > 1 && (pref[n - 1] == '/' || pref[n - 1] == '\\'))
        n--;
    if (n >= size) {
        SDL_free(pref);
        SDL_SetError("save root path too long");
        return -1;
    }
    memcpy(path, pref, n);
    path[n] = 0;
    SDL_free(pref);
    return 0;
}
