#include "ui_dots.h"
#include "util.h"
#include <pebble.h>

struct UiDots {
  Layer *layer;
  UiDotsOptions options;
  uint16_t count;
  uint16_t total;
  time_t start;
  time_t now;
  // Pre-rendered pixel lines (8-bit framebuffer) for a full row of highlighted / faded dots.
  // A dot line on screen is always a prefix of row_highlight followed by a suffix of row_faded.
  int16_t width;
  uint8_t *row_highlight;
  uint8_t *row_faded;
};

static int16_t prv_pitch(const UiDotsOptions *options) {
  return options->size + options->gap;
}

static void prv_fill_row(uint8_t *row, int16_t width, const UiDotsOptions *options, GColor color) {
  int16_t pitch = prv_pitch(options);
  for (int16_t x = 0; x < width; x++) {
    row[x] = (x % pitch < options->size) ? color.argb : options->background.argb;
  }
}

static bool prv_build_rows(UiDotsRef ui_dots, int16_t width) {
  ui_dots->width = width;
  ui_dots->row_highlight = malloc(width);
  ui_dots->row_faded = malloc(width);
  if (!ui_dots->row_highlight || !ui_dots->row_faded) {
    return false;
  }
  prv_fill_row(ui_dots->row_highlight, width, &ui_dots->options, ui_dots->options.highlight);
  prv_fill_row(ui_dots->row_faded, width, &ui_dots->options, ui_dots->options.faded);
  return true;
}

// Writes dot lines straight into the framebuffer with two memcpys per line. Gap lines are left
// untouched (the window background already painted them). Cost is independent of count.
static void prv_update_proc(Layer *layer, GContext *ctx) {
  UiDotsRef ui_dots = *(UiDotsRef *)layer_get_data(layer);
  GRect bounds = layer_get_bounds(layer);
  int16_t width = MIN(bounds.size.w, ui_dots->width);
  if (width <= 0) {
    return;
  }

  int16_t size = ui_dots->options.size;
  int16_t pitch = prv_pitch(&ui_dots->options);
  int16_t cols = (width + pitch - 1) / pitch;
  uint16_t full_rows = ui_dots->count / cols;
  int16_t partial_split = (ui_dots->count % cols) * pitch;

  GBitmap *fb = graphics_capture_frame_buffer(ctx);
  if (!fb) {
    return;
  }
  GRect fb_bounds = gbitmap_get_bounds(fb);
  GPoint origin = layer_convert_point_to_screen(layer, GPointZero);
  const uint8_t *row_highlight = ui_dots->row_highlight;
  const uint8_t *row_faded = ui_dots->row_faded;

  uint16_t row = 0;
  for (int16_t row_y = 0; row_y < bounds.size.h; row_y += pitch, row++) {
    // Layer x where faded dots begin on this row.
    int16_t split = row < full_rows ? width : (row == full_rows ? partial_split : 0);

    for (int16_t dy = 0; dy < size && row_y + dy < bounds.size.h; dy++) {
      int16_t sy = origin.y + row_y + dy;
      if (sy < fb_bounds.origin.y || sy >= fb_bounds.origin.y + fb_bounds.size.h) {
        continue;
      }
      GBitmapDataRowInfo info = gbitmap_get_data_row_info(fb, sy);
      // Visible screen span [x0, x1) of this line (handles round displays and off-screen layers).
      int16_t x0 = MAX(info.min_x, origin.x);
      int16_t x1 = MIN(info.max_x + 1, origin.x + width);
      if (x0 >= x1) {
        continue;
      }
      int16_t sx_split = CLAMP(origin.x + split, x0, x1);
      memcpy(info.data + x0, row_highlight + (x0 - origin.x), sx_split - x0);
      memcpy(info.data + sx_split, row_faded + (sx_split - origin.x), x1 - sx_split);
    }
  }

  graphics_release_frame_buffer(ctx, fb);
}

UiDotsRef ui_dots_init(UiDotsOptions options) {
  if (!options.parent) {
    LOG_ERROR("UiDots parent must not be NULL");
    return NULL;
  }
  if (options.size == 0) {
    LOG_ERROR("UiDots size must be > 0");
    return NULL;
  }

  UiDotsRef ui_dots = malloc(sizeof(struct UiDots));
  GUARD_NOT_NULL(ui_dots, "Failed to allocate UiDots");
  memset(ui_dots, 0, sizeof(struct UiDots));
  ui_dots->options = options;

  GRect bounds = grect_inset(layer_get_bounds(options.parent), GEdgeInsets(options.padding));
  if (bounds.size.w <= 0 || bounds.size.h <= 0) {
    LOG_ERROR("UiDots padding %d leaves no room for dots", options.padding);
    free(ui_dots);
    return NULL;
  }
  if (!prv_build_rows(ui_dots, bounds.size.w)) {
    free(ui_dots->row_highlight);
    free(ui_dots->row_faded);
    free(ui_dots);
    GUARD_NOT_NULL(NULL, "Failed to allocate UiDots rows");
  }

  int16_t pitch = prv_pitch(&options);
  int16_t cols = (bounds.size.w + pitch - 1) / pitch;
  int16_t rows = (bounds.size.h + pitch - 1) / pitch;
  ui_dots->total = (uint16_t)MIN((int32_t)cols * rows, UINT16_MAX);

  ui_dots->layer = layer_create_with_data(bounds, sizeof(UiDotsRef));
  *(UiDotsRef *)layer_get_data(ui_dots->layer) = ui_dots;
  layer_set_update_proc(ui_dots->layer, prv_update_proc);
  layer_add_child(options.parent, ui_dots->layer);

  return ui_dots;
}

void ui_dots_deinit(UiDotsRef ui_dots) {
  if (!ui_dots) {
    return;
  }
  layer_destroy(ui_dots->layer);
  free(ui_dots->row_highlight);
  free(ui_dots->row_faded);
  free(ui_dots);
}

uint16_t ui_dots_get_count(UiDotsRef ui_dots) {
  if (!ui_dots) {
    return 0;
  }
  return ui_dots->count;
}

void ui_dots_set_count(UiDotsRef ui_dots, uint16_t count) {
  if (!ui_dots || ui_dots->count == count) {
    return;
  }
  ui_dots->count = count;
  layer_mark_dirty(ui_dots->layer);
}

uint16_t ui_dots_get_total(UiDotsRef ui_dots) {
  if (!ui_dots) {
    return 0;
  }
  return ui_dots->total;
}

static void prv_update_count(UiDotsRef ui_dots) {
  if (!ui_dots->start || !ui_dots->now || ui_dots->options.duration == 0) {
    return;
  }
  int64_t elapsed = (int64_t)ui_dots->now - (int64_t)ui_dots->start;
  elapsed = CLAMP(elapsed, 0, (int64_t)ui_dots->options.duration);
  ui_dots_set_count(ui_dots, (uint16_t)(ui_dots->total * elapsed / ui_dots->options.duration));
}

void ui_dots_set_start(UiDotsRef ui_dots, time_t start) {
  if (!ui_dots || ui_dots->start == start) {
    return;
  }
  ui_dots->start = start;
  prv_update_count(ui_dots);
}

time_t ui_dots_get_start(UiDotsRef ui_dots) {
  if (!ui_dots) {
    return 0;
  }
  return ui_dots->start;
}

void ui_dots_set_time(UiDotsRef ui_dots, time_t now) {
  if (!ui_dots) {
    return;
  }
  ui_dots->now = now;
  prv_update_count(ui_dots);
}
