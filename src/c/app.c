#include "app.h"
#include "interval.h"
#include "messages.h"
#include "ticker.h"
#include "ui.h"
#include "util.h"
#include <pebble.h>

struct App {
  UiRef ui;
  IntervalRef interval;
  TickerRef ticker;
  MessagesRef messages;
  time_t start; // from phone, Unix seconds; 0 until first message
};

static void prv_state(time_t start, void *context) {
  AppRef app = context;
  app->start = start;
}

static void prv_interval_tick(void *context) {
  AppRef app = context;
  UiDotsRef dots = ui_get_dots(app->ui);
  ui_dots_set_count(dots, ui_dots_get_count(dots) + 1);
}

static void prv_minute_tick(struct tm *time, void *context) {
  AppRef app = context;
  ui_clock_set_time(ui_get_clock(app->ui), time);
}

static void prv_ui_load(void *context) {
  AppRef app = context;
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
  app->ui = ui_init(
      (UiHandlers){
          .load = prv_ui_load,
          .unload = prv_ui_unload,
      },
      app);

  app->messages = messages_init(
      (MessagesHandlers){
          .state = prv_state,
      },
      app);
  messages_request_state(app->messages);
  return app;
}

void app_deinit(AppRef app) {
  if (!app) {
    return;
  }
  messages_deinit(app->messages);
  ui_deinit(app->ui);
  free(app);
}
