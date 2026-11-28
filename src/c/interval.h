#pragma once

#include <pebble.h>

typedef struct Interval Interval;
typedef struct Interval *IntervalRef;

typedef void (*IntervalHandler)(void *context);

IntervalRef interval_init(IntervalHandler handler, void *context);
void interval_deinit(IntervalRef interval);
