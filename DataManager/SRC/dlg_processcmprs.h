#ifndef DIALOGPROCESSCMPRS_H
#define DIALOGPROCESSCMPRS_H

#include <QDialog>
#include "datamanager.h"
#include "probadatamodel.h"
#include "experiment_data.h"
#include "qcustomplot.h"

#include <QTimer>
#include <QTextBrowser>

#include "math_methods.h"

namespace Ui {
class DialogProcessCmprs;
}

class DialogProcessCmprs : public QDialog
{
    Q_OBJECT

public:
    explicit DialogProcessCmprs(QWidget *parent = 0);
    ~DialogProcessCmprs();

    void SetMainObject (TDataManager *pMainObject);

    void SetMainTitle (QString s);
    void SetProbaDataModel (QAbstractItemModel *pModel);
    QAbstractItemModel * GetProbaDataModel ();
    void SetData (TDBTableProcess_Cmprs &argProcessData);
    void GetData (TDBTableProcess_Cmprs &argProcessData);

    // подготовка данных для отчёта (в т. ч. и графиков)
    // для случая, когда расчёт уже произведён
    void MakeDataForReport (/*TReportParamsCommon &argParamsCommon, */TReportParamsCmprs &argReportCmprs);

    void ShowWithCallMakeReport () {show(); setModal(true); on_btnReportCreate_clicked ();}

    bool WasReportMade (QString &argReportFileName);

public slots:
    void SetModeNew  ();
    void SetModeView ();
    void SetModeEdit ();

private:
    Ui::DialogProcessCmprs *ui;

    TDBTableProcess_Cmprs ProcessData;

    // структура данных одной точки границы (верхней или нижней) интервала расчёта
    typedef struct TOneIntervalBorderPoint
    {
        int PointIdx; ///< Индекс точки в массиве данных эксперимента (если эта точка
                      ///< взята оттуда, если же это расчётная точка, то PointIdx = -1)

        double Pressure;    ///< давление (кПа)
        double Epsylon ;    ///< отн. деформация (д.е.)
        double deltaH  ;    ///< абс. деформация (мм)

//      double Eoed    ;    ///< Eoed на интервале от предыдущей до текущей точки (кПа)
//      double KPorist ;    ///< значения в точках на границах ступеней нагружения: коэффициент пористости (д.е.)
//      double Ek      ;    ///< значения на ступенях нагружения: Ek   на интервале от предыдущей до текущей точки (кПа)
//      double m0      ;    ///< значения на ступенях нагружения: m0   на интервале от предыдущей до текущей точки (кПа-1)
    }
    TOneIntervalBorderPoint;


    typedef struct TProcessDataForOneObrazec
    {
        bool UsedFlagAll;

        QVector <double> Src_Pressure;    ///< значения во всех точках эксперимента: давление (кПа)
        QVector <double> Src_Epsylon ;    ///< значения во всех точках эксперимента: отн. деформация (д.е.)
        QVector <double> Src_deltaH  ;    ///< значения во всех точках эксперимента: абс. деформация (мм)

        /// индекс выбранной точки в полном наборе данных эксперимента (дело в том, что для расчёта
        /// компрессионного сжатия выбираются не все точки, а только границы ступеней нагружения)
        QVector <int   > PointIdx;

        QVector <double> Pressure;    ///< значения в точках на границах ступеней нагружения: давление (кПа)
        QVector <double> Epsylon ;    ///< значения в точках на границах ступеней нагружения: отн. деформация (д.е.)
        QVector <double> deltaH  ;    ///< значения в точках на границах ступеней нагружения: абс. деформация (мм)

        QVector <double> Eoed    ;    ///< значения на ступенях нагружения: Eoed на интервале от предыдущей до текущей точки (кПа)
//      QVector <double> EoedPref;
        QVector <double> KPorist ;    ///< значения в точках на границах ступеней нагружения: коэффициент пористости (д.е.)
        QVector <double> Ek      ;    ///< значения на ступенях нагружения: Ek   на интервале от предыдущей до текущей точки (кПа)
        QVector <double> m0      ;    ///< значения на ступенях нагружения: m0   на интервале от предыдущей до текущей точки (кПа-1)

        // !!!ATT!!! данные наборы точек сейчас ещё не заменяют
        //           приведённые выше массивы PointIdx, Pressure, Epsylon, deltaH.
        //           Пока что они служат вспомогательным хранилищем значений
        //           границ. Это сделано для уменьшения объёма переделок при
        //           переходе к варианту с возможным ручным заданием границ
        // точки границ интервалов расчёта, получаемые напрямую из данных эксперимента
        // (по границам ступеней нагружения)
        QVector <TOneIntervalBorderPoint> IntervalBorderPoints_Original;
        // текущие используемые точки границ интервалов расчёта
        // (изначально берутся напрямую из данных эксперимента, но
        // впоследствии могут быть изменены вручную, например, для
        // расчётов по экспериментам релаксации)
        QVector <TOneIntervalBorderPoint> IntervalBorderPoints_Current;


        double PressureMax;
        double EpsylonMax ;
        double deltaHMax  ;
        double EoedMax    ;
//      double EoedPrefMax;
        double KPoristMax ;
        double Src_PressureMax;
        double Src_EpsylonMax ;
        double Src_deltaHMax  ;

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

        pObrazec->Src_Pressure.clear ();
        pObrazec->Src_Epsylon .clear ();
        pObrazec->Src_deltaH  .clear ();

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
        pObrazec->Src_PressureMax = 0.0;
        pObrazec->Src_EpsylonMax  = 0.0;
        pObrazec->Src_deltaHMax   = 0.0;

        pObrazec->pGraphSigmaEpsylon = 0;
        pObrazec->pGraphCoulombMohr  = 0;

        pObrazec->Obrazec_KPorist_0 = 0.0;
        pObrazec->Obrazec_Beta      = 0.0;
    }
    QVector <TProcessDataForOneObrazec> ProcessDataForObrazcy;

