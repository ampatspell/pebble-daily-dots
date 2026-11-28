#pragma once

#include "ui_clock.h"
#include "ui_dots.h"

typedef struct Ui *UiRef;

typedef struct {
  void (*load)(void *context);
  void (*unload)(void *context);
} UiHandlers;

UiRef ui_init(UiHandlers handlers, void *context);
void ui_deinit(UiRef ui);

UiDotsRef ui_get_dots(UiRef ui);
UiClockRef ui_get_clock(UiRef ui);
