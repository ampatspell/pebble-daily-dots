#pragma once

#include "ui_action.h"
#include <pebble.h>

typedef struct UiActionConfirm *UiActionConfirmRef;

typedef struct {
  const char *title; // row title, also shown as "Is it <title>?"; must outlive the action
  uint32_t icon;     // resource id of a recolorable icon (tools/svg2png) for the row and the confirmation
} UiActionConfirmOptions;

// An always visible row of the actions menu. Selecting it asks "Is it <title>?" with ui_action_bar and logs
// the answer.
UiActionConfirmRef ui_action_confirm_init(UiActionConfirmOptions options);
void ui_action_confirm_deinit(UiActionConfirmRef action);

// The row description, owned by the module; valid until ui_action_confirm_deinit. NULL for NULL.
const UiAction *ui_action_confirm_get_action(UiActionConfirmRef action);
