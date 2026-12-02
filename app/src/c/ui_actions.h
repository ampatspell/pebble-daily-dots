#pragma once

#include <pebble.h>

typedef struct UiActions *UiActionsRef;

typedef struct {
  Layer *parent; // layer the menu is added to, must be in a window; the menu fills its bounds and takes over the
                 // window's up/select/down buttons
} UiActionsOptions;

// A MenuLayer listing the app's visible actions (Sunrise and Sunset, each a ui_action_confirm). Select calls the row's
// on_select. Create it in the window's load handler and destroy it in unload.
UiActionsRef ui_actions_init(UiActionsOptions options);
void ui_actions_deinit(UiActionsRef ui_actions);
