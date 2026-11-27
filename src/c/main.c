#include <pebble.h>
#include "app.h"

int main(void) {
  App *app = app_init();
  app_event_loop();
  app_deinit(app);
}
