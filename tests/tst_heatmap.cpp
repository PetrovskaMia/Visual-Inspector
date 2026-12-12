#include "inspector/heatmap.h"
#include <QtTest>

#include <array>

using namespace inspector;

namespace {

constexpr std::array<std::uint8_t, 4> kTransparent{0, 0, 0, 0};

std::array<std::uint8_t, 4> visible(std::uint8_t green)
{
    return {255, green, 0, kOverlayAlpha};
}

// Compares the 4 channels of one pixel, so a failure names the exact pixel and channel.
void comparePixel(const std::vector<std::uint8_t> &rgba, std::size_t pixel, const std::array<std::uint8_t, 4> &expected)
{
    QVERIFY2(rgba.size() >= (pixel + 1) * 4, "pixel index out of range");
    for (std::size_t channel = 0; channel < 4; ++channel) {
        QCOMPARE(rgba[pixel * 4 + channel], expected[channel]);
    }
}

} // namespace

class TestHeatmap : public QObject
{
    Q_OBJECT
private slots:
    void testEmptyInput()
    {
        const std::vector<std::uint8_t> scores;
        QCOMPARE(scoresToRgba(scores, 100).size(), std::size_t(0));
    }

    void testOutputSize()
    {
        const std::vector<std::uint8_t> scores{0, 50, 100, 150, 200, 255, 7};
        QCOMPARE(scoresToRgba(scores, 100).size(), scores.size() * 4);
    }

    void testScoreAtThresholdIsYellow()
    {
        // The rule: the threshold is the first defect score, so it is colored (yellow).
        const std::vector<std::uint8_t> scores{99, 100};
        const auto rgba = scoresToRgba(scores, 100);
        comparePixel(rgba, 0, kTransparent); // 99 < 100
        comparePixel(rgba, 1, visible(255)); // 255 * 155 / 155 = 255
    }

    void testJustAboveThresholdIsNearlyYellow()
    {
        // 255 * (255 - 101) / (255 - 100) = 39270 / 155 = 253
        const std::vector<std::uint8_t> scores{101};
        comparePixel(scoresToRgba(scores, 100), 0, visible(253));
    }

    void testMaxScoreIsRed()
    {
        const std::vector<std::uint8_t> scores{255};
        comparePixel(scoresToRgba(scores, 100), 0, visible(0));
    }

    void testGradient()
    {
        // threshold 10, divisor 245: green = 255 * (255 - score) / 245, truncated
        const std::vector<std::uint8_t> scores{0, 9, 10, 50, 100, 150, 200, 255};
        const auto rgba = scoresToRgba(scores, 10);
        comparePixel(rgba, 0, kTransparent); // 0 < 10
        comparePixel(rgba, 1, kTransparent); // 9 < 10
        comparePixel(rgba, 2, visible(255)); // 62475 / 245 = 255, first colored score
        comparePixel(rgba, 3, visible(213)); // 52275 / 245 = 213.4
        comparePixel(rgba, 4, visible(161)); // 39525 / 245 = 161.3
        comparePixel(rgba, 5, visible(109)); // 26775 / 245 = 109.3
        comparePixel(rgba, 6, visible(57));  // 14025 / 245 = 57.2
        comparePixel(rgba, 7, visible(0));   // 0 / 245 = 0
    }

    void testGreenNeverIncreases()
    {
        // Higher score must never look "more yellow" than a lower one.
        std::vector<std::uint8_t> scores(256);
        for (std::size_t i = 0; i < scores.size(); ++i) {
            scores[i] = std::uint8_t(i);
        }
        const auto rgba = scoresToRgba(scores, 40);
        for (std::size_t i = 41; i < scores.size(); ++i) { // 40 is the first colored score
            QVERIFY2(rgba[i * 4 + 1] <= rgba[(i - 1) * 4 + 1], "green increased with the score");
        }
    }

    void testThreshold255OnlyMaxScore()
    {
        // The division-by-zero trap: 255 - threshold is 0 here.
        const std::vector<std::uint8_t> scores{0, 128, 254, 255};
        const auto rgba = scoresToRgba(scores, 255);
        comparePixel(rgba, 0, kTransparent);
        comparePixel(rgba, 1, kTransparent);
        comparePixel(rgba, 2, kTransparent);
        comparePixel(rgba, 3, visible(0)); // pure red, no 0/0
    }

    void testThreshold254()
    {
        // Smallest non-zero divisor: 255 - 254 = 1.
        const std::vector<std::uint8_t> scores{253, 254, 255};
        const auto rgba = scoresToRgba(scores, 254);
        comparePixel(rgba, 0, kTransparent); // 253 < 254
        comparePixel(rgba, 1, visible(255)); // 255 * 1 / 1 = 255
        comparePixel(rgba, 2, visible(0));   // 0 / 1 = 0
    }

    void testThreshold0ColorsEverything()
    {
        // Every score is >= 0, so every pixel is colored, even score 0.
        const std::vector<std::uint8_t> scores{0, 1, 255};
        const auto rgba = scoresToRgba(scores, 0);
        comparePixel(rgba, 0, visible(255)); // 255 * 255 / 255 = 255
        comparePixel(rgba, 1, visible(254)); // 255 * 254 / 255 = 254
        comparePixel(rgba, 2, visible(0));
    }
};

QTEST_APPLESS_MAIN(TestHeatmap)
#include "tst_heatmap.moc"
