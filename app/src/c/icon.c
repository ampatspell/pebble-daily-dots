#include "icon.h"
#include "util.h"
#include <pebble.h>

struct Icon {
  GDrawCommandImage *image;
  GColor color; // color the commands currently carry
};

static bool prv_set_color(GDrawCommand *command, uint32_t index, void *context) {
  GColor color = *(GColor *)context;
  gdraw_command_set_stroke_color(command, color);
  if (!gcolor_equal(gdraw_command_get_fill_color(command), GColorClear)) {
    gdraw_command_set_fill_color(command, color);
  }
  return true;
}

IconRef icon_init(uint32_t resource_id) {
  IconRef icon = malloc(sizeof(struct Icon));
  GUARD_NOT_NULL(icon, "Failed to allocate Icon");
  memset(icon, 0, sizeof(struct Icon));

  icon->image = gdraw_command_image_create_with_resource(resource_id);
  if (!icon->image) {
    LOG_ERROR("Failed to load icon resource %lu", (unsigned long)resource_id);
    free(icon);
    return NULL;
  }
  icon->color = GColorBlack; // svg2pdc writes black strokes and fills
  return icon;
}

void icon_deinit(IconRef icon) {
  if (!icon) {
    return;
  }
  gdraw_command_image_destroy(icon->image);
  free(icon);
}

GSize icon_get_size(IconRef icon) {
  if (!icon) {
    return GSizeZero;
  }
  return gdraw_command_image_get_bounds_size(icon->image);
}

void icon_draw(IconRef icon, GContext *ctx, GPoint origin, GColor color) {
  if (!icon) {
    return;
  }
  if (!gcolor_equal(icon->color, color)) {
    icon->color = color;
    gdraw_command_list_iterate(gdraw_command_image_get_command_list(icon->image), prv_set_color, &color);
  }
  gdraw_command_image_draw(ctx, icon->image, origin);
}
