#include "ui.h"
#include "ui_clock.h"
#include "ui_dots.h"
#include "util.h"
#include "window.h"
#include <pebble.h>

struct Ui {
  UiWindowRef window;
  UiDotsRef dots;
  UiClockRef clock;
  UiHandlers handlers;
  void *context;
};

static void prv_window_load(Layer *root, void *context) {
  UiRef ui = context;
  ui->dots = ui_dots_init((UiDotsOptions){
      .parent = root,
      .padding = 10,
      .size = 1,
      .gap = 1,
      .highlight = GColorBlack,
      .faded = GColorLightGray,
      .background = GColorWhite,
      .duration = 16 * SECONDS_PER_HOUR,
  });
  ui->clock = ui_clock_init((UiClockOptions){
      .parent = root,
      .size = 3,
      .gap = 1,
      .foreground = GColorBlack,
  });
  if (ui->handlers.load) {
    ui->handlers.load(ui, ui->context);
  }
}

static void prv_window_unload(void *context) {
  UiRef ui = context;
  if (ui->handlers.unload) {
    ui->handlers.unload(ui->context);
  }
  ui_clock_deinit(ui->clock);
  ui->clock = NULL;
  ui_dots_deinit(ui->dots);
  ui->dots = NULL;
}

UiRef ui_init(UiHandlers handlers, void *context) {
  UiRef ui = malloc(sizeof(struct Ui));
  GUARD_NOT_NULL(ui, "Failed to allocate Ui");
  memset(ui, 0, sizeof(struct Ui));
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

void ui_deinit(UiRef ui) {
  if (!ui) {
    return;
  }
  ui_window_deinit(ui->window);
  free(ui);
}

UiDotsRef ui_get_dots(UiRef ui) {
  if (!ui) {
    return NULL;
  }
  return ui->dots;
}

UiClockRef ui_get_clock(UiRef ui) {
  if (!ui) {
    return NULL;
  }
  return ui->clock;
}
