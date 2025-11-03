/**
  ******************************************************************
  * @file    dlg_processslump.h
  * @author  Kamenika-Lab
  * @version 0.2
  * @date    first commit: 16.11.2021
  * @date    last update : 16.02.2022
  * @brief   K-Lab.Pro
  * @details header-file for dialog of slump experiment processing
  ******************************************************************
  * @attention
  *
  * <h2><center>&copy; COPYRIGHT 2017-2021 ProgressGeo</center></h2>
  * All rights reserved
  *
  ******************************************************************
  */

#ifndef DLG_PROCESSSLUMP_H
#define DLG_PROCESSSLUMP_H

#include <QDialog>
/*
#include "datamanager.h"
#include "probadatamodel.h"
#include "experiment_data.h"
*/
#include "qcustomplot.h"
#include <QTimer>
#include "void_value_work.h"

#include "experiment_type_data_SLUMP.h"
#include "datatablestruct.h"
#include "reportparams.h"

namespace Ui {
class DialogProcessSlump;
}

//using namespace spcExpType_SLUMP;

class DialogProcessSlump : public QDialog
{
    Q_OBJECT

public:
    explicit DialogProcessSlump(QWidget *parent = 0);
    ~DialogProcessSlump();
    void SetMainTitle (QString s);
    void SetMonolithData (TDBTableRecordProba * in_pMonolithData);
    void SetObrazcyList  (const QList <spcExpType_SLUMP::TObrazecAndExperimentData> * in_Obrazcy);
    void SetProcessData  (spcExpType_SLUMP::TProcessData_Slump   inProcessData);
    void GetProcessData  (spcExpType_SLUMP::TProcessData_Slump &outProcessData) {outProcessData = ProcessData_Result;}
/*
    void SetMainObject (TDataManager *pMainObject);
    void SetProbaDataModel (QAbstractItemModel *pModel);
    QAbstractItemModel * GetProbaDataModel ();
    void SetData (TDBTableProcess_Universal &argProcessData);
    void GetData (TDBTableProcess_Universal &argProcessData);

    // подготовка данных для отчёта
    // для случая, когда расчёт уже произведён
    void MakeDataForReport (TReportParamsSlump &argReportSlump);

    bool WasReportMade (QString &argReportFileName);
*/
    // подготовка данных для отчёта
    // для случая, когда расчёт уже произведён
    void MakeDataForReport (TReportParamsSlump &argReportSlump);

    virtual void setVisible (bool set)
    {
        QDialog::setVisible (set);
        if (set) SlotOnOpenDialog ();
    }

public slots:

    void SetModeNew  ();
    void SetModeView ();
    void SetModeEdit ();

private:
    Ui::DialogProcessSlump *ui;

    typedef enum TMainMode
    {
        mainmodeNew  = 1,
        mainmodeEdit = 2,
        mainmodeView = 3,

        mainmodeStub = 0
    }
    TMainMode;
    TMainMode MainMode;

    const TDBTableRecordProba * pMonolithData;
    const QList <spcExpType_SLUMP::TObrazecAndExperimentData> * pObrazcy;

    spcExpType_SLUMP::TProcessData_Slump ProcessData_Result;    ///< данные обработки текущие (если они уже имеются)
    spcExpType_SLUMP::TProcessData_Slump ProcessData_Temp  ;    ///< данные обработки готовящиеся стать новыми текущими

    spcExpType_SLUMP::TProcessData_Slump ProcessData_AtStart;   ///< первоначальные данные обработки (чтобы отслеживать, что обработка была изменена)

    typedef enum TSubMode
    {
        submodeShowResult  = 0,
        submodeMakeProcess = 1,
        submodeShowProcessDetails = 2
    }
    TSubMode;
    TSubMode ShowResult_MakeProcess_SubMode;

    int ColorSelectCounter;
    QColor AutoColorForTrend ();
    QColor ContrastTextColor (const QColor &BackgroundColor);

    void ShowValOnLabel (QLabel *pLabel, double Val);

    // Переотрисовка таблицы со списком образцов чтобы отобразить
    // признаки использования экспериментов.
    void ShowUsingSignsInObrazcyList ();

    // дополнительные расчёты для исходных точек
    // - проход по всем точкам исходных данных чтобы заполнить возможно
    //   недостающие поля (может потребоваться потом для отчётов)
    void PreProcess_CalcMissingValuesInSrcData (spcExpType_SLUMP::TObrazecAndExperimentData &ioObrazecAndExperimentData);

