#pragma once

#include <pebble.h>

#define LOG_ERROR(fmt, ...) APP_LOG(APP_LOG_LEVEL_ERROR, fmt, ##__VA_ARGS__)
#define LOG_INFO(fmt, ...) APP_LOG(APP_LOG_LEVEL_INFO, fmt, ##__VA_ARGS__)

#define GUARD_NOT_NULL(ptr, fmt, ...)                                                                                  \
  do {                                                                                                                 \
    if (!(ptr)) {                                                                                                      \
      LOG_ERROR(fmt, ##__VA_ARGS__);                                                                                   \
      return NULL;                                                                                                     \
    }                                                                                                                  \
  } while (0)

#ifndef MIN
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#endif

#ifndef MAX
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#endif

#ifndef CLAMP
#define CLAMP(v, lo, hi) MIN(MAX(v, lo), hi)
#endif
