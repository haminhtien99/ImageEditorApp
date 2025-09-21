#include "TransparentDialog.h"

#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFileDialog>
#include <QMessageBox>
#include <QPainter>
#include <QPixmap>

TransparentDialog::TransparentDialog(const QImage &transparentImg, QWidget *parent)
    : QDialog(parent), transparentImage(transparentImg) {

    setWindowTitle("Transparent Image");
    resize(600, 400);

    imageLabel = new QLabel(this);
    imageLabel->setAlignment(Qt::AlignCenter);

    // prepare checkerboard preview
    QImage preview = makeCheckerboard(transparentImage);
    imageLabel->setPixmap(QPixmap::fromImage(preview).scaled(500, 300, Qt::KeepAspectRatio, Qt::SmoothTransformation));

    saveButton = new QPushButton("Save", this);
    rejectButton = new QPushButton("Reject", this);

    connect(saveButton, &QPushButton::clicked, this, &TransparentDialog::onSaveClicked);
    connect(rejectButton, &QPushButton::clicked, this, &TransparentDialog::onRejectClicked);

    QHBoxLayout *btnLayout = new QHBoxLayout;
    btnLayout->addStretch();
    btnLayout->addWidget(saveButton);
    btnLayout->addWidget(rejectButton);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(imageLabel);
    mainLayout->addLayout(btnLayout);

    setLayout(mainLayout);
}

QImage TransparentDialog::makeCheckerboard(const QImage &src) {
    QImage result(src.size(), QImage::Format_ARGB32);
    QPainter p(&result);

    const int size = 10;
    for (int y = 0; y < src.height(); y += size) {
        for (int x = 0; x < src.width(); x += size) {
            QColor color = ((x / size + y / size) % 2 == 0) ?
                           QColor(220, 220, 220) : QColor(255, 255, 255);
            p.fillRect(x, y, size, size, color);
        }
    }

    // draw the transparent image on top
    p.drawImage(0, 0, src);
    p.end();
    return result;
}

void TransparentDialog::onSaveClicked() {
    QString fileName = QFileDialog::getSaveFileName(this, "Save Transparent Image", "",
                                                    "PNG Image (*.png)");
    if (!fileName.isEmpty()) {
        if (!transparentImage.save(fileName, "PNG")) {
            QMessageBox::warning(this, "Save Error", "Failed to save image.");
        } else {
            accept(); // close dialog
        }
    }
}

void TransparentDialog::onRejectClicked() {
    reject();
}