    /// \brief MakeProcess - собственно расчёт (обработка) в зависимости от
    ///     выбранного метода, а также отрисовка данных производящегося расчёта.
    void MakeProcess ();

    /// \brief Нахождение в исходных данных эксперимента точек, соответствующих
    /// условной стабилизации деформации (это точки границ ступеней
    /// нагружения). Эти данные заносятся в отдельный массив точек для
    /// дальнейшей обработки
//  void MakeProcess_SelectStabilizationPoints (QList <spcExpType_SLUMP::TExperimentOnePointData>  inExperimentData,
//                                              QList <spcExpType_SLUMP::TExperimentOnePointData> &ioSelectedData  );
    void MakeProcess_SelectStabilizationPoints ();
    void SelectStabilizationPoints_ForUsedExperiment (spcExpType_SLUMP::TExperimentDataUsedInProcess &ioUsedObrazecData);

    /// \brief расчёт значений параметров на ступенях нагружения
    /// - проход по всем точкам стабилизации и расчёт всех необходимых
    ///   значений на этих точках и интервалах между ними
//  void MakeProcess_CalcValuesInStabilizationPoints (spcExpType_SLUMP::TObrazecAndExperimentData ioObrazecAndExperimentData);    //QList <spcExpType_SLUMP::TExperimentOnePointData> &ioSelectedData  );
//  void MakeProcess_CalcValuesInStabilizationPoints (QList <spcExpType_SLUMP::TExperimentOnePointData> &ioSelectedData  );
//  void MakeProcess_CalcValuesInStabilizationPoints (spcExpType_SLUMP::TExperimentDataUsedInProcess &ioUsedExperiment);
    void MakeProcess_CalcValuesInStabilizationPoints ();
    void CalcValuesInStabilizationPoints_ForUsedExperiment (spcExpType_SLUMP::TExperimentDataUsedInProcess &ioUsedObrazecData);

    // нахождение параметра Pзаданное (Pз, оно же Pset)
    void MakeProcess_OneCurve_Pset ();
    void MakeProcess_TwoCurve_Pset ();

    // расчёт параметра EpsylonSL
    void MakeProcess_CalcEpsylonSl_ForSoakAtEnd (int inUsedExperimentIdx);
    void SoakAtEnd_CalcEpsylonSl_ForProcess (spcExpType_SLUMP::TProcessData_Slump &ioProcessData, int inUsedExperimentIdx);
    void MakeProcess_OneCurve_CalcEpsylonSl ();
    void MakeProcess_TwoCurve_CalcEpsylonSl ();
    void TwoCurve_CalcEpsylonSl_ForProcess (spcExpType_SLUMP::TProcessData_Slump &ioProcessData);

    // расчёт параметра Psl
    void MakeProcess_TwoCurve_CalcPsl ();

    // отображение данных на графике расчёта
    void MakeProcess_OneCurve_ShowDiagramm      ();
    void MakeProcess_TwoCurve_ShowDiagramm      ();
    void MakeProcess_Combined_ShowDiagramm      ();
    void MakeProcess_FourFiveCurve_ShowDiagramm ();

    // заполнение таблицы текущих расчётных данных по ступеням нагружения
    void MakeProcess_ShowTable (QTableWidget *inPTable, int inObrazecIdxInUsedList);
    void MakeProcess_OneCurve_ShowTable ();
    void MakeProcess_TwoCurve_ShowTable ();

    // показ аременных результирующих данных (отдельных чисео, которые
    // не относятся к таблице)
    void MakeProcess_OneCurve_ShowCurrValues ();
    void MakeProcess_TwoCurve_ShowCurrValues ();

    /// @brief TCalcTableColumns - содержимое столбцов рассчётной таблицы
    typedef enum TCalcTableColumns
    {
        calctablecolNo         =  0,    ///< No ступени
        calctablecolPI_1       =  1,    ///< P начала ступени
        calctablecolPI         =  2,    ///< P завершения ступени
        calctablecolEPSYLONI_1 =  3,    ///< отн. деформация начала ступени
        calctablecolEPSYLONI   =  4,    ///< отн. деформация завершения ступени
        calctablecolKPORISTI_1 =  5,    ///< коэф. порист. начала ступени
        calctablecolKPORISTI   =  6,    ///< коэф. порист. завершения ступени
        calctablecolEOED       =  7,    ///< Eoed на текущей ступени
        calctablecolEK         =  8,    ///< Ek   на текущей ступени
        calctablecolM0         =  9,    ///< m0   на текущей ступени
        calctablecolDELTA_H_1  = 10,    ///< deltaH начала ступени
        calctablecolDELTA_H    = 11,    ///< deltaH завершения ступени

        calctablecolCOUNT  = 12, ///< Общее число используемых стобцов
        calctablecolCStub  = 0
    }
    TCalcTableColumns;

