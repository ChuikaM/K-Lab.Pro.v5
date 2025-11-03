#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "experiment_data.h"

#include <QAxObject>


/*------------------------------------------------------------------*/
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
    void on_actExit_triggered();

    void on_actOpen_triggered();

    void on_actSave_triggered();

    void SlotListTagsClicked (QModelIndex Index);

private:
    Ui::MainWindow *ui;

    QAxObject *pWord;
    QAxObject *pDoc ;
};
/*------------------------------------------------------------------*/

#endif // MAINWINDOW_H
