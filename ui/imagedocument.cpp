#include "imagedocument.h"

#include <QElapsedTimer>
#include <QFileInfo>
#include <QtConcurrent>
#include <QFutureWatcher>

void ImageDocument::open(const QUrl &url)
{
    const quint64 request = ++m_request;
    m_fileName = url.fileName();
    m_error.clear();
    m_status = Loading;
    emit changed();

    if (!url.isLocalFile()) {
        finish(request, {QImage(), QString(), QStringLiteral("Only local files can be opened")}, 0);
        return;
    }

    using Timed = std::pair<LoadResult, double>;

    QFuture<Timed> future = QtConcurrent::run([path = url.toLocalFile()]() -> Timed {
        QElapsedTimer timer;
        timer.start();
        LoadResult result = loadImageFile(path);
        return {std::move(result), double(timer.nsecsElapsed()) / 1e6};
    });

    auto *watcher = new QFutureWatcher<Timed>(this);
    connect(watcher, &QFutureWatcher<Timed>::finished, this, [this, request, watcher]() {
        const Timed timed = watcher->result();
        finish(request, timed.first, timed.second);
        watcher->deleteLater();
    });
    watcher->setFuture(future);
}

void ImageDocument::finish(quint64 request, const LoadResult &result, double milliseconds)
{
    if (request != m_request)
        return; // A newer open() replaced this one.
    m_image = result.image;
    m_format = result.format;
    m_error = result.error;
    m_loadMs = milliseconds;
    m_status = m_image.isNull() ? Error : Ready;
    emit imageChanged();
    emit changed();
}

QString ImageDocument::pixelText(int x, int y) const
{
    if (!m_image.valid(x, y))
        return {};
    const QColor c = m_image.pixelColor(x, y);
    if (m_image.isGrayscale() && m_image.format() == QImage::Format_Grayscale8)
        return QStringLiteral("x %1  y %2   gray %3").arg(x).arg(y).arg(c.red());
    return QStringLiteral("x %1  y %2   rgb %3 %4 %5").arg(x).arg(y).arg(c.red()).arg(c.green()).arg(c.blue());
}
