#pragma once

#include <QGraphicsView>
#include <QRect>

class QGraphicsScene;
class QGraphicsPixmapItem;
class QRubberBand;

class ImageView : public QGraphicsView {
    Q_OBJECT

public:
    explicit ImageView(QWidget *parent = nullptr);
    ~ImageView() override = default;

    // Set the image to display (image coordinates = pixels)
    void setImage(const QImage &image);

    // Enable or disable crop mode (user can draw a rectangle)
    void enableCropMode(bool enable);

    // Current crop rectangle in image pixel coordinates (if any)
    QRect currentCropArea() const;

signals:
    // Emitted when user finished drawing a crop rectangle.
    // QRect is in image pixel coordinates (origin at top-left of the image).
    void cropCompleted(const QRect &imageRect);

protected:
    // zoom with wheel
    void wheelEvent(QWheelEvent *event) override;

    // mouse for crop rectangle / panning
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    QGraphicsScene *m_scene = nullptr;
    QGraphicsPixmapItem *m_pixmapItem = nullptr;
    QImage m_currentImage;
    double m_scaleFactor = 1.0;

    // rubber-band cropping
    QRubberBand *m_rubberBand = nullptr;
    QPoint m_rubberOrigin;       // in viewport coordinates
    QRect m_cropRectImage;       // crop rect in image pixel coords
    bool m_cropMode = false;
};
