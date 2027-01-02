#include "game_platform.h"
#include <stdlib.h>
#include <time.h>

// screen size 480 x 320 px
// cell 16 x 16 px

#define SCREEN_W 480
#define SCREEN_H 320

#define CELL_W 16

#define GRID_W    30
#define GRID_H    20
#define MAX_CELLS (GRID_W * GRID_H)

#define COLOR_BLACK  0x0000u  // RGB565(0, 0, 0)
#define COLOR_GREEN  0x07E0u  // RGB565(0, 255, 0)
#define COLOR_YELLOW 0xFFE0u
#define COLOR_RED    0x00F8u



// Worm State
// - head = index, tail = index, length, direction [0, 1, 2, 3]
// - buffer [MAX_CELLS] = cell_cords
// - treat = cell_cords

typedef struct {
  int x;
  int y;
} cell;

struct {
  int head;
  int tail;
  int length;
  int direction;
  int is_grow;
  cell *head_c;
  cell *tail_c;
  cell treat;
  cell buffer[MAX_CELLS];
  int running;

} worm_state;

// Worm Movement

// Step

// change direction on input

void change_direction(gp_key_t k) {
  switch (k) {
    case GP_KEY_LEFT:
      worm_state.direction = 0;
      break;
    case GP_KEY_UP:
      worm_state.direction = 1;
      break;
    case GP_KEY_RIGHT:
      worm_state.direction = 2;
      break;
    case GP_KEY_DOWN:
      worm_state.direction = 3;
      break;
  }
}

int incr_index(int i) { return ++i >= MAX_CELLS ? 0 : i; }

cell get_cell(cell c, int d) {
  cell h;
  h.x = c.x;
  h.y = c.y;

  if (d == 0) {
    h.x = c.x-1 < 0 ? GRID_W - 1 : c.x-1;
  }
  if (d == 1) {
    h.y = c.y-1 < 0 ? GRID_H - 1 : c.y-1;
  }
  if (d == 2) {
    h.x = c.x+1 >= GRID_W ? 0 : c.x+1;
  }
  if (d == 3) {
    h.y = c.y+1 >= GRID_H ? 0 : c.y+1;
  }
  return h;
}

void move_tail(void) {
  // redraw tail;
  if (worm_state.is_grow) {
    worm_state.is_grow = 0;
    return;
  }

  gp_display_rect(worm_state.tail_c->x*CELL_W+1, worm_state.tail_c->y*CELL_W+1, CELL_W-1, CELL_W-1, COLOR_BLACK);
  worm_state.tail_c = &worm_state.buffer[worm_state.tail];
  worm_state.tail = incr_index(worm_state.tail);
}

int buffer_includes(cell *b, cell c, int t, int h) {
  int i = t;
  while (1) {
    if (b[i].x == c.x && b[i].y == c.y) return 1;
    if (i == h) break;
    i = incr_index(i);
  }
  return 0;
}

void check_collision(cell head, cell *buffer) {
  if (buffer_includes(buffer, head, worm_state.tail, worm_state.head) == 1) {
    worm_state.running = 0;
  }
}

void move_head(void) {
  cell next = get_cell(worm_state.buffer[worm_state.head], worm_state.direction);

  check_collision(next, worm_state.buffer);
  if (!worm_state.running) return;

  gp_display_rect(worm_state.head_c->x * CELL_W + 1, worm_state.head_c->y * CELL_W + 1,
                  CELL_W - 1, CELL_W - 1, COLOR_YELLOW);

  worm_state.head = incr_index(worm_state.head);
  worm_state.buffer[worm_state.head] = next;
  worm_state.head_c = &worm_state.buffer[worm_state.head];

  // redraw head;
  gp_display_rect(worm_state.head_c->x*CELL_W+1, worm_state.head_c->y*CELL_W+1, CELL_W-1, CELL_W-1, COLOR_GREEN);
}

void place_treat() {
  int x, y;
  cell c;
  while(1) {
    c.x = rand() % GRID_W;
    c.y = rand() % GRID_H;

    if (buffer_includes(worm_state.buffer, c, worm_state.tail, worm_state.head) != 1) {
      worm_state.treat = c;

      gp_display_rect(c.x * CELL_W + 1, c.y * CELL_W + 1, CELL_W - 1, CELL_W - 1,
                      COLOR_RED);

      return;
    }
  }
}

void treat(cell *head, cell *treat) {
  if (head->x == treat->x && head->y == treat->y) {
    place_treat();

    worm_state.length++;
    worm_state.is_grow = 1;

    return;
  }
}

void worm_step(void) {
  move_tail();
  move_head();
  if(!worm_state.running) return;
  treat(worm_state.head_c, &worm_state.treat);
}

void worm_init(void) {
  worm_state.buffer[0].x = 2;
  worm_state.buffer[0].y = 10;

  worm_state.buffer[1].x = 3;
  worm_state.buffer[1].y = 10;

  worm_state.buffer[2].x = 4;
  worm_state.buffer[2].y = 10;

  worm_state.buffer[3].x = 5;
  worm_state.buffer[3].y = 10;

  worm_state.head = 3;
  worm_state.tail = 0;

  worm_state.head_c = &worm_state.buffer[3];
  worm_state.tail_c = &worm_state.buffer[0];

  worm_state.length = 4;
  worm_state.direction = 2;
  worm_state.running = 1;

  worm_state.is_grow = 0;

  place_treat();
}

#ifdef DESKTOP_SIM
int main(void) {
  srand(time(NULL));

  if (gp_display_init(SCREEN_W, SCREEN_H) != 0) {
    return 1;
  }

  worm_init();
  uint32_t last_tick = gp_now_ms();
  struct timespec ts = { 0, 5000000 };

  while (worm_state.running) {
    gp_key_t key = gp_poll_key();
    change_direction(key);

    uint32_t now = gp_now_ms();
    if (now - last_tick >= 120) {
        last_tick = now;
        worm_step();
        gp_display_present();
    }

    nanosleep(&ts, NULL);
  }

  return 0;
}

// tail += 1; check overflow
// prev_head = buffer[head];
// head += 1; check overflow
// buffer[head] = get_cell(prev_head, direction); check cell overflow;
// is_collision(buffer[head], buffer, tail, head-1) : return false : return true;
// is_treat(buffer[head], treat) : ++length; --tail;


// main game cycle

#endif