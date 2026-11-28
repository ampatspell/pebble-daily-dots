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
} UiDotsOptions;

UiDotsRef ui_dots_init(UiDotsOptions options);
void ui_dots_deinit(UiDotsRef ui_dots);

uint16_t ui_dots_get_count(UiDotsRef ui_dots);
void ui_dots_set_count(UiDotsRef ui_dots, uint16_t count);
