#ifndef DLG_REPORTPARAMSVALUEFORMAT_H
#define DLG_REPORTPARAMSVALUEFORMAT_H

#include <QDialog>
#include "reportparams.h"

namespace Ui {
class TDialog_ReportParamsValueFormat;
}

class TDialog_ReportParamsValueFormat : public QDialog
{
    Q_OBJECT

public:
    explicit TDialog_ReportParamsValueFormat(QWidget *parent = 0);
    ~TDialog_ReportParamsValueFormat();

    void HideAllGroups ();
    void SetVisibleGroup_Prs3        (bool VisibleFlag);
    void SetVisibleGroup_Cmprs       (bool VisibleFlag);
    void SetVisibleGroup_Shear       (bool VisibleFlag);
    void SetVisibleGroup_FrozenCmprs (bool VisibleFlag);
    void SetVisibleGroup_Slump       (bool VisibleFlag);


    void SetPRS3_Format_Fi  (TReportValueFormat &argFormat);
    void SetPRS3_Format_C   (TReportValueFormat &argFormat);
    void SetPRS3_Format_E50 (TReportValueFormat &argFormat);
    void SetPRS3_Format_Cu  (TReportValueFormat &argFormat);
    void SetPRS3_Format_PUASSON  (TReportValueFormat &argFormat);
    void SetPRS3_Format_DILATAN  (TReportValueFormat &argFormat);

    void SetPRS3_Format_ConsPressMpa_FiC (TReportValueFormat &argFormat);
    void SetPRS3_Format_ConsPressMpa_E50 (TReportValueFormat &argFormat);

    void SetPRS3_Format_ExperimentData_Pressure (TReportValueFormat &argFormat);

    void SetPRS3_Format_Plot_Pressure (TReportValueFormat &argFormat);
    void SetPRS3_AxisDir_Plot_Epsylon (TReportPlotAxisDirection &argDirection);

    void SetPRS3_NN_KN_KD_Full  (bool argFlag);
    void SetPRS3_Legend_Plot    (bool argFlag);
    void SetPRS3_LegendPos_Plot (TReportPlotLegendPosition &argPosition);

    void SetCMPRS_Format_P        (TReportValueFormat &argFormat);
    void SetCMPRS_Format_Epsylon  (TReportValueFormat &argFormat);
    void SetCMPRS_Format_Eoed     (TReportValueFormat &argFormat);
    void SetCMPRS_Format_m0       (TReportValueFormat &argFormat);
    void SetCMPRS_Format_m        (TReportValueFormat &argFormat);
    void SetCMPRS_Format_DeltaH   (TReportValueFormat &argFormat);
    void SetCMPRS_Format_e_porist (TReportValueFormat &argFormat);
    void SetCMPRS_GraphPLogarithm (bool argFlag);

    void SetCMPRS_Format_Plot_Pressure  (TReportValueFormat &argFormat);
    void SetCMPRS_AxisDir_Plot_Epsylon  (TReportPlotAxisDirection &argDirection);
    void SetCMPRS_AxisDir_Plot_e_porist (TReportPlotAxisDirection &argDirection);
    void SetCMPRS_Legend_Plot    (bool argFlag);
    void SetCMPRS_LegendPos_Plot (TReportPlotLegendPosition &argPosition);

    void SetSHEAR_Format_Fi  (TReportValueFormat &argFormat);
    void SetSHEAR_Format_C   (TReportValueFormat &argFormat);

    void SetSHEAR_Format_ExperimentData_Pressure (TReportValueFormat &argFormat);

    void SetSHEAR_Format_Plot_Pressure (TReportValueFormat &argFormat);
    void SetSHEAR_AxisDir_Plot_Epsylon (TReportPlotAxisDirection &argDirection);
    void SetSHEAR_Legend_Plot    (bool argFlag);
    void SetSHEAR_LegendPos_Plot (TReportPlotLegendPosition &argPosition);

    void SetFROZENCMPRS_Format_P        (TReportValueFormat &argFormat);
    void SetFROZENCMPRS_Format_Epsylon  (TReportValueFormat &argFormat);
    void SetFROZENCMPRS_Format_DeltaH   (TReportValueFormat &argFormat);
    void SetFROZENCMPRS_Format_Ef       (TReportValueFormat &argFormat);
    void SetFROZENCMPRS_Format_mf       (TReportValueFormat &argFormat);
    void SetFROZENCMPRS_Format_Ath      (TReportValueFormat &argFormat);
    void SetFROZENCMPRS_Format_mth      (TReportValueFormat &argFormat);
    void SetFROZENCMPRS_Format_H        (TReportValueFormat &argFormat);
    void SetFROZENCMPRS_Format_e_porist (TReportValueFormat &argFormat);

    void SetFROZENCMPRS_Format_Plot_Pressure (TReportValueFormat &argFormat);
    void SetFROZENCMPRS_AxisDir_Plot_Epsylon (TReportPlotAxisDirection &argDirection);
    void SetFROZENCMPRS_Legend_Plot    (bool argFlag);
    void SetFROZENCMPRS_LegendPos_Plot (TReportPlotLegendPosition &argPosition);

    void SetSLUMP_Format_P        (TReportValueFormat &argFormat);
    void SetSLUMP_Format_Epsylon  (TReportValueFormat &argFormat);
    void SetSLUMP_Format_Eoed     (TReportValueFormat &argFormat);
    void SetSLUMP_Format_m0       (TReportValueFormat &argFormat);
    void SetSLUMP_Format_m        (TReportValueFormat &argFormat);
    void SetSLUMP_Format_DeltaH   (TReportValueFormat &argFormat);
    void SetSLUMP_Format_e_porist (TReportValueFormat &argFormat);
    void SetSLUMP_GraphPLogarithm (bool argFlag);

