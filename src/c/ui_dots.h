#pragma once

#include <pebble.h>

typedef struct UiDots *UiDotsRef;

typedef struct {
  Layer *parent;     // layer the dots are added to; dots fill its bounds minus padding
  uint8_t padding;   // inset in px from each edge of the parent bounds
  uint8_t size;      // dot edge length in px, must be > 0
  uint8_t gap;       // space between dots in px
  GColor highlight;  // dots with index < count
  GColor faded;      // dots with index >= count
  GColor background; // must match the window background; used for gaps inside a dot line
  uint32_t duration; // seconds that all dots together represent when a start time is set
} UiDotsOptions;

UiDotsRef ui_dots_init(UiDotsOptions options);
void ui_dots_deinit(UiDotsRef ui_dots);

uint16_t ui_dots_get_count(UiDotsRef ui_dots);
void ui_dots_set_count(UiDotsRef ui_dots, uint16_t count);

// Total number of dots that fit in the layer.
uint16_t ui_dots_get_total(UiDotsRef ui_dots);

// Start time (Unix seconds), 0 for none. While set, ui_dots_set_time derives count from the time
// elapsed since start: total * elapsed / duration, clamped to [0, total].
void ui_dots_set_start(UiDotsRef ui_dots, time_t start);
time_t ui_dots_get_start(UiDotsRef ui_dots);
void ui_dots_set_time(UiDotsRef ui_dots, time_t now);
