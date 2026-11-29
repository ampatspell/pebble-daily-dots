#include "ui_action_sunset.h"
#include "util.h"
#include <pebble.h>

struct UiActionSunset {
  UiAction action;
};

static bool prv_is_visible(void *context) {
  return true;
}

static void prv_on_select(void *context) {
  LOG_INFO("Sunset selected");
}

UiActionSunsetRef ui_action_sunset_init(void) {
  UiActionSunsetRef sunset = malloc(sizeof(struct UiActionSunset));
  GUARD_NOT_NULL(sunset, "Failed to allocate UiActionSunset");
  memset(sunset, 0, sizeof(struct UiActionSunset));
  GBitmap *icon = bitmap_create_recolorable(RESOURCE_ID_ICON_SUNSET_28); // NULL: row without icon
  sunset->action = (UiAction){
      .title = "Sunset",
      .icon = icon,
      .is_visible = prv_is_visible,
      .on_select = prv_on_select,
      .context = sunset,
  };
  return sunset;
}

void ui_action_sunset_deinit(UiActionSunsetRef sunset) {
  if (!sunset) {
    return;
  }
  gbitmap_destroy(sunset->action.icon);
  free(sunset);
}

const UiAction *ui_action_sunset_get_action(UiActionSunsetRef sunset) {
  if (!sunset) {
    return NULL;
  }
  return &sunset->action;
}
