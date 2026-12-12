#include "inspector/heatmap.h"

namespace inspector {

std::vector<std::uint8_t> scoresToRgba(std::span<const std::uint8_t> scores, std::uint8_t threshold)
{
    std::vector<std::uint8_t> rgba;
    rgba.reserve(scores.size() * 4);

    // No range checks needed: std::uint8_t can only hold 0-255.
    for (const std::uint8_t score : scores)
    {
        if (score < threshold)
        {
            rgba.insert(rgba.end(), {0, 0, 0, 0}); // fine: transparent
            continue;
        }

        // Green falls from 255 (yellow, at the threshold) to 0 (red, at 255).
        // uint8_t values are promoted to int before the math, so nothing wraps.
        // Threshold 255 would divide 0 by 0; the only score that reaches here
        // is then 255 itself, which is pure red.
        const int green = threshold == 255 ? 0 : 255 * (255 - score) / (255 - threshold);
        rgba.insert(rgba.end(), {255, std::uint8_t(green), 0, kOverlayAlpha});
    }

    return rgba;
}

} // namespace inspector
