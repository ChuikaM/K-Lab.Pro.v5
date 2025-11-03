#ifndef DIALOGPROCESSCMPRS_H
#define DIALOGPROCESSCMPRS_H

#include <QDialog>
#include "datamanager.h"
#include "probadatamodel.h"
#include "experiment_data.h"
#include "qcustomplot.h"

#include <QTimer>


namespace Ui {
class DialogProcessCmprs2;
}

class DialogProcessCmprs2 : public QDialog
{
    Q_OBJECT

public:
    explicit DialogProcessCmprs2(QWidget *parent = 0);
    ~DialogProcessCmprs2();

    void SetMainObject (TDataManager *pMainObject);

    void SetMainTitle (QString s);
    void SetProbaDataModel (QAbstractItemModel *pModel);
    QAbstractItemModel * GetProbaDataModel ();
    void SetData (TDBTableProcess_Cmprs &argProcessData);
    void GetData (TDBTableProcess_Cmprs &argProcessData);

    // подготовка данных для отчёта, по параметрам Fi, C (в т. ч. и графиков)
    // для случая, когда расчёт уже произведён
    void MakeDataForReport (/*TReportParamsCommon &argParamsCommon, */TReportParamsCmprs &argReportCmprs);

    void ShowWithCallMakeReport () {show(); setModal(true); on_btnReportCreate_clicked ();}

    bool WasReportMade (QString &argReportFileName);

public slots:
    void SetModeNew  ();
    void SetModeView ();
    void SetModeEdit ();

private:
    Ui::DialogProcessCmprs2 *ui;

    TDBTableProcess_Cmprs ProcessData;

    typedef struct TProcessDataForOneObrazec
    {
        bool UsedFlagAll;

        /// индекс выбранной точки в полном наборе данных эксперимента (дело в том, что для расчёта
        /// компрессионного сжатия выбираются не все точки, а только границы ступеней нагружения)
        QVector <int   > PointIdx;

        QVector <double> Pressure;    ///< значения в выбранных точках: давление (кПа)
        QVector <double> Epsylon ;    ///< значения в выбранных точках: отн. деформация (д.е.)
        QVector <double> deltaH  ;    ///< значения в выбранных точках: абс. деформация (мм)

        QVector <double> Eoed    ;    ///< значения в выбранных точках: Eoed на интервале от предыдущей до текущей точки (кПа)
//      QVector <double> EoedPref;
        QVector <double> KPorist ;    ///< значения в выбранных точках: коэффициент пористости (д.е.)
        QVector <double> Ek      ;    ///< значения в выбранных точках: Ek   на интервале от предыдущей до текущей точки (кПа)
        QVector <double> m0      ;    ///< значения в выбранных точках: m0   на интервале от предыдущей до текущей точки (кПа-1)

        double PressureMax;
        double EpsylonMax ;
        double deltaHMax  ;
        double EoedMax    ;
//      double EoedPrefMax;
        double KPoristMax ;

        QCPGraph *pGraphSigmaEpsylon;
        QCPGraph *pGraphCoulombMohr ;

        QString GruntState;
        QString Equipment ;
//      int     ExperimentSchema; // !!!ATT!!! перевести на enum
        int     DrenType  ; // !!!ATT!!! перевести на enum
        int     PressType ; // !!!ATT!!! перевести на enum
        QString ExperimentMode  ;
        double  ObrazecDiameter ;
        double  ObrazecHeight   ;
        QDateTime DATE           ; ///< дата проведения эксперимента над данным образцом

        double Obrazec_KPorist_0;    // значение e0 - начального коэффициента пористости, указанное в данных образца
        double Obrazec_Beta     ;    // значение коэффициента Beta, указанное для образца при импорте данных эксперимента

    }
    TProcessDataForOneObrazec;
    void   ClearProcessDataForOneObrazec (TProcessDataForOneObrazec *pObrazec)
    {
        pObrazec->UsedFlagAll = false;

        pObrazec->PointIdx.clear ();

        pObrazec->Pressure.clear ();
        pObrazec->Epsylon .clear ();
        pObrazec->deltaH  .clear ();
//      pObrazec->Eoed    .clear ();
//      pObrazec->EoedPref.clear ();

        pObrazec->Eoed    .clear ();    ///< значения в выбранных точках: Eoed на интервале от предыдущей до текущей точки (кПа)
        pObrazec->KPorist .clear ();    ///< значения в выбранных точках: коэффициент пористости (д.е.)
        pObrazec->Ek      .clear ();    ///< значения в выбранных точках: Ek   на интервале от предыдущей до текущей точки (кПа)
        pObrazec->m0      .clear ();    ///< значения в выбранных точках: m0   на интервале от предыдущей до текущей точки (кПа-1)

        pObrazec->PressureMax = 0.0;
        pObrazec->EpsylonMax  = 0.0;
        pObrazec->deltaHMax   = 0.0;
        pObrazec->EoedMax     = 0.0;
//      pObrazec->EoedPrefMax = 0.0;

        pObrazec->pGraphSigmaEpsylon = 0;
        pObrazec->pGraphCoulombMohr  = 0;

        pObrazec->Obrazec_KPorist_0 = 0.0;
        pObrazec->Obrazec_Beta      = 0.0;
    }
    QVector <TProcessDataForOneObrazec> ProcessDataForObrazcy;

