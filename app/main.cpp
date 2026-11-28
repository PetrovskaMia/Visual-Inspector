#include <QDir>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlExtensionPlugin>
#include <QUrl>

Q_IMPORT_QML_PLUGIN(VisualInspectorPlugin)

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    QGuiApplication::setApplicationName(QStringLiteral("Visual Inspector"));

    QQmlApplicationEngine engine;
    engine.addImportPath(QStringLiteral("qrc:/qt/qml"));
    const QStringList args = QGuiApplication::arguments();
    if (args.size() > 1) {
        const QUrl file = QUrl::fromLocalFile(QDir::current().absoluteFilePath(args.at(1)));
        engine.setInitialProperties({{QStringLiteral("initialFile"), file}});
    }
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreationFailed, &app,
                     [] { QCoreApplication::exit(1); }, Qt::QueuedConnection);
    engine.load(QUrl(QStringLiteral("qrc:/qt/qml/VisualInspector/Main.qml")));
    return QGuiApplication::exec();
}
