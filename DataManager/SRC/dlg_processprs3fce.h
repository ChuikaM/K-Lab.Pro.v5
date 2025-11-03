#ifndef DIALOGPROCESSPRS3FCE_H
#define DIALOGPROCESSPRS3FCE_H

#include <QDialog>
#include "datamanager.h"
#include "probadatamodel.h"
#include "experiment_data.h"
#include "qcustomplot.h"

#include <QTimer>

namespace Ui {
class DialogProcessPrs3FCE;
};

//class Mk_DlgGoodLineSetting;

class DialogProcessPrs3FCE : public QDialog
{
    Q_OBJECT

public:
    explicit DialogProcessPrs3FCE (QWidget *parent = 0);
    ~DialogProcessPrs3FCE();

    void SetMainObject (TDataManager *pMainObject);

    void SetMainTitle (QString s);
//  void SetData      (TProbaDataModel *pModel);
//  void GetData      (TProbaDataModel *pModel);
//  void SetData      (QAbstractItemModel *pModel);
//  void GetData      (QAbstractItemModel *pModel);
    void SetProbaDataModel (QAbstractItemModel *pModel);
    QAbstractItemModel * GetProbaDataModel ();
    void SetData (TDBTableProcess_Prs3 &argProcessData);
    void GetData (TDBTableProcess_Prs3 &argProcessData);

    void ShowWithCallMakeReport () {show(); setModal(true); on_btnReportCreate_clicked ();};

    // подготовка данных для отчёта, по параметрам Fi, C (в т. ч. и графиков)
    // для случая, когда расчёт уже произведён
    void MakeDataForReport (/*TReportParamsCommon &argParamsCommon, */TReportParamsPrs3 &argReportPrs3);

    typedef enum
    {
        fce_fc_eMODE_FCE = 1,
        fce_fc_eMODE_FC  = 2,
        fce_fc_eMODE_E   = 3,

        fce_fc_eMODE_FC_SHEAR = 4,

        fce_fc_eMODE_Stub = 0
    }
    TFCE_FC_E_Mode;

    void SetFCE_FC_E (TFCE_FC_E_Mode mode);

    TFCE_FC_E_Mode FCE_FC_E_Mode;

    // временный способ указать какой тип обработки PRS3 используется,
    // чтобы знать, с какой таблицей в БД иметь дело.
    // может быть "PRS3_FCE", "PRS3_FC", "PRS3_E", "PRS3_CU" и "PRS3"
    QString ProcessType;

    bool WasReportMade (QString &argReportFileName);

public slots:
    void SetModeNew  ();
    void SetModeView ();
    void SetModeEdit ();

private:
// 04.02.24
    void closeEvent( QCloseEvent* event );
    bool MKCalcFiAndC_GOST ();

    void MK_ShowMohrRound(QCustomPlot *plt , double Start_point,double diameter , QColor color1 );

    void Mk_LinePainter(double c,double fi,double max_x);
    void MkRepaintSelectedCircles(int count,double* kR);
    bool MK_Flag_SetRange=false;  // не использовать полукруги MK для размеров графика Кулона-Мора
    // Cохранение csv - файла
    void   MkReplaceCSV(int obrazcy_list_idx,double kR);

    TDBTableProcess_Prs3 ProcessData;

    typedef struct TProcessDataForOneObrazec
    {
//      int ObrazecID;

        bool UsedFlagFIC;
        bool UsedFlagE  ;

        QVector <double> Sigma1  ;
        QVector <double> Epsylon1;
        QVector <double> Deviator;

        QVector <double> ShearPressure;
        QVector <double> ShearDeform  ;

        double Sigma1Max  ;
        double Epsylon1Max;
        double DeviatorMax;

        double Sigma1CTC  ;
        double Epsylon1CTC;
        double DeviatorCTC;

        double Sigma1_50  ;
        double Epsylon1_50;
        double Deviator_50;

        double Sigma3;

        double DestructPoint_Sigma1  ;
        double DestructPoint_Epsylon1;
        double DestructPoint_EpsylonV;
        double DestructPoint_Deviator;
        double DestructPoint_Ppore   ;

        int    FirstCTCPoint;

        QVector <double> CoulombMohrRoundSigma;
        QVector <double> CoulombMohrRoundTau  ;

//      QCPGraph *pGraphSigmaEpsylon;
//      QCPGraph *pGraphCoulombMohr ;

//      QCPCurve *pCurveReportCoulombMohr    ;
//      QCPCurve *pCurveReportDeviatorEpsylon;

        QString   GruntState;
        QString   Equipment ;
        TNN_KN_KD ExperimentSchema;
        QString   ExperimentMode  ;
        double    ObrazecDiameter ;
        double    ObrazecHeight   ;
        QDateTime DATE            ; ///< дата проведения эксперимента над данным образцом

        double PorePressMax;
        double PorePressMin;

//    MK сигмы для для пересчёта отображения диаграмм
        double MKSigma1Max;
//      double SigmaVerticalForShear;
    }
    TProcessDataForOneObrazec;
    void   ClearProcessDataForOneObrazec (TProcessDataForOneObrazec *pObrazec)
    {
        pObrazec->UsedFlagFIC = false;
        pObrazec->UsedFlagE   = false;
        pObrazec->Sigma1  .clear ();
        pObrazec->Epsylon1.clear ();
        pObrazec->Deviator.clear ();
        pObrazec->Sigma1Max   = 0.0;
        pObrazec->Epsylon1Max = 0.0;
        pObrazec->DeviatorMax = 0.0;
        pObrazec->Sigma1CTC   = 0.0;
        pObrazec->Epsylon1CTC = 0.0;
        pObrazec->DeviatorCTC = 0.0;
        pObrazec->Sigma1_50   = 0.0;
        pObrazec->Epsylon1_50 = 0.0;
        pObrazec->Deviator_50 = 0.0;
        pObrazec->Sigma3      = 0.0;
        pObrazec->CoulombMohrRoundSigma.clear ();
        pObrazec->CoulombMohrRoundTau  .clear ();
//      pObrazec->pGraphSigmaEpsylon = 0;
//      pObrazec->pGraphCoulombMohr  = 0;

//      pObrazec->pCurveReportCoulombMohr     = 0;
//      pObrazec->pCurveReportDeviatorEpsylon = 0;
    }
    QVector <TProcessDataForOneObrazec> ProcessDataForObrazcy;

