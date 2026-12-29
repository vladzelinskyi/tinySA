#include "game_platform.h"

#include <SDL2/SDL.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static SDL_Window *g_window = NULL;
static SDL_Renderer *g_renderer = NULL;
static SDL_Texture *g_texture = NULL;
static uint16_t *g_fb = NULL;
static int g_w = 0;
static int g_h = 0;

void gp_log(const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    vfprintf(stderr, fmt, args);
    fputc('\n', stderr);
    va_end(args);
}

void *gp_alloc(size_t size) {
    return malloc(size);
}

void gp_free(void *ptr) {
    free(ptr);
}

uint32_t gp_now_ms(void) {
    return SDL_GetTicks();
}

int gp_display_init(int width, int height) {
    g_w = width;
    g_h = height;

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        gp_log("SDL_Init failed: $s", SDL_GetError());
        return -1;
    }

    g_window = SDL_CreateWindow("tinySA Worm Sim", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width * 2, height * 2, SDL_WINDOW_SHOWN);

    if (!g_window) {
        gp_log("SDL_CreateWindow failed: %s", SDL_GetError());
        return -1;
    }

    g_renderer = SDL_CreateRenderer(g_window, -1, SDL_RENDERER_ACCELERATED);

    if (!g_renderer) {
        gp_log("SDL_CreateRenderer failed: %s", SDL_GetError());
        return -1;
    }

    g_texture = SDL_CreateTexture(g_renderer, SDL_PIXELFORMAT_RGB565, SDL_TEXTUREACCESS_STREAMING, width, height);

    if (!g_texture) {
        gp_log("SDL_CreateTexture failed: %s", SDL_GetError());
        return -1;
    }

    g_fb = (uint16_t *)gp_alloc((size_t)width * (size_t)height * sizeof(uint16_t));

    if (!g_fb) {
        return -1;
    }

    return 0;
}

void gp_display_shutdown(void) {
    gp_free(g_fb);
    g_fb = NULL;
    if (g_texture) { SDL_DestroyTexture(g_texture); g_texture = NULL; }
    if (g_renderer) { SDL_DestroyRenderer(g_renderer); g_renderer = NULL; }
    if (g_window) { SDL_DestroyWindow(g_window); g_window = NULL; }
    SDL_Quit();
}

void gp_display_clear(uint16_t rgb565) {
    if (!g_fb) return;
    int total = g_w * g_h;
    for (int i = 0; i < total; i++) {
        g_fb[i] = rgb565;
    }
}

void gp_display_rect(int x, int y, int w, int h, uint16_t rgb565) {
    if (!g_fb) return;
    if (x < 0) {w += x; x = 0; }
    if (y < 0) {h += y; y = 0; }
    if (x + w > g_w) w = g_w - x;
    if (y + h > g_h) h = g_h - y;
    if (w <= 0 || h <= 0) return;

    for (int row = y; row < y + h; row++) {
        uint16_t *dst = &g_fb[row * g_w + x];
        for (int col = 0; col < w; col++) {
            dst[col] = rgb565;
        }
    }
}

void gp_display_present(void) {
    if (!g_fb || !g_texture || !g_renderer) return;
    SDL_UpdateTexture(g_texture, NULL, g_fb, g_w * (int)sizeof(uint16_t));
    SDL_RenderClear(g_renderer);
    SDL_RenderCopy(g_renderer, g_texture, NULL, NULL);
    SDL_RenderPresent(g_renderer);
}

gp_key_t gp_poll_key(void) {
    SDL_Event ev;
    while (SDL_PollEvent(&ev)) {
        if (ev.type == SDL_QUIT) {
            return GP_KEY_EXIT;
        }
        if (ev.type == SDL_KEYDOWN) {
            switch (ev.key.keysym.sym) {
                case SDLK_UP:
                case SDLK_w:
                    return GP_KEY_UP;
                case SDLK_DOWN:
                case SDLK_s:
                    return GP_KEY_DOWN;
                case SDLK_LEFT:
                case SDLK_a:
                    return GP_KEY_LEFT;
                case SDLK_RIGHT:
                case SDLK_d:
                    return GP_KEY_RIGHT;
                case SDLK_RETURN:
                case SDLK_SPACE:
                    return GP_KEY_SELECT;
                case SDLK_ESCAPE:
                case SDLK_q:
                    return GP_KEY_EXIT;
                default:
                    break;
            }
        }
    }
    return GP_KEY_NONE;
}