#include "mainwindow.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

//  QApplication::setStyle ("plastique");
    QApplication::setStyle ("cleanlook");

    MainWindow w;
    w.showFullScreen ();

    return a.exec();
}
