#pragma once

#include <pebble.h>

typedef struct UiWindow UiWindow;

typedef struct {
  void (*load)(Layer *root, void *context);
  void (*unload)(void *context);
} UiWindowHandlers;

UiWindow *ui_window_init(UiWindowHandlers handlers, void *context);
void ui_window_deinit(UiWindow *ui_window);
