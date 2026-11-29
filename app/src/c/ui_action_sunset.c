#include "ui_action_sunset.h"
#include "ui_action_bar.h"
#include "util.h"
#include <pebble.h>

struct UiActionSunset {
  UiAction action;
  UiActionBarRef confirm;
};

static bool prv_is_visible(void *context) {
  return true;
}

static void prv_on_select(void *context) {
  UiActionSunsetRef sunset = context;
  ui_action_bar_show(sunset->confirm);
}

static void prv_confirm(void *context) {
  LOG_INFO("Sunset confirmed");
}

static void prv_cancel(void *context) {
  LOG_INFO("Sunset cancelled");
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
  sunset->confirm = ui_action_bar_init(
      (UiActionBarOptions){
          .name = sunset->action.title,
          .icon = icon,
      },
      (UiActionBarHandlers){
          .confirm = prv_confirm,
          .cancel = prv_cancel,
      },
      sunset);
  if (!sunset->confirm) {
    LOG_ERROR("Failed to create Sunset confirmation");
  }
  return sunset;
}

void ui_action_sunset_deinit(UiActionSunsetRef sunset) {
  if (!sunset) {
    return;
  }
  ui_action_bar_deinit(sunset->confirm);
  gbitmap_destroy(sunset->action.icon);
  free(sunset);
}

const UiAction *ui_action_sunset_get_action(UiActionSunsetRef sunset) {
  if (!sunset) {
    return NULL;
  }
  return &sunset->action;
}
