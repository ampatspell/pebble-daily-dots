#include "app.h"
#include <pebble.h>

int main(void) {
  AppRef app = app_init();
  app_event_loop();
  app_deinit(app);
}
