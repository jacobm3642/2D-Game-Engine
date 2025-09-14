#include <SDL2/SDL.h>
#include <SDL2/SDL_events.h>
#include <stdio.h>
#include "window.h"
#include "basic_datatypes.h"
#include "utils.h"

static uint32_t *pixels;
static size_t WIDTH, HEIGHT;

void init_window_ctx(Window_ctx *ctx)
{
        if (SDL_Init(SDL_INIT_VIDEO) < 0) {
                return;
        }
        ctx->window = SDL_CreateWindow(
                "silly little game",
                SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, 
                SCREEN_WIDTH, SCREEN_HEIGHT,
                SDL_WINDOW_SHOWN
        );

        
        WIDTH = SCREEN_WIDTH;
        HEIGHT = SCREEN_HEIGHT;

        ctx->screenSurface = SDL_GetWindowSurface(ctx->window);

        ctx->pixels = (Uint32*)ctx->screenSurface->pixels;
        
        pixels = ctx->pixels;

        DEBUG_MSG("pixel scaleing ratio height: %f", (float)HEIGHT/360);
        DEBUG_MSG("pixel scaleing ratio width: %f", (float)WIDTH/640);
}

void handle_events(Event_ctx *ctx)
{
        SDL_Event e;
        ctx->keycodes = 0;
        int keyindex = -1;
        while (SDL_PollEvent(&e)) {
                switch (e.type) {
                        case SDL_QUIT:
                                ctx->running = 0;
                                break;
                        case SDL_KEYDOWN:
                                keyindex = keycodeToIndex(e.key.keysym.sym);
                                if (keyindex != -1) { 
                                        ctx->keycodes |= 0x1 << keyindex;
                                }
                                break;
                }
        }  
}

uint32_t *get_pixel_space()
{
        return pixels;
}
