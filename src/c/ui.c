#include "ui.h"
#include "ui_dots.h"
#include "util.h"
#include "window.h"
#include <pebble.h>

struct Ui {
  UiWindow *window;
  UiDots *dots;
  UiHandlers handlers;
  void *context;
};

static void prv_window_load(Layer *root, void *context) {
  Ui *ui = context;
  ui->dots = ui_dots_init(root);
  if (ui->handlers.load) {
    ui->handlers.load(ui->context);
  }
}

static void prv_window_unload(void *context) {
  Ui *ui = context;
  if (ui->handlers.unload) {
    ui->handlers.unload(ui->context);
  }
  ui_dots_deinit(ui->dots);
  ui->dots = NULL;
}

Ui *ui_init(UiHandlers handlers, void *context) {
  Ui *ui = malloc(sizeof(Ui));
  GUARD_NOT_NULL(ui, "Failed to allocate Ui");
  memset(ui, 0, sizeof(Ui));
  ui->handlers = handlers;
  ui->context = context;
  ui->window = ui_window_init(
      (UiWindowHandlers){
          .load = prv_window_load,
          .unload = prv_window_unload,
      },
      ui);
  return ui;
}

void ui_deinit(Ui *ui) {
  if (!ui) {
    return;
  }
  ui_window_deinit(ui->window);
  free(ui);
}

UiDots *ui_get_dots(Ui *ui) {
  if (!ui) {
    return NULL;
  }
  return ui->dots;
}
