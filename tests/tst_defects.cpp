#include "inspector/defects.h"
#include <QtTest>

using namespace inspector;

class TestDefects : public QObject
{
    Q_OBJECT
    private slots:
        void testEmptyImage()
        {
            Image emptyImage;
            emptyImage.width = 0;
            emptyImage.height = 0;
            emptyImage.format = PixelFormat::Gray8;
            auto scores = inspector::imageScore(emptyImage);
            QCOMPARE(scores.size(), std::size_t(0));
        }

        void testInvalidPixelsImage()
        {
            Image invalidImage;
            invalidImage.width = 2;
            invalidImage.height = 2;
            invalidImage.pixels = {0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 5, 5}; // 12 bytes for a 4-pixel gray image
            invalidImage.format = PixelFormat::Gray8; 
            auto scores = inspector::imageScore(invalidImage);
            QCOMPARE(scores.size(), std::size_t(0));
        }

        void testOnePixelImage()
        {
            Image onePixelImage;
            onePixelImage.width = 1;
            onePixelImage.height = 1;
            onePixelImage.pixels = {128}; // 1x1 grayscale image
            onePixelImage.format = PixelFormat::Gray8;
            auto scores = inspector::imageScore(onePixelImage);
            QCOMPARE(scores.size(), std::size_t(1));
            QCOMPARE(scores[0], std::uint8_t(0)); // No neighbors, score should be 0
        }

        void testValidImage()
        {
            Image validImage;
            validImage.width = 3;
            validImage.height = 3;
            validImage.pixels = {
                0, 128, 255,  // Row 0: Black, Gray, White
                64, 128, 192, // Row 1: Dark Gray, Gray, Light Gray
                255, 128, 0   // Row 2: White, Gray, Black
            };
            validImage.format = PixelFormat::Gray8;
            auto scores = inspector::imageScore(validImage);
            QCOMPARE(scores.size(), std::size_t(9));
            // Check some expected scores based on the neighbors
            QCOMPARE(scores[0], std::uint8_t(106)); // Top-left pixel (0) has neighbors 128, 128 and 64, average is 106.67, score is |106.67 - 0| = 106.67, rounded down to 106
            QCOMPARE(scores[4], std::uint8_t(1));  // Center pixel (128) has neighbors 0, 128, 255, 64, 192, 255, 128, 0, average is 127, score is |128 - 127| = 1
            QCOMPARE(scores[8], std::uint8_t(149)); // Bottom-right pixel (0) has neighbors 192, 128 and 128, average is 149.33, score is |149.33 - 0| = 149.33, rounded down to 149
        }

        void testNonGrayscaleImage()
        {
            Image nonGrayImage;
            nonGrayImage.width = 2;
            nonGrayImage.height = 2;
            nonGrayImage.pixels = std::vector<std::uint8_t>(2 * 2 * 3); // valid 2x2 RGB size
            nonGrayImage.format = PixelFormat::Rgb8;
            auto scores = inspector::imageScore(nonGrayImage);
            QCOMPARE(scores.size(), std::size_t(0));
        }
        
        void testFlatImage()
        {
            Image flatImage;
            flatImage.format = PixelFormat::Gray8;
            flatImage.width = 3;
            flatImage.height = 3;
            flatImage.pixels = {
                100, 100, 100,
                100, 100, 100,
                100, 100, 100
            };
            auto scores = inspector::imageScore(flatImage);
            QCOMPARE(scores.size(), std::size_t(9));
            for (const auto &score : scores) {
                QCOMPARE(score, std::uint8_t(0)); // All pixels are the same, so all scores should be 0
            }
        }

        void testSingleRowImage()
        {
            Image singleRowImage;
            singleRowImage.format = PixelFormat::Gray8;
            singleRowImage.width = 5;
            singleRowImage.height = 1;
            singleRowImage.pixels = {10, 30, 30, 0, 50};
            auto scores = inspector::imageScore(singleRowImage);
            QCOMPARE(scores.size(), std::size_t(5));
            // Check expected scores based on the neighbors
            QCOMPARE(scores[0], std::uint8_t(20)); // Neighbors: 30, average: 30, score: |30 - 10| = 20
            QCOMPARE(scores[1], std::uint8_t(10)); // Neighbors: 10, 30, average: 20, score: |20 - 30| = 10
            QCOMPARE(scores[2], std::uint8_t(15)); // Neighbors: 30, 0, average: 15, score: |15 - 30| = 15
            QCOMPARE(scores[3], std::uint8_t(40)); // Neighbors: 30, 50, average: 40, score: |40 - 0| = 40
            QCOMPARE(scores[4], std::uint8_t(50)); // Neighbors: 0, average: 0, score: |0 - 50| = 50
        }

        void testSingleColumnImage()
        {
            Image singleColumnImage;
            singleColumnImage.format = PixelFormat::Gray8;
            singleColumnImage.width = 1;
            singleColumnImage.height = 5;
            singleColumnImage.pixels = {10, 30, 30, 0, 50};
            auto scores = inspector::imageScore(singleColumnImage);
            QCOMPARE(scores.size(), std::size_t(5));
            // Check expected scores based on the neighbors
            QCOMPARE(scores[0], std::uint8_t(20)); // Neighbors: 30, average: 30, score: |30 - 10| = 20
            QCOMPARE(scores[1], std::uint8_t(10)); // Neighbors: 10, 30, average: 20, score: |20 - 30| = 10
            QCOMPARE(scores[2], std::uint8_t(15)); // Neighbors: 30, 0, average: 15, score: |15 - 30| = 15
            QCOMPARE(scores[3], std::uint8_t(40)); // Neighbors: 30, 50, average: 40, score: |40 - 0| = 40
            QCOMPARE(scores[4], std::uint8_t(50)); // Neighbors: 0, average: 0, score: |0 - 50| = 50
        }

        void testBrightCenterImage()
        {
            Image brightCenterImage;
            brightCenterImage.format = PixelFormat::Gray8;
            brightCenterImage.width = 3;
            brightCenterImage.height = 3;
            brightCenterImage.pixels = {
                0, 0, 0,
                0, 255, 0,
                0, 0, 0
            };
            auto scores = inspector::imageScore(brightCenterImage);
            QCOMPARE(scores.size(), std::size_t(9));
            // Check expected scores based on the neighbors
            QCOMPARE(scores[4], std::uint8_t(255)); // Center pixel (255) has neighbors all 0, average is 0, score is |0 - 255| = 255
            QCOMPARE(scores[0], std::uint8_t(85)); // Corner pixel (0) has neighbors 0, 0, 255, average is 85, score is |85 - 0| = 85
        }
};

QTEST_APPLESS_MAIN(TestDefects)
#include "tst_defects.moc"
