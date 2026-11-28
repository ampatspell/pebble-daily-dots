#pragma once

#include <pebble.h>

typedef struct UiDots UiDots;

UiDots *ui_dots_init(Layer *parent);
void ui_dots_deinit(UiDots *ui_dots);

uint16_t ui_dots_get_count(UiDots *ui_dots);
void ui_dots_set_count(UiDots *ui_dots, uint16_t count);
