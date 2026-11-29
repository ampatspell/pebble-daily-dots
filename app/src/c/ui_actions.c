#include "ui_actions.h"
#include "util.h"
#include <pebble.h>

typedef struct {
  const char *title;
  uint32_t icon; // bitmap resource, rendered from resources/icons/*.svg by tools/svg2png
} Row;

// Placeholder rows until real actions exist, in menu order.
static const Row s_rows[] = {
    {"Sunrise", RESOURCE_ID_ICON_SUNRISE_28},
    {"Sunset", RESOURCE_ID_ICON_SUNSET_28},
};
#define ROW_COUNT ARRAY_LENGTH(s_rows)

struct UiActions {
  MenuLayer *menu;
  GBitmap *icons[ROW_COUNT]; // NULL if the resource failed to load; the row then has no icon
};

static uint16_t prv_get_num_rows(MenuLayer *menu, uint16_t section, void *context) {
  return ROW_COUNT;
}

static void prv_draw_row(GContext *ctx, const Layer *cell, MenuIndex *index, void *context) {
  UiActionsRef ui_actions = context;
  if (index->row >= ROW_COUNT) {
    return;
  }
  GBitmap *icon = ui_actions->icons[index->row];
  // svg2png icons are black; menu_cell_basic_draw draws them as they are, so make them white on the
  // highlighted (black) row.
  bitmap_recolor(icon, menu_cell_layer_is_highlighted(cell) ? GColorWhite : GColorBlack);
  menu_cell_basic_draw(ctx, cell, s_rows[index->row].title, NULL, icon);
}

static void prv_destroy_icons(UiActionsRef ui_actions) {
  for (size_t i = 0; i < ROW_COUNT; i++) {
    gbitmap_destroy(ui_actions->icons[i]);
    ui_actions->icons[i] = NULL;
  }
}

UiActionsRef ui_actions_init(UiActionsOptions options) {
  if (!options.parent) {
    LOG_ERROR("UiActions needs a parent layer");
    return NULL;
  }
  Window *window = layer_get_window(options.parent);
  if (!window) {
    LOG_ERROR("UiActions parent layer is not in a window");
    return NULL;
  }

  UiActionsRef ui_actions = malloc(sizeof(struct UiActions));
  GUARD_NOT_NULL(ui_actions, "Failed to allocate UiActions");
  memset(ui_actions, 0, sizeof(struct UiActions));
  for (size_t i = 0; i < ROW_COUNT; i++) {
    ui_actions->icons[i] = gbitmap_create_with_resource(s_rows[i].icon);
    if (!ui_actions->icons[i]) {
      LOG_ERROR("Failed to load icon for row %d", (int)i);
    } else if (!bitmap_palette_size(ui_actions->icons[i])) {
      LOG_ERROR("Icon for row %d is not palettized (format %d), it can't be recoloured", (int)i,
                (int)gbitmap_get_format(ui_actions->icons[i]));
    }
  }

  ui_actions->menu = menu_layer_create(layer_get_bounds(options.parent));
  if (!ui_actions->menu) {
    LOG_ERROR("Failed to create UiActions menu layer");
    prv_destroy_icons(ui_actions);
    free(ui_actions);
    return NULL;
  }
  menu_layer_set_callbacks(ui_actions->menu, ui_actions,
                           (MenuLayerCallbacks){
                               .get_num_rows = prv_get_num_rows,
                               .draw_row = prv_draw_row,
                           });
  menu_layer_set_click_config_onto_window(ui_actions->menu, window);
  layer_add_child(options.parent, menu_layer_get_layer(ui_actions->menu));

  return ui_actions;
}

void ui_actions_deinit(UiActionsRef ui_actions) {
  if (!ui_actions) {
    return;
  }
  layer_remove_from_parent(menu_layer_get_layer(ui_actions->menu));
  menu_layer_destroy(ui_actions->menu);
  prv_destroy_icons(ui_actions);
  free(ui_actions);
}
