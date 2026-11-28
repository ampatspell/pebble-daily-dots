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
  IntervalRef interval = data;
  // Reschedule before calling the handler so the handler may safely call interval_deinit().
  interval->timer = app_timer_register(INTERVAL_MS, prv_timer_callback, interval);
  if (interval->handler) {
    interval->handler(interval->context);
  }
}

IntervalRef interval_init(IntervalHandler handler, void *context) {
  IntervalRef interval = malloc(sizeof(struct Interval));
  GUARD_NOT_NULL(interval, "Failed to allocate Interval");
  memset(interval, 0, sizeof(struct Interval));
  interval->handler = handler;
  interval->context = context;
  interval->timer = app_timer_register(INTERVAL_MS, prv_timer_callback, interval);
  return interval;
}

void interval_deinit(IntervalRef interval) {
  if (!interval) {
    return;
  }
  if (interval->timer) {
    app_timer_cancel(interval->timer);
  }
  free(interval);
}
