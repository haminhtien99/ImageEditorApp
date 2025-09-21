#include <QApplication>
#include <QIcon>

#include "MainWindow.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    QString windowName = "Image Editor";
    int width = 1000, height = 700;
    MainWindow window(nullptr, windowName, width, height);
    window.showMaximized();

    return app.exec();
}