    /// \brief ShowMainTitle - показ текста основного заголовка в
    ///     зависимости от того, какой режим работы окна выбран
    ///     (New, Edit, View)
    void ShowMainTitle ();

    /// \brief ShowMonolithData - отображение общих данных монолита
    ///     (для сведения)
    void ShowMonolithData ();

    /// \brief ShowResult - комплексный показ текущих ланных
    /// обработки (без показа деталей расчёта)
    /// \details cgthdf устанавливается подрежим просмотра
    /// (см. @ref SetSubMode_ShowResult ), после чего вызывается
    /// отрисовка всех необходимых элементов отображения
    void ShowResult ()
    {
        SetSubMode_ShowResult ();

        ShowResultProcessData_InValuePanel ();
        ShowResultProcessData_InDiagramm   ();
        ShowOrHideProceesEnterButtonPanel  ();
        ShowOrHideMainDialogButtons        ();
        ShowOrHideProcessExitButtons       ();
        ShowOrHideProcessSchemeIndicators  ();
        ShowUsingSignsInObrazcyList        ();
    }

    /// \brief SetSubMode_ShowResult - установка подрежима (состояния)
    /// отображения данных текущего имеющегося расчёта.
    void SetSubMode_ShowResult ();

    /// \brief SetSubMode_MakeProcess - установка подрежима (состояния)
    /// проведения расчёта по соответствующей схеме
    /// \param inScheme - схема, по которой должен проводиться расчёт
//  void SetSubMode_MakeProcess (spcExpType_SLUMP::TScheme inScheme);
    /// \brief SetSubMode_MakeProcess - установка подрежима (состояния)
    /// проведения расчёта
    void SetSubMode_MakeProcess ();

    /// \brief ShowResultProcessData_OnValuePanel - отображение
    /// числовых (и текстовых) результирующих данных в панели
    /// числовых значений
    void ShowResultProcessData_InValuePanel ();
    /// \brief ShowResultProcessData_InValuePanel_OpenSchemePanel -
    /// составная часть ShowResultProcessData_InValuePanel,
    /// отвечает за открытие нужной вкладки в панели числовых
    /// значений в зависимости от схемы результирующего расчёта
    void ShowResultProcessData_InValuePanel_OpenSchemePanel ();

    /// \brief ShowResultProcessData_InDiagramm - отображение
    /// результирующих данных в панели обобщённого
    /// графика результатов
    void ShowResultProcessData_InDiagramm ();
    /// \brief ShowResultProcessData_InDiagramm_OpenSchemePanel -
    /// составная часть ShowResultProcessData_InDiagramm,
    /// отвечает за открытие нужной вкладки в панели обобщённого
    /// графика результатов в зависимости от схемы результирующего расчёта
    void ShowResultProcessData_InDiagramm_OpenSchemePanel ();

//  void SetResultScheme  (spcExpType_SLUMP::TScheme inScheme);

//  void ShowProcessData_Result ();

    /// \brief ShowOrHideProceesButtonPanel - показ/скрытие
    /// панелей с кнопками перехода к расчётам, то есть,
    /// с кнопками входа в подрежим расчёта
    void ShowOrHideProceesEnterButtonPanel ();

    /// \brief ShowOrHideMainDialogButtons -
    /// показ общих кнопок  диалога Ok и Cancel или Close
    /// (в зависимости от того, в каком режиме открыт диалог в целом -
    /// с возможностью проведения и сохранения расчёта или только
    /// просмотра расчёта, без его применения)
    /// Если никаких изменений обработки ещё не было сделано, то
    /// кнопки Ok и Cancel тоже прячем, а показываем Close
    void ShowOrHideMainDialogButtons ();

    /// \brief показ/скрытие кнопок Process_Apply, Process_Cancel и Process_Close,
    /// то есть, кнопок выхода из подрежима расчёта
    void ShowOrHideProcessExitButtons ();

