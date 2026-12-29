// Exercise the real collision tick with deterministic wave placements.
#include <stdio.h>
#include "../src/c/gp.h"

static int roll;
#define rand() roll
#include "../src/c/games/asteroids.c"
#undef rand
#undef fprintf  // Restore host diagnostics after the watch SDK headers.

static int failures;
#define CHECK(condition) do { \
  if (!(condition)) { \
    fprintf(stderr, "%dx%d %s:%d failed: %s\n", s_w, s_h, __func__, __LINE__, #condition); \
    ++failures; \
  } \
} while (0)

bool gp_highscore_submit(GameId id, int score) { return false; }
void vibes_short_pulse(void) {}
void vibes_long_pulse(void) {}
int32_t sin_lookup(int32_t angle) { return 0; }
int32_t cos_lookup(int32_t angle) { return TRIG_MAX_RATIO; }

// Capture the bullet center submitted by the watch renderer.
static GPoint shot;
GRect layer_get_bounds(const Layer *layer) { return GRect(0, 0, s_w, s_h); }
void graphics_context_set_fill_color(GContext *ctx, GColor c) {}
void graphics_context_set_stroke_color(GContext *ctx, GColor c) {}
void graphics_context_set_stroke_width(GContext *ctx, uint8_t w) {}
void graphics_fill_rect(GContext *ctx, GRect r, uint16_t radius, GCornerMask mask) {}
void graphics_draw_line(GContext *ctx, GPoint a, GPoint b) {}
void graphics_fill_circle(GContext *ctx, GPoint p, uint16_t radius) { shot = p; }
void gp_hud(GContext *ctx, GRect b, int score, const char *right, GColor accent) {}
void gp_overlay_gameover(GContext *ctx, GRect b, const char *title,
                         int score, int best, bool record, bool blink) {}

static void clear_field(void) {
  for (int i = 0; i < MAX_AST; ++i) s_ast[i].active = false;
  for (int i = 0; i < MAX_BUL; ++i) s_bul[i].active = false;
  s_score = s_inv = 0;
  s_lives = 3;
  s_svx = s_svy = 0;
}

// A small rock scores 100. Its radius is 6, and the ship adds another 6.
static void check_shot(float x, float y, float rock_x, float rock_y, bool hit) {
  clear_field();
  s_inv = 10;
  s_ast[0] = (Asteroid){.x = rock_x, .y = rock_y, .active = true};
  s_bul[0] = (Bullet){.x = x, .y = y + BSPEED, .vy = -BSPEED, .life = 5, .active = true};
  step();
  CHECK(s_score == (hit ? 100 : 0));
  CHECK(s_bul[0].active == !hit && s_ast[0].active == !hit);
}

// Same upward shot, different approach to the wrapped corner.
static void check_aim(int ship_x, int expected_score) {
  clear_field();
  s_sx = ship_x;
  s_sy = 16;
  s_sangle = 0;
  s_ast[0] = (Asteroid){.x = s_w - 2, .y = s_h - 2, .active = true};
  fire();
  step();
  CHECK(s_score == expected_score && s_lives == 3);
}

static void check_ship(float x, float y, float rock_x, float rock_y, int grace, bool hit) {
  clear_field();
  s_sx = x;
  s_sy = y;
  s_inv = grace;
  s_ast[0] = (Asteroid){.x = rock_x, .y = rock_y, .active = true};
  step();
  CHECK(s_lives == (hit ? 2 : 3));
}

static void check_wave(int x, int y, int value) {
  clear_field();
  s_sx = x;
  s_sy = y;
  roll = value;
  s_wave = 1;
  step();  // No rocks left. Four new ones arrive.
  CHECK(s_wave == 2 && s_ast[3].active && !s_ast[4].active);
  step();
  CHECK(s_lives == 3);
}

static void check_visible(int w, int h) {
  s_w = w;
  s_h = h;
  clear_field();
  // Check all four corners and the midpoint of every side against the
  // physical display and the opaque band painted last by gp_hud.
  for (int i = 0; i < 3; ++i) {
    for (int j = 0; j < 3; ++j) {
      int x = i * (w - 1) / 2, y = j * (h - 1) / 2;
      s_bul[0] = (Bullet){.x = x, .y = y, .active = true};
      shot = GPoint(-1, -1);
      render(NULL, NULL);
      CHECK(shot.y >= GP_HUD_H && shot.y < h);
      CHECK(shot.x >= 0 && shot.x < w);
#ifdef PBL_ROUND
      int dx = 2 * shot.x + 1 - w, dy = 2 * shot.y + 1 - h;
      CHECK(dx * dx + dy * dy < w * w);
#endif
    }
  }
}

static void check_screen(int w, int h) {
  check_visible(w, h);
  check_aim(8, 0);
  check_aim(2, 100);
  check_shot(44, 44, 40, 44, true);
  check_shot(46, 44, 40, 44, false);
  check_shot(2, 44, w - 2, 44, true);
  check_shot(44, h - 2, 44, 2, true);
  check_shot(2, 2, w - 2, h - 2, true);
  check_shot(w - 4, 2, 2, h - 2, false);
  check_ship(2, 44, w - 2, 44, 0, true);
  check_ship(44, h - 2, 44, 2, 0, true);
  check_ship(w - 2, h - 2, 2, 2, 0, true);
  check_ship(2, 44, w - 10, 44, 0, false);
  check_ship(2, 44, w - 2, 44, 2, false);
  check_wave(1, 1, 1);
  check_wave(w - 1, h - 1, 0);
  fprintf(stderr, "Checked visible field, wrapped shots, ship contact and wave starts at %d x %d\n", w, h);
}

int main(void) {
#ifdef PBL_ROUND
  check_screen(180, 180);
  check_screen(260, 260);
#else
  check_screen(144, 168);
  check_screen(200, 228);
#endif
  return failures != 0;
}
