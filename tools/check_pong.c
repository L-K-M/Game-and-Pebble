// Exercise the real tick with no rendering or emulator dependencies.
#include <assert.h>
#include "../src/c/games/pong.c"

bool gp_highscore_submit(GameId id, int score) { return false; }
void vibes_short_pulse(void) {}
void vibes_long_pulse(void) {}
void vibes_double_pulse(void) {}

static void court(int score) {
  s_w = 144;
  s_h = 168;
  s_pw = 36;
  s_py = 152;
  s_aiy = 30;
  s_px = s_aix = 72;
  s_lives = 3;
  s_score = score;
  s_dead = false;
  serve(1);
  s_serving = false;
}

int main(void) {
  // Tick 8 reaches y=156.96 after y=147.84, skipping the 148..156 band.
  for (int dir = -1; dir <= 1; dir += 2) {
    court(51);
    s_vx = dir * base_speed() * 0.45f;
    for (int tick = 0; tick < 8; tick++) {
      if (tick == 0 || tick == 2 || tick == 4 || tick == 6) move(dir);
      step();
    }
    assert(s_vy < 0 && s_lives == 3 && s_score == 51);

    // Same serve without moving far enough still costs a life.
    court(51);
    s_vx = dir * base_speed() * 0.45f;
    for (int tick = 0; tick < 10; tick++) step();
    assert(s_lives == 2 && s_serving && s_score == 51);
  }

  // A fast, straight return can't tunnel through a centered CPU paddle.
  court(57);
  s_by = s_py - 4;
  s_vx = 0;
  s_vy = -base_speed();
  for (int tick = 0; tick < 12; tick++) step();
  assert(s_vy > 0 && s_score == 57);

  // The x ranges overlap only before the ball reaches the player's row.
  court(57);
  s_by = s_py - 4 - 1;
  s_bx = s_px + s_pw / 2.0f - 0.5f;
  s_vx = s_vy = base_speed();
  step();
  assert(s_vy > 0);
  return 0;
}
