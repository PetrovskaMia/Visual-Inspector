#include "imageloader.h"

#include "inspector/netpbm.h"

#include <QFile>
#include <QImageReader>

namespace {

constexpr qint64 kMaxFileBytes = qint64(inspector::kMaxPixelBytes) + 64 * 1024;

LoadResult failure(const QString &message) { return {QImage(), QString(), message}; }

QImage toQImage(const inspector::Image &source)
{
    const auto stride = qsizetype(source.width * inspector::bytesPerPixel(source.format));
    const auto format = source.format == inspector::PixelFormat::Gray8 ? QImage::Format_Grayscale8
                                                                       : QImage::Format_RGB888;
    // copy() detaches from the parser's buffer, which dies with `source`.
    return QImage(source.pixels.data(), int(source.width), int(source.height), stride, format).copy();
}

} // namespace

LoadResult loadImageFile(const QString &path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly))
        return failure(QStringLiteral("Cannot open file: %1").arg(file.errorString()));
    if (file.size() > kMaxFileBytes)
        return failure(QStringLiteral("File exceeds the size limit"));

    const QByteArray magic = file.peek(2);
    if (magic == "P5" || magic == "P6") {
        const QByteArray bytes = file.read(kMaxFileBytes);
        const auto parsed = inspector::parseNetpbm(
            {reinterpret_cast<const std::uint8_t *>(bytes.constData()), std::size_t(bytes.size())});
        if (const auto *error = std::get_if<inspector::NetpbmError>(&parsed)) {
            const auto text = inspector::describe(*error);
            return failure(QStringLiteral("Invalid image: %1")
                               .arg(QString::fromUtf8(text.data(), qsizetype(text.size()))));
        }
        const QImage image = toQImage(std::get<inspector::Image>(parsed));
        if (image.isNull())
            return failure(QStringLiteral("Not enough memory for this image"));
        return {image, magic == "P5" ? QStringLiteral("PGM") : QStringLiteral("PPM"), QString()};
    }

    QImageReader reader(&file);
    reader.setDecideFormatFromContent(true);
    reader.setAutoTransform(true);
    const QSize size = reader.size();
    if (size.width() > int(inspector::kMaxDimension) || size.height() > int(inspector::kMaxDimension))
        return failure(QStringLiteral("Image exceeds the size limit"));
    const QString format = QString::fromLatin1(reader.format()).toUpper();
    const QImage image = reader.read();
    if (image.isNull())
        return failure(QStringLiteral("Invalid image: %1").arg(reader.errorString()));
    if (image.width() > int(inspector::kMaxDimension) || image.height() > int(inspector::kMaxDimension))
        return failure(QStringLiteral("Image exceeds the size limit"));
    return {image, format, QString()};
}
