// Exercise the watch's movement and physics without an emulator.
#include <assert.h>
#include "../src/c/games/breakout.c"

bool gp_highscore_submit(GameId id, int score) { return false; }
void vibes_short_pulse(void) {}
void vibes_double_pulse(void) {}

static void check_serve(int width, int dir, bool wait_for_tick) {
  s_fx = 0;
  s_fw = width;
  s_fy = GP_HUD_H;
  s_fh = 168 - s_fy;
  s_paddle_w = width / 5;
  s_paddle_y = 156;
  s_paddle_x = width / 2.0f;
  s_level = 1;
  s_bw = width / COLS;
  s_bh = 11;
  s_btop = s_fy + 8;
  launch_ball();
  // Fix the launch direction so the two input schedules are identical.
  s_vx = ball_speed() * 0.5f;
  float vx = s_vx;
  move_paddle(dir);
  if (wait_for_tick) step();
  s_launched = true;  // SELECT while waiting to serve
  step();
  assert(s_bx == s_paddle_x + vx);

  // Once launched, moving the paddle must not drag the ball along.
  float x = s_bx;
  move_paddle(-dir);
  assert(s_bx == x);
}

int main(void) {
  const int widths[] = {144, 180, 200, 260};
  for (int i = 0; i < 4; ++i) {
    for (int dir = -1; dir <= 1; dir += 2) {
      check_serve(widths[i], dir, true);
      check_serve(widths[i], dir, false);

      launch_ball();
      for (int n = 0; n < widths[i]; ++n) move_paddle(dir);
      float half = s_paddle_w / 2.0f;
      assert(s_bx == (dir < 0 ? half : widths[i] - half));
    }
  }
  // A level 27 descent passes the entire eight-pixel contact band.
  s_level = 27;
  s_paddle_x = s_fw / 2.0f;
  s_bx = s_paddle_x;
  s_by = s_paddle_y - BALL_R - 0.5f;
  s_launched = true;
  s_vx = 0;
  s_vy = ball_speed();
  step();
  assert(s_vy < 0 && s_by == s_paddle_y - BALL_R);

  // A ball already behind the paddle cannot be rescued.
  s_by = s_paddle_y + 6;
  s_vy = 1;
  step();
  assert(s_vy > 0);
  return 0;
}
