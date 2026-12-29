#ifndef GAME_PLATFORM_H
#define GAME_PLATFORM_H

#include <stddef.h>
#include <stdint.h>

typedef enum {
    GP_KEY_NONE = 0,
    GP_KEY_UP,
    GP_KEY_DOWN,
    GP_KEY_LEFT,
    GP_KEY_RIGHT,
    GP_KEY_SELECT,
    GP_KEY_EXIT
} gp_key_t;

void gp_log(const char *fmt, ...);
void *gp_alloc(size_t size);
void gp_free(void *ptr);
uint32_t gp_now_ms(void);

int gp_display_init(int width, int height);
void gp_display_shutdown(void);
void gp_display_clear(uint16_t rgb565);
void gp_display_rect(int x, int y, int w, int h, uint16_t rgb565);
void gp_display_present(void);
gp_key_t gp_poll_key(void);

#endif