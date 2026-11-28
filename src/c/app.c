#include "app.h"
#include "interval.h"
#include "ui.h"
#include "util.h"
#include <pebble.h>

struct App {
  UiRef ui;
  IntervalRef interval;
};

static void prv_interval_tick(void *context) {
  AppRef app = context;
  UiDotsRef dots = ui_get_dots(app->ui);
  ui_dots_set_count(dots, ui_dots_get_count(dots) + 1);
}

// tick_timer_service has no context pointer, so the app that owns the subscription is kept here.
static AppRef s_tick_app;

static void prv_minute_tick(struct tm *tick_time, TimeUnits units_changed) {
  if (s_tick_app) {
    ui_clock_set_time(ui_get_clock(s_tick_app->ui), tick_time);
  }
}

static void prv_ui_load(void *context) {
  AppRef app = context;
  time_t now = time(NULL);
  ui_clock_set_time(ui_get_clock(app->ui), localtime(&now));
  s_tick_app = app;
  tick_timer_service_subscribe(MINUTE_UNIT, prv_minute_tick);
  app->interval = interval_init(prv_interval_tick, app);
}

static void prv_ui_unload(void *context) {
  AppRef app = context;
  tick_timer_service_unsubscribe();
  s_tick_app = NULL;
  interval_deinit(app->interval);
  app->interval = NULL;
}

AppRef app_init(void) {
  AppRef app = malloc(sizeof(struct App));
  GUARD_NOT_NULL(app, "Failed to allocate App");
  memset(app, 0, sizeof(struct App));
  app->ui = ui_init(
      (UiHandlers){
          .load = prv_ui_load,
          .unload = prv_ui_unload,
      },
      app);
  return app;
}

void app_deinit(AppRef app) {
  if (!app) {
    return;
  }
  ui_deinit(app->ui);
  free(app);
}
