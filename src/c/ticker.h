#pragma once

#include <pebble.h>

typedef struct Ticker *TickerRef;

typedef void (*TickerHandler)(struct tm *time, void *context);

// Wraps tick_timer_service. The handler is called once immediately with the current time, then on
// every change of `units`. Only one ticker can be active at a time (tick_timer_service allows a
// single subscription); ticker_init returns NULL if one already exists.
TickerRef ticker_init(TimeUnits units, TickerHandler handler, void *context);
void ticker_deinit(TickerRef ticker);
