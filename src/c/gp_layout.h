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

// Cell size in the simulation stays fixed. Only the drawing grid shrinks.
typedef struct { int x, y, cell; } GPGrid;

static inline GPGrid gp_grid(int w, int h, int cols, int rows, int cell, int border) {
#ifdef PBL_ROUND
  // The grid is centered or pushed down to clear the HUD. The bottom
  // corners are therefore at least as far from the center as the top.
  for (; cell > 1; cell--) {
    int x = (w - cols * cell) / 2;
    int y = (h - rows * cell) / 2;
    if (y < GP_HUD_H + border) y = GP_HUD_H + border;
    if (x - border >= gp_edge_inset(w, y + rows * cell + border))
      return (GPGrid){x, y, cell};
  }
#else
  (void)border;
#endif
  return (GPGrid){(w - cols * cell) / 2, GP_HUD_H + (h - GP_HUD_H - rows * cell) / 2, cell};
}

static inline int gp_hud_inset(int width) {
  return 6 + gp_edge_inset(width, GP_HUD_TEXT_Y);
}

static inline int gp_lane_width(int width, int catch_y) {
  int inset = gp_edge_inset(width, catch_y + 12);
  return (width - 10 - 2 * inset) / CATCH_LANES;
}
