#include "ImageView.h"

#include <QGraphicsScene>
#include <QGraphicsPixmapItem>
#include <QRubberBand>
#include <QWheelEvent>
#include <QMouseEvent>
#include <QPixmap>
#include <QDebug>

ImageView::ImageView(QWidget *parent)
    : QGraphicsView(parent),
      m_scene(new QGraphicsScene(this)),
      m_pixmapItem(nullptr),
      m_rubberBand(new QRubberBand(QRubberBand::Rectangle, this)),
      m_scaleFactor(1.0),
      m_cropMode(false)
{
    setScene(m_scene);
    setDragMode(QGraphicsView::ScrollHandDrag);
    setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    setResizeAnchor(QGraphicsView::AnchorUnderMouse);
    setViewportUpdateMode(QGraphicsView::SmartViewportUpdate);
    m_rubberBand->hide();
}

void ImageView::setImage(const QImage &image)
{
    m_currentImage = image;
    m_scene->clear();
    m_pixmapItem = m_scene->addPixmap(QPixmap::fromImage(m_currentImage));
    m_scene->setSceneRect(m_pixmapItem->boundingRect());

    // fit to view initially
    fitInView(m_scene->sceneRect(), Qt::KeepAspectRatio);
    m_scaleFactor = 1.0;

    // exit crop mode and hide rubberband
    m_cropMode = false;
    m_rubberBand->hide();
    setDragMode(QGraphicsView::ScrollHandDrag);
}

void ImageView::enableCropMode(bool enable)
{
    m_cropMode = enable;
    if (m_cropMode) {
        // disable panning while cropping
        setDragMode(QGraphicsView::NoDrag);
        m_rubberBand->hide();
    } else {
        setDragMode(QGraphicsView::ScrollHandDrag);
        m_rubberBand->hide();
    }
}

QRect ImageView::currentCropArea() const
{
    return m_cropRectImage;
}

void ImageView::wheelEvent(QWheelEvent *event)
{
    // use modern API angleDelta()
    const int deltaY = event->angleDelta().y();
    if (deltaY == 0) {
        QGraphicsView::wheelEvent(event);
        return;
    }

    const double factor = (deltaY > 0) ? 1.25 : 0.8;
    scale(factor, factor);
    m_scaleFactor *= factor;
    event->accept();
}

void ImageView::mousePressEvent(QMouseEvent *event)
{
    if (m_cropMode && event->button() == Qt::LeftButton) {
        // start rubber band in viewport coords
        m_rubberOrigin = event->pos();
        m_rubberBand->setGeometry(QRect(m_rubberOrigin, QSize()));
        m_rubberBand->show();
        return; // don't pass to base (no panning)
    }

    // default behaviour (panning, selection, etc.)
    QGraphicsView::mousePressEvent(event);
}

void ImageView::mouseMoveEvent(QMouseEvent *event)
{
    if (m_cropMode && m_rubberBand->isVisible()) {
        // free rectangle: allow any aspect ratio
        QRect r(m_rubberOrigin, event->pos());
        m_rubberBand->setGeometry(r.normalized());
        return;
    }

    QGraphicsView::mouseMoveEvent(event);
}

void ImageView::mouseReleaseEvent(QMouseEvent *event)
{
    if (m_cropMode && event->button() == Qt::LeftButton && m_rubberBand->isVisible()) {
        QRect rubberViewportRect = m_rubberBand->geometry(); // viewport coordinates
        m_rubberBand->hide();

        // Map viewport rectangle to scene coordinates (image coordinates)
        QPointF topLeftScene = mapToScene(rubberViewportRect.topLeft());
        QPointF bottomRightScene = mapToScene(rubberViewportRect.bottomRight());
        QRectF sceneRectF(topLeftScene, bottomRightScene);
        sceneRectF = sceneRectF.normalized();

        // Intersect selection with pixmap bounds
        if (m_pixmapItem) {
            QRectF pixRect = m_pixmapItem->boundingRect();
            QRectF intersected = sceneRectF.intersected(pixRect);
            if (intersected.isValid() && !intersected.isEmpty()) {
                // Convert to integer image pixel rect
                QRect imageRect = intersected.toAlignedRect();
                // Clip to image rect
                QRect imageBounds = QRect(QPoint(0,0), m_currentImage.size());
                imageRect = imageRect.intersected(imageBounds);

                if (imageRect.isValid() && !imageRect.isEmpty()) {
                    m_cropRectImage = imageRect;
                    // emit the cropCompleted in image pixel coords
                    enableCropMode(false); // exit crop mode
                    emit cropCompleted(m_cropRectImage);
                    return;
                }
            }
        }

        // invalid selection: just exit crop mode
        enableCropMode(false);
        return;
    }

    QGraphicsView::mouseReleaseEvent(event);
}
