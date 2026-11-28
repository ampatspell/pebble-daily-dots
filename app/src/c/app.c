#include "app.h"
#include "util.h"
#include "window.h"
#include <pebble.h>

struct App {
  UiWindowRef window;
};

static void prv_window_load(Layer *root, void *context) {
  LOG_INFO("App window loaded");
}

static void prv_window_unload(void *context) {
}

AppRef app_init(void) {
  AppRef app = malloc(sizeof(struct App));
  GUARD_NOT_NULL(app, "Failed to allocate App");
  memset(app, 0, sizeof(struct App));
  app->window = ui_window_init(
      (UiWindowHandlers){
          .load = prv_window_load,
          .unload = prv_window_unload,
      },
      app);
  return app;
}

void app_deinit(AppRef app) {
  if (!app) {
    return;
  }
  ui_window_deinit(app->window);
  free(app);
}
