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

// Number of palette entries if bitmap is palettized (1, 2 or 4 bit), otherwise 0. 0 for NULL.
uint8_t bitmap_palette_size(const GBitmap *bitmap);

// Loads a bitmap resource meant for bitmap_recolor (e.g. an icon from tools/svg2png). Logs an error and
// returns NULL if it can't be loaded; logs an error but still returns it if it isn't palettized.
GBitmap *bitmap_create_recolorable(uint32_t resource_id);

// Sets the RGB of every palette entry to color and keeps each entry's alpha, so an anti-aliased
// single-colour icon (e.g. from tools/svg2png) is redrawn in color. Changes the bitmap in place, so
// it affects every later draw. Does nothing for NULL or non-palettized bitmaps.
void bitmap_recolor(GBitmap *bitmap, GColor color);
