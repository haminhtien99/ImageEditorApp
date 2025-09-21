#include "MainWindow.h"
#include "ImageView.h"
#include "CropDialog.h"
#include "TransparentDialog.h"
#include "ImageEditor.h"
#include "ReplaceDialog.h"

#include <QMenuBar>
#include <QMenu>
#include <QToolBar>
#include <QFileDialog>
#include <QMessageBox>
#include <QScrollArea>
#include <QScrollBar>
#include <QVBoxLayout>
#include <QDebug>
#include <QIcon>

MainWindow::MainWindow(QWidget *parent, const QString windowName, int width, int height)
    : QMainWindow(parent), imageView(new ImageView(this)) {

    setWindowTitle(windowName);
    resize(width, height);
    setWindowIcon(QIcon(":/icons/app.png"));  // app icon


    // --- Menus and Actions ---
    QMenu *fileMenu = menuBar()->addMenu("File");
    QMenu *editMenu = menuBar()->addMenu("Edit");

    openAction = new QAction(QIcon(":/icons/open.png"), "Open", this);
    saveAction = new QAction(QIcon(":/icons/save.png"), "Save", this);
    cropAction = new QAction(QIcon(":/icons/crop.png"), "Crop", this);
    transparentAction = new QAction(QIcon(":/icons/transparent.png"), "Get Transparent", this);
    undoAction = new QAction(QIcon(":/icons/undo.png"), "Undo", this);
    redoAction = new QAction(QIcon(":/icons/redo.png"), "Redo", this);

    fileMenu->addAction(openAction);
    fileMenu->addAction(saveAction);

    editMenu->addAction(cropAction);
    editMenu->addAction(transparentAction);
    editMenu->addSeparator();
    editMenu->addAction(undoAction);
    editMenu->addAction(redoAction);

    // Toolbar
    QToolBar *toolbar = addToolBar("Main Toolbar");
    toolbar->addAction(openAction);
    toolbar->addAction(saveAction);
    toolbar->addAction(cropAction);
    toolbar->addAction(transparentAction);
    toolbar->addAction(undoAction);
    toolbar->addAction(redoAction);

    // Connect actions
    connect(openAction, &QAction::triggered, this, &MainWindow::openImage);
    connect(saveAction, &QAction::triggered, this, &MainWindow::saveImage);
    connect(cropAction, &QAction::triggered, this, &MainWindow::cropImage);
    connect(transparentAction, &QAction::triggered, this, &MainWindow::getTransparent);
    connect(undoAction, &QAction::triggered, this, &MainWindow::onUndoTriggered);
    connect(redoAction, &QAction::triggered, this, &MainWindow::onRedoTriggered);

    // Image view in central widget
    setCentralWidget(imageView);

    // Connect crop signal
    connect(imageView, &ImageView::cropCompleted, this, &MainWindow::onCropCompleted);

    updateActions();
}

MainWindow::~MainWindow() {}

void MainWindow::openImage() {
    QString fileName = QFileDialog::getOpenFileName(this, "Open Image", "",
                                                    "Images (*.png *.jpg *.jpeg *.bmp)");
    if (!fileName.isEmpty()) {
        QImage img(fileName);
        if (img.isNull()) {
            QMessageBox::warning(this, "Open Error", "Failed to open image.");
            return;
        }
        currentImage = img;
        imageView->setImage(currentImage);
        undoStack.clear();
        redoStack.clear();
        updateActions();
    }
}

void MainWindow::saveImage() {
    if (currentImage.isNull()) {
        QMessageBox::warning(this, "No Image", "No image to save.");
        return;
    }
    QString fileName = QFileDialog::getSaveFileName(this, "Save Image", "",
                                                    "PNG Image (*.png);;JPEG Image (*.jpg *.jpeg)");
    if (!fileName.isEmpty()) {
        if (!currentImage.save(fileName)) {
            QMessageBox::warning(this, "Save Error", "Failed to save image.");
        } else {
            undoStack.clear();
            redoStack.clear();
            updateActions();
        }
    }
}

void MainWindow::cropImage() {
    if (currentImage.isNull()) {
        QMessageBox::information(this, "No Image", "Please open an image first.");
        return;
    }
    imageView->enableCropMode(true);
}

void MainWindow::getTransparent() {
    if (currentImage.isNull()) {
        QMessageBox::information(this, "No Image", "Please open an image first.");
        return;
    }
    QImage transparent = ImageEditor::makeTransparent(currentImage);
    TransparentDialog td(transparent, this);
    td.exec();
}

void MainWindow::onUndoTriggered() {
    if (!undoStack.isEmpty()) {
        redoStack.push(currentImage);
        currentImage = undoStack.pop();
        imageView->setImage(currentImage);
    }
    updateActions();
}

void MainWindow::onRedoTriggered() {
    if (!redoStack.isEmpty()) {
        undoStack.push(currentImage);
        currentImage = redoStack.pop();
        imageView->setImage(currentImage);
    }
    updateActions();
}

void MainWindow::onCropCompleted(const QRect &rect) {
    if (currentImage.isNull())
        return;

    CropDialog *cd = new CropDialog(currentImage, rect, this);
    connect(cd, &CropDialog::replaceWith, this, &MainWindow::onReplaceConfirmed);

    cd->exec();
}

void MainWindow::onReplaceConfirmed(const QRect &rect, const QImage &replacement) {
    QImage modified = currentImage;
    QPainter painter(&modified);
    painter.drawImage(rect, replacement);
    painter.end();

    pushUndoStack(currentImage);
    currentImage = modified;
    imageView->setImage(currentImage);
    updateActions();
}

void MainWindow::pushUndoStack(const QImage &image) {
    if (undoStack.size() >= 2)
        undoStack.removeFirst();
    undoStack.push(image);
    redoStack.clear();
}

void MainWindow::updateActions() {
    bool hasImage = !currentImage.isNull();
    saveAction->setEnabled(hasImage);
    cropAction->setEnabled(hasImage);
    transparentAction->setEnabled(hasImage);
    undoAction->setEnabled(!undoStack.isEmpty());
    redoAction->setEnabled(!redoStack.isEmpty());
}
