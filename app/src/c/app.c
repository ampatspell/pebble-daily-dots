#include "app.h"
#include "ui_actions.h"
#include "util.h"
#include "window.h"
#include <pebble.h>

struct App {
  UiWindowRef window;
  UiActionsRef actions;
};

static void prv_window_load(Layer *root, void *context) {
  AppRef app = context;
  app->actions = ui_actions_init((UiActionsOptions){
      .parent = root,
  });
  LOG_INFO("App window loaded");
}

static void prv_window_unload(void *context) {
  AppRef app = context;
  ui_actions_deinit(app->actions);
  app->actions = NULL;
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
