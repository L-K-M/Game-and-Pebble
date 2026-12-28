#pragma once

// Depth is positive past the paddle face. Keep the original eight-pixel
// catch window. For a fast crossing, also test x at the face itself: testing
// the full horizontal span would award hits for balls that passed wide.
static inline bool gp_paddle_hit(float from_x, float *x, float depth, float speed,
                                 float paddle_x, float reach) {
  if (speed <= 0 || depth < 0) return false;
  float left = paddle_x - reach, right = paddle_x + reach;
  if (depth <= 8 && *x >= left && *x <= right) return true;
  if (depth >= speed) return false;
  float contact = *x + (from_x - *x) * (depth / speed);
  if (contact < left || contact > right) return false;
  *x = contact;
  return true;
}
