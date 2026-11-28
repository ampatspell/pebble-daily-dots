#pragma once

#include <pebble.h>

typedef struct UiDots UiDots;
typedef struct UiDots *UiDotsRef;

UiDotsRef ui_dots_init(Layer *parent);
void ui_dots_deinit(UiDotsRef ui_dots);

uint16_t ui_dots_get_count(UiDotsRef ui_dots);
void ui_dots_set_count(UiDotsRef ui_dots, uint16_t count);
