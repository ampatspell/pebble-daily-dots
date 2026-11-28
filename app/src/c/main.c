#include "app.h"
#include <pebble.h>

int main(void) {
#ifdef DEV
  light_enable(true);
#endif

  AppRef app = app_init();
  app_event_loop();
  app_deinit(app);

#ifdef DEV
  light_enable(false);
#endif
}
