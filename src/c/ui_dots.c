#include "ui_dots.h"
#include "util.h"
#include <pebble.h>

#define DOT_SIZE 2
#define DOT_GAP 1
#define DOT_PITCH (DOT_SIZE + DOT_GAP)
#define DOT_COLOR_HIGHLIGHT GColorBlack
#define DOT_COLOR_FADED PBL_IF_COLOR_ELSE(GColorLightGray, GColorWhite)

struct UiDots {
  Layer *layer;
  uint16_t count;
};

static void prv_update_proc(Layer *layer, GContext *ctx) {
  UiDotsRef ui_dots = *(UiDotsRef *)layer_get_data(layer);
  GRect bounds = layer_get_bounds(layer);
  uint16_t index = 0;

  graphics_context_set_fill_color(ctx, DOT_COLOR_HIGHLIGHT);
  for (int16_t y = 0; y < bounds.size.h; y += DOT_PITCH) {
    for (int16_t x = 0; x < bounds.size.w; x += DOT_PITCH) {
      if (index == ui_dots->count) {
        graphics_context_set_fill_color(ctx, DOT_COLOR_FADED);
      }
      graphics_fill_rect(ctx, GRect(x, y, DOT_SIZE, DOT_SIZE), 0, GCornerNone);
      index++;
    }
  }
}

UiDotsRef ui_dots_init(Layer *parent) {
  UiDotsRef ui_dots = malloc(sizeof(struct UiDots));
  GUARD_NOT_NULL(ui_dots, "Failed to allocate UiDots");
  memset(ui_dots, 0, sizeof(struct UiDots));

  ui_dots->layer = layer_create_with_data(layer_get_bounds(parent), sizeof(UiDotsRef));
  *(UiDotsRef *)layer_get_data(ui_dots->layer) = ui_dots;
  layer_set_update_proc(ui_dots->layer, prv_update_proc);
  layer_add_child(parent, ui_dots->layer);

  return ui_dots;
}

void ui_dots_deinit(UiDotsRef ui_dots) {
  if (!ui_dots) {
    return;
  }
  layer_destroy(ui_dots->layer);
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