    bool   GetExperimentDataForObrazec (int obrazcy_list_idx, TProcessDataForOneObrazec *pObrazec);

    // !!!ATT!!! данная функция для копирования набора точек в
    //           массивы PointIdx, Pressure, Epsylon, deltaH -
    //           временная - пока сейчас ещё используются эти массивы.
    //           Пока что они служат вспомогательным хранилищем значений
    //           границ. Это сделано для уменьшения объёма переделок при
    //           переходе к варианту с возможным ручным заданием границ
    // Копирование набора точек интервала в массивы, которые в текущей
    // версии непосредственно используются для отображения расчётов и др.
    void CopyCurrentIntervalBorderPointsToArrays (TProcessDataForOneObrazec *pObrazec)
    {
         pObrazec->PointIdx.clear ();
         pObrazec->Pressure.clear ();
         pObrazec->Epsylon .clear ();
         pObrazec->deltaH  .clear ();

         for (int i=0; i<pObrazec->IntervalBorderPoints_Current.count(); i++)
         {
             pObrazec->PointIdx.append (pObrazec->IntervalBorderPoints_Current.at(i).PointIdx);
             pObrazec->Pressure.append (pObrazec->IntervalBorderPoints_Current.at(i).Pressure);
             pObrazec->Epsylon .append (pObrazec->IntervalBorderPoints_Current.at(i).Epsylon );
             pObrazec->deltaH  .append (pObrazec->IntervalBorderPoints_Current.at(i).deltaH  );
         }
    }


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
    double NewCalcVal_EoedK;
    double NewCalcVal_Epsylon1A;
    double NewCalcVal_Epsylon1ZG;
    QString NewCalcVal_ApproxType;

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
    QColor DifferentCurveColor (const QColor &aSrcColor);

    void StoreIndexOfSelectedObrazec ();    ///< заносит индекс выбранного для расчёта образца в IndexOfSelectedObrazec (и 0 в SelectedGraphForCalcAll)
    int  IndexOfSelectedObrazec;

//  bool CalcFiAndC ();
//  bool CalcE50    ();
//  bool CalcParams ();
    bool CalcParamsRef ();
    void StoreDefaultValuesToBetaAndE0 ();
    void CalcParamsForExperimentPoints ();
    void ShowPointsDataInTableAndPlot ();
    void ShowEoedKAuxLinesInCalcPlot ();
    void ShowEoedKCalcValues ();
    void SelectDefaultInterval ();
    void CalcEoedK_Auto ();
    void ShowEoedKAuxLinesInReportPlot ();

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

    QTextBrowser *pHelpBrowser;

    // Для расчёта по новому ГОСТ 12248.4 требуется значение
    // вертикального напряжения от собственного веса грунта
    // (бытовое давление)
    double SigmaZGravity_MPa;

    // параметры для расчёта EoedK (ГОСТ 12248.4)
    enum TCalcModeEtangent
    {
        etancalcmodeAUTO   = 1,
        etancalcmodeMANUAL = 2,

        etancalcmodeStub = 0

    } CalcModeEtangent;

    int MouseClickOnGraphMode;  ///< 0 - обычный режим (выделение графика)
                                ///  1 - указание точки 1 для ручного расчёта Etangent
                                ///  2 - указание точки 2 для ручного расчёта Etangent
    QCPItemTracer *pGraphTracer;
    double CalcEoedKManual_Point1_Epsylon;
    double CalcEoedKManual_Point1_Sigma  ;
    double CalcEoedKManual_Point2_Epsylon;
    double CalcEoedKManual_Point2_Sigma  ;

    bool flagIn_on_rbtCalcParamsE_Auto_clicked  ;
    bool flagIn_on_rbtCalcParamsE_Manual_clicked;

    double CalcEoedKCoefB;
    bool   FlagCalcEoedKCoefB_IsUnknown;


    void ShowCalcParamsEoedK ();
    void HideCalcParamsEoedK ();
    bool CalcParamsEIsVisible;

    bool CalcPlot_LegendShow; ///< признак "показывать легенду на расчётных графиках"

    TMathMethods *pSmoothedCalcExperimentData;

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
    void on_btnHelp_clicked();
    void on_btnCalcParamE_clicked();
    void on_btnProcessConfig_clicked();
    void on_btnIntervals_clicked();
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

