#include <cassert>
#include <cstddef>
#include <cstdint>
#include <vector>

#include "rgb565_tint.h"

using esphome::artwork_image::rgb565_signature;
using esphome::artwork_image::rgb565_tint;
using esphome::artwork_image::rgb565_tint_pixel;

static uint16_t read_pixel(const std::vector<uint8_t> &data, size_t index, bool big_endian) {
  const uint8_t *p = data.data() + index * 2u;
  return big_endian ? static_cast<uint16_t>((p[0] << 8) | p[1])
                    : static_cast<uint16_t>(p[0] | (p[1] << 8));
}

static void test_pixel_blend() {
  // Zero opacity keeps the picture; full opacity gives the tint colour.
  assert(rgb565_tint_pixel(0x1234, 0xFF, 0x00, 0x00, 0) == 0x1234);
  assert(rgb565_tint_pixel(0x1234, 0xFF, 0x00, 0x00, 255) == 0xF800);
  // 60% black over white matches a translucent black layer: 40% of white.
  const uint16_t dimmed = rgb565_tint_pixel(0xFFFF, 0, 0, 0, 153);
  assert(((dimmed >> 11) & 0x1F) == 12);
  assert(((dimmed >> 5) & 0x3F) == 25);
  assert((dimmed & 0x1F) == 12);
}

static void test_byte_order() {
  for (bool big_endian : {false, true}) {
    std::vector<uint8_t> data{0xFF, 0xFF, 0x00, 0x00};
    rgb565_tint(data.data(), 2, big_endian, 0, 0, 0, 153);
    assert(read_pixel(data, 0, big_endian) == rgb565_tint_pixel(0xFFFF, 0, 0, 0, 153));
    assert(read_pixel(data, 1, big_endian) == 0x0000);
  }
}

static void test_signature_tracks_pixels() {
  const int width = 32;
  const int height = 16;
  std::vector<uint8_t> data(width * height * 2u);
  for (size_t i = 0; i < data.size(); i++) data[i] = static_cast<uint8_t>(i * 7u);
  const uint32_t original = rgb565_signature(data.data(), width, height);
  assert(original == rgb565_signature(data.data(), width, height));
  rgb565_tint(data.data(), width * height, false, 20, 40, 60, 153);
  const uint32_t tinted = rgb565_signature(data.data(), width, height);
  assert(tinted != original);
  // A new picture in the same buffer no longer matches the tinted one.
  for (size_t i = 0; i < data.size(); i++) data[i] = static_cast<uint8_t>(i * 13u);
  assert(rgb565_signature(data.data(), width, height) != tinted);
  assert(rgb565_signature(nullptr, width, height) == 0);
}

int main() {
  test_pixel_blend();
  test_byte_order();
  test_signature_tracks_pixels();
  return 0;
}
