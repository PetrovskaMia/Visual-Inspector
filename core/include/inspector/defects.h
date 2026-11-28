#pragma once
#include "inspector/image.h"

#include <cstdint>
#include <vector>

namespace inspector {

// Scores each pixel by how much it differs from the average of its up to 8 neighbors.
// Returns one score per pixel (same order as image.pixels), or an empty vector if the
// image is not a valid grayscale image. A pixel with no neighbors scores 0.
std::vector<std::uint8_t> imageScore(const Image &image);

} // namespace inspector
