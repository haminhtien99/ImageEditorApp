#pragma once
#include <QImage>
#include <QRect>

namespace ImageEditor {

// Crop the given region from the image
QImage crop(const QImage &input, const QRect &region);

// Replace the region in base image with replacement image (resized to fit region)
QImage replaceRegion(const QImage &base, const QRect &region, const QImage &replacement);

// Make white/near-white pixels transparent (used for signature-like effect)
QImage makeTransparent(const QImage &input);

// Save image to file (always PNG to preserve transparency)
bool saveImage(const QImage &image, const QString &filePath);

} // namespace ImageEditor
