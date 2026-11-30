#pragma once

#include <cstddef>
#include <cstdint>

namespace esphome {
namespace artwork_image {

// Blend a colour into packed RGB565 pixels, matching a translucent LVGL layer
// of the same colour and opacity drawn over them. Applying it once to a still
// image saves blending that layer on every redraw.
inline uint16_t rgb565_tint_pixel(uint16_t pixel, uint8_t red, uint8_t green,
                                  uint8_t blue, uint8_t opa) {
  const uint32_t keep = 255u - opa;
  const uint32_t r = (((pixel >> 11) & 0x1F) * keep + (red >> 3) * opa + 127u) / 255u;
  const uint32_t g = (((pixel >> 5) & 0x3F) * keep + (green >> 2) * opa + 127u) / 255u;
  const uint32_t b = ((pixel & 0x1F) * keep + (blue >> 3) * opa + 127u) / 255u;
  return static_cast<uint16_t>((r << 11) | (g << 5) | b);
}

inline void rgb565_tint(uint8_t *data, size_t pixels, bool big_endian,
                        uint8_t red, uint8_t green, uint8_t blue, uint8_t opa) {
  if (!data || opa == 0) return;
  for (size_t i = 0; i < pixels; i++) {
    uint8_t *p = data + i * 2u;
    const uint16_t pixel = big_endian
      ? static_cast<uint16_t>((p[0] << 8) | p[1])
      : static_cast<uint16_t>(p[0] | (p[1] << 8));
    const uint16_t tinted = rgb565_tint_pixel(pixel, red, green, blue, opa);
    p[big_endian ? 0 : 1] = static_cast<uint8_t>(tinted >> 8);
    p[big_endian ? 1 : 0] = static_cast<uint8_t>(tinted & 0xFF);
  }
}

// A cheap fingerprint of an 8x8 grid of pixels. It tells whether a buffer
// still holds the pixels that were tinted, or has since received new ones.
inline uint32_t rgb565_signature(const uint8_t *data, int width, int height) {
  if (!data || width <= 0 || height <= 0) return 0;
  uint32_t hash = 2166136261u;
  auto mix = [&hash](uint32_t value) {
    hash ^= value;
    hash *= 16777619u;
  };
  mix(static_cast<uint32_t>(width));
  mix(static_cast<uint32_t>(height));
  for (int gy = 0; gy < 8; gy++) {
    const int y = (2 * gy + 1) * height / 16;
    for (int gx = 0; gx < 8; gx++) {
      const int x = (2 * gx + 1) * width / 16;
      const size_t offset = (static_cast<size_t>(y) * width + x) * 2u;
      mix(static_cast<uint32_t>(data[offset] | (data[offset + 1] << 8)));
    }
  }
  return hash;
}

}  // namespace artwork_image
}  // namespace esphome
