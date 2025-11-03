#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "experiment_data.h"


/*------------------------------------------------------------------*/
//#define BIG_APPROX_POLYNOM_POWER         3 // степень аппроксимирующего полинома при сглаживании участков графиков
#define BIG_APPROX_POLYNOM_POWER         4 // степень аппроксимирующего полинома при сглаживании участков графиков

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

//  QVector <TDataPoint> BigApprox_RefPoints ;
    QVector <int> BigApprox_RefPoints ;
    QVector <TDataPoint> BigApprox_DataPoints;
    int  BigApprox_IntervalsCount;
    void BigApprox_Calc ();
    void BigApprox_FillRefPoints ();
    double BigApprox_CoeffArray [BIG_APPROX_POLYNOM_POWER + 1];
    bool   MarkIntervalsWithBigDeviation ();

    int Step;

    double Polynom (double ArgX, int PolynomPower, double * CoeffArray);
/*
    double Ka;
    double Kb;

    bool CalcKaKb ();
*/
  private:
    void   Init () {DataPoints.clear (); BigApprox_DataPoints.clear (); BigApprox_RefPoints.clear ();}
    void DeInit () {DataPoints.clear (); BigApprox_DataPoints.clear (); BigApprox_RefPoints.clear ();}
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
