#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "experiment_data.h"


/*------------------------------------------------------------------*/
class TWorkData
{
  public:
    TWorkData () {  Init ();}
   ~TWorkData () {DeInit ();}

    void Clear () {Init ();}

    class TDataPoint
    {
      public:
        TDataPoint () {TDataPoint (0.0, 0.0);}
        TDataPoint (double argX, double argY) {X=argX; Y=argY;}
       ~TDataPoint () {}
        double X;
        double Y;
    };

    QVector <TDataPoint> DataPoints;
    double Ka;
    double Kb;

    bool CalcKaKb ();

  private:
    void   Init () {DataPoints.clear (); Ka = 0.0; Kb = 0.0;}
    void DeInit () {DataPoints.clear (); Ka = 0.0; Kb = 0.0;}
};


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

private:
    Ui::MainWindow *ui;

    TWorkData WorkData;
    void FillWorkDataFromExperimentPrs3 (QVector <DataPoint_TriaxialCompression> *pData);
};
/*------------------------------------------------------------------*/

#endif // MAINWINDOW_H
