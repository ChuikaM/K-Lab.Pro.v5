#ifndef DLG_PROCESSFROZENCMPRS_H
#define DLG_PROCESSFROZENCMPRS_H

#include <QDialog>
#include "datamanager.h"
#include "probadatamodel.h"
#include "experiment_data.h"
#include "qcustomplot.h"

#include <QTimer>


namespace Ui {
class DialogProcessFrozenCmprs;
}

class DialogProcessFrozenCmprs : public QDialog
{
    Q_OBJECT

public:
    explicit DialogProcessFrozenCmprs(QWidget *parent = 0);
    ~DialogProcessFrozenCmprs();

    void SetMainObject (TDataManager *pMainObject);

    void SetMainTitle (QString s);
    void SetProbaDataModel (QAbstractItemModel *pModel);
    QAbstractItemModel * GetProbaDataModel ();
    void SetData (TDBTableProcess_FrozenCmprs &argProcessData);
    void GetData (TDBTableProcess_FrozenCmprs &argProcessData);

    // подготовка данных для отчёта, по параметрам Fi, C (в т. ч. и графиков)
    // для случая, когда расчёт уже произведён
    void MakeDataForReport (/*TReportParamsCommon &argParamsCommon, */TReportParamsFrozenCmprs &argReportFrozenCmprs);

    void ShowWithCallMakeReport () {show(); setModal(true); on_btnReportCreate_clicked ();}

    bool WasReportMade (QString &argReportFileName);

public slots:
    void SetModeNew  ();
    void SetModeView ();
    void SetModeEdit ();

private:
    Ui::DialogProcessFrozenCmprs *ui;

    TDBTableProcess_FrozenCmprs ProcessData;

    typedef enum
    {
        soil_st_frozen     = 0,
        soil_st_is_thawing = 1,
        soil_st_thawed     = 2,

        soil_st_unknown = -1
    }
    TSoilSt;

    typedef struct TProcessDataForOneObrazec
    {
        bool UsedFlagAll;

        QVector <double> Pressure ;
        QVector <double> Epsylon  ;
        QVector <double> Ef       ;
        QVector <double> KPorist  ;
        QVector <double> mf       ;
        QVector <double> EpsylonTh;
        QVector <double> H;
        QVector <double> deltaH;

        QVector <QString> FrozenThawedStateString;
        QVector <TSoilSt> FrozenThawedStateCode  ;

        double PressureMax;
        double EpsylonMax ;
        double EfMax      ;
        double KPoristMax ;
        double mfMax      ;

        double deltaHg;
        double H1;

//      QCPGraph *pGraphSigmaEpsylon;
//      QCPGraph *pGraphCoulombMohr ;

        QString GruntState;
        QString Equipment ;
//      int     ExperimentSchema; // !!!ATT!!! перевести на enum
//      int     DrenType  ; // !!!ATT!!! перевести на enum
//      int     PressType ; // !!!ATT!!! перевести на enum
        double  Beta      ;
        bool    IsThawing ;

        QString ExperimentMode  ;
        double  ObrazecDiameter ;
        double  ObrazecHeight   ;

        QString Temperature;
    }
    TProcessDataForOneObrazec;

    void   ClearProcessDataForOneObrazec (TProcessDataForOneObrazec *pObrazec)
    {
        pObrazec->UsedFlagAll = false;

        pObrazec->Pressure .clear ();
        pObrazec->Epsylon  .clear ();
        pObrazec->Ef       .clear ();
        pObrazec->KPorist  .clear ();
        pObrazec->mf       .clear ();
        pObrazec->EpsylonTh.clear ();
        pObrazec->H        .clear ();
        pObrazec->deltaH   .clear ();

        pObrazec->PressureMax = 0.0;
        pObrazec->EpsylonMax  = 0.0;
        pObrazec->EfMax       = 0.0;
        pObrazec->KPoristMax  = 0.0;
        pObrazec->mfMax       = 0.0;

        pObrazec->deltaHg     = 0.0;
        pObrazec->H1          = 0.0;

//      pObrazec->pGraphSigmaEpsylon = 0;
//      pObrazec->pGraphCoulombMohr  = 0;
//      pObrazec->pGraphCalcAthMth   = 0;

        pObrazec->Temperature = "";
    }
    QVector <TProcessDataForOneObrazec> ProcessDataForObrazcy;

