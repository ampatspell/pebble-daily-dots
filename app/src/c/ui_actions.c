#include "ui_actions.h"
#include "icon.h"
#include "util.h"
#include <pebble.h>

struct UiActions {
  MenuLayer *menu;
  IconRef sunrise;
};

#define ROW_ICON_INSET 10 // gap between the cell's left edge and the icon

static uint16_t prv_get_num_rows(MenuLayer *menu, uint16_t section, void *context) {
  return 1; // placeholder row until real actions exist
}

static void prv_draw_row(GContext *ctx, const Layer *cell, MenuIndex *index, void *context) {
  UiActionsRef ui_actions = context;
  GRect bounds = layer_get_bounds(cell);
  GColor color = menu_cell_layer_is_highlighted(cell) ? GColorWhite : GColorBlack;
  GSize size = icon_get_size(ui_actions->sunrise);
  GPoint origin = GPoint(bounds.origin.x + ROW_ICON_INSET, bounds.origin.y + (bounds.size.h - size.h) / 2);
  icon_draw(ui_actions->sunrise, ctx, origin, color);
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
  ui_actions->sunrise = icon_init(RESOURCE_ID_ICON_SUNRISE_36); // NULL draws nothing

  ui_actions->menu = menu_layer_create(layer_get_bounds(options.parent));
  if (!ui_actions->menu) {
    LOG_ERROR("Failed to create UiActions menu layer");
    icon_deinit(ui_actions->sunrise);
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
  icon_deinit(ui_actions->sunrise);
  free(ui_actions);
}
