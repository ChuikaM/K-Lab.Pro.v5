#include "mainwindow.h"
#include <QApplication>
#include "softwareregistration.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);


    TSoftwareRegistration SR;
    if (!SR.Check()) return 5;

    MainWindow w;
    w.show();

    return a.exec();
}
