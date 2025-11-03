#include "mainwindow.h"
#include <QApplication>
#include <QFile>

#include <QTranslator>
#include <QLibraryInfo>

#include "softwareregistration.h"
#include "log_helper.h"

int main(int argc, char *argv[])
{
//  Q_INIT_RESOURCE(resources);
/*
    QStringList paths = QCoreApplication::libraryPaths();
    paths.append(".");
    paths.append("accessible");
    paths.append("iconengines");
    paths.append("imageformats");
    paths.append("platforms");
    paths.append("sqldrivers");
    paths.append("translations");
    QCoreApplication::setLibraryPaths(paths);
*/
    QApplication a(argc, argv);

    // установка обработчика записей в программный лог
//  LogHelper :: setDebugMessageHandler ();

    TSoftwareRegistration SR;
#ifdef CHECK_SOFTWARE_REGISTRATION
    if (!SR.Check()) return 5;
#endif /* CHECK_SOFTWARE_REGISTRATION */

    QTranslator qtTranslator;
    if (qtTranslator.load(QLocale::system(), "qt", "_", QLibraryInfo::location(QLibraryInfo::TranslationsPath))) {
        qApp->installTranslator(&qtTranslator);
    }

    QTranslator qtBaseTranslator;
    if (qtBaseTranslator.load("qtbase_" + QLocale::system().name(), QLibraryInfo::location(QLibraryInfo::TranslationsPath))) {
        qApp->installTranslator(&qtBaseTranslator);
    }

//  QApplication::setStyle ("plastique");
//  QApplication::setStyle ("cleanlook");

    QFile file(":/styles/styles/green.qss");
//  QFile file(":/styles/styles/old.qss");
    file.open(QFile::ReadOnly);

    QString styleSheet = QString::fromLatin1(file.readAll());
    a.setStyleSheet(styleSheet);
    file.close();

    MainWindow w;
//  w.showFullScreen ();
//  w.show ();
    w.SetProgrammActivationParams (SR.GetExtraParams());
    w.setGeometry (0, 0, 640, 480);
    w.showMaximized ();

    return a.exec();
}
