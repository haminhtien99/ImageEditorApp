#pragma once

#include <QDialog>
#include <QImage>

class QLabel;
class QPushButton;

class ReplaceDialog : public QDialog {
    Q_OBJECT

public:
    explicit ReplaceDialog(const QImage &croppedImage, QWidget *parent = nullptr);

    QImage getReplacementImage() const { return replacementImage; }

private slots:
    void onApplyClicked();
    void onRejectClicked();

private:
    QLabel *croppedLabel;
    QLabel *replacementLabel;
    QPushButton *applyButton;
    QPushButton *rejectButton;

    QImage originalCropped;
    QImage replacementImage;
};
