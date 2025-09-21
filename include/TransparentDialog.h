#pragma once

#include <QDialog>
#include <QImage>

class QLabel;
class QPushButton;

class TransparentDialog : public QDialog {
    Q_OBJECT

public:
    explicit TransparentDialog(const QImage &transparentImg, QWidget *parent = nullptr);

private slots:
    void onSaveClicked();
    void onRejectClicked();

private:
    QImage makeCheckerboard(const QImage &src);

    QLabel *imageLabel;
    QPushButton *saveButton;
    QPushButton *rejectButton;

    QImage transparentImage;   // original with transparency
};
