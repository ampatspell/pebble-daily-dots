#include "interval.h"
#include "util.h"
#include <pebble.h>

#define INTERVAL_MS 1000

struct Interval {
  AppTimer *timer;
  IntervalHandler handler;
  void *context;
};

static void prv_timer_callback(void *data) {
  Interval *interval = data;
  // Reschedule before calling the handler so the handler may safely call interval_deinit().
  interval->timer = app_timer_register(INTERVAL_MS, prv_timer_callback, interval);
  if (interval->handler) {
    interval->handler(interval->context);
  }
}

Interval *interval_init(IntervalHandler handler, void *context) {
  Interval *interval = malloc(sizeof(Interval));
  GUARD_NOT_NULL(interval, "Failed to allocate Interval");
  memset(interval, 0, sizeof(Interval));
  interval->handler = handler;
  interval->context = context;
  interval->timer = app_timer_register(INTERVAL_MS, prv_timer_callback, interval);
  return interval;
}

void interval_deinit(Interval *interval) {
  if (!interval) {
    return;
  }
  if (interval->timer) {
    app_timer_cancel(interval->timer);
  }
  free(interval);
}
