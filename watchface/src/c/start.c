#include "start.h"
#include "util.h"
#include <pebble.h>

#define PERSIST_KEY_START 1

struct Start {
  time_t value;
  StartHandler handler;
  void *context;
};

StartRef start_init(StartHandler handler, void *context) {
  StartRef start = malloc(sizeof(struct Start));
  GUARD_NOT_NULL(start, "Failed to allocate Start");
  memset(start, 0, sizeof(struct Start));
  start->handler = handler;
  start->context = context;
  if (persist_exists(PERSIST_KEY_START)) {
    start->value = (time_t)persist_read_int(PERSIST_KEY_START);
  }
  LOG_INFO("start restored = %ld", (long)start->value);
  return start;
}

void start_deinit(StartRef start) {
  if (!start) {
    return;
  }
  free(start);
}

time_t start_get(StartRef start) {
  if (!start) {
    return 0;
  }
  return start->value;
}

void start_set(StartRef start, time_t value) {
  if (!start || start->value == value) {
    return;
  }
  start->value = value;
  status_t result = persist_write_int(PERSIST_KEY_START, (int32_t)value);
  if (result < 0) {
    LOG_ERROR("start persist failed: %d", (int)result);
  }
  if (start->handler) {
    start->handler(value, start->context);
  }
}
