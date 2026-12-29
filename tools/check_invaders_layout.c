// Capture the real drawing calls at the two ends of the cannon's travel.
#include <assert.h>
#include "../src/c/games/invaders.c"

static GRect screen;
static bool playing;
static int rectangles, bombs;

GRect layer_get_bounds(const Layer *layer) { return screen; }
Layer *window_get_root_layer(const Window *window) { return NULL; }
int gp_highscore_get(GameId id) { return 0; }
void graphics_context_set_fill_color(GContext *ctx, GColor color) {}
void graphics_context_set_stroke_color(GContext *ctx, GColor color) {}
void graphics_context_set_stroke_width(GContext *ctx, uint8_t width) {}
void gp_overlay_gameover(GContext *ctx, GRect b, const char *title,
                         int score, int best, bool record, bool blink) { assert(false); }
void gp_hud(GContext *ctx, GRect b, int score, const char *right, GColor accent) {
  playing = false;
}

static void check_point(int x, int y) {
  assert(x >= 0 && x <= s_w && y >= GP_HUD_H && y <= s_h);
#ifdef PBL_ROUND
  int radius = s_w / 2;
  int dx = x - radius, dy = y - radius;
  assert(dx * dx + dy * dy <= radius * radius);
#endif
}

void graphics_fill_rect(GContext *ctx, GRect r, uint16_t radius, GCornerMask corners) {
  if (!playing || (r.size.w == s_w && r.size.h == s_h)) return;
  rectangles++;
  assert(r.size.w > 0 && r.size.h > 0);
  for (int x = r.origin.x; x <= r.origin.x + r.size.w; x += r.size.w)
    for (int y = r.origin.y; y <= r.origin.y + r.size.h; y += r.size.h)
      check_point(x, y);
}

void graphics_draw_line(GContext *ctx, GPoint a, GPoint b) {
  bombs++;
  check_point(a.x, a.y);
  check_point(b.x, b.y);
  assert(a.x == b.x && a.y < b.y);
}

static void check_screen(int w, int h) {
  screen = GRect(0, 0, w, h);
  for (int dir = -1; dir <= 1; dir += 2) {
    reset_game();
    move_cannon(dir * w);
    int x = dir < 0 ? 12 : w - 12;
    assert(s_cannon_x == x);
    s_bul = true; s_bx = x; s_by = GP_HUD_H;
    s_bomb[0].active = true;
    s_bomb[0].x = x; s_bomb[0].y = s_cannon_y;
    playing = true;
    rectangles = bombs = 0;
    render(NULL, NULL);
    assert(s_bx == x && s_cannon_x == x);
    assert(rectangles == AROWS * ACOLS * 5 + NSHIELD * SH * SW + 3);
    assert(bombs == 1);
  }
}

int main(void) {
#ifdef PBL_ROUND
  check_screen(180, 180);
  check_screen(260, 260);
#else
  check_screen(144, 168);
  check_screen(200, 228);
#endif
  return 0;
}
