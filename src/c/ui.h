#pragma once

#include "ui_dots.h"

typedef struct Ui Ui;

typedef struct {
  void (*load)(void *context);
  void (*unload)(void *context);
} UiHandlers;

Ui *ui_init(UiHandlers handlers, void *context);
void ui_deinit(Ui *ui);

UiDots *ui_get_dots(Ui *ui);
