#pragma once

#include <pebble.h>

typedef struct Icon *IconRef;

// A vector icon loaded from a Pebble Draw Command resource (.pdc, generated from
// resources/icons/*.svg by tools/svg2pdc). Returns NULL if the resource is missing or not a PDC image.
IconRef icon_init(uint32_t resource_id);
void icon_deinit(IconRef icon);

// Edge lengths in px; GSizeZero for NULL.
GSize icon_get_size(IconRef icon);

// Draws the icon with its top-left corner at origin. Every stroke, and every fill that isn't clear,
// is drawn in color.
void icon_draw(IconRef icon, GContext *ctx, GPoint origin, GColor color);
