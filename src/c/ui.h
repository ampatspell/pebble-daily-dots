#pragma once

#include "ui_clock.h"
#include "ui_dots.h"

typedef struct Ui *UiRef;

typedef struct {
  // Called during ui_init (the window loads synchronously), before ui_init has returned `ui`.
  void (*load)(UiRef ui, void *context);
  void (*unload)(void *context);
} UiHandlers;

UiRef ui_init(UiHandlers handlers, void *context);
void ui_deinit(UiRef ui);

UiDotsRef ui_get_dots(UiRef ui);
UiClockRef ui_get_clock(UiRef ui);