    bool   GetExperimentDataForObrazec (int obrazcy_list_idx, TProcessDataForOneObrazec *pObrazec);

    double NewCalcVal_Pi_1;
    double NewCalcVal_Pi  ;
    double NewCalcVal_Epsylon1i_1;
    double NewCalcVal_Epsylon1i  ;
    double NewCalcVal_Ef  ;
    double NewCalcVal_mf  ;
    double NewCalcVal_Kporist;
    double NewCalcVal_e0  ;
    double NewCalcVal_Beta;
    double NewCalcVal_nu  ;
    double NewCalcVal_DeltaHi_1;
    double NewCalcVal_DeltaHi  ;
    double NewCalcVal_mth ;
    double NewCalcVal_Ath ;

    TDataManager *pMainObject;
    QAbstractItemModel *pProbaDataModel;
    TDBTableRecordProba             Proba  ;
    QVector <TDBTableRecordObrazec> Obrazcy;
    TExperimentData_Universal *pExperimentData;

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

    bool CalcParams ();
//  bool CalcParamsRef ();

    typedef struct TGraphForCalcAll
    {
        int ObrazecIdxInList;
        QCPGraph *pGraph;
        QCPCurve *pGraphCurve;
    }
    TGraphForCalcAll;

    QVector <TGraphForCalcAll> GparhsForCalcAll;
    int               SelectedGraphForCalcAll;
    double            ESecLine_X1;
    double            ESecLine_Y1;
    double            ESecLine_X2;
    double            ESecLine_Y2;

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

    QCPGraph *GraphCalcAthMth  ;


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

    /* CalcAthAndMth - расчёт величин Ath и Mth путём проведения        */
    /* аппроксимирующей касательной к точкам графика                    */
    bool CalcAthAndMth ();

    void CalcAllOk ();

private slots:
    void SlotShowProcessedData ();
    void SlotSelectionChanged ();
    void SlotOnTableClicked (int Row, int Column);
    void SlotRepaintAndRecalc ();
    void SlotSetRangeCoulombMohr_2 ();
    void SlotSetRangeCoulombMohr_0 ();
//  void SlotSetRangeReportCoulombMohr ();
    void SlotIntervalSelected ();
//  void SlotShowEpsylonApproxPref ();
    void SlotShowEoedApproxPowerFun ();

    void SlotPlotCalcEMouseClick (QMouseEvent *);
//  void SlotPlotCalcESelectChanged ();
    void SlotPlotCalcSelectChanged ();

//  void SlotPrefChanged ();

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
    void on_btnCalcAllCloseTh_clicked();
    void on_btnCalcAllCancelTh_clicked();
    void on_btnCalcAllOkTh_clicked();
    void on_btnDiagramm3_2_clicked();

//  void contextMenuRequest(QPoint pos);
    void contextMenuRequest(QMouseEvent *);
    void showLegend();
    void hideLegend();
};

/*------------------------------------------------------------------*/
/* TDataForEoedPowerFunApprox - подготовленные данные для расчёта   */
/* показателя аппроксимирующей функции степенной функции для Eoed   */
/*------------------------------------------------------------------*/
class TDataForFrozenEoedPowerFunApprox
{
  public:

    // конструктор
    TDataForFrozenEoedPowerFunApprox () {ClearAll ();}
    // деструктор
   ~TDataForFrozenEoedPowerFunApprox () {ClearAll ();}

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

#endif // DLG_PROCESSFROZENCMPRS_H
