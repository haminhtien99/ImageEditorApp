#include "ReplaceDialog.h"

#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFileDialog>
#include <QMessageBox>
#include <QPixmap>

ReplaceDialog::ReplaceDialog(const QImage &croppedImage, QWidget *parent)
    : QDialog(parent), originalCropped(croppedImage) {

    setWindowTitle("Replace Cropped Image");
    resize(700, 400);

    croppedLabel = new QLabel(this);
    croppedLabel->setAlignment(Qt::AlignCenter);
    croppedLabel->setPixmap(QPixmap::fromImage(originalCropped)
                                .scaled(300, 300, Qt::KeepAspectRatio, Qt::SmoothTransformation));

    replacementLabel = new QLabel(this);
    replacementLabel->setAlignment(Qt::AlignCenter);
    replacementLabel->setText("No replacement image loaded");

    // Ask user to select replacement immediately
    QString fileName = QFileDialog::getOpenFileName(this, "Select Replacement Image", "",
                                                    "Images (*.png *.jpg *.jpeg *.bmp)");
    if (!fileName.isEmpty()) {
        QImage img(fileName);
        if (!img.isNull()) {
            replacementImage = img.scaled(originalCropped.size(),
                                          Qt::IgnoreAspectRatio,
                                          Qt::SmoothTransformation);
            replacementLabel->setPixmap(QPixmap::fromImage(replacementImage)
                                            .scaled(300, 300, Qt::KeepAspectRatio,
                                                    Qt::SmoothTransformation));
        } else {
            QMessageBox::warning(this, "Open Error", "Failed to open replacement image.");
        }
    }

    applyButton = new QPushButton("Apply", this);
    rejectButton = new QPushButton("Reject", this);

    connect(applyButton, &QPushButton::clicked, this, &ReplaceDialog::onApplyClicked);
    connect(rejectButton, &QPushButton::clicked, this, &ReplaceDialog::onRejectClicked);

    QHBoxLayout *previewLayout = new QHBoxLayout;
    previewLayout->addWidget(croppedLabel);
    previewLayout->addWidget(replacementLabel);

    QHBoxLayout *btnLayout = new QHBoxLayout;
    btnLayout->addStretch();
    btnLayout->addWidget(applyButton);
    btnLayout->addWidget(rejectButton);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->addLayout(previewLayout);
    mainLayout->addLayout(btnLayout);

    setLayout(mainLayout);
}

void ReplaceDialog::onApplyClicked() {
    if (replacementImage.isNull()) {
        QMessageBox::warning(this, "No Image", "Please select a replacement image.");
        return;
    }
    accept(); // will be handled in CropDialog
}

void ReplaceDialog::onRejectClicked() {
    reject();
}
