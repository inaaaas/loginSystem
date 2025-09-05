#include <QApplication>
#include "ApplicationController.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    ApplicationController controller;
    controller.start();

    return app.exec();
}
