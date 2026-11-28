#include "ticker.h"
#include "util.h"
#include <pebble.h>

struct Ticker {
  TickerHandler handler;
  void *context;
};

// tick_timer_service has no context pointer, so the active ticker is kept here.
static TickerRef s_ticker;

static void prv_tick(struct tm *tick_time, TimeUnits units_changed) {
  if (s_ticker && s_ticker->handler) {
    s_ticker->handler(tick_time, s_ticker->context);
  }
}

TickerRef ticker_init(TimeUnits units, TickerHandler handler, void *context) {
  if (s_ticker) {
    LOG_ERROR("Ticker already active");
    return NULL;
  }

  TickerRef ticker = malloc(sizeof(struct Ticker));
  GUARD_NOT_NULL(ticker, "Failed to allocate Ticker");
  memset(ticker, 0, sizeof(struct Ticker));
  ticker->handler = handler;
  ticker->context = context;
  s_ticker = ticker;

  time_t now = time(NULL);
  prv_tick(localtime(&now), units);
  tick_timer_service_subscribe(units, prv_tick);
  return ticker;
}

void ticker_deinit(TickerRef ticker) {
  if (!ticker) {
    return;
  }
  if (s_ticker == ticker) {
    tick_timer_service_unsubscribe();
    s_ticker = NULL;
  }
  free(ticker);
}
