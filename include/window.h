#ifndef WINDOW_H
#define WINDOW_H
#ifdef DEBUG
#include <stdio.h>
#endif
#include <SDL2/SDL.h>
#include <stdint.h>

typedef struct Window_ctx {
        SDL_Window* window;
        SDL_Surface* screenSurface;
        Uint32* pixels;
}Window_ctx;

typedef struct Event_ctx{
        uint64_t keycodes;
        uint8_t running;
} Event_ctx;

void init_window_ctx(Window_ctx *ctx);
void handle_events(Event_ctx *ctx);
uint32_t *get_pixel_space();

#endif // !WINDOW_H
