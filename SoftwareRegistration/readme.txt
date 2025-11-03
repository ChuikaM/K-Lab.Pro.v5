Пример использования:

#include "mainwindow.h"
#include <QApplication>

#include "softwareregistration.h"    // Добавляется включение head-файла

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);


    TSoftwareRegistration SR;        // Создаётся объект, осуществляющий проверку
    if (!SR.Check()) return 5;       // Вызывается проверка и действия если проверка не пройдена

                                     // При необходимости, использовать подстроку дополнительных
                                     // параметров регистрации, переданную в составе кода активации
                                     // Подстрока считывается через GetExtraParams ()

    someObject.SetInstallParams (SR.GetExtraParams ());    

    MainWindow w;
    w.show();

    return a.exec();
}
