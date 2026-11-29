#pragma once

#include "ui_action.h"
#include <pebble.h>

typedef struct UiActionSunrise *UiActionSunriseRef;

// The "Sunrise" row of the actions menu. Always visible; selecting it asks "Is it Sunrise?" with
// ui_action_bar and logs the answer.
UiActionSunriseRef ui_action_sunrise_init(void);
void ui_action_sunrise_deinit(UiActionSunriseRef action);

// The row description, owned by the module; valid until ui_action_sunrise_deinit. NULL for NULL.
const UiAction *ui_action_sunrise_get_action(UiActionSunriseRef action);
