#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLabel>
#include "probaselect_interface.h"

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = 0);
    ~MainWindow();

private slots:
    void on_actionConnect_triggered();
    void on_actionDisconnect_triggered();
    void on_actionAbout_triggered();
    void on_actionDB_Open_triggered();
    void on_actionDB_Close_triggered();
    void on_actionDB_Open_Dialog_triggered();
    void on_actionExit_triggered();

    void SlotOnDataBaseStatusChanged ();
    void on_actionDB_Dialog_Objects_triggered();

private:
    Ui::MainWindow *ui;

    ProbaSelectPluginInterface * pProbaSelectPlugin; ///< переменная для доступа к Plugin ProbaSelect
    QPluginLoader              * pPluginLoader     ; ///< run-time загрузчик Plugin


    // отслеживание доступности пунктов меню в зависимости от того, включен ли Plugin
    void CheckMenuItemsEnable ();

    // отображение статусной строки
    QLabel * pStatusLabel;
    void ShowStatus ();

    void ShowMsg (QString txt);
    void ShowWrn (QString txt);
    void ShowErr (QString txt);
};

#endif // MAINWINDOW_H
