#include "game_platform.h"

#include <stdarg.h>

#define FW_POOL_SIZE 4096
static uint8_t g_pool[FW_POOL_SIZE];
static size_t g_pool_offset = 0;

void gp_log(const char *fmt, ...) {
    (void)fmt;
}

void *gp_alloc(size_t size) {
    size = (size + 7u) & ~7u;
    if (g_pool_offset + size > FW_POOL_SIZE) {
        return NULL;
    }
    void *ptr = &g_pool[g_pool_offset];
    g_pool_offset += size;
    return ptr;
}

void gp_free(void *ptr) {
    (void)ptr;
}

uint32_t gp_now_ms(void) {
    return 0;
}

int gp_display_init(int width, int height) {
    (void)width;
    (void)height;
    return 0;
}

void gp_display_shutdown(void) {
}

void gp_display_clear(uint16_t rgb565) {
    (void)rgb565;
}

void gp_display_rect(int x, int y, int w, int h, uint16_t rgb565) {
    (void)x;
    (void)y;
    (void)w;
    (void)h;
    (void)rgb565;
}

void gp_display_present(void){
}

gp_key_t gp_poll_key(void) {
    return GP_KEY_NONE;
}