#pragma once
#include <cstdint>
#include <span>
#include <vector>

namespace inspector {

// Opacity of colored overlay pixels: 80%, so the metal stays visible underneath.
inline constexpr std::uint8_t kOverlayAlpha = 204;

// Converts defect scores to RGBA colors for an overlay, 4 bytes per score (r, g, b, a).
// `threshold` is the first score that counts as a defect:
//  - scores below it are fully transparent (0, 0, 0, 0)
//  - scores at or above it go from yellow (at the threshold) to red (255), with alpha kOverlayAlpha
// A threshold of 0 colors every pixel; a threshold of 255 colors only score 255.
std::vector<std::uint8_t> scoresToRgba(std::span<const std::uint8_t> scores, std::uint8_t threshold);

} // namespace inspector
