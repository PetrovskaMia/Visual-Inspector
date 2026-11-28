#include "imagedocument.h"

#include <QSignalSpy>
#include <QTemporaryDir>
#include <QtTest>

class TestDocument : public QObject
{
    Q_OBJECT
    QTemporaryDir m_dir;

    QUrl write(const QString &name, const QByteArray &bytes)
    {
        QFile file(m_dir.filePath(name));
        if (!file.open(QIODevice::WriteOnly) || file.write(bytes) != bytes.size())
            qFatal("cannot write test file");
        return QUrl::fromLocalFile(file.fileName());
    }

private slots:
    void loadsPgm()
    {
        ImageDocument doc;
        doc.open(write("a.pgm", QByteArray("P5 3 2 255 abcdef")));
        QCOMPARE(doc.status(), ImageDocument::Loading);
        QTRY_COMPARE(doc.status(), ImageDocument::Ready);
        QCOMPARE(doc.imageSize(), QSize(3, 2));
        QCOMPARE(doc.formatName(), QString("PGM"));
        QCOMPARE(doc.pixelText(2, 1), QString("x 2  y 1   gray 102"));
        QVERIFY(doc.pixelText(3, 0).isEmpty());
    }
    void loadsPng()
    {
        QImage image(5, 4, QImage::Format_RGB32);
        image.fill(Qt::red);
        const QString path = m_dir.filePath("b.png");
        QVERIFY(image.save(path));
        ImageDocument doc;
        doc.open(QUrl::fromLocalFile(path));
        QTRY_COMPARE(doc.status(), ImageDocument::Ready);
        QCOMPARE(doc.imageSize(), QSize(5, 4));
        QCOMPARE(doc.formatName(), QString("PNG"));
    }
    void reportsErrors()
    {
        ImageDocument doc;
        doc.open(write("bad.pgm", "P5 9 9 255 short"));
        QTRY_COMPARE(doc.status(), ImageDocument::Error);
        QVERIFY(doc.errorString().contains("ends before"));
        doc.open(write("bad.png", "not an image"));
        QTRY_COMPARE(doc.status(), ImageDocument::Error);
        doc.open(QUrl::fromLocalFile(m_dir.filePath("missing.png")));
        QTRY_COMPARE(doc.status(), ImageDocument::Error);
        QVERIFY(doc.errorString().startsWith("Cannot open"));
        doc.open(QUrl("https://example.com/a.png"));
        QCOMPARE(doc.status(), ImageDocument::Error);
    }
    void newestRequestWins()
    {
        // A slow load followed by a fast one: the slow result must be dropped.
        const QByteArray big = QByteArray("P5 8000 8000 255 ") + QByteArray(64000000, 'a');
        const QUrl slow = write("slow.pgm", big);
        const QUrl fast = write("fast.pgm", "P5 1 1 255 z");
        ImageDocument doc;
        QSignalSpy images(&doc, &ImageDocument::imageChanged);
        doc.open(slow);
        doc.open(fast);
        QTRY_COMPARE(doc.status(), ImageDocument::Ready);
        QThreadPool::globalInstance()->waitForDone();
        QTest::qWait(50);
        QCOMPARE(doc.imageSize(), QSize(1, 1));
        QCOMPARE(images.count(), 1);
    }
    void survivesDestructionWhileLoading()
    {
        const QUrl url = QUrl::fromLocalFile(m_dir.filePath("slow.pgm"));
        {
            ImageDocument doc;
            doc.open(url);
        }
        QThreadPool::globalInstance()->waitForDone();
        QTest::qWait(50);
    }
};

QTEST_GUILESS_MAIN(TestDocument)
#include "tst_document.moc"
