// Host regression test for the HUD, menu title, paddle games and Catch on all target watches.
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

static void check_screen(int w, int h) {
  int inset = gp_hud_inset(w);
  assert(w - 2 * inset - GP_LIVES_WIDTH - 4 >= 40);
  assert(GP_HUD_TEXT_Y + 15 <= GP_HUD_H && GP_LIVES_Y + 6 <= GP_HUD_H);
  check_box(w, h, inset, GP_HUD_TEXT_Y, w - 2 * inset, 15);
  check_box(w, h, w - inset - GP_LIVES_WIDTH, GP_LIVES_Y - 6, GP_LIVES_WIDTH, 12);
  assert(BANNER_TITLE + 18 <= BANNER_H);
  check_box(w, h, w / 2 - 55, BANNER_TITLE, 110, 18);

  // All the bricks, paddles and side walls must stay on the glass, even
  // when the player is hard against one wall at the bottom of the screen.
  int left = gp_court_x(w, 0), right = gp_court_x(w, w);
  int top = gp_court_y(h, GP_HUD_H), bottom = gp_court_y(h, h);
  check_box(w, h, left, top, right - left, bottom - top);
  assert(top >= GP_HUD_H && right - left >= w * 2 / 3);
  assert(gp_court_x(w, w / 2) == w / 2);
  assert(gp_court_y(h, h - 7) - gp_court_y(h, h - 12) >= 3);
#ifndef PBL_ROUND
  assert(left == 0 && right == w && top == GP_HUD_H && bottom == h);
#endif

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
