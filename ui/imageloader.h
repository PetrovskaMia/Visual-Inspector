#pragma once
#include <QImage>
#include <QString>

struct LoadResult {
    QImage image; // null on failure
    QString format;
    QString error;
};

// Thread-safe. Uses the core parser for PGM/PPM and Qt for everything else.
LoadResult loadImageFile(const QString &path);
