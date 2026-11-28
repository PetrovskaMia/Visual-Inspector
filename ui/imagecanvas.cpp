#include "imagecanvas.h"

#include <QQuickWindow>
#include <QSGImageNode>
#include <QtMath>

ImageCanvas::ImageCanvas(QQuickItem *parent) : QQuickItem(parent)
{
    setFlag(ItemHasContents);
    setClip(true);
}

void ImageCanvas::setDocument(ImageDocument *document)
{
    if (m_document == document)
        return;
    if (m_document)
        m_document->disconnect(this);
    m_document = document;
    if (m_document)
        connect(m_document, &ImageDocument::imageChanged, this, &ImageCanvas::onImageChanged);
    emit documentChanged();
    onImageChanged();
}

void ImageCanvas::onImageChanged()
{
    m_image = m_document ? m_document->image() : QImage();
    m_textureDirty = true;
    fit();
}

void ImageCanvas::fit()
{
    m_fitted = true;
    if (!m_image.isNull() && width() > 0 && height() > 0) {
        m_zoom = qMin(width() / m_image.width(), height() / m_image.height());
        m_offset = QPointF((width() - m_image.width() * m_zoom) / 2, (height() - m_image.height() * m_zoom) / 2);
    }
    refresh();
}

void ImageCanvas::zoomAt(QPointF position, qreal factor)
{
    if (m_image.isNull() || factor <= 0)
        return;
    const qreal zoom = qBound(0.01, m_zoom * factor, 64.0);
    // Keep the image point under the cursor where it is.
    m_offset = position - (position - m_offset) * (zoom / m_zoom);
    m_zoom = zoom;
    m_fitted = false;
    refresh();
}

void ImageCanvas::panBy(QPointF delta)
{
    if (m_image.isNull())
        return;
    m_offset += delta;
    m_fitted = false;
    refresh();
}

QPoint ImageCanvas::imagePoint(QPointF position) const
{
    const QPointF p = (position - m_offset) / m_zoom;
    return {qFloor(p.x()), qFloor(p.y())};
}

void ImageCanvas::refresh()
{
    emit viewChanged();
    update();
}

void ImageCanvas::geometryChange(const QRectF &newGeometry, const QRectF &oldGeometry)
{
    QQuickItem::geometryChange(newGeometry, oldGeometry);
    if (m_fitted && newGeometry.size() != oldGeometry.size())
        fit();
}

// Runs on the render thread while the GUI thread is blocked, so reading members is safe.
QSGNode *ImageCanvas::updatePaintNode(QSGNode *oldNode, UpdatePaintNodeData *)
{
    auto *node = static_cast<QSGImageNode *>(oldNode);
    if (m_image.isNull()) {
        delete node;
        return nullptr;
    }
    if (!node) {
        node = window()->createImageNode();
        node->setOwnsTexture(true);
        m_textureDirty = true;
    }
    if (m_textureDirty) {
        node->setTexture(window()->createTextureFromImage(m_image));
        node->setSourceRect(QRectF(QPointF(0, 0), QSizeF(m_image.size())));
        m_textureDirty = false;
    }
    node->setFiltering(m_zoom >= 2 ? QSGTexture::Nearest : QSGTexture::Linear);
    node->setRect(QRectF(m_offset, QSizeF(m_image.size()) * m_zoom));
    return node;
}
