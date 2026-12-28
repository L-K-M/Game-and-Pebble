#pragma once
#include "gp.h"

// Transform both endpoints so adjacent objects share a pixel boundary.
static inline GRect gp_court_rect(GSize size, GRect rect) {
  int x = gp_court_x(size.w, rect.origin.x);
  int y = gp_court_y(size.h, rect.origin.y);
  int right = gp_court_x(size.w, rect.origin.x + rect.size.w);
  int bottom = gp_court_y(size.h, rect.origin.y + rect.size.h);
  return GRect(x, y, right - x, bottom - y);
}

static inline void gp_court_walls(GContext *ctx, GSize size) {
#ifdef PBL_ROUND
  // The bezel no longer marks where the ball changes direction.
  int left = gp_court_x(size.w, 0), right = gp_court_x(size.w, size.w);
  int top = gp_court_y(size.h, GP_HUD_H);
  int height = gp_court_y(size.h, size.h) - top;
  graphics_context_set_fill_color(ctx, GColorDarkGray);
  graphics_fill_rect(ctx, GRect(left, top, 1, height), 0, GCornerNone);
  graphics_fill_rect(ctx, GRect(right - 1, top, 1, height), 0, GCornerNone);
#else
  (void)ctx;
  (void)size;
#endif
}
