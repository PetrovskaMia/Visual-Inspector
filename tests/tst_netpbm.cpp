#include "inspector/netpbm.h"

#include <QtTest>
#include <string>

using namespace inspector;

namespace {
auto parse(const std::string &s)
{
    return parseNetpbm({reinterpret_cast<const std::uint8_t *>(s.data()), s.size()});
}
} // namespace

class TestNetpbm : public QObject
{
    Q_OBJECT
private slots:
    void parsesGray()
    {
        const auto result = parse("P5\n# a comment\n3 2\n255\nabcdef");
        QVERIFY(std::holds_alternative<Image>(result));
        const auto &image = std::get<Image>(result);
        QCOMPARE(image.width, 3u);
        QCOMPARE(image.height, 2u);
        QCOMPARE(image.pixels.size(), std::size_t(6));
        QCOMPARE(image.pixels.back(), std::uint8_t('f'));
    }
    void parsesColor()
    {
        const auto result = parse("P6 1 1 255 rgb");
        QVERIFY(std::holds_alternative<Image>(result));
        QCOMPARE(std::get<Image>(result).format, PixelFormat::Rgb8);
    }
    void keepsWhitespacePixels()
    {
        // The first pixel is a newline and must not be eaten as a separator.
        const auto result = parse("P5 2 1 255 \nA");
        QVERIFY(std::holds_alternative<Image>(result));
        QCOMPARE(std::get<Image>(result).pixels.front(), std::uint8_t('\n'));
    }
    void rejectsBadInput_data()
    {
        QTest::addColumn<QByteArray>("input");
        QTest::addColumn<int>("error");
        const auto row = [](const char *name, const char *input, NetpbmError e) {
            QTest::newRow(name) << QByteArray(input) << int(e);
        };
        row("empty", "", NetpbmError::BadMagic);
        row("ascii variant", "P2 1 1 255 0", NetpbmError::BadMagic);
        row("missing separator", "P53 2 255 abcdef", NetpbmError::BadHeader);
        row("negative width", "P5 -1 2 255 a", NetpbmError::BadHeader);
        row("number overflow", "P5 99999999999999999999 1 255 a", NetpbmError::BadHeader);
        row("header only", "P5 1 1 255", NetpbmError::BadHeader);
        row("16-bit", "P5 1 1 65535 ab", NetpbmError::UnsupportedDepth);
        row("zero width", "P5 0 1 255 a", NetpbmError::BadDimensions);
        row("dimension limit", "P5 16385 1 255 a", NetpbmError::TooLarge);
        row("byte limit", "P6 16384 16384 255 a", NetpbmError::TooLarge);
        row("truncated", "P5 2 2 255 abc", NetpbmError::Truncated);
    }
    void rejectsBadInput()
    {
        QFETCH(QByteArray, input);
        QFETCH(int, error);
        const auto result = parse(input.toStdString());
        QVERIFY(std::holds_alternative<NetpbmError>(result));
        QCOMPARE(int(std::get<NetpbmError>(result)), error);
    }
    void everyPrefixFails()
    {
        const std::string full = "P6\n2 2\n255\n0123456789ab";
        for (std::size_t n = 0; n < full.size(); ++n)
            QVERIFY(std::holds_alternative<NetpbmError>(parse(full.substr(0, n))));
        QVERIFY(std::holds_alternative<Image>(parse(full)));
    }
};

QTEST_APPLESS_MAIN(TestNetpbm)
#include "tst_netpbm.moc"
