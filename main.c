#include "Graphics.h"
#include "stack.h"
#include <string.h>

static uint32_t buf[W * H];
static uint8_t cells[W_logical * H_logical];

void bufferFiller(Stack *buffer, const uint8_t *cells) {
  for (int32_t j = 0; j < H_logical; j += 1) {
    for (int32_t i = 0; i < W_logical; i += 1) {
      // Checking Moore Neighbors
      uint8_t n_alive = 0;
      for (int x = i - 1; x <= i + 1; x++) {
        if (x < 0 || x >= W_logical)
          continue;
        for (int y = j - 1; y <= j + 1; y++) {
          if ((x == i && y == j) || y < 0 || y >= H_logical)
            continue;
          n_alive += cells[y * W_logical + x];
        }
      }

      if ((cells[j * W_logical + i] == 1 && (n_alive < 2 || n_alive > 3)) ||
          (cells[j * W_logical + i] == 0 && n_alive == 3)) {
        Coordinates cell = {i, j};
        push(buffer, &cell);
      }
    }
  }
}

void bufferDrainer(Stack *buffer, uint8_t *cells) {
  Coordinates *cell = NULL;
  while ((cell = pop(buffer))) {
    toggle(&cells[cell->y * W_logical + cell->x]);
  }
}

void gameOfLife(Stack *buffer, uint8_t *cells, int64_t* last_draw_tick, int64_t sim_delay, bool paused)
{
  int64_t current_time = fenster_time();
  if (!paused && (current_time - *last_draw_tick >= sim_delay)) {
    bufferFiller(buffer, cells);
    bufferDrainer(buffer, cells);
    *last_draw_tick = current_time;
    }
}

int main() {
  Stack *buffer = calloc(1, sizeof(Stack));
  init(buffer, sizeof(cells));

  struct fenster f = {.title = "hello", .width = W, .height = H, .buf = buf};
  vsync_now = fenster_time();

  bool was_clicked = false;
  bool was_p = false;
  bool paused = true;
  int64_t last_draw_tick = fenster_time();

  
  fenster_open(&f);
  while (fenster_loop(&f) == 0) {
    // refreshing
    memset(buf, 0, sizeof(buf));

    // drawing border
    if (border) drawBorder(&f, paused);

    // painting cells using mouse clicks
    if (f.mouse && !was_clicked && paused) {
      was_clicked = true;
      Coordinates A = toLogical((Coordinates){f.x, f.y});
      toggle(&cells[A.y * W_logical + A.x]);      
    } else if (!f.mouse && was_clicked) {
      was_clicked = false;
    }

    // pauses simulation
    if (f.keys['P'] && !was_p) {
      was_p = true;
      paused = !paused;
    } else if (!f.keys['P'] && was_p) {
      was_p = false;
    }
    // Game of life
    gameOfLife(buffer, cells, &last_draw_tick, 100,paused);

    // clears all cells
    if (f.keys['C'] && paused) {
      memset(cells, 0, sizeof(cells));
    }

    // vsync
    if (vsync) {
      wait_for_vsync(&vsync_now, fenster_time());
    }

    updateFrame(&f, cells);

  }
  fenster_close(&f);
  
  return 0;
}