#include "ui_clock.h"
#include "util.h"
#include <pebble.h>

#define GLYPH_HEIGHT 5
#define TEXT_MAX 11 // "HH:MM", sized for any int hour so snprintf cannot truncate

// 3x5 pixel font. Each row is 3 bits, most significant bit is the leftmost cell.
static const uint8_t s_digits[10][GLYPH_HEIGHT] = {
    {0b111, 0b101, 0b101, 0b101, 0b111}, // 0
    {0b010, 0b110, 0b010, 0b010, 0b111}, // 1
    {0b111, 0b001, 0b111, 0b100, 0b111}, // 2
    {0b111, 0b001, 0b111, 0b001, 0b111}, // 3
    {0b101, 0b101, 0b111, 0b001, 0b001}, // 4
    {0b111, 0b100, 0b111, 0b001, 0b111}, // 5
    {0b111, 0b100, 0b111, 0b101, 0b111}, // 6
    {0b111, 0b001, 0b001, 0b001, 0b001}, // 7
    {0b111, 0b101, 0b111, 0b101, 0b111}, // 8
    {0b111, 0b101, 0b111, 0b001, 0b111}, // 9
};

// 1x5 colon.
static const uint8_t s_colon[GLYPH_HEIGHT] = {0b0, 0b1, 0b0, 0b1, 0b0};

struct UiClock {
  Layer *layer;
  UiClockOptions options;
  char text[TEXT_MAX + 1];
};

static const uint8_t *prv_glyph(char c, int16_t *width) {
  if (c >= '0' && c <= '9') {
    *width = 3;
    return s_digits[c - '0'];
  }
  if (c == ':') {
    *width = 1;
    return s_colon;
  }
  *width = 0;
  return NULL;
}

// Width of text in cells, with one empty cell between glyphs.
static int16_t prv_text_cells(const char *text) {
  int16_t cells = 0;
  for (const char *c = text; *c; c++) {
    int16_t width;
    prv_glyph(*c, &width);
    cells += width + (c == text ? 0 : 1);
  }
  return cells;
}

static void prv_update_proc(Layer *layer, GContext *ctx) {
  UiClockRef ui_clock = *(UiClockRef *)layer_get_data(layer);
  const UiClockOptions *options = &ui_clock->options;
  int16_t cols = prv_text_cells(ui_clock->text);
  if (cols == 0) {
    return;
  }

  int16_t size = options->size;
  int16_t pitch = size + options->gap;
  GSize text_size = GSize(cols * pitch - options->gap, GLYPH_HEIGHT * pitch - options->gap);
  GRect bounds = layer_get_bounds(layer);
  GPoint origin = GPoint((bounds.size.w - text_size.w) / 2, (bounds.size.h - text_size.h) / 2);

  graphics_context_set_fill_color(ctx, options->foreground);
  int16_t col = 0;
  for (const char *c = ui_clock->text; *c; c++) {
    int16_t width;
    const uint8_t *glyph = prv_glyph(*c, &width);
    for (int16_t y = 0; y < GLYPH_HEIGHT; y++) {
      for (int16_t x = 0; x < width; x++) {
        if (glyph[y] & (1 << (width - 1 - x))) {
          graphics_fill_rect(ctx, GRect(origin.x + (col + x) * pitch, origin.y + y * pitch, size, size), 0,
                             GCornerNone);
        }
      }
    }
    col += width + 1;
  }
}

UiClockRef ui_clock_init(UiClockOptions options) {
  if (!options.parent) {
    LOG_ERROR("UiClock parent must not be NULL");
    return NULL;
  }
  if (options.size == 0) {
    LOG_ERROR("UiClock size must be > 0");
    return NULL;
  }

  UiClockRef ui_clock = malloc(sizeof(struct UiClock));
  GUARD_NOT_NULL(ui_clock, "Failed to allocate UiClock");
  memset(ui_clock, 0, sizeof(struct UiClock));
  ui_clock->options = options;

  GRect bounds = layer_get_bounds(options.parent);
  ui_clock->layer = layer_create_with_data(bounds, sizeof(UiClockRef));
  if (!ui_clock->layer) {
    free(ui_clock);
    GUARD_NOT_NULL(NULL, "Failed to allocate UiClock layer");
  }
  *(UiClockRef *)layer_get_data(ui_clock->layer) = ui_clock;
  layer_set_update_proc(ui_clock->layer, prv_update_proc);
  layer_add_child(options.parent, ui_clock->layer);

  return ui_clock;
}

void ui_clock_deinit(UiClockRef ui_clock) {
  if (!ui_clock) {
    return;
  }
  layer_destroy(ui_clock->layer);
  free(ui_clock);
}

void ui_clock_set_time(UiClockRef ui_clock, const struct tm *time) {
  if (!ui_clock || !time) {
    return;
  }
  char text[TEXT_MAX + 1];
  if (clock_is_24h_style()) {
    snprintf(text, sizeof(text), "%02d:%02d", time->tm_hour, time->tm_min);
  } else {
    int hour = time->tm_hour % 12;
    snprintf(text, sizeof(text), "%d:%02d", hour == 0 ? 12 : hour, time->tm_min);
  }
  if (strcmp(text, ui_clock->text) == 0) {
    return;
  }
  strcpy(ui_clock->text, text);
  layer_mark_dirty(ui_clock->layer);
}
