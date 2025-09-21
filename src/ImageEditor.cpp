#include "ImageEditor.h"
#include <QColor>
#include <QFileInfo>
#include <QPainter>

namespace ImageEditor {

// Crop region from image
QImage crop(const QImage &input, const QRect &region) {
    if (input.isNull() || !region.isValid()) {
        return QImage();
    }
    return input.copy(region.intersected(input.rect()));
}

// Replace region with another image (resized to fit)
QImage replaceRegion(const QImage &base, const QRect &region, const QImage &replacement) {
    if (base.isNull() || replacement.isNull() || !region.isValid()) {
        return base;
    }

    QImage result = base.convertToFormat(QImage::Format_ARGB32);
    QImage scaledReplacement = replacement.scaled(region.size(), Qt::KeepAspectRatio, Qt::SmoothTransformation);

    QPainter painter(&result);
    painter.drawImage(region.topLeft(), scaledReplacement);
    painter.end();

    return result;
}

// Make near-white background transparent (signature-like effect)
QImage makeTransparent(const QImage &input) {
    QImage transparent = input.convertToFormat(QImage::Format_ARGB32);

    for (int y = 0; y < transparent.height(); ++y) {
        QRgb *scan = reinterpret_cast<QRgb *>(transparent.scanLine(y));
        for (int x = 0; x < transparent.width(); ++x) {
            QColor c = QColor::fromRgba(scan[x]);
            // Treat almost-white pixels as background
            if (c.red() > 240 && c.green() > 240 && c.blue() > 240) {
                c.setAlpha(0);   // transparent
            } else {
                c.setAlpha(255); // opaque
            }
            scan[x] = c.rgba();
        }
    }

    return transparent;
}

// Save image (force PNG for transparency support)
bool saveImage(const QImage &image, const QString &filePath) {
    if (image.isNull()) {
        return false;
    }

    QString path = filePath;
    QFileInfo info(path);
    if (info.suffix().toLower() != "png") {
        path += ".png"; // enforce PNG extension
    }

    return image.save(path, "PNG");
}

} // namespace ImageEditor
