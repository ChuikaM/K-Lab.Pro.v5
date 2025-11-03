#ifndef DIALOGEXPERIMENTPRS3_H
#define DIALOGEXPERIMENTPRS3_H

#include <QDialog>
#include <QMessageBox>
#include "datamanager.h"
#include "experiment_data.h"
#include "qcustomplot.h"

#define POINTS_AS_BASE_TO_SMOOTH         25 // число точек на границах со сглаживаем участком, по которым проводится сглаживание
#define INTERVALS_TO_CALC_SMOOTHINTERVAL  2 // число интервалов на границах со сглаживаем участком, по которым берётся средний интервал для точек сглаживания
#define POLYNOM_POWER                     3 // степень аппроксимирующего полинома при сглаживании участков графиков

#include "softwareregistration.h"

/*------------------------------------------------------------------*/
class one_interval_data
{
  public:

    int begin;
    int end  ;
    double max_dev;
    double mid_dev;

    bool wybros;

    bool deleted;
    double polynom_coef [POLYNOM_POWER+1];

    one_interval_data ()
    {
        begin = -1;
        end   = -1;
        max_dev = 0.0;
        mid_dev = 0.0;

        wybros = false;

        deleted = false;
        for (int i=0; i<=POLYNOM_POWER; i++) polynom_coef [i] = 0.0;
    }
};

/*------------------------------------------------------------------*/
namespace Ui {
class DialogExperimentPrs3;
}

/*------------------------------------------------------------------*/
class DialogExperimentPrs3 : public QDialog
{
    Q_OBJECT

public:
    explicit DialogExperimentPrs3(QWidget *parent = 0);
    ~DialogExperimentPrs3();

    void SetMainObject (TDataManager *pMainObject);

    void SetData      (TDBTableExperimentMetaData_Prs3 *pRec);
    void GetData      (TDBTableExperimentMetaData_Prs3 *pRec);

    void SetModeImport ();
    void SetModeView   ();
    void SetModeEdit   ();
public slots:
    virtual void keyPressEvent   (QKeyEvent *event);
    virtual void keyReleaseEvent (QKeyEvent *event);
    //MK28.12.23
        void MkSaveFileCsv();

private:
//public:
    Ui::DialogExperimentPrs3 *ui;

    // -------------------------------------------------------------
    // основные данные
    // -------------------------------------------------------------
    TDataManager *pMainObject;

    void SetMainTitle (QString s);

    enum Mode
    {
        modeImport = 1,
        modeEdit   = 2,
        modeView   = 3,

        modeStub   = 0
    };
    int  Mode;
    void SetEditable (bool editable);

    // -------------------------------------------------------------
    // данные и методы, касающиеся отображения/редактирования
    // описателя эксперимента (metadata)
    // -------------------------------------------------------------
    void DataSourceParamsSetEditMode (bool);
    void FillDataSourceCombobox ();
    QList <QString> DataSourceType_TextList;
    QList <int>     DataSourceType_IDList  ;
    int DataSourceType_ID;

    void FileInDBSetVisible (bool);
    QString FileInDBName;

    double CommonSampleHeight_mm  ;
    double CommonSampleDiameter_mm;
    double PrevSigma3;

    bool OpenSourceFile_Liga   (QString FileName);
    bool OpenSourceFile_GeoTek (QString FileName);

    // -------------------------------------------------------------
    // данные и методы, касающиеся отображения/редактирования
    // непосредственно данных эксперимента (в виде таблицы данных
    // и графика)
    // -------------------------------------------------------------
    TExperimentData_Prs3 *pExperimentData;
    bool SaveImportedExperimentDataToArchieveFile ();
    bool SaveEditedExperimentDataToArchieveFile   ();

    void SetOriginalExperimentData (QVector <DataPoint_TriaxialCompression> *pData);
    void GetPreparedExperimentData (QVector <DataPoint_TriaxialCompression> *pData);

    void ShowPanel_ExperimentData ();
    void HidePanel_ExperimentData ();

//  QVector <DataPoint_TriaxialCompression> OriginalData;
    TExperimentData_Prs3 OriginalData;
/*
    typedef struct tagPreparedDataPoint
    {
        bool Used;
        DataPoint_TriaxialCompression Data;
    }
    TPrepareDataPoint;
    QVector <TPrepareDataPoint> PreparedData;
*/
//----    QVector <bool> PreparedDataUsed;
    TExperimentData_Prs3 PreparedData;

    // массивы для отрисовки данных на графике
    QVector <double> Xoriginal;
    QVector <double> Yoriginal;
    QVector <double> Xprepared;
    QVector <double> Yprepared;
/*
    QVector <double> Xoriginal_Shear;
    QVector <double> Yoriginal_Shear;
    QVector <double> Xprepared_Shear;
    QVector <double> Yprepared_Shear;
*/
    // границы графика
    double Xmin;
    double Xmax;
    double Ymin;
    double Ymax;
/*
    double Xmin_Shear;
    double Xmax_Shear;
    double Ymin_Shear;
    double Ymax_Shear;
*/
    void CalcPlotLimits  ();

