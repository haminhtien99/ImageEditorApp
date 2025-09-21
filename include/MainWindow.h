#pragma once

#include <QMainWindow>
#include <QImage>
#include <QStack>

class ImageView;
class QAction;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(
        QWidget *parent = nullptr,
        const QString windowName = "Image Editor",
        int width = 1000, int height = 700
    );
    ~MainWindow();

private slots:
    void openImage();
    void saveImage();
    void cropImage();
    void getTransparent();
    void onUndoTriggered();
    void onRedoTriggered();

    void onCropCompleted(const QRect &rect);
    void onReplaceConfirmed(const QRect &rect, const QImage &replacement);

private:
    void updateActions();
    void pushUndoStack(const QImage &image);

    ImageView *imageView;
    QImage currentImage;

    // Actions
    QAction *openAction;
    QAction *saveAction;
    QAction *cropAction;
    QAction *transparentAction;
    QAction *undoAction;
    QAction *redoAction;

    // Undo/Redo stacks
    QStack<QImage> undoStack;
    QStack<QImage> redoStack;
};
