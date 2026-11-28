#pragma once
#include "inspector/image.h"

#include <span>
#include <string_view>
#include <variant>

namespace inspector {

enum class NetpbmError { BadMagic, BadHeader, UnsupportedDepth, BadDimensions, TooLarge, Truncated };

std::string_view describe(NetpbmError error);

// Parses binary PGM (P5) and PPM (P6) with a maximum value of 255.
// Input is untrusted: every read is bounds-checked and sizes are validated before allocating.
std::variant<Image, NetpbmError> parseNetpbm(std::span<const std::uint8_t> bytes);

} // namespace inspector