    /// \brief показ/скрытие индикаторов того, что производится расчёт
    void ShowOrHideProcessSchemeIndicators ();

    /// \brief показ требуемой вкладки в панели диаграмм в
    /// соответствии со схемой расчёта
    void OpenProcessDiagramm ();

    /// \brief SelectTrendColor - установка цвета графику выбранного образца
    /// \param inRowInObrazcyList - номер строки выбранного образца в списке
    void SelectTrendColor (int inRowInObrazcyList);

    /// \brief Отобразить сохранённые цвета графиков в списке образцов для
    /// тех из них, которые используются в эксперименте
    /// \details По умолчанию в списке образцов задаются цвета, можно
    /// сказать, случайным образом. Однако, впоследствии пользователь может
    /// выбрать другие цвета. Эти изменения сохраняются в данных обработки.
    /// Чтобы в следующий раз при показе данных обработки отобразить выбранные
    /// цвета и нужна эта функция.
    void ShowSavedColorsForUsedObrazcy ();

/*  !!!ATT!!! если эта функция не потребуется, то данный фрагмент можно будет удалить
    void ShowResult_ForReport ()
    {
        SetSubMode_ShowResult ();
        ShowResultProcessData_InDiagramm_ForReport ();

        ShowResultProcessData_InValuePanel ();
        ShowResultProcessData_InDiagramm   ();
        ShowOrHideProceesEnterButtonPanel  ();
        ShowOrHideMainDialogButtons        ();
        ShowOrHideProcessExitButtons       ();
        ShowOrHideProcessSchemeIndicators  ();
        ShowUsingSignsInObrazcyList        ();
    }
*/

    /// \brief ShowResultProcessData_InDiagramm_ForReport - отображение
    /// результирующих данных в панели, предназначенной для
    /// экспорта графика результатов в отчёт
    void ShowResultProcessData_InDiagramm_ForReport ();
    /// \brief ShowResultProcessData_InDiagramm_OpenSchemePanel_ForReport -
    /// составная часть ShowResultProcessData_InDiagramm_ForReport,
    /// отвечает за открытие нужной вкладки в панели экспорта обобщённого
    /// графика результатов в отчёт (в зависимости от схемы результирующего расчёта)
    void ShowResultProcessData_InDiagramm_OpenSchemePanel_ForReport ();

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

/*
    TDBTableProcess_Universal ProcessData;

    typedef enum
    {
        soil_st_dry         = 0,
        soil_st_part_soaked = 1,
        soil_st_soaked      = 2,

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

        QVector <QString> SoakedStateString;
        QVector <TSoilSt> SoakedStateCode  ;

        double PressureMax;
        double EpsylonMax ;
        double EfMax      ;
        double KPoristMax ;
        double mfMax      ;

        double deltaHg;
        double H1;

        QString GruntState;
        QString Equipment ;
        double  Beta      ;
//      bool    IsThawing ;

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

    // CalcAthAndMth - расчёт величин Ath и Mth путём проведения
    // аппроксимирующей касательной к точкам графика
    bool CalcAthAndMth ();

    void CalcAllOk ();
*/
private slots:
/*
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
*/
    void on_btnTest1_clicked();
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

    void contextMenuRequest(QMouseEvent *);
    void showLegend();
    void hideLegend();
    void on_btnHelp_clicked();

    void on_btnMakeProc_OneCurve_clicked();
    void on_btnMakeProc_TwoCurve_clicked();
    void on_btnMakeProc_Combined_clicked();
    void on_btnMakeProc_FourFiveCurve_clicked();
    void on_btnProcessAll_Apply_clicked();
    void on_btnProcessAll_Cancel_clicked();
    void on_btnProcessAll_Close_clicked();

    void FillTableObrazcy ();

    void SlotSelectionChanged ();
    void SlotOnTableClicked   (int Row, int Column);

    void SlotOnOpenDialog ();
    void on_btnViewProc_clicked();
};

/*------------------------------------------------------------------*/
/* TDataForEoedPowerFunApprox - подготовленные данные для расчёта   */
/* показателя аппроксимирующей функции степенной функции для Eoed   */
/*------------------------------------------------------------------*/
namespace NAMESPACE_PROCESS_SLUMP
{
/*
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
*/
} // end namespace NAMESPACE_PROCESS_SLUMP
/*------------------------------------------------------------------*/

#endif // DLG_PROCESSSLUMP_H
