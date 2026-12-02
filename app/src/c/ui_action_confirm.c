#include "ui_action_confirm.h"
#include "ui_action_bar.h"
#include "util.h"
#include <pebble.h>

struct UiActionConfirm {
  UiAction action;
  UiActionBarRef confirm;
};

static void prv_on_select(void *context) {
  UiActionConfirmRef action = context;
  ui_action_bar_show(action->confirm);
}

static void prv_confirm(void *context) {
  UiActionConfirmRef action = context;
  LOG_INFO("%s confirmed", action->action.title);
}

static void prv_cancel(void *context) {
  UiActionConfirmRef action = context;
  LOG_INFO("%s cancelled", action->action.title);
}

UiActionConfirmRef ui_action_confirm_init(UiActionConfirmOptions options) {
  if (!options.title) {
    LOG_ERROR("UiActionConfirm needs a title");
    return NULL;
  }

  UiActionConfirmRef action = malloc(sizeof(struct UiActionConfirm));
  GUARD_NOT_NULL(action, "Failed to allocate UiActionConfirm");
  memset(action, 0, sizeof(struct UiActionConfirm));
  GBitmap *icon = bitmap_create_recolorable(options.icon); // NULL: row without icon
  action->action = (UiAction){
      .title = options.title,
      .icon = icon,
      .on_select = prv_on_select,
      .context = action,
  };
  action->confirm = ui_action_bar_init(
      (UiActionBarOptions){
          .name = options.title,
          .icon = icon,
      },
      (UiActionBarHandlers){
          .confirm = prv_confirm,
          .cancel = prv_cancel,
      },
      action);
  if (!action->confirm) {
    LOG_ERROR("Failed to create %s confirmation", options.title);
  }
  return action;
}

void ui_action_confirm_deinit(UiActionConfirmRef action) {
  if (!action) {
    return;
  }
  ui_action_bar_deinit(action->confirm);
  gbitmap_destroy(action->action.icon);
  free(action);
}

const UiAction *ui_action_confirm_get_action(UiActionConfirmRef action) {
  if (!action) {
    return NULL;
  }
  return &action->action;
}
