#ifndef DIALOGPROCESSPRS3EUR_H
#define DIALOGPROCESSPRS3EUR_H

#include <QDialog>
#include "datamanager.h"
#include "probadatamodel.h"
#include "experiment_data.h"
#include "qcustomplot.h"

#include <QTimer>

namespace Ui {
class DialogProcessPrs3EUR;
}

class DialogProcessPrs3EUR : public QDialog
{
    Q_OBJECT

public:
    explicit DialogProcessPrs3EUR (QWidget *parent = 0);
    ~DialogProcessPrs3EUR();

    void SetMainObject (TDataManager *pMainObject);

    void SetMainTitle (QString s);
    void SetProbaDataModel (QAbstractItemModel *pModel);
    QAbstractItemModel * GetProbaDataModel ();
    void SetData (TDBTableProcess_Prs3 &argProcessData);
    void GetData (TDBTableProcess_Prs3 &argProcessData);

    void ShowWithCallMakeReport () {show(); setModal(true); on_btnReportCreate_clicked ();}

    // подготовка данных для отчёта, по параметрам Fi, C (в т. ч. и графиков)
    // для случая, когда расчёт уже произведён
    void MakeDataForReport (/*TReportParamsCommon &argParamsCommon, */TReportParamsPrs3 &argReportPrs3);

    // временный способ указать какой тип обработки PRS3 используется,
    // чтобы знать, с какой таблицей в БД иметь дело.
    // может быть "PRS3_FCE", "PRS3_FC", "PRS3_E", "PRS3_CU" и "PRS3"
    QString ProcessType;

    void SomePrepare ();

    bool WasReportMade (QString &argReportFileName);

public slots:
    void SetModeNew  ();
    void SetModeView ();
    void SetModeEdit ();

private:
    TDBTableProcess_Prs3 ProcessData;

    typedef struct TProcessDataForOneObrazec
    {
//      int ObrazecID;

//      bool UsedFlagFIC;
        bool UsedFlagE  ;

        QVector <double> Sigma1  ;
        QVector <double> Epsylon1;
        QVector <double> Deviator;
        QVector <double> EpsylonV;

        double Sigma1Max  ;
        double Epsylon1Max;
        double DeviatorMax;
        double EpsylonVMax;

        double Sigma1CTC  ;
        double Epsylon1CTC;
        double DeviatorCTC;
        double EpsylonVCTC;

        double Sigma1_50  ;
        double Epsylon1_50;
        double Deviator_50;
        double EpsylonV_50;

        double Sigma3;

        int    FirstCTCPoint;

        QString   GruntState;
        QString   Equipment ;
        TNN_KN_KD ExperimentSchema;
        QString   ExperimentMode  ;
        double    ObrazecDiameter ;
        double    ObrazecHeight   ;
        QDateTime DATE            ; ///< дата проведения эксперимента над данным образцом

        double PorePressMax;
        double PorePressMin;
    }
    TProcessDataForOneObrazec;

    void   ClearProcessDataForOneObrazec (TProcessDataForOneObrazec *pObrazec)
    {
//      pObrazec->UsedFlagFIC = false;
        pObrazec->UsedFlagE   = false;
        pObrazec->Sigma1  .clear ();
        pObrazec->Epsylon1.clear ();
        pObrazec->Deviator.clear ();
        pObrazec->EpsylonV.clear ();

        pObrazec->Sigma1Max   = 0.0;
        pObrazec->Epsylon1Max = 0.0;
        pObrazec->DeviatorMax = 0.0;
        pObrazec->EpsylonVMax = 0.0;

        pObrazec->Sigma1CTC   = 0.0;
        pObrazec->Epsylon1CTC = 0.0;
        pObrazec->DeviatorCTC = 0.0;
        pObrazec->EpsylonVCTC = 0.0;

        pObrazec->Sigma1_50   = 0.0;
        pObrazec->Epsylon1_50 = 0.0;
        pObrazec->Deviator_50 = 0.0;
        pObrazec->EpsylonV_50 = 0.0;

        pObrazec->Sigma3      = 0.0;
    }
    QVector <TProcessDataForOneObrazec> ProcessDataForObrazcy;

    bool   GetExperimentDataForObrazec (int obrazcy_list_idx, TProcessDataForOneObrazec *pObrazec);

/*
    double NewCalcVal_Fi ;
    double NewCalcVal_C  ;
    double NewCalcVal_E50;
    double NewCalcVal_Etangent;
    double NewCalcVal_FiCApproxA;
    double NewCalcVal_FiCApproxB;
    double NewCalcVal_Puasson; 
    double NewCalcVal_Dilatan; */
    double NewCalcVal_Eur;

    Ui::DialogProcessPrs3EUR *ui;
    TDataManager *pMainObject;
    QAbstractItemModel *pProbaDataModel;
    TDBTableRecordProba             Proba  ;
    QVector <TDBTableRecordObrazec> Obrazcy;
    TExperimentData_Prs3 *pExperimentData;

//  QList <bool> UsingForFiC;
    QList <bool> UsingForE  ;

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

        calcmodeStub = 0
    }
    TCalcMode;
    TCalcMode CalcMode;

    void SetCalcModeNone ();
    void SetCalcModeE    ();
    void SetCalcModeFIC  ();
    void CalcButtonsSetVisible ();

    int ColorSelectCounter;
    QColor AutoColorForTrend ();
    QColor ContrastTextColor (const QColor &BackgroundColor);