    void SetSLUMP_Format_Plot_Pressure  (TReportValueFormat &argFormat);
    void SetSLUMP_AxisDir_Plot_Epsylon  (TReportPlotAxisDirection &argDirection);
    void SetSLUMP_AxisDir_Plot_e_porist (TReportPlotAxisDirection &argDirection);
    void SetSLUMP_Legend_Plot    (bool argFlag);
    void SetSLUMP_LegendPos_Plot (TReportPlotLegendPosition &argPosition);




    TReportValueFormat GetPRS3_Format_Fi  ();
    TReportValueFormat GetPRS3_Format_C   ();
    TReportValueFormat GetPRS3_Format_E50 ();
    TReportValueFormat GetPRS3_Format_Cu  ();
    TReportValueFormat GetPRS3_Format_PUASSON  ();
    TReportValueFormat GetPRS3_Format_DILATAN  ();

    TReportValueFormat GetPRS3_Format_ConsPressMpa_FiC ();
    TReportValueFormat GetPRS3_Format_ConsPressMpa_E50 ();

    TReportValueFormat GetPRS3_Format_ExperimentData_Pressure ();

    TReportValueFormat GetPRS3_Format_Plot_Pressure ();
    TReportPlotAxisDirection GetPRS3_AxisDir_Plot_Epsylon ();

    bool GetPRS3_NN_KN_KD_Full ();
    bool GetPRS3_Legend_Plot ();
    TReportPlotLegendPosition GetPRS3_LegendPos_Plot ();



    TReportValueFormat GetCMPRS_Format_P       ();
    TReportValueFormat GetCMPRS_Format_Epsylon ();
    TReportValueFormat GetCMPRS_Format_Eoed    ();
    TReportValueFormat GetCMPRS_Format_m0      ();
    TReportValueFormat GetCMPRS_Format_m       ();
    TReportValueFormat GetCMPRS_Format_DeltaH  ();
    TReportValueFormat GetCMPRS_Format_e_porist();

    TReportValueFormat GetCMPRS_Format_Plot_Pressure ();
    TReportPlotAxisDirection GetCMPRS_AxisDir_Plot_Epsylon  ();
    TReportPlotAxisDirection GetCMPRS_AxisDir_Plot_e_porist ();

    bool GetCMPRS_GraphPLogarithm ();
    bool GetCMPRS_Legend_Plot ();
    TReportPlotLegendPosition GetCMPRS_LegendPos_Plot ();


    TReportValueFormat GetSHEAR_Format_Fi  ();
    TReportValueFormat GetSHEAR_Format_C   ();

    TReportValueFormat GetSHEAR_Format_ExperimentData_Pressure ();

    TReportValueFormat GetSHEAR_Format_Plot_Pressure ();
    TReportPlotAxisDirection GetSHEAR_AxisDir_Plot_Epsylon ();
    bool GetSHEAR_Legend_Plot ();
    TReportPlotLegendPosition GetSHEAR_LegendPos_Plot ();

    TReportValueFormat GetFROZENCMPRS_Format_P        ();
    TReportValueFormat GetFROZENCMPRS_Format_Epsylon  ();
    TReportValueFormat GetFROZENCMPRS_Format_DeltaH   ();
    TReportValueFormat GetFROZENCMPRS_Format_Ef       ();
    TReportValueFormat GetFROZENCMPRS_Format_mf       ();
    TReportValueFormat GetFROZENCMPRS_Format_Ath      ();
    TReportValueFormat GetFROZENCMPRS_Format_mth      ();
    TReportValueFormat GetFROZENCMPRS_Format_H        ();
    TReportValueFormat GetFROZENCMPRS_Format_e_porist ();

    TReportValueFormat GetFROZENCMPRS_Format_Plot_Pressure ();
    TReportPlotAxisDirection GetFROZENCMPRS_AxisDir_Plot_Epsylon ();
    bool GetFROZENCMPRS_Legend_Plot ();
    TReportPlotLegendPosition GetFROZENCMPRS_LegendPos_Plot ();

    TReportValueFormat GetSLUMP_Format_P       ();
    TReportValueFormat GetSLUMP_Format_Epsylon ();
    TReportValueFormat GetSLUMP_Format_Eoed    ();
    TReportValueFormat GetSLUMP_Format_m0      ();
    TReportValueFormat GetSLUMP_Format_m       ();
    TReportValueFormat GetSLUMP_Format_DeltaH  ();
    TReportValueFormat GetSLUMP_Format_e_porist();

    TReportValueFormat GetSLUMP_Format_Plot_Pressure ();
    TReportPlotAxisDirection GetSLUMP_AxisDir_Plot_Epsylon  ();
    TReportPlotAxisDirection GetSLUMP_AxisDir_Plot_e_porist ();

    bool GetSLUMP_GraphPLogarithm ();
    bool GetSLUMP_Legend_Plot ();
    TReportPlotLegendPosition GetSLUMP_LegendPos_Plot ();

private:
    Ui::TDialog_ReportParamsValueFormat *ui;

    QString UnitNameForUserText     (QString InternalName);
    QString UnitNameForInternalView (QString UserText    );

    void AdjustSize ();

    void SetVisibleGroup (bool aVisibleFlag, int aPageIndex);

private slots:
    void SlotAdjustSize () {this->adjustSize ();}
};

#endif // DLG_REPORTPARAMSVALUEFORMAT_H
