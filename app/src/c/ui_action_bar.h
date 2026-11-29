#pragma once

#include <pebble.h>

typedef struct UiActionBar *UiActionBarRef;

typedef struct {
  const char *name; // shown as "Is it <name>?", must outlive the action bar
  GBitmap *icon;    // shown above the question, owned by the caller; NULL for no icon. Recoloured black in place
} UiActionBarOptions;

typedef struct {
  void (*confirm)(void *context); // up (check)
  void (*cancel)(void *context);  // down (cross) or back
} UiActionBarHandlers;

// A confirmation window: the icon and "Is it <name>?" next to an ActionBarLayer with a check (up) and a
// cross (down). The window is created at init but only pushed by ui_action_bar_show. It is popped before
// either handler is called, so a handler may show it again or deinit it.
UiActionBarRef ui_action_bar_init(UiActionBarOptions options, UiActionBarHandlers handlers, void *context);
void ui_action_bar_deinit(UiActionBarRef action_bar);

// Pushes the confirmation window. Does nothing if it is already on the window stack.
void ui_action_bar_show(UiActionBarRef action_bar);
