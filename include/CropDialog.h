#pragma once

#include <QDialog>
#include <QImage>
#include <QRect>

class QLabel;
class QPushButton;

class CropDialog : public QDialog {
    Q_OBJECT

public:
    explicit CropDialog(const QImage &image, const QRect &cropRect, QWidget *parent = nullptr);

signals:
    void replaceWith(const QRect &rect, const QImage &replacement);
    void redrawRequested();
    void makeTransparentRequested(const QRect &rect);

private slots:
    void onReplaceClicked();
    void onRedrawClicked();
    void onSaveClicked();
    void onTransparentClicked();

private:
    QImage croppedImage;
    QRect cropRect;

    QLabel *previewLabel;
    QPushButton *replaceButton;
    QPushButton *redrawButton;
    QPushButton *saveButton;
    QPushButton *transparentButton;
};
