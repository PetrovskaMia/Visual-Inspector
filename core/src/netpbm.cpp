#include "inspector/netpbm.h"

#include <limits>
#include <optional>

namespace inspector {
namespace {

bool isSpace(std::uint8_t c) { return c == ' ' || (c >= '\t' && c <= '\r'); }

class Reader {
public:
    explicit Reader(std::span<const std::uint8_t> bytes) : m_bytes(bytes) {}

    bool atEnd() const { return m_pos >= m_bytes.size(); }
    std::span<const std::uint8_t> rest() const { return m_bytes.subspan(m_pos); }

    std::optional<std::uint8_t> next()
    {
        if (atEnd())
            return std::nullopt;
        return m_bytes[m_pos++];
    }

    // Skips whitespace and '#' comments; at least one whitespace byte or comment must be present.
    bool skipSeparator()
    {
        const std::size_t start = m_pos;
        while (!atEnd()) {
            if (isSpace(m_bytes[m_pos])) {
                ++m_pos;
            } else if (m_bytes[m_pos] == '#') {
                while (!atEnd() && m_bytes[m_pos] != '\n' && m_bytes[m_pos] != '\r')
                    ++m_pos;
            } else {
                break;
            }
        }
        return m_pos > start;
    }

    std::optional<std::uint32_t> readNumber()
    {
        std::uint64_t value = 0;
        const std::size_t start = m_pos;
        while (!atEnd() && m_bytes[m_pos] >= '0' && m_bytes[m_pos] <= '9') {
            value = value * 10 + (m_bytes[m_pos++] - '0');
            if (value > std::numeric_limits<std::uint32_t>::max())
                return std::nullopt;
        }
        if (m_pos == start)
            return std::nullopt;
        return static_cast<std::uint32_t>(value);
    }

private:
    std::span<const std::uint8_t> m_bytes;
    std::size_t m_pos = 0;
};

} // namespace

std::string_view describe(NetpbmError error)
{
    switch (error) {
    case NetpbmError::BadMagic: return "not a binary PGM or PPM file";
    case NetpbmError::BadHeader: return "malformed header";
    case NetpbmError::UnsupportedDepth: return "only 8-bit images with maximum value 255 are supported";
    case NetpbmError::BadDimensions: return "image width or height is zero";
    case NetpbmError::TooLarge: return "image exceeds the size limit";
    case NetpbmError::Truncated: return "file ends before all pixels were read";
    }
    return "unknown error";
}

std::variant<Image, NetpbmError> parseNetpbm(std::span<const std::uint8_t> bytes)
{
    Reader reader(bytes);
    if (reader.next() != 'P')
        return NetpbmError::BadMagic;
    const auto kind = reader.next();
    if (kind != '5' && kind != '6')
        return NetpbmError::BadMagic;

    std::uint32_t fields[3] = {}; // width, height, maximum value
    for (auto &field : fields) {
        if (!reader.skipSeparator())
            return NetpbmError::BadHeader;
        const auto number = reader.readNumber();
        if (!number)
            return NetpbmError::BadHeader;
        field = *number;
    }
    // Exactly one whitespace byte separates the header from the pixels.
    const auto separator = reader.next();
    if (!separator || !isSpace(*separator))
        return NetpbmError::BadHeader;

    Image image;
    image.width = fields[0];
    image.height = fields[1];
    image.format = kind == '5' ? PixelFormat::Gray8 : PixelFormat::Rgb8;
    if (fields[2] != 255)
        return NetpbmError::UnsupportedDepth;
    if (image.width == 0 || image.height == 0)
        return NetpbmError::BadDimensions;
    if (image.width > kMaxDimension || image.height > kMaxDimension)
        return NetpbmError::TooLarge;

    // Cannot overflow: both dimensions are at most 16384 and there are at most 3 channels.
    const std::size_t size = std::size_t{image.width} * image.height * bytesPerPixel(image.format);
    if (size > kMaxPixelBytes)
        return NetpbmError::TooLarge;
    const auto raster = reader.rest();
    if (raster.size() < size)
        return NetpbmError::Truncated;
    image.pixels.assign(raster.begin(), raster.begin() + static_cast<std::ptrdiff_t>(size));
    return image;
}

} // namespace inspector