/*
    bool CalcFiAndC ();
    bool CalcFiAndC_GOST ();
    bool CalcE50    ();
    bool CalcEtangent (); */
    bool CalcEur ();

    typedef struct TGraphForCalcE
    {
        int ObrazecIdxInList;
        QCPGraph *pGraph;
        QCPCurve *pGraphCurve;
/*
        QVector <double> Sigma1  ;
        QVector <double> Epsylon1;
        QVector <double> Deviator;
        double Sigma1Max;
        int    FirstActPoint;
*/
    }
    TGraphForCalcE;

    QVector <TGraphForCalcE> GparhsForCalcE;
//  void SaveGraphForCalcE (TGraphForCalcE &Graph, QVector <double> &epsilon1, QVector <double> &deviator, QVector <double> &sigma1);
    int               SelectedGraphForCalcE;
    double            ESecLine_X1;
    double            ESecLine_Y1;
    double            ESecLine_X2;
    double            ESecLine_Y2;

    QCPGraph *GraphCalcEMaxSigma1;
    QCPGraph *GraphCalcESigma1_50;
    QCPGraph *GraphCalcEMinSigma1;
    QCPGraph *GraphCalcEEpsylon1_50;
//  QCPGraph *GraphCalcESecant   ;
//  QCPGraph *GraphCalcETangent  ;
    QCPGraph *GraphCalcE        ;
    QCPGraph *GraphCalcEurPoint1;
    QCPGraph *GraphCalcEurPoint2;

    QCPGraph *GraphEMaxSigma1;
    QCPGraph *GraphESigma1_50;
    QCPGraph *GraphEMinSigma1;
    QCPGraph *GraphEEpsylon1_50;
//  QCPGraph *GraphESecant   ;
//  QCPGraph *GraphETangent  ;
    QCPGraph *GraphE         ;

//  QString ReportFileName;

    void ShowReportPanel ();

    void ShowCalcParamsE ();
    void HideCalcParamsE ();
    bool CalcParamsEIsVisible;

    // параметры для расчёта E (Etangent)
    enum TCalcModeE
    {
        etancalcmodeAUTO   = 1,
        etancalcmodeMANUAL = 2,

        etancalcmodeStub = 0

    } CalcModeE;

    int MouseClickOnGraphMode;  ///< 0 - обычный режим (выделение графика)
                                ///  1 - указание точки 1 для ручного расчёта E
                                ///  2 - указание точки 2 для ручного расчёта E
    QCPItemTracer *pGraphTracer;
    double CalcEManual_Point1_Epsylon1;
    double CalcEManual_Point1_Sigma1  ;
    double CalcEManual_Point2_Epsylon1;
    double CalcEManual_Point2_Sigma1  ;
//  double CalcEManual_Point1_EpsylonV;
//  double CalcEManual_Point2_EpsylonV;

    bool flagIn_on_rbtCalcParamsE_Auto_clicked  ;
    bool flagIn_on_rbtCalcParamsE_Manual_clicked;

//  double CalcEtangentCoefB;
//  bool   FlagCalcEtangentCoefB_IsUnknown;
    double CalcECoefB;
    bool   FlagCalcECoefB_IsUnknown;

    class TExperimentDataPart
    {
      public:
        TExperimentDataPart () : TExperimentDataPart (QString()) {}
        TExperimentDataPart (QString argName)
        {
            Name = argName;
            BeginPoint = -1;
            EndPoint   = -1;
            CrossPoint = -1;
        }

        QString Name  ;
        int BeginPoint;
        int EndPoint  ;
        int CrossPoint;
    };

    QList <TExperimentDataPart> UnloadParts;
    void FillUnloadParts (int obrazec_idx);
    bool FindUnloadAndReloadCross (int obrazec_idx, int &cross_point_iidx);
    bool FindReloadPointsBySigma (int obrazec_idx, double sigma, int &point_under_idx, int &point_over_idx);
    double CFG_FillUnloadParts_HiRatio;
    double CFG_FillUnloadParts_LoRatio;
    double CFG_UnReloadCross_FindStartRatio;

    // настройка вывода графиков для отчёта
    struct
    {
        int  Pressure_Precision;
        bool Pressure_Unit_MPa ;
        bool EpsylonDirection_Down;
    }
    Report_Plot_Format;

private slots:
    void SlotShowProcessedData ();
    void SlotSelectionChanged ();
    void SlotOnTableClicked (int Row, int Column);
    void SlotRepaintAndRecalc ();

    void SlotPlotCalcEMouseClick (QMouseEvent *);
    void SlotPlotCalcESelectChanged ();

    void SlotApply ();

    void on_btnDiagramm2_clicked();
    void on_btnDiagramm1_clicked();
    void on_btnDiagramm3_clicked();
    void on_btnDiagramm4_clicked();
    void on_btnDiagramm0_clicked();
//  void on_btnCalcFicOk_clicked();
//  void on_btnCalcFicCancel_clicked();
    void on_btnCalcEOk_clicked();
    void on_btnCalcECancel_clicked();
//  void on_btnCalcFicClose_clicked();
    void on_btnCalcEClose_clicked();
    void on_btnTest1_clicked();
    void on_btnReportCreate_clicked();
    void on_btnReportView_clicked();
    void on_btnReportDelete_clicked();
    void on_btnReportNew_clicked();
    void on_btnCalcParamE_clicked();
    void on_btnCalcParamsE_Point1_clicked();
    void on_btnCalcParamsE_Point2_clicked();
    void on_rbtCalcParamsE_Auto_clicked();
    void on_rbtCalcParamsE_Manual_clicked();
//  void on_chkShowCalcLines_E50_clicked();
//  void on_chkShowCalcLines_Etangent_clicked();
    void on_chkShowCalcLines_E_clicked();

    void SlotAdjustSize () {this->adjustSize ();}

    void SlotCalcParamsE_AutoK1 ();
    void SlotCalcParamsE_AutoK2 ();
};

#endif // DIALOGPROCESSPRSEUR_H
