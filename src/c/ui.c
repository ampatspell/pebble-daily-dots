#include <pebble.h>
#include "ui.h"
#include "hello.h"

struct Ui {
  Window *window;
  Hello *hello;
};

static void prv_window_load(Window *window) {
  Ui *ui = window_get_user_data(window);
  Layer *root = window_get_root_layer(window);
  ui->hello = hello_init(root);
}

static void prv_window_unload(Window *window) {
  Ui *ui = window_get_user_data(window);
  hello_deinit(ui->hello);
  ui->hello = NULL;
}

Ui *ui_init(void) {
  Ui *ui = malloc(sizeof(Ui));
  if (!ui) {
    APP_LOG(APP_LOG_LEVEL_ERROR, "Failed to allocate Ui");
    return NULL;
  }
  memset(ui, 0, sizeof(Ui));

  ui->window = window_create();
  window_set_user_data(ui->window, ui);
  window_set_window_handlers(ui->window, (WindowHandlers) {
    .load = prv_window_load,
    .unload = prv_window_unload,
  });
  window_stack_push(ui->window, true);

  return ui;
}

void ui_deinit(Ui *ui) {
  if (!ui) {
    return;
  }
  window_destroy(ui->window);
  free(ui);
}
