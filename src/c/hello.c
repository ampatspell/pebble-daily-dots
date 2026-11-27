#include <pebble.h>
#include "hello.h"

struct Hello {
  TextLayer *text_layer;
};

Hello *hello_init(Layer *parent) {
  Hello *hello = malloc(sizeof(Hello));
  if (!hello) {
    APP_LOG(APP_LOG_LEVEL_ERROR, "Failed to allocate Hello");
    return NULL;
  }
  memset(hello, 0, sizeof(Hello));

  GRect bounds = layer_get_bounds(parent);
  GFont font = fonts_get_system_font(FONT_KEY_GOTHIC_14);
  int16_t height = 18;
  hello->text_layer = text_layer_create(
      GRect(0, (bounds.size.h - height) / 2, bounds.size.w, height));
  text_layer_set_text(hello->text_layer, "Hello");
  text_layer_set_font(hello->text_layer, font);
  text_layer_set_text_alignment(hello->text_layer, GTextAlignmentCenter);
  layer_add_child(parent, text_layer_get_layer(hello->text_layer));

  return hello;
}

void hello_deinit(Hello *hello) {
  if (!hello) {
    return;
  }
  text_layer_destroy(hello->text_layer);
  free(hello);
}
