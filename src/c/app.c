#include "app.h"
#include "interval.h"
#include "messages.h"
#include "start.h"
#include "ticker.h"
#include "ui.h"
#include "util.h"
#include <pebble.h>

struct App {
  UiRef ui;
  IntervalRef interval;
  TickerRef ticker;
  MessagesRef messages;
  StartRef start;
};

static void prv_update_dots(AppRef app, UiRef ui) {
  UiDotsRef dots = ui_get_dots(ui);
  ui_dots_set_start(dots, start_get(app->start));
  ui_dots_set_time(dots, time(NULL));
}

static void prv_start_changed(time_t start, void *context) {
  AppRef app = context;
  LOG_INFO("start changed = %ld", (long)start);
  prv_update_dots(app, app->ui);
}

static void prv_message_start(time_t start, void *context) {
  AppRef app = context;
  start_set(app->start, start);
}

static void prv_interval_tick(void *context) {
  AppRef app = context;
  UiDotsRef dots = ui_get_dots(app->ui);
  if (ui_dots_get_start(dots)) {
    ui_dots_set_time(dots, time(NULL));
  } else {
    // No start yet: keep the placeholder animation.
    ui_dots_set_count(dots, ui_dots_get_count(dots) + 1);
  }
}

static void prv_minute_tick(struct tm *time, void *context) {
  AppRef app = context;
  ui_clock_set_time(ui_get_clock(app->ui), time);
}

static void prv_ui_load(UiRef ui, void *context) {
  AppRef app = context;
  prv_update_dots(app, ui);
  app->ticker = ticker_init(MINUTE_UNIT, prv_minute_tick, app);
  app->interval = interval_init(prv_interval_tick, app);
}

static void prv_ui_unload(void *context) {
  AppRef app = context;
  ticker_deinit(app->ticker);
  app->ticker = NULL;
  interval_deinit(app->interval);
  app->interval = NULL;
}

AppRef app_init(void) {
  AppRef app = malloc(sizeof(struct App));
  GUARD_NOT_NULL(app, "Failed to allocate App");
  memset(app, 0, sizeof(struct App));
  // Before ui_init: the window loads synchronously there and reads the start time.
  app->start = start_init(prv_start_changed, app);
  app->ui = ui_init(
      (UiHandlers){
          .load = prv_ui_load,
          .unload = prv_ui_unload,
      },
      app);

  app->messages = messages_init(
      (MessagesHandlers){
          .start = prv_message_start,
      },
      app);
  messages_request_start(app->messages);
  return app;
}

void app_deinit(AppRef app) {
  if (!app) {
    return;
  }
  messages_deinit(app->messages);
  start_deinit(app->start);
  ui_deinit(app->ui);
  free(app);
}
