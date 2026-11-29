#pragma once

#include "ui_action.h"
#include <pebble.h>

typedef struct UiActionSunset *UiActionSunsetRef;

// The "Sunset" row of the actions menu. Always visible; selecting it asks "Is it Sunset?" with
// ui_action_bar and logs the answer.
UiActionSunsetRef ui_action_sunset_init(void);
void ui_action_sunset_deinit(UiActionSunsetRef action);

// The row description, owned by the module; valid until ui_action_sunset_deinit. NULL for NULL.
const UiAction *ui_action_sunset_get_action(UiActionSunsetRef action);
