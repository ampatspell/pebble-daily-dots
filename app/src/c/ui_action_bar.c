#include "ui_action_bar.h"
#include "util.h"
#include <pebble.h>

#define ICON_TEXT_GAP 4

struct UiActionBar {
  UiActionBarOptions options;
  UiActionBarHandlers handlers;
  void *context;
  Window *window;
  // Created in the window's load handler, destroyed in unload.
  ActionBarLayer *action_bar;
  GBitmap *check;
  GBitmap *cross;
  Layer *icon;
  TextLayer *text;
  char question[32];
};

static void prv_icon_update(Layer *layer, GContext *ctx) {
  UiActionBarRef action_bar = *(UiActionBarRef *)layer_get_data(layer);
  GBitmap *icon = action_bar->options.icon;
  if (!icon) {
    return;
  }
  // The menu recolours the same bitmap white for its highlighted row.
  bitmap_recolor(icon, GColorBlack);
  graphics_context_set_compositing_mode(ctx, GCompOpSet);
  graphics_draw_bitmap_in_rect(ctx, icon, layer_get_bounds(layer));
}

static void prv_close(UiActionBarRef action_bar, void (*handler)(void *context)) {
  window_stack_remove(action_bar->window, true);
  if (handler) {
    handler(action_bar->context); // last: it may deinit action_bar
  }
}

static void prv_up_click(ClickRecognizerRef recognizer, void *context) {
  UiActionBarRef action_bar = context;
  prv_close(action_bar, action_bar->handlers.confirm);
}

static void prv_cancel_click(ClickRecognizerRef recognizer, void *context) {
  UiActionBarRef action_bar = context;
  prv_close(action_bar, action_bar->handlers.cancel);
}

static void prv_click_config(void *context) {
  window_single_click_subscribe(BUTTON_ID_UP, prv_up_click);
  window_single_click_subscribe(BUTTON_ID_DOWN, prv_cancel_click);
  window_single_click_subscribe(BUTTON_ID_BACK, prv_cancel_click);
}

static void prv_window_load(Window *window) {
  UiActionBarRef action_bar = window_get_user_data(window);
  Layer *root = window_get_root_layer(window);
  GRect bounds = layer_get_bounds(root);
  int16_t width = bounds.size.w - ACTION_BAR_WIDTH;

  action_bar->check = bitmap_create_recolorable(RESOURCE_ID_ICON_CHECK_18);
  action_bar->cross = bitmap_create_recolorable(RESOURCE_ID_ICON_X_18);
  bitmap_recolor(action_bar->check, GColorWhite);
  bitmap_recolor(action_bar->cross, GColorWhite);

  action_bar->action_bar = action_bar_layer_create();
  action_bar_layer_set_context(action_bar->action_bar, action_bar);
  action_bar_layer_set_click_config_provider(action_bar->action_bar, prv_click_config);
  action_bar_layer_set_icon(action_bar->action_bar, BUTTON_ID_UP, action_bar->check);
  action_bar_layer_set_icon(action_bar->action_bar, BUTTON_ID_DOWN, action_bar->cross);
  action_bar_layer_add_to_window(action_bar->action_bar, window);

  snprintf(action_bar->question, sizeof(action_bar->question), "Is it %s?", action_bar->options.name);
  GFont font = fonts_get_system_font(FONT_KEY_GOTHIC_28_BOLD);
  GRect text_frame = GRect(0, 0, width, bounds.size.h);
  GSize text_size = graphics_text_layout_get_content_size(action_bar->question, font, text_frame,
                                                          GTextOverflowModeWordWrap, GTextAlignmentCenter);

  GSize icon_size = action_bar->options.icon ? gbitmap_get_bounds(action_bar->options.icon).size : GSizeZero;
  int16_t gap = icon_size.h ? ICON_TEXT_GAP : 0;
  int16_t top = (bounds.size.h - icon_size.h - gap - text_size.h) / 2;

  action_bar->icon =
      layer_create_with_data(GRect((width - icon_size.w) / 2, top, icon_size.w, icon_size.h), sizeof(UiActionBarRef));
  *(UiActionBarRef *)layer_get_data(action_bar->icon) = action_bar;
  layer_set_update_proc(action_bar->icon, prv_icon_update);
  layer_add_child(root, action_bar->icon);

  // Gothic draws a few px below the frame top; the extra height keeps descenders from being clipped.
  action_bar->text = text_layer_create(GRect(0, top + icon_size.h + gap - 6, width, text_size.h + 8));
  text_layer_set_text(action_bar->text, action_bar->question);
  text_layer_set_font(action_bar->text, font);
  text_layer_set_text_alignment(action_bar->text, GTextAlignmentCenter);
  text_layer_set_background_color(action_bar->text, GColorClear);
  layer_add_child(root, text_layer_get_layer(action_bar->text));
}

static void prv_window_unload(Window *window) {
  UiActionBarRef action_bar = window_get_user_data(window);
  text_layer_destroy(action_bar->text);
  layer_destroy(action_bar->icon);
  action_bar_layer_destroy(action_bar->action_bar);
  gbitmap_destroy(action_bar->check);
  gbitmap_destroy(action_bar->cross);
  action_bar->text = NULL;
  action_bar->icon = NULL;
  action_bar->action_bar = NULL;
  action_bar->check = NULL;
  action_bar->cross = NULL;
}

UiActionBarRef ui_action_bar_init(UiActionBarOptions options, UiActionBarHandlers handlers, void *context) {
  if (!options.name) {
    LOG_ERROR("UiActionBar needs a name");
    return NULL;
  }

  UiActionBarRef action_bar = malloc(sizeof(struct UiActionBar));
  GUARD_NOT_NULL(action_bar, "Failed to allocate UiActionBar");
  memset(action_bar, 0, sizeof(struct UiActionBar));
  action_bar->options = options;
  action_bar->handlers = handlers;
  action_bar->context = context;

  action_bar->window = window_create();
  if (!action_bar->window) {
    LOG_ERROR("Failed to create UiActionBar window");
    free(action_bar);
    return NULL;
  }
  window_set_user_data(action_bar->window, action_bar);
  window_set_window_handlers(action_bar->window, (WindowHandlers){
                                                     .load = prv_window_load,
                                                     .unload = prv_window_unload,
                                                 });
  return action_bar;
}

void ui_action_bar_deinit(UiActionBarRef action_bar) {
  if (!action_bar) {
    return;
  }
  window_stack_remove(action_bar->window, false);
  window_destroy(action_bar->window);
  free(action_bar);
}

void ui_action_bar_show(UiActionBarRef action_bar) {
  if (!action_bar || window_stack_contains_window(action_bar->window)) {
    return;
  }
  window_stack_push(action_bar->window, true);
}
