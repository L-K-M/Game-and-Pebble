// Replay two flights that differ by a single tap at the first pipe.
#include <stdio.h>
#include "../src/c/gp.h"

#define rand() 39  // gap centre 76 on a 144 x 168 display
#include "../src/c/games/flappy.c"
#undef rand
#undef fprintf

static int submitted, pulses;

Layer *window_get_root_layer(const Window *window) { return NULL; }
GRect layer_get_bounds(const Layer *layer) { return GRect(0, 0, 144, 168); }
int gp_highscore_get(GameId id) { return 0; }
bool gp_highscore_submit(GameId id, int score) {
  submitted = score;
  return true;
}
void vibes_long_pulse(void) {}
void vibes_short_pulse(void) { ++pulses; }

static bool fly(bool correct) {
  submitted = -1;
  pulses = 0;
  reset_game();
  for (int tick = 1; tick <= 82; ++tick) {
    if (tick == 1 || tick == 17 || tick == 47 || tick == 55 || (correct && tick == 76)) {
      s_started = true;
      s_vy = -5.0f;
    }
    step();

    // Tick 76 leaves five pixels of overlap. Only the extra flap keeps
    // the bird in the gap until its rear clears the pipe on tick 79.
    int expected = correct && tick >= 79 ? 1 : 0;
    bool crash = !correct && tick == 76;
    if (s_dead != crash || s_score != expected || pulses != expected ||
        submitted != (crash ? 0 : -1)) {
      fprintf(stderr, "tap=%d tick=%d dead=%d score=%d pulses=%d saved=%d\n",
              correct, tick, s_dead, s_score, pulses, submitted);
      return false;
    }
    if (crash) break;
  }
  return true;
}

int main(void) {
  bool crash = fly(false);
  bool clear = fly(true);
  if (!crash || !clear) return 1;
  puts("Trailing collision saved zero. Clean passage scored and vibrated once.");
  return 0;
}