    void TableWidgetFill ();

    enum
    {
        graphidxMAIN     = 0,
//      graphidxUSED     = 1,
        graphidxPREPARED = 1,
        graphidxFIRST_H  = 2,
        graphidxFIRST_V  = 3,
        graphidxLAST_H   = 4,
        graphidxLAST_V   = 5,

        graphidxStub = -1
    }
    GraphsIdx;

    QCPItemTracer *pGraphTracer;
    QCPItemTracer *pGraphTracer_Shear;

    bool ShiftPressed;

    double PolynomCoef [POLYNOM_POWER+1];
    double Polynom (double x);
    double PolynomDeriv (double x);
    double PolynomDerivDeriv (double x);
    double LinearFromThetaAndRo (double x, double Theta, double Ro);
    void   FluctuationRangeAboutPolynom (int Count, double *X, double *Y, double &FluctMin, double &FluctMax);
/*
    void PrepCTCSetSigma3AndRecalcDeviator (double Sigma3);
    void PrepCTCSetSigma3AndRecalcSigma1   (double Sigma3);
*/
//  void IntervalPrepare_Delete (int RowFirst, int RowLast);
    void IntervalPrepare_Smooth (int RowFirst, int RowLast);
    void GetReferenceIntervalForApproximation (int FirstExcludedPoint, int LastExcludedPoint, QVector <DataPoint_TriaxialCompression> & ReferencePoints);
    void DivideInterval (int IntervalBegin, int IntervalEnd, QVector <one_interval_data> &SubIntervals, double BoundaryValue);
    void ApproximateAllByLinearIntervals (QVector <one_interval_data> &intervals, double MaxDeviationLimit);
    bool ApproximateOneIntervalByLine (double &Theta, double &R, double &CoefA, double &CoefB);

    QCPCurve *pCurveMain;
    QCPCurve *pCurvePrep;
/*
    QCPCurve *pCurveMain_Shear;
    QCPCurve *pCurvePrep_Shear;
*/
    // признаки видимости (доступности) различных элементов интерфейса
    // в зависимости от настроек программы
    bool Allowed_PrepareButton_CutLeft    ;
    bool Allowed_PrepareButton_CutRight   ;
    bool Allowed_PrepareButton_DelInterval;
    bool Allowed_PrepareButton_MoveZero   ;
    bool Allowed_PrepareButton_Smooth     ;
    bool Allowed_PrepareButton_AutoCalc   ;
    bool Allowed_PrepareButton_Combo      ;
    bool Allowed_PrepareButton_UndoAll    ;
    bool Allowed_PrepareButton_Scale      ;

    bool Allowed_ChkDebugDataToFile       ;

    bool Allowed_BtnExperimentDataPrepareConfig;

    void SetAllowToPrepareButtons  (QString AllowCode);
    void ShowHide_DebugModeWarning (QString AllowCode);

private slots:

    // -------------------------------------------------------------
    // слоты, касающиеся отображения/редактирования
    // описателя эксперимента (metadata)
    // -------------------------------------------------------------
    void SlotDataSourceSelected ();
    void on_btnLiga_SourceFile_clicked();
    void on_btnGeoTek_SourceFile_clicked();

    // -------------------------------------------------------------
    // слоты, касающиеся отображения/редактирования
    // непосредственно данных эксперимента (в виде таблицы данных
    // и графика)
    // -------------------------------------------------------------
    void SlotPaintRefresh ();
    void SlotShowSelectedPoints ();
    void SlotMouseClick (QMouseEvent *);

    void SlotPrepDeletePointsLeft     ();
    void SlotPrepDeletePointsRight    ();
    void SlotPrepDeletePointsInterval ();
    void SlotPrepMoveBeginToZero      ();
    void SlotPrepSmooth               ();
//  void SlotPrepComboFix1            ();
    void SlotPrepAutoCalc             ();
    void SlotPrepUndoAll              ();
//  void SlotPrepDebug                ();
    void SlotPrepCombo                ();
    void SlotPrepScale                ();

    void on_btnClose_clicked();
    void on_btnOk_clicked();
    void on_btnCancel_clicked();
    void on_btnExperimentDataPanel_clicked();
    void on_spnSigma3_editingFinished();
//  void on_tabExperimentType_currentChanged (int index);
    void on_btnExperimentDataPrepareConfig_clicked();

    void SlotAdjustSize () {this->adjustSize ();}
};
/*------------------------------------------------------------------*/



#endif // DIALOGEXPERIMENTPRS3_H
