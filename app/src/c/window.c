#include "window.h"
#include "util.h"
#include <pebble.h>

struct UiWindow {
  Window *window;
  UiWindowHandlers handlers;
  void *context;
};

static void prv_window_load(Window *window) {
  UiWindowRef ui_window = window_get_user_data(window);
  if (ui_window->handlers.load) {
    ui_window->handlers.load(window_get_root_layer(window), ui_window->context);
  }
}

static void prv_window_unload(Window *window) {
  UiWindowRef ui_window = window_get_user_data(window);
  if (ui_window->handlers.unload) {
    ui_window->handlers.unload(ui_window->context);
  }
}

UiWindowRef ui_window_init(UiWindowHandlers handlers, void *context) {
  UiWindowRef ui_window = malloc(sizeof(struct UiWindow));
  GUARD_NOT_NULL(ui_window, "Failed to allocate UiWindow");
  memset(ui_window, 0, sizeof(struct UiWindow));
  ui_window->handlers = handlers;
  ui_window->context = context;

  ui_window->window = window_create();
  window_set_user_data(ui_window->window, ui_window);
  window_set_window_handlers(ui_window->window, (WindowHandlers){
                                                    .load = prv_window_load,
                                                    .unload = prv_window_unload,
                                                });
  window_stack_push(ui_window->window, true);

  return ui_window;
}

void ui_window_deinit(UiWindowRef ui_window) {
  if (!ui_window) {
    return;
  }
  window_destroy(ui_window->window);
  free(ui_window);
}
