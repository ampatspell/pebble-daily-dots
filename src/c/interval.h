#pragma once

#include <pebble.h>

typedef struct Interval Interval;

typedef void (*IntervalHandler)(void *context);

Interval *interval_init(IntervalHandler handler, void *context);
void interval_deinit(Interval *interval);
