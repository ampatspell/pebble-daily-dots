#include "ui_action_sunrise.h"
#include "util.h"
#include <pebble.h>

struct UiActionSunrise {
  UiAction action;
};

static bool prv_is_visible(void *context) {
  return true;
}

static void prv_on_select(void *context) {
  LOG_INFO("Sunrise selected");
}

UiActionSunriseRef ui_action_sunrise_init(void) {
  UiActionSunriseRef sunrise = malloc(sizeof(struct UiActionSunrise));
  GUARD_NOT_NULL(sunrise, "Failed to allocate UiActionSunrise");
  memset(sunrise, 0, sizeof(struct UiActionSunrise));
  GBitmap *icon = bitmap_create_recolorable(RESOURCE_ID_ICON_SUNRISE_28); // NULL: row without icon
  sunrise->action = (UiAction){
      .title = "Sunrise",
      .icon = icon,
      .is_visible = prv_is_visible,
      .on_select = prv_on_select,
      .context = sunrise,
  };
  return sunrise;
}

void ui_action_sunrise_deinit(UiActionSunriseRef sunrise) {
  if (!sunrise) {
    return;
  }
  gbitmap_destroy(sunrise->action.icon);
  free(sunrise);
}

const UiAction *ui_action_sunrise_get_action(UiActionSunriseRef sunrise) {
  if (!sunrise) {
    return NULL;
  }
  return &sunrise->action;
}
