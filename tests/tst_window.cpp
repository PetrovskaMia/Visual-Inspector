#include "imagecanvas.h"

#include <QQmlApplicationEngine>
#include <QQmlExtensionPlugin>
#include <QQuickWindow>
#include <QTemporaryDir>
#include <QtTest>

Q_IMPORT_QML_PLUGIN(VisualInspectorPlugin)

class TestWindow : public QObject
{
    Q_OBJECT
private slots:
    void showsImage()
    {
        QTemporaryDir dir;
        const QString path = dir.filePath("red.png");
        QImage red(40, 30, QImage::Format_RGB32);
        red.fill(Qt::red);
        QVERIFY(red.save(path));

        QQmlApplicationEngine engine;
        engine.addImportPath("qrc:/qt/qml");
        QSignalSpy warnings(&engine, &QQmlEngine::warnings);
        engine.setInitialProperties({{"initialFile", QUrl::fromLocalFile(path)}});
        engine.load(QUrl("qrc:/qt/qml/VisualInspector/Main.qml"));
        QCOMPARE(engine.rootObjects().size(), 1);
        auto *window = qobject_cast<QQuickWindow *>(engine.rootObjects().constFirst());
        QVERIFY(window);
        auto *doc = window->property("document").value<ImageDocument *>();
        QVERIFY(doc);
        QTRY_COMPARE(doc->status(), ImageDocument::Ready);

        const QImage shot = window->grabWindow();
        QVERIFY(!shot.isNull());
        QCOMPARE(shot.pixelColor(shot.width() / 2, shot.height() / 2), QColor(Qt::red));
        QCOMPARE(warnings.count(), 0);
    }
    void zoomKeepsPointUnderCursor()
    {
        QTemporaryDir dir;
        const QString path = dir.filePath("a.png");
        QImage image(100, 50, QImage::Format_RGB32);
        image.fill(Qt::blue);
        QVERIFY(image.save(path));
        ImageDocument doc;
        ImageCanvas canvas;
        canvas.setSize(QSizeF(400, 400));
        canvas.setDocument(&doc);
        doc.open(QUrl::fromLocalFile(path));
        QTRY_COMPARE(doc.status(), ImageDocument::Ready);
        QCOMPARE(canvas.zoom(), 4.0);

        const QPointF cursor(130, 190);
        const QPoint before = canvas.imagePoint(cursor);
        canvas.zoomAt(cursor, 2);
        QCOMPARE(canvas.zoom(), 8.0);
        QCOMPARE(canvas.imagePoint(cursor), before);
        canvas.fit();
        QCOMPARE(canvas.zoom(), 4.0);
    }
};

QTEST_MAIN(TestWindow)
#include "tst_window.moc"
