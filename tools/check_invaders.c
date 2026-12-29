// Exercise the actual tick and high-score logic without a watch or emulator.
#include <assert.h>
#include "../src/c/gp_common.c"
#include "../src/c/games/invaders.c"

static int saved, writes, pulses;
bool persist_exists(uint32_t key) { return key == HISCORE_KEY_BASE + GAME_INVADERS; }
int32_t persist_read_int(uint32_t key) { assert(persist_exists(key)); return saved; }
status_t persist_write_int(uint32_t key, int32_t value) {
  assert(persist_exists(key));
  saved = value;
  writes++;
  return S_SUCCESS;
}
void vibes_long_pulse(void) { pulses++; }
void vibes_double_pulse(void) {}

static void setup(int lives) {
  saved = 100;
  pulses = writes = 0;
  s_w = 144; s_h = 168;
  s_ax = 21; s_ay = 15; s_alien_w = 15;
  s_cannon_x = 72; s_cannon_y = 154; s_scell = 6;
  s_score = 250; s_wave = 1; s_lives = lives; s_inv = s_killed = 0;
  s_dead = s_record = s_bul = false;
  build_aliens();
  for (int i = 0; i < NBOMB; ++i) {
    s_bomb[i].active = i < 2;
    s_bomb[i].x = s_cannon_x;
    s_bomb[i].y = s_cannon_y - 8;
  }
}

static void approach_line(int cannon_x) {
  setup(1);
  for (int i = 0; i < NBOMB; ++i) s_bomb[i].active = false;
  // One alien left in the bottom row, at x=62..77, y=133..143.
  for (int c = 0; c < ACOLS; ++c) s_alien[AROWS - 1][c] = c == 2;
  s_killed = ACOLS - 1;
  s_fx += 12;
  s_fy += 60;
  s_march_acc = march_interval() - TICK_MS;
  s_bul = true; s_bx = s_cannon_x = cannon_x; s_by = s_cannon_y - 6;
  step();  // Bullet at y=141, then the formation descends.
  assert(!s_dead && s_fy == 98);
  // March left twice, then descend again at the opposite edge.
  march(); march(); march();
  assert(s_fy == 108);
}

int main(void) {
  setup(1);
  step();
  assert(s_dead && s_lives == 0 && s_record);
  assert(saved == 250 && writes == 1 && pulses == 1);

  setup(1);
  s_bomb[1].active = false;
  // A march due on this very tick would also end the game.
  s_fy += 70;  // Bottom edge at 153, one pixel above the cannon.
  s_fx += 12;  // The next march must descend.
  s_march_acc = march_interval() - TICK_MS;
  step();
  assert(s_dead && s_record && pulses == 1 && s_frame == 0);

  setup(2);
  step();
  assert(!s_dead && s_lives == 1 && s_inv > 0);
  assert(saved == 100 && writes == 0 && pulses == 1);

  approach_line(93);  // Miss. The last alien crosses the line.
  assert(s_dead && s_record && writes == 1 && pulses == 1);

  approach_line(72);  // Hit. The lowest surviving row ends at 148.
  assert(!s_alien[AROWS - 1][2] && s_score == 260);
  assert(!s_dead && writes == 0 && pulses == 0);
  march(); march(); march();
  assert(s_dead && s_record && saved == 260 && writes == 1 && pulses == 1);

  // Two empty rows. A lone survivor at the left must still count even
  // though the other columns only have aliens in the top row.
  setup(1);
  for (int c = 0; c < ACOLS; ++c) {
    s_alien[1][c] = c == 0;
    s_alien[2][c] = s_alien[3][c] = false;
  }
  s_fy = s_cannon_y - s_ay - 11;
  march();
  assert(!s_dead);
  s_fy++;
  march();
  assert(s_dead && writes == 1 && pulses == 1);
  return 0;
}