    bool   GetExperimentDataForObrazec (int obrazcy_list_idx, TProcessDataForOneObrazec *pObrazec);


//  double NewCalcVal_Fi ;
//  double NewCalcVal_C  ;
//  double NewCalcVal_E50;
//  double NewCalcVal_FiCApproxA;
//  double NewCalcVal_FiCApproxB;

    double NewCalcVal_Pi_1;
    double NewCalcVal_Pi  ;
    double NewCalcVal_Epsylon1i_1;
    double NewCalcVal_Epsylon1i  ;
    double NewCalcVal_Eoed;
    double NewCalcVal_m0  ;
    double NewCalcVal_Ek  ;
    double NewCalcVal_Eoed_ref;
    double NewCalcVal_m   ;
    double NewCalcVal_Pref;
    double NewCalcVal_e0  ;
    double NewCalcVal_ei_1;
    double NewCalcVal_ei  ;
//  double NewCalcVal_e   ;
    double NewCalcVal_Beta;
    double NewCalcVal_nu  ;
    double NewCalcVal_DeltaHi_1;
    double NewCalcVal_DeltaHi  ;


    TDataManager *pMainObject;
    QAbstractItemModel *pProbaDataModel;
    TDBTableRecordProba             Proba  ;
    QVector <TDBTableRecordObrazec> Obrazcy;
    TExperimentData_Cmprs *pExperimentData;

//  QList <bool> UsingForFiC;
//  QList <bool> UsingForE  ;
    QList <bool> UsingForCalc;

    typedef enum TMainMode
    {
        mainmodeNew  = 1,
        mainmodeEdit = 2,
        mainmodeView = 3,

        mainmodeStub = 0
    }
    TMainMode;
    TMainMode MainMode;

    void MainButtonsShow ();
    void MainButtonsHide ();

    typedef enum TCalcMode
    {
        calcmodeNone = 0,
        calcmodeE    = 1,
        calcmodeFIC  = 2,
        calcmodeALL  = 1,

        calcmodeStub = 0
    }
    TCalcMode;
    TCalcMode CalcMode;

    void SetCalcModeNone ();
    void SetCalcModeE    ();
    void SetCalcModeFIC  ();
    void SetCalcModeALL  ();
    void CalcButtonsSetVisible ();

    int ColorSelectCounter;
    QColor AutoColorForTrend ();
    QColor ContrastTextColor (const QColor &BackgroundColor);

    void StoreIndexOfSelectedObrazec ();    ///< заносит индекс выбранного для расчёта образца в IndexOfSelectedObrazec (и 0 в SelectedGraphForCalcAll)
    int  IndexOfSelectedObrazec;

//  bool CalcFiAndC ();
//  bool CalcE50    ();
//  bool CalcParams ();
    bool CalcParamsRef ();
    void StoreDefaultValuesToBetaAndE0 ();
    void CalcParamsForExperimentPoints ();
    void ShowPointsDataInTableAndPlot ();
    void SelectDefaultInterval ();

    typedef struct TGraphForCalcAll
    {
        int ObrazecIdxInList;
        QCPGraph *pGraph;
/*
        QVector <double> Sigma1  ;
        QVector <double> Epsylon1;
        QVector <double> Deviator;
        double Sigma1Max;
        int    FirstActPoint;
*/
    }
    TGraphForCalcAll;

    QVector <TGraphForCalcAll> GparhsForCalcAll;
//  void SaveGraphForCalcE (TGraphForCalcE &Graph, QVector <double> &epsilon1, QVector <double> &deviator, QVector <double> &sigma1);
    int  SelectedGraphForCalcAll;
/*
    double            ESecLine_X1;
    double            ESecLine_Y1;
    double            ESecLine_X2;
    double            ESecLine_Y2;
*/
    QCPGraph *GraphCalcEoed;
    QCPGraph *GraphCalcSelectedIntervalEpsylon;
    QCPGraph *GraphCalcSelectedIntervalEoed   ;
    QCPGraph *GraphCalcSelectedIntervalVertical1 ;
    QCPGraph *GraphCalcSelectedIntervalVertical2 ;
    QCPGraph *GraphCalcSelectedIntervalVertical3 ;
    QCPGraph *GraphCalcSelectedIntervalVertical4 ;
    QCPGraph *GraphCalcSelectedIntervalHorizontal;
    QCPGraph *GraphCalcPref;
    QCPGraph *GraphCalcPrefPolynom;
    QCPGraph *GraphCalcEoedRef;
    QCPGraph *GraphCalcEoedPowerFun;
/*
    QCPGraph *GraphCalcEMaxSigma1;
    QCPGraph *GraphCalcESigma1_50;
    QCPGraph *GraphCalcEMinSigma1;
    QCPGraph *GraphCalcEEpsylon1_50;
    QCPGraph *GraphCalcESecant   ;

    QCPGraph *GraphEMaxSigma1;
    QCPGraph *GraphESigma1_50;
    QCPGraph *GraphEMinSigma1;
    QCPGraph *GraphEEpsylon1_50;
    QCPGraph *GraphESecant   ;
*/

//  QString ReportFileName;

