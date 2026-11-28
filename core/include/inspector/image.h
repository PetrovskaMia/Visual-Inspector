#pragma once
#include <cstddef>
#include <cstdint>
#include <vector>

namespace inspector {

enum class PixelFormat : std::uint8_t { Gray8 = 1, Rgb8 = 3 };

constexpr std::size_t bytesPerPixel(PixelFormat f) { return static_cast<std::size_t>(f); }

// Tightly packed, top-down image: pixels.size() == width * height * bytesPerPixel(format).
struct Image {
    std::uint32_t width = 0;
    std::uint32_t height = 0;
    PixelFormat format = PixelFormat::Gray8;
    std::vector<std::uint8_t> pixels;
};

// Limits applied to every loader before any pixel memory is allocated.
inline constexpr std::uint32_t kMaxDimension = 16384;
inline constexpr std::size_t kMaxPixelBytes = std::size_t{256} * 1024 * 1024;

} // namespace inspector
