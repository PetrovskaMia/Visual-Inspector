#pragma once
#include "imagedocument.h"

#include <QPointF>
#include <QPointer>
#include <QQuickItem>

// Draws a document's image with pan and zoom.
class ImageCanvas : public QQuickItem
{
    Q_OBJECT
    QML_ELEMENT
    Q_PROPERTY(ImageDocument *document READ document WRITE setDocument NOTIFY documentChanged)
    Q_PROPERTY(qreal zoom READ zoom NOTIFY viewChanged)

public:
    explicit ImageCanvas(QQuickItem *parent = nullptr);

    ImageDocument *document() const { return m_document; }
    void setDocument(ImageDocument *document);
    qreal zoom() const { return m_zoom; }

    Q_INVOKABLE void fit();
    Q_INVOKABLE void zoomAt(QPointF position, qreal factor);
    Q_INVOKABLE void panBy(QPointF delta);
    Q_INVOKABLE QPoint imagePoint(QPointF position) const;

signals:
    void documentChanged();
    void viewChanged();

protected:
    QSGNode *updatePaintNode(QSGNode *oldNode, UpdatePaintNodeData *) override;
    void geometryChange(const QRectF &newGeometry, const QRectF &oldGeometry) override;

private:
    void onImageChanged();
    void refresh();

    QPointer<ImageDocument> m_document;
    QImage m_image;
    QPointF m_offset;
    qreal m_zoom = 1;
    bool m_fitted = true;
    bool m_textureDirty = false;
};
