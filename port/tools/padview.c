/*
 * Opens the port's window and prints the PS2 pad state whenever it changes,
 * to check the gamepad and keyboard mapping by hand. Close the window or
 * press Escape to quit.
 */
#include "sdl_platform.h"

#include <SDL3/SDL.h>

#include <stdio.h>
#include <string.h>

static const char *const button_names[16] = {
    "Select", "L3", "R3", "Start", "Up", "Right", "Down", "Left",
    "L2", "R2", "L1", "R1", "Triangle", "Circle", "Cross", "Square",
};

typedef struct View {
    SDL_Renderer *renderer;
    Ps2PadState last;
    int frames;
} View;

static int frame(void *user, const Ps2PadState *pad)
{
    View *view = user;
    int held = 0;

    if (SDL_GetKeyboardState(NULL)[SDL_SCANCODE_ESCAPE])
        return 0;
    if (view->frames++ == 0 || memcmp(pad, &view->last, sizeof(*pad)) != 0) {
        printf("LX %3u LY %3u RX %3u RY %3u  L2 %3u R2 %3u ", pad->lx, pad->ly, pad->rx, pad->ry,
               pad->pressure[PAD_PRESSURE_L2], pad->pressure[PAD_PRESSURE_R2]);
        for (int i = 0; i < 16; i++)
            if (pad->buttons & (1u << i))
                printf(" %s", button_names[i]);
        printf("\n");
        fflush(stdout);
        view->last = *pad;
    }
    held = pad->buttons != 0;
    SDL_SetRenderDrawColor(view->renderer, held ? 0x30 : 0x10, 0x10, held ? 0x10 : 0x30, 0xFF);
    SDL_RenderClear(view->renderer);
    SDL_RenderPresent(view->renderer);
    return 1;
}

int main(int argc, char **argv)
{
    Platform *platform;
    View view;

    (void)argc;
    (void)argv;
    platform = platform_open("sotc padview", 640, 448);
    if (!platform) {
        fprintf(stderr, "padview: %s\n", platform_error());
        return 1;
    }
    memset(&view, 0, sizeof(view));
    view.renderer = SDL_CreateRenderer(platform_window(platform), NULL);
    if (!view.renderer) {
        fprintf(stderr, "padview: %s\n", platform_error());
        platform_close(platform);
        return 1;
    }
    platform_run(platform, frame, &view);
    SDL_DestroyRenderer(view.renderer);
    platform_close(platform);
    return 0;
}
