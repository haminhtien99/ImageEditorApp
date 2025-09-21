#include "CropDialog.h"
#include "TransparentDialog.h"
#include "ReplaceDialog.h"
#include "ImageEditor.h"

#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFileDialog>
#include <QMessageBox>
#include <QPixmap>

CropDialog::CropDialog(const QImage &image, const QRect &rect, QWidget *parent)
    : QDialog(parent), cropRect(rect) {

    setWindowTitle("Crop Options");
    resize(500, 400);

    // Extract cropped image safely
    croppedImage = image.copy(rect.intersected(image.rect()));

    // Preview label
    previewLabel = new QLabel(this);
    previewLabel->setAlignment(Qt::AlignCenter);
    previewLabel->setPixmap(QPixmap::fromImage(croppedImage)
                                .scaled(400, 250, Qt::KeepAspectRatio, Qt::SmoothTransformation));

    // Buttons
    replaceButton = new QPushButton("Replace with", this);
    redrawButton = new QPushButton("Redraw", this);
    saveButton = new QPushButton("Save", this);
    transparentButton = new QPushButton("Transparent", this);

    // Set smaller size
    replaceButton->setFixedWidth(90);
    redrawButton->setFixedWidth(90);
    saveButton->setFixedWidth(90);
    transparentButton->setFixedWidth(90);

    connect(replaceButton, &QPushButton::clicked, this, &CropDialog::onReplaceClicked);
    connect(redrawButton, &QPushButton::clicked, this, &CropDialog::onRedrawClicked);
    connect(saveButton, &QPushButton::clicked, this, &CropDialog::onSaveClicked);
    connect(transparentButton, &QPushButton::clicked, this, &CropDialog::onTransparentClicked);

    // Layout
    QHBoxLayout *buttonLayout = new QHBoxLayout;
    buttonLayout->addStretch();
    buttonLayout->addWidget(replaceButton);
    buttonLayout->addWidget(redrawButton);
    buttonLayout->addWidget(saveButton);
    buttonLayout->addWidget(transparentButton);
    buttonLayout->addStretch();

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(previewLabel);
    mainLayout->addLayout(buttonLayout);

    setLayout(mainLayout);
}

void CropDialog::onReplaceClicked() {
    // Show replace dialog with cropped image
    ReplaceDialog replaceDialog(croppedImage, this);
    int result = replaceDialog.exec();

    if (result == QDialog::Accepted) {
        // user confirmed replacement
        QImage replacement = replaceDialog.getReplacementImage();
        emit replaceWith(cropRect, replacement);
        accept(); // close crop dialog only after Apply
    }
}

void CropDialog::onRedrawClicked() {
    emit redrawRequested();
    accept();
}

void CropDialog::onSaveClicked() {
    QString fileName = QFileDialog::getSaveFileName(this, "Save Cropped Image", "",
                                                    "PNG Image (*.png);;JPEG Image (*.jpg *.jpeg)");
    if (!fileName.isEmpty()) {
        if (!croppedImage.save(fileName)) {
            QMessageBox::warning(this, "Save Error", "Failed to save cropped image.");
        } else {
            accept();
        }
    }
}

void CropDialog::onTransparentClicked() {
    QImage transparent = ImageEditor::makeTransparent(croppedImage);

    TransparentDialog td(transparent, this);
    int result = td.exec();

    if (result == QDialog::Accepted) {
        // If user saved transparent image, close crop dialog too
        accept();
    }
}
