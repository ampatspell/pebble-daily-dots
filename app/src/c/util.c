#include "util.h"
#include <pebble.h>

uint8_t bitmap_palette_size(const GBitmap *bitmap) {
  if (!bitmap) {
    return 0;
  }
  switch (gbitmap_get_format(bitmap)) {
  case GBitmapFormat1BitPalette:
    return 2;
  case GBitmapFormat2BitPalette:
    return 4;
  case GBitmapFormat4BitPalette:
    return 16;
  default:
    return 0;
  }
}

GBitmap *bitmap_create_recolorable(uint32_t resource_id) {
  GBitmap *bitmap = gbitmap_create_with_resource(resource_id);
  if (!bitmap) {
    LOG_ERROR("Failed to load bitmap resource %lu", (unsigned long)resource_id);
  } else if (!bitmap_palette_size(bitmap)) {
    LOG_ERROR("Bitmap resource %lu is not palettized (format %d), it can't be recoloured", (unsigned long)resource_id,
              (int)gbitmap_get_format(bitmap));
  }
  return bitmap;
}

void bitmap_recolor(GBitmap *bitmap, GColor color) {
  uint8_t count = bitmap_palette_size(bitmap);
  GColor *palette = count ? gbitmap_get_palette(bitmap) : NULL;
  for (uint8_t i = 0; palette && i < count; i++) {
    palette[i] = (GColor){.argb = (palette[i].argb & 0xC0) | (color.argb & 0x3F)}; // alpha bits | rgb bits
  }
}
