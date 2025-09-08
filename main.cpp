#include "mainwindow.h"

#include <QApplication>
#include <QStyleFactory>

#include <QGraphicsItem>
#include <QGraphicsEllipseItem>

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);
    a.setStyle("Fusion");

    MainWindow m;
    m.show();

    return a.exec();
}


