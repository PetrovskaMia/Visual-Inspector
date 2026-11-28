#include "inspector/defects.h"

#include <array>
#include <cstdint>

namespace inspector {

std::vector<std::uint8_t> imageScore(const Image &image)
{
    const std::size_t pixelCount = std::size_t(image.width) * image.height;
    const std::size_t byteCount = pixelCount * bytesPerPixel(image.format);
    if (image.format != PixelFormat::Gray8 || pixelCount == 0 || image.pixels.size() != byteCount) {
        return {};
    }

    std::vector<std::uint8_t> scores;
    scores.reserve(pixelCount);

    struct Offset {
        int x;
        int y;
    };

    constexpr std::array<Offset, 8> offsets
    {{
        {-1, -1}, // top-left
        {0, -1},  // top
        {1, -1},  // top-right
        {-1, 0},  // left
        {1, 0},   // right
        {-1, 1},  // bottom-left
        {0, 1},   // bottom
        {1, 1}    // bottom-right
    }};

    // Signed coordinates, so a neighbor left of x = 0 is -1 rather than a huge unsigned number.
    const std::int64_t width = image.width;
    const std::int64_t height = image.height;

    for (std::int64_t y = 0; y < height; ++y)
    {
        for (std::int64_t x = 0; x < width; ++x)
        {
            std::uint32_t sum = 0;
            std::uint32_t neighborCount = 0;
            const std::uint32_t pixelValue = image.pixels[std::size_t(y * width + x)];

            for (const auto &offset : offsets)
            {
                const std::int64_t neighborX = x + offset.x;
                const std::int64_t neighborY = y + offset.y;

                if (neighborX < 0 || neighborX >= width || neighborY < 0 || neighborY >= height)
                {
                    continue; // Skip out-of-bounds neighbors
                }

                sum += image.pixels[std::size_t(neighborY * width + neighborX)];
                ++neighborCount;
            }

            if (neighborCount == 0)
            {
                scores.push_back(0); // A lone pixel has nothing to differ from
                continue;
            }

            // Subtract the smaller from the larger so the unsigned result never wraps.
            const std::uint32_t average = sum / neighborCount;
            const std::uint32_t score = average > pixelValue ? average - pixelValue : pixelValue - average;
            scores.push_back(std::uint8_t(score));
        }
    }

    return scores;
}

} // namespace inspector
