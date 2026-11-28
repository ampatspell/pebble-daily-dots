#pragma once

#include <pebble.h>

typedef struct UiClock *UiClockRef;

typedef struct {
  Layer *parent;     // layer the clock is added to; the time is centered in its bounds
  uint8_t size;      // edge length of one font cell in px, must be > 0
  uint8_t gap;       // space between font cells in px
  GColor foreground; // lit font cells; unlit cells are not drawn (transparent)
} UiClockOptions;

UiClockRef ui_clock_init(UiClockOptions options);
void ui_clock_deinit(UiClockRef ui_clock);

// Shows tm's hour and minute, using the user's 12h / 24h preference.
void ui_clock_set_time(UiClockRef ui_clock, const struct tm *time);
