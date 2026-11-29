#include "ui_actions.h"
#include "ui_action.h"
#include "ui_action_sunrise.h"
#include "ui_action_sunset.h"
#include "util.h"
#include <pebble.h>

#define ACTION_COUNT 2

struct UiActions {
  MenuLayer *menu;
  UiActionSunriseRef sunrise;
  UiActionSunsetRef sunset;
  const UiAction *actions[ACTION_COUNT]; // in menu order; NULL if its module failed to init
};

static bool prv_is_visible(const UiAction *action) {
  return action && (!action->is_visible || action->is_visible(action->context));
}

// Index into actions of the action shown in menu row `row`, or -1.
static int prv_action_index_for_row(UiActionsRef ui_actions, uint16_t row) {
  for (int i = 0; i < ACTION_COUNT; i++) {
    if (prv_is_visible(ui_actions->actions[i]) && row-- == 0) {
      return i;
    }
  }
  return -1;
}

static uint16_t prv_get_num_rows(MenuLayer *menu, uint16_t section, void *context) {
  UiActionsRef ui_actions = context;
  uint16_t count = 0;
  for (int i = 0; i < ACTION_COUNT; i++) {
    count += prv_is_visible(ui_actions->actions[i]);
  }
  return count;
}

static void prv_draw_row(GContext *ctx, const Layer *cell, MenuIndex *index, void *context) {
  UiActionsRef ui_actions = context;
  int i = prv_action_index_for_row(ui_actions, index->row);
  if (i < 0) {
    return;
  }
  GBitmap *icon = ui_actions->actions[i]->icon;
  // svg2png icons are black; menu_cell_basic_draw draws them as they are, so make them white on the
  // highlighted (black) row.
  bitmap_recolor(icon, menu_cell_layer_is_highlighted(cell) ? GColorWhite : GColorBlack);
  menu_cell_basic_draw(ctx, cell, ui_actions->actions[i]->title, NULL, icon);
}

static void prv_select_click(MenuLayer *menu, MenuIndex *index, void *context) {
  UiActionsRef ui_actions = context;
  int i = prv_action_index_for_row(ui_actions, index->row);
  if (i < 0) {
    return;
  }
  const UiAction *action = ui_actions->actions[i];
  if (action->on_select) {
    action->on_select(action->context);
  }
}

static void prv_destroy_actions(UiActionsRef ui_actions) {
  for (int i = 0; i < ACTION_COUNT; i++) {
    ui_actions->actions[i] = NULL;
  }
  ui_action_sunset_deinit(ui_actions->sunset);
  ui_action_sunrise_deinit(ui_actions->sunrise);
  ui_actions->sunset = NULL;
  ui_actions->sunrise = NULL;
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

  ui_actions->sunrise = ui_action_sunrise_init();
  ui_actions->sunset = ui_action_sunset_init();
  ui_actions->actions[0] = ui_action_sunrise_get_action(ui_actions->sunrise);
  ui_actions->actions[1] = ui_action_sunset_get_action(ui_actions->sunset);

  for (int i = 0; i < ACTION_COUNT; i++) {
    if (!ui_actions->actions[i]) {
      LOG_ERROR("Failed to create action %d", i);
    }
  }

  ui_actions->menu = menu_layer_create(layer_get_bounds(options.parent));
  if (!ui_actions->menu) {
    LOG_ERROR("Failed to create UiActions menu layer");
    prv_destroy_actions(ui_actions);
    free(ui_actions);
    return NULL;
  }
  menu_layer_set_callbacks(ui_actions->menu, ui_actions,
                           (MenuLayerCallbacks){
                               .get_num_rows = prv_get_num_rows,
                               .draw_row = prv_draw_row,
                               .select_click = prv_select_click,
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
  prv_destroy_actions(ui_actions);
  free(ui_actions);
}
