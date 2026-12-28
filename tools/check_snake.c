// Force every random draw to hit the same occupied square on the old board.
#include <assert.h>
#include "../src/c/gp.h"
#define rand() 0
#include "../src/c/games/snake.c"

static int saved, submissions;
bool gp_highscore_submit(GameId id, int score) {
  assert(id == GAME_SNAKE);
  submissions++;
  saved = score;
  return true;
}
void vibes_short_pulse(void) {}

static void almost_full(void) {
  // A winding path ending at (1, 2), with the next apple at (2, 2).
  // The body wraps across the end of the ring buffer.
  const GPoint path[] = {
    GPoint(0, 0), GPoint(1, 0), GPoint(2, 0), GPoint(3, 0),
    GPoint(3, 1), GPoint(2, 1), GPoint(1, 1), GPoint(0, 1),
    GPoint(0, 2), GPoint(1, 2)
  };
  s_cols = 4; s_rows = 3;
  s_len = 10; s_head = 1;
  for (int i = 0; i < s_len; i++) {
    s_body[(s_head + MAX_CELLS + 1 - s_len + i) % MAX_CELLS] = path[i];
  }
  s_food = GPoint(2, 2);
  s_score = s_len - START_LEN;
  s_ndx = 1; s_ndy = 0;
  s_record = false;
  submissions = 0;
}

static int win(void) {
  almost_full();
  step();
  assert(s_score == 7 && submissions == 0);
  assert(s_food.x == 3 && s_food.y == 2);
  step();
  assert(s_len == 12 && s_score == 8);
  assert(s_record && submissions == 1 && saved == 8);

  return 0;
}

static int collision(void) {
  // From the same position, steering into the body still ends the game.
  almost_full();
  step();
  turn_left(NULL, NULL);
  step();
  assert(s_len == 11 && submissions == 1 && saved == 7);
  return 0;
}

int main(int argc, char **argv) {
  return argc == 1 ? win() : collision();
}
