#include <pebble.h>
#include "app.h"
#include "ui.h"

struct App {
  Ui *ui;
};

App *app_init(void) {
  App *app = malloc(sizeof(App));
  if (!app) {
    APP_LOG(APP_LOG_LEVEL_ERROR, "Failed to allocate App");
    return NULL;
  }
  memset(app, 0, sizeof(App));
  app->ui = ui_init();
  return app;
}

void app_deinit(App *app) {
  if (!app) {
    return;
  }
  ui_deinit(app->ui);
  free(app);
}