    void ShowReportPanel ();

    QVector <double> PolynomCoef;   // Набор коэффициентов полинома
    double Polynom      (double x); // Функция, вычисляющая значение полинома в точке x
    double PolynomDeriv (double x); // Функция, вычисляющая производную полинома в точке x
    double EpsApproxPmin;
    double EpsApproxPmax;
    bool   ApproximateEpsylonByPoynomNearPointP (double P);

    void ShowValOnLabel (QLabel *pLabel, double Val);
    void ShowCurrentCalcVals ();
    void RedrawAfterChangeInterval ();
    void AfterManualChangePInterval ();

    // настройка вывода графиков для отчёта
    struct
    {
        int  Pressure_Precision;
        bool Pressure_Unit_MPa ;
        bool EpsylonDirection_Down;
        bool Legend;
        TReportPlotLegendPosition LegendPos;
    }
    Report_Plot_Format;

    /// @brief TCalcTableColumns - содержимое столбцов рассчётной таблицы
    typedef enum TCalcTableColumns
    {
        calctablecolNo         = 0,    ///< No ступени
        calctablecolPI_1       = 1,    ///< P начала ступени
        calctablecolPI         = 2,    ///< P завершения ступени
        calctablecolEPSYLONI_1 = 3,    ///< отн. деформация начала ступени
        calctablecolEPSYLONI   = 4,    ///< отн. деформация завершения ступени
        calctablecolKPORISTI_1 = 5,    ///< коэф. порист. начала ступени
        calctablecolKPORISTI   = 6,    ///< коэф. порист. завершения ступени
        calctablecolEOED       = 7,    ///< Eoed на текущей ступени
        calctablecolEK         = 8,    ///< Ek   на текущей ступени
        calctablecolM0         = 9,    ///< m0   на текущей ступени

        calctablecolCOUNT  = 10, ///< Общее число используемых стобцов
        calctablecolCStub  = 0
    }
    TCalcTableColumns;

private slots:
    void SlotShowProcessedData ();
    void SlotSelectionChanged ();
    void SlotOnTableClicked (int Row, int Column);
    void SlotRepaintAndRecalc ();
    void SlotIntervalSelected ();
    void SlotShowEpsylonApproxPref ();
    void SlotShowEoedApproxPowerFun ();

    void SlotPrefChanged ();

    void SlotApply ();

    void on_btnDiagramm2_clicked();
    void on_btnDiagramm1_clicked();
    void on_btnDiagramm3_clicked();
    void on_btnDiagramm4_clicked();
    void on_btnDiagramm0_clicked();
    void on_btnCalcFicOk_clicked();
    void on_btnCalcFicCancel_clicked();
    void on_btnCalcEOk_clicked();
    void on_btnCalcECancel_clicked();
    void on_btnCalcFicClose_clicked();
    void on_btnCalcEClose_clicked();
    void on_btnTest1_clicked();
    void on_btnReportCreate_clicked();
    void on_btnReportView_clicked();
    void on_btnReportDelete_clicked();
    void on_btnReportNew_clicked();
    void on_pushButton_clicked();
    void on_btnCalcAllOk_clicked();
    void on_btnCalcAllCancel_clicked();
    void on_btnCalcAllClose_clicked();
    void on_spnCalcIntervalFrom_editingFinished();
    void on_spnCalcIntervalTo_editingFinished();

    void SlotAdjustSize () {this->adjustSize ();}
    void on_spnBeta_editingFinished();

    void contextMenuRequest(QMouseEvent *);
    void showLegend();
    void hideLegend();
};


/*------------------------------------------------------------------*/
/* TDataForEoedPowerFunApprox - подготовленные данные для расчёта   */
/* показателя аппроксимирующей функции степенной функции для Eoed   */
/*------------------------------------------------------------------*/
class TDataForEoedPowerFunApprox
{
  public:

    // конструктор
    TDataForEoedPowerFunApprox () {ClearAll ();}
    // деструктор
   ~TDataForEoedPowerFunApprox () {ClearAll ();}

    typedef struct TOneIntervalData
    {
        double P_prev;
        double P_curr;
        double E_oed ;
    }
    TOneIntervalData;

    QVector <TOneIntervalData> Intervals;
    double Pref;
    double Eoed_ref;

    // конструктор
    void ClearAll ()
    {
        Intervals.clear ();
        TVoidValueWork::SetNoValue (Pref    );
        TVoidValueWork::SetNoValue (Eoed_ref);
    }

};
/*------------------------------------------------------------------*/



#endif // DIALOGPROCESSCMPRS_H

