// Host regression test for the HUD, menu title and Catch on all target watches.
#include <assert.h>
#include <stdio.h>

#ifdef PBL_ROUND
#define PBL_IF_ROUND_ELSE(r, o) (r)
#else
#define PBL_IF_ROUND_ELSE(r, o) (o)
#endif
#include "../src/c/gp_layout.h"

static void check_box(int width, int height, int x, int y, int w, int h) {
  assert(w > 0 && h > 0 && x >= 0 && y >= 0);
  assert(x + w <= width && y + h <= height);
#ifdef PBL_ROUND
  // Independent of gp_edge_inset. All four corners must fit within the circle.
  int radius = width / 2;
  for (int dx = x - radius; dx <= x + w - radius; dx += w)
    for (int dy = y - radius; dy <= y + h - radius; dy += h)
      assert(dx * dx + dy * dy <= radius * radius);
#endif
}

static void check_grid(int w, int h, int cols, int rows, int cell, int border) {
  GPGrid grid = gp_grid(w, h, cols, rows, cell, border);
  assert(grid.cell >= 7 && grid.cell <= cell);
  assert(grid.y >= GP_HUD_H);
#ifdef PBL_ROUND
  check_box(w, h, grid.x - border, grid.y - border,
            cols * grid.cell + 2 * border, rows * grid.cell + 2 * border);
#else
  assert(grid.cell == cell);
  assert(grid.x == (w - cols * cell) / 2);
  assert(grid.y == GP_HUD_H + (h - GP_HUD_H - rows * cell) / 2);
#endif
  for (int row = 0; row < rows; row++)
    for (int col = 0; col < cols; col++)
      check_box(w, h, grid.x + col * grid.cell, grid.y + row * grid.cell,
                grid.cell, grid.cell);
}

static void check_screen(int w, int h) {
  int play = h - GP_HUD_H;
  check_grid(w, h, w / 10, play / 10, 10, 2);       // Snake
  check_grid(w, h, 10, 16, play / 16, 2);           // Blocks
  check_grid(w, h, 10, play / (w / 10), w / 10, 0); // Frog

  int inset = gp_hud_inset(w);
  assert(w - 2 * inset - GP_LIVES_WIDTH - 4 >= 40);
  assert(GP_HUD_TEXT_Y + 15 <= GP_HUD_H && GP_LIVES_Y + 6 <= GP_HUD_H);
  check_box(w, h, inset, GP_HUD_TEXT_Y, w - 2 * inset, 15);
  check_box(w, h, w - inset - GP_LIVES_WIDTH, GP_LIVES_Y - 6, GP_LIVES_WIDTH, 12);
  assert(BANNER_TITLE + 18 <= BANNER_H);
  check_box(w, h, w / 2 - 55, BANNER_TITLE, 110, 18);

  int header = 11 + gp_edge_inset(w, CATCH_LCD_TOP + 2);
  assert(w - 2 * header >= 84);
  check_box(w, h, header, CATCH_LCD_TOP + 2, w - 2 * header, 27);
  int y = h - 5 - 22;
  int lane = gp_lane_width(w, y);
  int start = (w - CATCH_LANES * lane) / 2;
  for (int i = 0; i < CATCH_LANES; i++)
    check_box(w, h, start + i * lane + lane / 2 - 13, y, 26, 12);
  printf("Layout passed at %d x %d\n", w, h);
}

int main(void) {
#ifdef PBL_ROUND
  check_screen(180, 180); // chalk
  check_screen(260, 260); // gabbro
#else
  check_screen(144, 168); // basalt, diorite, flint
  check_screen(200, 228); // emery
#endif
  return 0;
}
