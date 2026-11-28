#pragma once

#include <pebble.h>

typedef struct UiWindow UiWindow;
typedef struct UiWindow *UiWindowRef;

typedef struct {
  void (*load)(Layer *root, void *context);
  void (*unload)(void *context);
} UiWindowHandlers;

UiWindowRef ui_window_init(UiWindowHandlers handlers, void *context);
void ui_window_deinit(UiWindowRef ui_window);
