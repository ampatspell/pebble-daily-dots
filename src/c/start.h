#pragma once

#include <pebble.h>

typedef struct Start *StartRef;

typedef void (*StartHandler)(time_t start, void *context);

// Holds the start time (Unix seconds) sent by the phone. The value is persisted, so start_init
// restores the last known value; 0 means none has been received yet. The handler is called from
// start_set when the value changes.
StartRef start_init(StartHandler handler, void *context);
void start_deinit(StartRef start);

time_t start_get(StartRef start);
void start_set(StartRef start, time_t value);