    bool   GetExperimentDataForObrazec (int obrazcy_list_idx, TProcessDataForOneObrazec *pObrazec);


    double NewCalcVal_Fi ;
    double NewCalcVal_C  ;
    double NewCalcVal_E50;
    double NewCalcVal_Etangent;
    double NewCalcVal_FiCApproxA;
    double NewCalcVal_FiCApproxB;

    Ui::DialogProcessPrs3FCE *ui;
    TDataManager *pMainObject;
    QAbstractItemModel *pProbaDataModel;
    TDBTableRecordProba             Proba  ;
    QVector <TDBTableRecordObrazec> Obrazcy;
    TExperimentData_Prs3 *pExperimentData;

    QList <bool> UsingForFiC;
    QList <bool> UsingForE  ;
/*
    enum Mode
    {
        modeImport = 1,
        modeEdit   = 2,
        modeView   = 3,

        modeStub   = 0
    };
    int  Mode;
*/
/*
    bool   GetPointsForExperiment (int obrazcy_list_idx, QVector <double> &epsilon1, QVector <double> &deviator, QVector <double> &sigma1,
                                   double &max_epsilon1, double &max_deviator, double &max_sigma1, double &sigma3, int &first_act_point);
*/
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

    bool CalcFiAndC ();
    bool CalcFiAndC_GOST ();
    bool CalcE50    ();
    bool CalcEtangent ();

    typedef struct TGraphForCalcE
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
    QCPGraph *GraphCalcESecant   ;
    QCPGraph *GraphCalcETangent  ;

    QCPGraph *GraphEMaxSigma1;
    QCPGraph *GraphESigma1_50;
    QCPGraph *GraphEMinSigma1;
    QCPGraph *GraphEEpsylon1_50;
    QCPGraph *GraphESecant   ;
    QCPGraph *GraphETangent  ;

//  QString ReportFileName;

    void ShowReportPanel ();
/*
    QVector <QCPCurve *> pCurveSigmaEpsylon_0       ;
    QVector <QCPCurve *> pCurveCoulombMohr_0        ;
    QVector <QCPCurve *> pCurveReportCoulombMohr    ;
    QVector <QCPCurve *> pCurveReportDeviatorEpsylon;
*/

    void ShowCalcParamsE ();
    void HideCalcParamsE ();
    bool CalcParamsEIsVisible;

    // параметры для расчёта E (Etangent)
    enum TCalcModeEtangent
    {
        etancalcmodeAUTO   = 1,
        etancalcmodeMANUAL = 2,

        etancalcmodeStub = 0

    } CalcModeEtangent;
//  int CalcETangentManual_Point1;
//  int CalcETangentManual_Point2;
    int MouseClickOnGraphMode;  ///< 0 - обычный режим (выделение графика)
                                ///  1 - указание точки 1 для ручного расчёта Etangent
                                ///  2 - указание точки 2 для ручного расчёта Etangent
    QCPItemTracer *pGraphTracer;
    double CalcEtangentManual_Point1_Epsylon1;
    double CalcEtangentManual_Point1_Sigma1  ;
    double CalcEtangentManual_Point2_Epsylon1;
    double CalcEtangentManual_Point2_Sigma1  ;

    bool flagIn_on_rbtCalcParamsE_Auto_clicked  ;
    bool flagIn_on_rbtCalcParamsE_Manual_clicked;

    double CalcEtangentCoefB;
    bool   FlagCalcEtangentCoefB_IsUnknown;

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
    void SlotSetRangeCoulombMohr_2 ();
    void SlotSetRangeCoulombMohr_0 ();
    void SlotSetRangeReportCoulombMohr ();

    void SlotPlotCalcEMouseClick (QMouseEvent *);
    void SlotPlotCalcESelectChanged ();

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
    void on_btnCalcParamE_clicked();
    void on_btnCalcParamsE_Point1_clicked();
    void on_btnCalcParamsE_Point2_clicked();
    void on_rbtCalcParamsE_Auto_clicked();
    void on_rbtCalcParamsE_Manual_clicked();
    void on_chkShowCalcLines_E50_clicked();
    void on_chkShowCalcLines_Etangent_clicked();

    void SlotAdjustSize () {this->adjustSize ();}

    void MakeMainTitleText ();
    void MK_SlotDlgChooseRad();
    int Mk_SlotGoodLineShow1(double c,double fi,double* pkR);
   void MK_SlotCalcLineUsingKR(double* kR,double* pfi,double* c);
   void MkSaveSlot(double* kR, int kRCoint );
};

#endif // DIALOGPROCESSPRS3FCE_H
