#include "app.h"
#include "interval.h"
#include "ui.h"
#include "util.h"
#include <pebble.h>

struct App {
  Ui *ui;
  Interval *interval;
};

static void prv_interval_tick(void *context) {
  App *app = context;
  UiDots *dots = ui_get_dots(app->ui);
  ui_dots_set_count(dots, ui_dots_get_count(dots) + 1);
}

static void prv_ui_load(void *context) {
  App *app = context;
  app->interval = interval_init(prv_interval_tick, app);
}

static void prv_ui_unload(void *context) {
  App *app = context;
  interval_deinit(app->interval);
  app->interval = NULL;
}

App *app_init(void) {
  App *app = malloc(sizeof(App));
  GUARD_NOT_NULL(app, "Failed to allocate App");
  memset(app, 0, sizeof(App));
  app->ui = ui_init(
      (UiHandlers){
          .load = prv_ui_load,
          .unload = prv_ui_unload,
      },
      app);
  return app;
}

void app_deinit(App *app) {
  if (!app) {
    return;
  }
  ui_deinit(app->ui);
  free(app);
}
