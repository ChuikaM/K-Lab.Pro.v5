#ifndef DLG_EXPERIMENTFROZENCMPRS_H
#define DLG_EXPERIMENTFROZENCMPRS_H

#include <QDialog>
#include "datamanager.h"
#include "experiment_data.h"
#include "qcustomplot.h"

#define POINTS_AS_BASE_TO_SMOOTH         25 // число точек на границах со сглаживаем участком, по которым проводится сглаживание
#define INTERVALS_TO_CALC_SMOOTHINTERVAL  2 // число интервалов на границах со сглаживаем участком, по которым берётся средний интервал для точек сглаживания
#define POLYNOM_POWER                     3 // степень аппроксимирующего полинома при сглаживании участков графиков



/*------------------------------------------------------------------*/
namespace Ui {
class DialogExperimentFrozenCmprs;
}

/*------------------------------------------------------------------*/

class DialogExperimentFrozenCmprs : public QDialog
{
    Q_OBJECT

public:
    explicit DialogExperimentFrozenCmprs(QWidget *parent = 0);
    ~DialogExperimentFrozenCmprs();

    void SetMainObject (TDataManager *pMainObject);

    void SetData      (TDBTableExperimentMetaData_FrozenCmprs *pRec);
    void GetData      (TDBTableExperimentMetaData_FrozenCmprs *pRec);

    void SetModeImport ();
    void SetModeView   ();
    void SetModeEdit   ();

public slots:
    virtual void keyPressEvent   (QKeyEvent *event);
    virtual void keyReleaseEvent (QKeyEvent *event);


private:
    Ui::DialogExperimentFrozenCmprs *ui;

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
//  double PrevSigma3;

    bool OpenSourceFile_Liga   (QString FileName);
    bool OpenSourceFile_GeoTek (QString FileName);

    // -------------------------------------------------------------
    // данные и методы, касающиеся отображения/редактирования
    // непосредственно данных эксперимента (в виде таблицы данных
    // и графика)
    // -------------------------------------------------------------
    TExperimentData_Universal *pExperimentData;
    bool SaveImportedExperimentDataToArchieveFile ();
    bool SaveEditedExperimentDataToArchieveFile   ();

    void SetOriginalExperimentData (QVector <DataPoint_Universal> *pData);
    void GetPreparedExperimentData (QVector <DataPoint_Universal> *pData);

    void ShowPanel_ExperimentData ();
    void HidePanel_ExperimentData ();

    TExperimentData_Universal OriginalData;

    QVector <bool> PreparedDataUsed;
    TExperimentData_Universal PreparedData;


    // массивы для отрисовки данных на графике
    QVector <double> Xoriginal_e_t;
    QVector <double> Yoriginal_e_t;
    QVector <double> Xprepared_e_t;
    QVector <double> Yprepared_e_t;

    QVector <double> Xoriginal_p_t;
    QVector <double> Yoriginal_p_t;
    QVector <double> Xprepared_p_t;
    QVector <double> Yprepared_p_t;

    QVector <double> Xoriginal_e_p;
    QVector <double> Yoriginal_e_p;
    QVector <double> Xprepared_e_p;
    QVector <double> Yprepared_e_p;

    // границы графика
    double Xmin_e_t;
    double Xmax_e_t;
    double Ymin_e_t;
    double Ymax_e_t;

    double Xmin_p_t;
    double Xmax_p_t;
    double Ymin_p_t;
    double Ymax_p_t;

    double Xmin_e_p;
    double Xmax_e_p;
    double Ymin_e_p;
    double Ymax_e_p;

    void CalcPlotLimits  ();
    void CalcPlotLimits_e_t  ();
    void CalcPlotLimits_p_t  ();
    void CalcPlotLimits_e_p  ();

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

        graphidxADD1_MAIN     = 6,
        graphidxADD1_PREPARED = 7,

        graphidxStub = -1
    }
    GraphsIdx;

    QCPCurve *pCurveMain_e_t;
    QCPCurve *pCurvePrep_e_t;
    QCPCurve *pCurveMain_p_t;
    QCPCurve *pCurvePrep_p_t;
    QCPCurve *pCurveMain_e_p;
    QCPCurve *pCurvePrep_e_p;
    QCPCurve *pCurveADD1Main_e_p;
    QCPCurve *pCurveADD1Prep_e_p;

    QCPItemTracer *pGraphTracer_e_t;
    QCPItemTracer *pGraphTracer_p_t;
    QCPItemTracer *pGraphTracer_e_p;

    bool ShiftPressed;

    double PolynomCoef [POLYNOM_POWER+1];
    double Polynom (double x);
    void   FluctuationRangeAboutPolynom (int Count, double *X, double *Y, double &FluctMin, double &FluctMax);

    void SlotMouseClick (QMouseEvent *, QString PlotName);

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
    void SlotShowSelectedPoints_e_t ();
    void SlotShowSelectedPoints_p_t ();
    void SlotShowSelectedPoints_e_p ();
    void SlotMouseClick_e_t (QMouseEvent *);
    void SlotMouseClick_p_t (QMouseEvent *);
    void SlotMouseClick_e_p (QMouseEvent *);

    void SlotPrepDeletePointsLeft     ();
    void SlotPrepDeletePointsRight    ();
    void SlotPrepDeletePointsInterval ();
    void SlotPrepMoveBeginToZero      ();
    void SlotPrepSmooth               ();
    void SlotPrepAutoCalc             ();
    void SlotPrepUndoAll              ();
    void SlotPrepCombo                ();
    void SlotPrepScale                ();

    void on_btnClose_clicked();
    void on_btnOk_clicked();
    void on_btnCancel_clicked();
    void on_btnExperimentDataPanel_clicked();
    void on_spnSigma3_editingFinished();
    void on_pushButton_clicked();

    void SlotAdjustSize () {this->adjustSize ();}
};

#endif // DLG_EXPERIMENTFROZENCMPRS_H

/*------------------------------------------------------------------*/
