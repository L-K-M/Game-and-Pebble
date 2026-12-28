#pragma once

// The round screen gets wider below the top edge. Keep all the HUD content
// in that wider strip, including three lives to the right of the score.
#define GP_HUD_H        PBL_IF_ROUND_ELSE(34, 22)
#define GP_HUD_TEXT_Y   PBL_IF_ROUND_ELSE(17, 1)
#define GP_LIVES_Y      PBL_IF_ROUND_ELSE(26, 11)
#define GP_LIVES_WIDTH  42
#define BANNER_H        PBL_IF_ROUND_ELSE(44, 34)
#define BANNER_LANE     PBL_IF_ROUND_ELSE(16, BANNER_H - 9)
#define BANNER_TITLE    PBL_IF_ROUND_ELSE(24, 1)
#define CATCH_LCD_TOP   PBL_IF_ROUND_ELSE(18, 5)
#define CATCH_LANES     4

// The clipped part of a row on either side of a circular display. Rounding
// the visible half-chord down keeps both ends of each row inside the bezel.
static inline int gp_edge_inset(int width, int y) {
#ifdef PBL_ROUND
  int radius = width / 2;
  int dy = radius - y;
  int chord_squared = radius * radius - dy * dy;
  if (chord_squared <= 0) return radius;
  return radius - (int)__builtin_sqrtf((float)chord_squared);
#else
  (void)width;
  (void)y;
  return 0;
#endif
}

static inline int gp_hud_inset(int width) {
  return 6 + gp_edge_inset(width, GP_HUD_TEXT_Y);
}

static inline int gp_lane_width(int width, int catch_y) {
  int inset = gp_edge_inset(width, catch_y + 12);
  return (width - 10 - 2 * inset) / CATCH_LANES;
}

// Keep the physics in screen coordinates. For drawing on a round screen,
// fit the court inside a square of side 0.70 * diameter (below 1/sqrt(2)).
// Leave the top edge below the HUD even on the smaller watch.
static inline int gp_court_x(int width, int x) {
#ifdef PBL_ROUND
  int inset = (width * 15 + 99) / 100;
  return inset + (x * (width - 2 * inset) + width / 2) / width;
#else
  (void)width;
  return x;
#endif
}

static inline int gp_court_y(int height, int y) {
#ifdef PBL_ROUND
  int inset = (height * 15 + 99) / 100;
  int top = inset > GP_HUD_H ? inset : GP_HUD_H;
  int span = height - GP_HUD_H;
  return top + ((y - GP_HUD_H) * (height - inset - top) + span / 2) / span;
#else
  (void)height;
  return y;
#endif
}
