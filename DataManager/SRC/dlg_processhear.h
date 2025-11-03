#ifndef DLG_PROCESSHEAR_H
#define DLG_PROCESSHEAR_H

#include <QDialog>
#include "datamanager.h"
#include "probadatamodel.h"
#include "experiment_data.h"
#include "qcustomplot.h"

#include <QTimer>

namespace Ui {
class DialogProcessShear;
}

class DialogProcessShear : public QDialog
{
    Q_OBJECT

public:
    explicit DialogProcessShear (QWidget *parent = 0);
    ~DialogProcessShear();

    void SetMainObject (TDataManager *pMainObject);

    void SetMainTitle (QString s);
//  void SetData      (TProbaDataModel *pModel);
//  void GetData      (TProbaDataModel *pModel);
//  void SetData      (QAbstractItemModel *pModel);
//  void GetData      (QAbstractItemModel *pModel);
    void SetProbaDataModel (QAbstractItemModel *pModel);
    QAbstractItemModel * GetProbaDataModel ();
    void SetData (TDBTableProcess_Shear &argProcessData);
    void GetData (TDBTableProcess_Shear &argProcessData);

    // подготовка данных для отчёта, по параметрам Fi, C (в т. ч. и графиков)
    // для случая, когда расчёт уже произведён
    void MakeDataForReport (/*TReportParamsCommon &argParamsCommon, */TReportParamsShear &argReportShear);

    void ShowWithCallMakeReport () {show(); setModal(true); on_btnReportCreate_clicked ();}

    typedef enum
    {
        fce_fc_eMODE_FCE = 1,
        fce_fc_eMODE_FC  = 2,
        fce_fc_eMODE_E   = 3,

        fce_fc_eMODE_Stub = 0
    }
    TFCE_FC_E_Mode;

    void SetFCE_FC_E (TFCE_FC_E_Mode mode);

    TFCE_FC_E_Mode FCE_FC_E_Mode;

    bool WasReportMade (QString &argReportFileName);

public slots:
    void SetModeNew  ();
    void SetModeView ();
    void SetModeEdit ();

private:
    TDBTableProcess_Shear ProcessData;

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

//      double Sigma1Max  ;
//      double Epsylon1Max;
//      double DeviatorMax;

        double Sigma1CTC  ;
        double Epsylon1CTC;
        double DeviatorCTC;

        double Sigma1_50  ;
        double Epsylon1_50;
        double Deviator_50;

        double Sigma3;

        double IsShearExperimentData;
        double SigmaShearVertical;
        double ShearPressureMax;
        double ShearDeformMax;

        int    FirstCTCPoint;

        QVector <double> CoulombMohrRoundSigma;
        QVector <double> CoulombMohrRoundTau  ;

        QCPGraph *pGraphSigmaEpsylon;
        QCPGraph *pGraphCoulombMohr ;

        QString GruntState;
        QString Equipment ;
        int     ExperimentSchema; // !!!ATT!!! перевести на enum
        QString ExperimentMode  ;
        double  ObrazecDiameter ;
        double  ObrazecHeight   ;
        QDateTime DATE          ; ///< дата проведения эксперимента над данным образцом

        double PorePressMax;
        double PorePressMin;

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
//      pObrazec->Sigma1Max   = 0.0;
//      pObrazec->Epsylon1Max = 0.0;
//      pObrazec->DeviatorMax = 0.0;
        pObrazec->Sigma1CTC   = 0.0;
        pObrazec->Epsylon1CTC = 0.0;
        pObrazec->DeviatorCTC = 0.0;
//      pObrazec->Sigma1_50   = 0.0;
//      pObrazec->Epsylon1_50 = 0.0;
//      pObrazec->Deviator_50 = 0.0;
//      pObrazec->Sigma3      = 0.0;
        pObrazec->CoulombMohrRoundSigma.clear ();
        pObrazec->CoulombMohrRoundTau  .clear ();
        pObrazec->pGraphSigmaEpsylon = 0;
        pObrazec->pGraphCoulombMohr  = 0;

        pObrazec->ShearDeform.clear ();
        pObrazec->ShearPressure.clear ();
        pObrazec->IsShearExperimentData = false;
        pObrazec->SigmaShearVertical = 0.0;
        pObrazec->ShearPressureMax = 0.0;
        pObrazec->ShearDeformMax   = 0.0;
    }
    QVector <TProcessDataForOneObrazec> ProcessDataForObrazcy;

    bool   GetExperimentDataForObrazec (int obrazcy_list_idx, TProcessDataForOneObrazec *pObrazec);


    double NewCalcVal_Fi ;
    double NewCalcVal_C  ;
    double NewCalcVal_E50;
    double NewCalcVal_FiCApproxA;
    double NewCalcVal_FiCApproxB;

    Ui::DialogProcessShear *ui;
    TDataManager *pMainObject;
    QAbstractItemModel *pProbaDataModel;
    TDBTableRecordProba             Proba  ;
    QVector <TDBTableRecordObrazec> Obrazcy;
    TExperimentData_Shear *pExperimentData;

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

    QCPGraph *GraphEMaxSigma1;
    QCPGraph *GraphESigma1_50;
    QCPGraph *GraphEMinSigma1;
    QCPGraph *GraphEEpsylon1_50;
    QCPGraph *GraphESecant   ;


//  QString ReportFileName;

    void ShowReportPanel ();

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

    void SlotAdjustSize () {this->adjustSize ();}
};

#endif // DLG_PROCESSHEAR_H
