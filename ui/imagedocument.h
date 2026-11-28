#pragma once
#include "imageloader.h"

#include <QImage>
#include <QObject>
#include <QSize>
#include <QUrl>
#include <QtQml/qqmlregistration.h>

class ImageDocument : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    Q_PROPERTY(Status status READ status NOTIFY changed)
    Q_PROPERTY(QString errorString READ errorString NOTIFY changed)
    Q_PROPERTY(QString fileName READ fileName NOTIFY changed)
    Q_PROPERTY(QString formatName READ formatName NOTIFY changed)
    Q_PROPERTY(QSize imageSize READ imageSize NOTIFY changed)
    Q_PROPERTY(double loadMilliseconds READ loadMilliseconds NOTIFY changed)

public:
    enum Status { Empty, Loading, Ready, Error };
    Q_ENUM(Status)

    using QObject::QObject;

    Status status() const { return m_status; }
    QString errorString() const { return m_error; }
    QString fileName() const { return m_fileName; }
    QString formatName() const { return m_format; }
    QSize imageSize() const { return m_image.size(); }
    double loadMilliseconds() const { return m_loadMs; }
    QImage image() const { return m_image; }

    // Loads on a worker thread. If called again before finishing, only the newest request is shown.
    Q_INVOKABLE void open(const QUrl &url);
    Q_INVOKABLE QString pixelText(int x, int y) const;

signals:
    void changed();
    void imageChanged();

private:
    void finish(quint64 request, const LoadResult &result, double milliseconds);

    Status m_status = Empty;
    QString m_error;
    QString m_fileName;
    QString m_format;
    QImage m_image;
    double m_loadMs = 0;
    quint64 m_request = 0;
};
