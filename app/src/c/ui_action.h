#pragma once

#include <pebble.h>

// One row in the actions menu. Each ui_action_<name> module owns one and returns it from
// ui_action_<name>_get_action; ui_actions reads it while drawing and on select.
typedef struct {
  const char *title; // row title, must outlive the action
  GBitmap *icon;     // row icon, owned by the module; NULL for no icon. ui_actions recolours it in place
  // Whether the row is shown; checked every time the menu lays out its rows. NULL means always visible.
  bool (*is_visible)(void *context);
  // Called when the row is selected with the select button. May be NULL.
  void (*on_select)(void *context);
  void *context; // passed to both callbacks
} UiAction;
