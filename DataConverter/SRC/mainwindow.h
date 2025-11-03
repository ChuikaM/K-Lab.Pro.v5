#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLabel>
#include <QTextBrowser>

#include "experiment_data.h"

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
    void on_actionExit_triggered();

    void on_actionAbout_triggered();

    void on_actionOpen_triggered();

    void on_actionSave_triggered();

    void on_actionProperties_triggered();

    void on_actionClose_triggered();

    void on_actionHelp_Content_triggered();

private:
    Ui::MainWindow *ui;

    // Messages in the status bar
    QLabel *pStatusLabelPermanent;
    QLabel *pStatusLabel1;
    QLabel *pStatusLabel2;

    bool OpenSourceFile_GeoTek (QString FileName);
    bool OpenSourceFile_LIGA   (QString FileName);
    TExperimentData_Universal *pExperimentData;

    bool DataLoadedFlag_CTC  ;
    bool DataLoadedFlag_NoCTC;

    void ClearLoadedData ();

    void TableWidgetFill ();

    QTextBrowser *pHelpBrowser;
};

#endif // MAINWINDOW_H
