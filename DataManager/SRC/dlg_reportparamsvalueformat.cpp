#include "dlg_reportparamsvalueformat.h"
#include "ui_dlg_reportparamsvalueformat.h"
#include <QDialog>
#include <QMetaObject>

static enum
{
    exppageVOID  = 0,
    exppagePRS3  = 1,
    exppageCMPRS = 2,
    exppageSHEAR = 3,
    exppageFROZENCMPRS = 4,
    exppageSLUMP = 5,

    exppageStub = 0
}
ExpStackedPage;

TDialog_ReportParamsValueFormat::TDialog_ReportParamsValueFormat(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::TDialog_ReportParamsValueFormat)
{
    ui->setupUi(this);

    setWindowTitle ("Форматы вывода величин");

    // временно не используемые элементы скрываются
    ui->grpShear->setVisible (false);

    ui->chkCMPRS_GraphPLogarithm->setVisible (false);

    // заполнение combobox-ов с направлениями осей графиков
    ui->cmbPRS3_Plot_Direction_Epsylon->clear ();
//  ui->cmbPRS3_Plot_Direction_Epsylon->addItem (QString("вверх "), reppltaxisdirUp   );
    ui->cmbPRS3_Plot_Direction_Epsylon->addItem (QString("вниз  "), reppltaxisdirDown );
//  ui->cmbPRS3_Plot_Direction_Epsylon->addItem (QString("влево "), reppltaxisdirLeft );
    ui->cmbPRS3_Plot_Direction_Epsylon->addItem (QString("вправо"), reppltaxisdirRight);

    ui->cmbCMPRS_Plot_Direction_Epsylon->clear ();
    ui->cmbCMPRS_Plot_Direction_Epsylon->addItem (QString("вверх "), reppltaxisdirUp   );
    ui->cmbCMPRS_Plot_Direction_Epsylon->addItem (QString("вниз  "), reppltaxisdirDown );
//  ui->cmbCMPRS_Plot_Direction_Epsylon->addItem (QString("влево "), reppltaxisdirLeft );
//  ui->cmbCMPRS_Plot_Direction_Epsylon->addItem (QString("вправо"), reppltaxisdirRight);
    ui->cmbCMPRS_Plot_Direction_e_porist->clear ();
    ui->cmbCMPRS_Plot_Direction_e_porist->addItem (QString("вверх "), reppltaxisdirUp   );
    ui->cmbCMPRS_Plot_Direction_e_porist->addItem (QString("вниз  "), reppltaxisdirDown );

    ui->cmbSHEAR_Plot_Direction_Epsylon->clear ();
//  ui->cmbSHEAR_Plot_Direction_Epsylon->addItem (QString("вверх "), reppltaxisdirUp   );
    ui->cmbSHEAR_Plot_Direction_Epsylon->addItem (QString("вниз  "), reppltaxisdirDown );
//  ui->cmbSHEAR_Plot_Direction_Epsylon->addItem (QString("влево "), reppltaxisdirLeft );
    ui->cmbSHEAR_Plot_Direction_Epsylon->addItem (QString("вправо"), reppltaxisdirRight);

    ui->cmbFROZENCMPRS_Plot_Direction_Epsylon->clear ();
    ui->cmbFROZENCMPRS_Plot_Direction_Epsylon->addItem (QString("вверх "), reppltaxisdirUp   );
    ui->cmbFROZENCMPRS_Plot_Direction_Epsylon->addItem (QString("вниз  "), reppltaxisdirDown );
//  ui->cmbFROZENCMPRS_Plot_Direction_Epsylon->addItem (QString("влево "), reppltaxisdirLeft );
//  ui->cmbFROZENCMPRS_Plot_Direction_Epsylon->addItem (QString("вправо"), reppltaxisdirRight);

    ui->cmbSLUMP_Plot_Direction_Epsylon->clear ();
    ui->cmbSLUMP_Plot_Direction_Epsylon->addItem (QString("вверх "), reppltaxisdirUp   );
    ui->cmbSLUMP_Plot_Direction_Epsylon->addItem (QString("вниз  "), reppltaxisdirDown );
    ui->cmbSLUMP_Plot_Direction_e_porist->clear ();
    ui->cmbSLUMP_Plot_Direction_e_porist->addItem (QString("вверх "), reppltaxisdirUp   );
    ui->cmbSLUMP_Plot_Direction_e_porist->addItem (QString("вниз  "), reppltaxisdirDown );

    // скрытие неиспользуемых элементов
    ui->spnPRS3_Plot_Precision_Pressure       ->hide ();
    ui->spnCMPRS_Plot_Precision_Pressure      ->hide ();
    ui->spnSHEAR_Plot_Precision_Pressure      ->hide ();
    ui->spnFROZENCMPRS_Plot_Precision_Pressure->hide ();
    ui->spnSLUMP_Plot_Precision_Pressure      ->hide ();

    // заполнение combobox-ов с расположением легенд графиков
    ui->cmbPRS3_Plot_LegendPos->clear ();
    ui->cmbPRS3_Plot_LegendPos->addItem (QString("сверху слева" ), reppltlegendposUpLeft   );
    ui->cmbPRS3_Plot_LegendPos->addItem (QString("сверху справа"), reppltlegendposUpRight  );
    ui->cmbPRS3_Plot_LegendPos->addItem (QString("снизу слева"  ), reppltlegendposDownLeft );
    ui->cmbPRS3_Plot_LegendPos->addItem (QString("снизу справа" ), reppltlegendposDownRight);

    ui->cmbCMPRS_Plot_LegendPos->clear ();
    ui->cmbCMPRS_Plot_LegendPos->addItem (QString("сверху слева" ), reppltlegendposUpLeft   );
    ui->cmbCMPRS_Plot_LegendPos->addItem (QString("сверху справа"), reppltlegendposUpRight  );
    ui->cmbCMPRS_Plot_LegendPos->addItem (QString("снизу слева"  ), reppltlegendposDownLeft );
    ui->cmbCMPRS_Plot_LegendPos->addItem (QString("снизу справа" ), reppltlegendposDownRight);

    ui->cmbSHEAR_Plot_LegendPos->clear ();
    ui->cmbSHEAR_Plot_LegendPos->addItem (QString("сверху слева" ), reppltlegendposUpLeft   );
    ui->cmbSHEAR_Plot_LegendPos->addItem (QString("сверху справа"), reppltlegendposUpRight  );
    ui->cmbSHEAR_Plot_LegendPos->addItem (QString("снизу слева"  ), reppltlegendposDownLeft );
    ui->cmbSHEAR_Plot_LegendPos->addItem (QString("снизу справа" ), reppltlegendposDownRight);

    ui->cmbFROZENCMPRS_Plot_LegendPos->clear ();
    ui->cmbFROZENCMPRS_Plot_LegendPos->addItem (QString("сверху слева" ), reppltlegendposUpLeft   );
    ui->cmbFROZENCMPRS_Plot_LegendPos->addItem (QString("сверху справа"), reppltlegendposUpRight  );
    ui->cmbFROZENCMPRS_Plot_LegendPos->addItem (QString("снизу слева"  ), reppltlegendposDownLeft );
    ui->cmbFROZENCMPRS_Plot_LegendPos->addItem (QString("снизу справа" ), reppltlegendposDownRight);

    ui->cmbSLUMP_Plot_LegendPos->clear ();
    ui->cmbSLUMP_Plot_LegendPos->addItem (QString("сверху слева" ), reppltlegendposUpLeft   );
    ui->cmbSLUMP_Plot_LegendPos->addItem (QString("сверху справа"), reppltlegendposUpRight  );
    ui->cmbSLUMP_Plot_LegendPos->addItem (QString("снизу слева"  ), reppltlegendposDownLeft );
    ui->cmbSLUMP_Plot_LegendPos->addItem (QString("снизу справа" ), reppltlegendposDownRight);

}

TDialog_ReportParamsValueFormat::~TDialog_ReportParamsValueFormat()
{
    delete ui;
}

void TDialog_ReportParamsValueFormat :: SetVisibleGroup (bool aVisibleFlag, int aPageIndex)
{
    ui->grpPrs3       ->setVisible (aVisibleFlag && (aPageIndex == exppagePRS3       ));
    ui->grpCmprs      ->setVisible (aVisibleFlag && (aPageIndex == exppageCMPRS      ));
    ui->grpShear      ->setVisible (aVisibleFlag && (aPageIndex == exppageSHEAR      ));
    ui->grpFrozenCmprs->setVisible (aVisibleFlag && (aPageIndex == exppageFROZENCMPRS));
    ui->grpSlump      ->setVisible (aVisibleFlag && (aPageIndex == exppageSLUMP      ));

    if (!aVisibleFlag) ui->stkWidget->setCurrentIndex (exppageVOID);
    else               ui->stkWidget->setCurrentIndex (aPageIndex );

    AdjustSize ();
}

void TDialog_ReportParamsValueFormat :: HideAllGroups ()
{
    SetVisibleGroup_Prs3        (false);
    SetVisibleGroup_Cmprs       (false);
    SetVisibleGroup_Shear       (false);
    SetVisibleGroup_FrozenCmprs (false);
    SetVisibleGroup_Slump       (false);

    ui->stkWidget->setCurrentIndex (exppageVOID);
}
void TDialog_ReportParamsValueFormat :: SetVisibleGroup_Prs3        (bool VisibleFlag) {SetVisibleGroup (VisibleFlag, exppagePRS3       );} // {ui->grpPrs3       ->setVisible (VisibleFlag); AdjustSize ();}
void TDialog_ReportParamsValueFormat :: SetVisibleGroup_Cmprs       (bool VisibleFlag) {SetVisibleGroup (VisibleFlag, exppageCMPRS      );} // {ui->grpCmprs      ->setVisible (VisibleFlag); AdjustSize ();}
void TDialog_ReportParamsValueFormat :: SetVisibleGroup_Shear       (bool VisibleFlag) {SetVisibleGroup (VisibleFlag, exppageSHEAR      );} // {ui->grpShear      ->setVisible (VisibleFlag); AdjustSize ();}
void TDialog_ReportParamsValueFormat :: SetVisibleGroup_FrozenCmprs (bool VisibleFlag) {SetVisibleGroup (VisibleFlag, exppageFROZENCMPRS);} // {ui->grpFrozenCmprs->setVisible (VisibleFlag); AdjustSize ();}
void TDialog_ReportParamsValueFormat :: SetVisibleGroup_Slump       (bool VisibleFlag) {SetVisibleGroup (VisibleFlag, exppageSLUMP      );} // {ui->grpSlump      ->setVisible (VisibleFlag); AdjustSize ();}

void TDialog_ReportParamsValueFormat :: AdjustSize ()
{
//  QMetaObject :: invokeMethod (this, &QDialog::adjustSize, Qt::QueuedConnection);
    QMetaObject :: invokeMethod (this, "SlotAdjustSize"    , Qt::QueuedConnection);
}

void TDialog_ReportParamsValueFormat :: SetPRS3_Format_Fi  (TReportValueFormat &argFormat)
{
    int cmb_index = ui->cmbPRS3_UnitName_Fi->findText (UnitNameForUserText(argFormat.UnitName));
    ui->cmbPRS3_UnitName_Fi->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
    ui->spnPRS3_Precision_Fi->setValue (argFormat.Precision);
}
void TDialog_ReportParamsValueFormat :: SetPRS3_Format_C   (TReportValueFormat &argFormat)
{
    int cmb_index = ui->cmbPRS3_UnitName_C->findText (UnitNameForUserText(argFormat.UnitName));
    ui->cmbPRS3_UnitName_C->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
    ui->spnPRS3_Precision_C->setValue (argFormat.Precision);
}
void TDialog_ReportParamsValueFormat :: SetPRS3_Format_E50 (TReportValueFormat &argFormat)
{
    int cmb_index = ui->cmbPRS3_UnitName_E50->findText (UnitNameForUserText(argFormat.UnitName));
    ui->cmbPRS3_UnitName_E50->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
    ui->spnPRS3_Precision_E50->setValue (argFormat.Precision);
}
void TDialog_ReportParamsValueFormat :: SetPRS3_Format_Cu  (TReportValueFormat &argFormat)
{
    int cmb_index = ui->cmbPRS3_UnitName_Cu->findText (UnitNameForUserText(argFormat.UnitName));
    ui->cmbPRS3_UnitName_Cu->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
    ui->spnPRS3_Precision_Cu->setValue (argFormat.Precision);
}
void TDialog_ReportParamsValueFormat :: SetPRS3_Format_PUASSON  (TReportValueFormat &argFormat)
{
    int cmb_index = ui->cmbPRS3_UnitName_Puasson->findText (UnitNameForUserText(argFormat.UnitName));
    ui->cmbPRS3_UnitName_Puasson->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
    ui->spnPRS3_Precision_Puasson->setValue (argFormat.Precision);
}

void TDialog_ReportParamsValueFormat :: SetPRS3_Format_ConsPressMpa_FiC (TReportValueFormat &argFormat)
{
    int cmb_index = ui->cmbPRS3_UnitName_ConsPressMpa_FiC->findText (UnitNameForUserText(argFormat.UnitName));
    ui->cmbPRS3_UnitName_ConsPressMpa_FiC->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
    ui->spnPRS3_Precision_ConsPressMpa_FiC->setValue (argFormat.Precision);
}
void TDialog_ReportParamsValueFormat :: SetPRS3_Format_ConsPressMpa_E50 (TReportValueFormat &argFormat)
{
    int cmb_index = ui->cmbPRS3_UnitName_ConsPressMpa_E50->findText (UnitNameForUserText(argFormat.UnitName));
    ui->cmbPRS3_UnitName_ConsPressMpa_E50->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
    ui->spnPRS3_Precision_ConsPressMpa_E50->setValue (argFormat.Precision);
}

void TDialog_ReportParamsValueFormat :: SetPRS3_Format_ExperimentData_Pressure (TReportValueFormat &argFormat)
{
    int cmb_index = ui->cmbPRS3_UnitName_ExperimentData_Pressure->findText (UnitNameForUserText(argFormat.UnitName));
    ui->cmbPRS3_UnitName_ExperimentData_Pressure->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
    ui->spnPRS3_Precision_ExperimentData_Pressure->setValue (argFormat.Precision);
}

void TDialog_ReportParamsValueFormat :: SetPRS3_Format_Plot_Pressure (TReportValueFormat &argFormat)
{
    int cmb_index = ui->cmbPRS3_Plot_UnitName_Pressure->findText (UnitNameForUserText(argFormat.UnitName));
    ui->cmbPRS3_Plot_UnitName_Pressure->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
    ui->spnPRS3_Plot_Precision_Pressure->setValue (argFormat.Precision);
}
void TDialog_ReportParamsValueFormat :: SetPRS3_AxisDir_Plot_Epsylon (TReportPlotAxisDirection &argDirection)
{
    int cmb_index = ui->cmbPRS3_Plot_Direction_Epsylon->findData (argDirection);
    ui->cmbPRS3_Plot_Direction_Epsylon->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
}
void TDialog_ReportParamsValueFormat :: SetPRS3_Format_DILATAN  (TReportValueFormat &argFormat)
{
    int cmb_index = ui->cmbPRS3_UnitName_Dilatan->findText (UnitNameForUserText(argFormat.UnitName));
    ui->cmbPRS3_UnitName_Dilatan->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
    ui->spnPRS3_Precision_Dilatan->setValue (argFormat.Precision);
}

void TDialog_ReportParamsValueFormat :: SetPRS3_NN_KN_KD_Full (bool argFlag)
{
    ui->chkPRS3_NN_KN_KD_Full->setChecked (argFlag);
}
void TDialog_ReportParamsValueFormat :: SetPRS3_Legend_Plot (bool argFlag)
{
    ui->chkPRS3_Plot_Legend->setChecked (argFlag);
}
void TDialog_ReportParamsValueFormat :: SetPRS3_LegendPos_Plot (TReportPlotLegendPosition &argPosition)
{
    int cmb_index = ui->cmbPRS3_Plot_LegendPos->findData (argPosition);
    ui->cmbPRS3_Plot_LegendPos->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
}




void TDialog_ReportParamsValueFormat :: SetCMPRS_Format_P  (TReportValueFormat &argFormat)
{
    int cmb_index = ui->cmbCMPRS_UnitName_P->findText (UnitNameForUserText(argFormat.UnitName));
    ui->cmbCMPRS_UnitName_P->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
    ui->spnCMPRS_Precision_P->setValue (argFormat.Precision);
}
void TDialog_ReportParamsValueFormat :: SetCMPRS_Format_Epsylon   (TReportValueFormat &argFormat)
{
    int cmb_index = ui->cmbCMPRS_UnitName_Epsylon->findText (UnitNameForUserText(argFormat.UnitName));
    ui->cmbCMPRS_UnitName_Epsylon->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
    ui->spnCMPRS_Precision_Epsylon->setValue (argFormat.Precision);
}
void TDialog_ReportParamsValueFormat :: SetCMPRS_Format_Eoed (TReportValueFormat &argFormat)
{
    int cmb_index = ui->cmbCMPRS_UnitName_Eoed->findText (UnitNameForUserText(argFormat.UnitName));
    ui->cmbCMPRS_UnitName_Eoed->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
    ui->spnCMPRS_Precision_Eoed->setValue (argFormat.Precision);
}
void TDialog_ReportParamsValueFormat :: SetCMPRS_Format_m0 (TReportValueFormat &argFormat)
{
    int cmb_index = ui->cmbCMPRS_UnitName_m0->findText (UnitNameForUserText(argFormat.UnitName));
    ui->cmbCMPRS_UnitName_m0->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
    ui->spnCMPRS_Precision_m0->setValue (argFormat.Precision);
}
void TDialog_ReportParamsValueFormat :: SetCMPRS_Format_m (TReportValueFormat &argFormat)
{
//  int cmb_index = ui->cmbCMPRS_UnitName_m->findText (UnitNameForUserText(argFormat.UnitName));
//  ui->cmbCMPRS_UnitName_m->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
    ui->spnCMPRS_Precision_m->setValue (argFormat.Precision);
}
void TDialog_ReportParamsValueFormat :: SetCMPRS_Format_DeltaH (TReportValueFormat &argFormat)
{
    int cmb_index = ui->cmbCMPRS_UnitName_DeltaH->findText (UnitNameForUserText(argFormat.UnitName));
    ui->cmbCMPRS_UnitName_DeltaH->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
    ui->spnCMPRS_Precision_DeltaH->setValue (argFormat.Precision);
}
void TDialog_ReportParamsValueFormat :: SetCMPRS_Format_Plot_Pressure (TReportValueFormat &argFormat)
{
    int cmb_index = ui->cmbCMPRS_Plot_UnitName_Pressure->findText (UnitNameForUserText(argFormat.UnitName));
    ui->cmbCMPRS_Plot_UnitName_Pressure->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
    ui->spnCMPRS_Plot_Precision_Pressure->setValue (argFormat.Precision);
}
void TDialog_ReportParamsValueFormat :: SetCMPRS_AxisDir_Plot_Epsylon (TReportPlotAxisDirection &argDirection)
{
    int cmb_index = ui->cmbCMPRS_Plot_Direction_Epsylon->findData (argDirection);
    ui->cmbCMPRS_Plot_Direction_Epsylon->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
}
void TDialog_ReportParamsValueFormat :: SetCMPRS_Format_e_porist (TReportValueFormat &argFormat)
{
    int cmb_index = ui->cmbCMPRS_UnitName_e_porist->findText (UnitNameForUserText(argFormat.UnitName));
    ui->cmbCMPRS_UnitName_e_porist->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
    ui->spnCMPRS_Precision_e_porist->setValue (argFormat.Precision);
}
void TDialog_ReportParamsValueFormat :: SetCMPRS_AxisDir_Plot_e_porist (TReportPlotAxisDirection &argDirection)
{
    int cmb_index = ui->cmbCMPRS_Plot_Direction_e_porist->findData (argDirection);
    ui->cmbCMPRS_Plot_Direction_e_porist->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
}
void TDialog_ReportParamsValueFormat :: SetCMPRS_GraphPLogarithm (bool argFlag)
{
    ui->chkCMPRS_GraphPLogarithm->setChecked (argFlag);
}
void TDialog_ReportParamsValueFormat :: SetCMPRS_Legend_Plot (bool argFlag)
{
    ui->chkCMPRS_Plot_Legend->setChecked (argFlag);
}
void TDialog_ReportParamsValueFormat :: SetCMPRS_LegendPos_Plot (TReportPlotLegendPosition &argPosition)
{
    int cmb_index = ui->cmbCMPRS_Plot_LegendPos->findData (argPosition);
    ui->cmbCMPRS_Plot_LegendPos->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
}



void TDialog_ReportParamsValueFormat :: SetSHEAR_Format_Fi  (TReportValueFormat &argFormat)
{
    int cmb_index = ui->cmbSHEAR_UnitName_Fi->findText (UnitNameForUserText(argFormat.UnitName));
    ui->cmbSHEAR_UnitName_Fi->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
    ui->spnSHEAR_Precision_Fi->setValue (argFormat.Precision);
}
void TDialog_ReportParamsValueFormat :: SetSHEAR_Format_C   (TReportValueFormat &argFormat)
{
    int cmb_index = ui->cmbSHEAR_UnitName_C->findText (UnitNameForUserText(argFormat.UnitName));
    ui->cmbSHEAR_UnitName_C->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
    ui->spnSHEAR_Precision_C->setValue (argFormat.Precision);
}

void TDialog_ReportParamsValueFormat :: SetSHEAR_Format_ExperimentData_Pressure (TReportValueFormat &argFormat)
{
    int cmb_index = ui->cmbSHEAR_UnitName_ExperimentData_Pressure->findText (UnitNameForUserText(argFormat.UnitName));
    ui->cmbSHEAR_UnitName_ExperimentData_Pressure->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
    ui->spnSHEAR_Precision_ExperimentData_Pressure->setValue (argFormat.Precision);
}
void TDialog_ReportParamsValueFormat :: SetSHEAR_Format_Plot_Pressure (TReportValueFormat &argFormat)
{
    int cmb_index = ui->cmbSHEAR_Plot_UnitName_Pressure->findText (UnitNameForUserText(argFormat.UnitName));
    ui->cmbSHEAR_Plot_UnitName_Pressure->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
    ui->spnSHEAR_Plot_Precision_Pressure->setValue (argFormat.Precision);
}
void TDialog_ReportParamsValueFormat :: SetSHEAR_AxisDir_Plot_Epsylon (TReportPlotAxisDirection &argDirection)
{
    int cmb_index = ui->cmbSHEAR_Plot_Direction_Epsylon->findData (argDirection);
    ui->cmbSHEAR_Plot_Direction_Epsylon->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
}
void TDialog_ReportParamsValueFormat :: SetSHEAR_Legend_Plot (bool argFlag)
{
    ui->chkSHEAR_Plot_Legend->setChecked (argFlag);
}
void TDialog_ReportParamsValueFormat :: SetSHEAR_LegendPos_Plot (TReportPlotLegendPosition &argPosition)
{
    int cmb_index = ui->cmbSHEAR_Plot_LegendPos->findData (argPosition);
    ui->cmbSHEAR_Plot_LegendPos->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
}


void TDialog_ReportParamsValueFormat :: SetFROZENCMPRS_Format_P  (TReportValueFormat &argFormat)
{
    int cmb_index = ui->cmbFROZENCMPRS_UnitName_P->findText (UnitNameForUserText(argFormat.UnitName));
    ui->cmbFROZENCMPRS_UnitName_P->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
    ui->spnFROZENCMPRS_Precision_P->setValue (argFormat.Precision);
}
void TDialog_ReportParamsValueFormat :: SetFROZENCMPRS_Format_Epsylon   (TReportValueFormat &argFormat)
{
    int cmb_index = ui->cmbFROZENCMPRS_UnitName_Epsylon->findText (UnitNameForUserText(argFormat.UnitName));
    ui->cmbFROZENCMPRS_UnitName_Epsylon->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
    ui->spnFROZENCMPRS_Precision_Epsylon->setValue (argFormat.Precision);
}
void TDialog_ReportParamsValueFormat :: SetFROZENCMPRS_Format_DeltaH (TReportValueFormat &argFormat)
{
    int cmb_index = ui->cmbFROZENCMPRS_UnitName_DeltaH->findText (UnitNameForUserText(argFormat.UnitName));
    ui->cmbFROZENCMPRS_UnitName_DeltaH->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
    ui->spnFROZENCMPRS_Precision_DeltaH->setValue (argFormat.Precision);
}
void TDialog_ReportParamsValueFormat :: SetFROZENCMPRS_Format_Ef (TReportValueFormat &argFormat)
{
    int cmb_index = ui->cmbFROZENCMPRS_UnitName_Ef->findText (UnitNameForUserText(argFormat.UnitName));
    ui->cmbFROZENCMPRS_UnitName_Ef->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
    ui->spnFROZENCMPRS_Precision_Ef->setValue (argFormat.Precision);
}
void TDialog_ReportParamsValueFormat :: SetFROZENCMPRS_Format_mf (TReportValueFormat &argFormat)
{
    int cmb_index = ui->cmbFROZENCMPRS_UnitName_mf->findText (UnitNameForUserText(argFormat.UnitName));
    ui->cmbFROZENCMPRS_UnitName_mf->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
    ui->spnFROZENCMPRS_Precision_mf->setValue (argFormat.Precision);
}
void TDialog_ReportParamsValueFormat :: SetFROZENCMPRS_Format_Ath (TReportValueFormat &argFormat)
{
    int cmb_index = ui->cmbFROZENCMPRS_UnitName_Ath->findText (UnitNameForUserText(argFormat.UnitName));
    ui->cmbFROZENCMPRS_UnitName_Ath->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
    ui->spnFROZENCMPRS_Precision_Ath->setValue (argFormat.Precision);
}
void TDialog_ReportParamsValueFormat :: SetFROZENCMPRS_Format_mth (TReportValueFormat &argFormat)
{
    int cmb_index = ui->cmbFROZENCMPRS_UnitName_mth->findText (UnitNameForUserText(argFormat.UnitName));
    ui->cmbFROZENCMPRS_UnitName_mth->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
    ui->spnFROZENCMPRS_Precision_mth->setValue (argFormat.Precision);
}
void TDialog_ReportParamsValueFormat :: SetFROZENCMPRS_Format_H (TReportValueFormat &argFormat)
{
    int cmb_index = ui->cmbFROZENCMPRS_UnitName_H->findText (UnitNameForUserText(argFormat.UnitName));
    ui->cmbFROZENCMPRS_UnitName_H->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
    ui->spnFROZENCMPRS_Precision_H->setValue (argFormat.Precision);
}
void TDialog_ReportParamsValueFormat :: SetFROZENCMPRS_Format_e_porist (TReportValueFormat &argFormat)
{
    int cmb_index = ui->cmbFROZENCMPRS_UnitName_e_porist->findText (UnitNameForUserText(argFormat.UnitName));
    ui->cmbFROZENCMPRS_UnitName_e_porist->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
    ui->spnFROZENCMPRS_Precision_e_porist->setValue (argFormat.Precision);
}

void TDialog_ReportParamsValueFormat :: SetFROZENCMPRS_Format_Plot_Pressure (TReportValueFormat &argFormat)
{
    int cmb_index = ui->cmbFROZENCMPRS_Plot_UnitName_Pressure->findText (UnitNameForUserText(argFormat.UnitName));
    ui->cmbFROZENCMPRS_Plot_UnitName_Pressure->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
    ui->spnFROZENCMPRS_Plot_Precision_Pressure->setValue (argFormat.Precision);
}
void TDialog_ReportParamsValueFormat :: SetFROZENCMPRS_AxisDir_Plot_Epsylon (TReportPlotAxisDirection &argDirection)
{
    int cmb_index = ui->cmbFROZENCMPRS_Plot_Direction_Epsylon->findData (argDirection);
    ui->cmbFROZENCMPRS_Plot_Direction_Epsylon->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
}
void TDialog_ReportParamsValueFormat :: SetFROZENCMPRS_Legend_Plot (bool argFlag)
{
    ui->chkFROZENCMPRS_Plot_Legend->setChecked (argFlag);
}
void TDialog_ReportParamsValueFormat :: SetFROZENCMPRS_LegendPos_Plot (TReportPlotLegendPosition &argPosition)
{
    int cmb_index = ui->cmbFROZENCMPRS_Plot_LegendPos->findData (argPosition);
    ui->cmbFROZENCMPRS_Plot_LegendPos->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
}

void TDialog_ReportParamsValueFormat :: SetSLUMP_Format_P  (TReportValueFormat &argFormat)
{
    int cmb_index = ui->cmbSLUMP_UnitName_P->findText (UnitNameForUserText(argFormat.UnitName));
    ui->cmbSLUMP_UnitName_P->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
    ui->spnSLUMP_Precision_P->setValue (argFormat.Precision);
}
void TDialog_ReportParamsValueFormat :: SetSLUMP_Format_Epsylon   (TReportValueFormat &argFormat)
{
    int cmb_index = ui->cmbSLUMP_UnitName_Epsylon->findText (UnitNameForUserText(argFormat.UnitName));
    ui->cmbSLUMP_UnitName_Epsylon->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
    ui->spnSLUMP_Precision_Epsylon->setValue (argFormat.Precision);
}
void TDialog_ReportParamsValueFormat :: SetSLUMP_Format_Eoed (TReportValueFormat &argFormat)
{
    int cmb_index = ui->cmbSLUMP_UnitName_Eoed->findText (UnitNameForUserText(argFormat.UnitName));
    ui->cmbSLUMP_UnitName_Eoed->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
    ui->spnSLUMP_Precision_Eoed->setValue (argFormat.Precision);
}
void TDialog_ReportParamsValueFormat :: SetSLUMP_Format_m0 (TReportValueFormat &argFormat)
{
    int cmb_index = ui->cmbSLUMP_UnitName_m0->findText (UnitNameForUserText(argFormat.UnitName));
    ui->cmbSLUMP_UnitName_m0->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
    ui->spnSLUMP_Precision_m0->setValue (argFormat.Precision);
}
void TDialog_ReportParamsValueFormat :: SetSLUMP_Format_m (TReportValueFormat &argFormat)
{
//  int cmb_index = ui->cmbSLUMP_UnitName_m->findText (UnitNameForUserText(argFormat.UnitName));
//  ui->cmbSLUMP_UnitName_m->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
    ui->spnSLUMP_Precision_m->setValue (argFormat.Precision);
}
void TDialog_ReportParamsValueFormat :: SetSLUMP_Format_DeltaH (TReportValueFormat &argFormat)
{
    int cmb_index = ui->cmbSLUMP_UnitName_DeltaH->findText (UnitNameForUserText(argFormat.UnitName));
    ui->cmbSLUMP_UnitName_DeltaH->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
    ui->spnSLUMP_Precision_DeltaH->setValue (argFormat.Precision);
}
void TDialog_ReportParamsValueFormat :: SetSLUMP_Format_Plot_Pressure (TReportValueFormat &argFormat)
{
    int cmb_index = ui->cmbSLUMP_Plot_UnitName_Pressure->findText (UnitNameForUserText(argFormat.UnitName));
    ui->cmbSLUMP_Plot_UnitName_Pressure->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
    ui->spnSLUMP_Plot_Precision_Pressure->setValue (argFormat.Precision);
}
void TDialog_ReportParamsValueFormat :: SetSLUMP_AxisDir_Plot_Epsylon (TReportPlotAxisDirection &argDirection)
{
    int cmb_index = ui->cmbSLUMP_Plot_Direction_Epsylon->findData (argDirection);
    ui->cmbSLUMP_Plot_Direction_Epsylon->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
}
void TDialog_ReportParamsValueFormat :: SetSLUMP_Format_e_porist (TReportValueFormat &argFormat)
{
    int cmb_index = ui->cmbSLUMP_UnitName_e_porist->findText (UnitNameForUserText(argFormat.UnitName));
    ui->cmbSLUMP_UnitName_e_porist->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
    ui->spnSLUMP_Precision_e_porist->setValue (argFormat.Precision);
}
void TDialog_ReportParamsValueFormat :: SetSLUMP_AxisDir_Plot_e_porist (TReportPlotAxisDirection &argDirection)
{
    int cmb_index = ui->cmbSLUMP_Plot_Direction_e_porist->findData (argDirection);
    ui->cmbSLUMP_Plot_Direction_e_porist->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
}
void TDialog_ReportParamsValueFormat :: SetSLUMP_GraphPLogarithm (bool argFlag)
{
    ui->chkSLUMP_GraphPLogarithm->setChecked (argFlag);
}
void TDialog_ReportParamsValueFormat :: SetSLUMP_Legend_Plot (bool argFlag)
{
    ui->chkSLUMP_Plot_Legend->setChecked (argFlag);
}
void TDialog_ReportParamsValueFormat :: SetSLUMP_LegendPos_Plot (TReportPlotLegendPosition &argPosition)
{
    int cmb_index = ui->cmbSLUMP_Plot_LegendPos->findData (argPosition);
    ui->cmbSLUMP_Plot_LegendPos->setCurrentIndex ((cmb_index >= 0) ? cmb_index : 0);
}


TReportValueFormat TDialog_ReportParamsValueFormat :: GetPRS3_Format_Fi  ()
{
    TReportValueFormat f;
    f.UnitName  = UnitNameForInternalView (ui->cmbPRS3_UnitName_Fi ->currentText ());
    f.Precision = ui->spnPRS3_Precision_Fi->value ();
    return f;
}
TReportValueFormat TDialog_ReportParamsValueFormat :: GetPRS3_Format_C   ()
{
    TReportValueFormat f;
    f.UnitName  = UnitNameForInternalView (ui->cmbPRS3_UnitName_C ->currentText ());
    f.Precision = ui->spnPRS3_Precision_C->value ();
    return f;
}
TReportValueFormat TDialog_ReportParamsValueFormat :: GetPRS3_Format_E50 ()
{
    TReportValueFormat f;
    f.UnitName  = UnitNameForInternalView (ui->cmbPRS3_UnitName_E50->currentText ());
    f.Precision = ui->spnPRS3_Precision_E50->value ();
    return f;
}
TReportValueFormat TDialog_ReportParamsValueFormat :: GetPRS3_Format_Cu  ()
{
    TReportValueFormat f;
    f.UnitName  = UnitNameForInternalView (ui->cmbPRS3_UnitName_Cu->currentText ());
    f.Precision = ui->spnPRS3_Precision_Cu->value ();
    return f;
}
TReportValueFormat TDialog_ReportParamsValueFormat :: GetPRS3_Format_PUASSON  ()
{
    TReportValueFormat f;
    f.UnitName  = UnitNameForInternalView (ui->cmbPRS3_UnitName_Puasson->currentText ());
    f.Precision = ui->spnPRS3_Precision_Puasson->value ();
    return f;
}

TReportValueFormat TDialog_ReportParamsValueFormat :: GetPRS3_Format_ConsPressMpa_FiC ()
{
    TReportValueFormat f;
    f.UnitName  = UnitNameForInternalView (ui->cmbPRS3_UnitName_ConsPressMpa_FiC->currentText ());
    f.Precision = ui->spnPRS3_Precision_ConsPressMpa_FiC->value ();
    return f;
}
TReportValueFormat TDialog_ReportParamsValueFormat :: GetPRS3_Format_ConsPressMpa_E50 ()
{
    TReportValueFormat f;
    f.UnitName  = UnitNameForInternalView (ui->cmbPRS3_UnitName_ConsPressMpa_E50->currentText ());
    f.Precision = ui->spnPRS3_Precision_ConsPressMpa_E50->value ();
    return f;
}

TReportValueFormat TDialog_ReportParamsValueFormat :: GetPRS3_Format_ExperimentData_Pressure ()
{
    TReportValueFormat f;
    f.UnitName  = UnitNameForInternalView (ui->cmbPRS3_UnitName_ExperimentData_Pressure->currentText ());
    f.Precision = ui->spnPRS3_Precision_ExperimentData_Pressure->value ();
    return f;
}

TReportValueFormat TDialog_ReportParamsValueFormat :: GetPRS3_Format_Plot_Pressure ()
{
    TReportValueFormat f;
    f.UnitName  = UnitNameForInternalView (ui->cmbPRS3_Plot_UnitName_Pressure->currentText ());
    f.Precision = ui->spnPRS3_Plot_Precision_Pressure->value ();
    return f;
}
TReportPlotAxisDirection TDialog_ReportParamsValueFormat :: GetPRS3_AxisDir_Plot_Epsylon ()
{
    TReportPlotAxisDirection dir;
    int dir_int;
    dir_int = ui->cmbPRS3_Plot_Direction_Epsylon->itemData (ui->cmbPRS3_Plot_Direction_Epsylon->currentIndex()).toInt();
    dir = (TReportPlotAxisDirection) dir_int;
    return dir;
}
TReportValueFormat TDialog_ReportParamsValueFormat :: GetPRS3_Format_DILATAN  ()
{
    TReportValueFormat f;
    f.UnitName  = UnitNameForInternalView (ui->cmbPRS3_UnitName_Dilatan->currentText ());
    f.Precision = ui->spnPRS3_Precision_Dilatan->value ();
    return f;
}

bool TDialog_ReportParamsValueFormat :: GetPRS3_NN_KN_KD_Full () {return ui->chkPRS3_NN_KN_KD_Full->isChecked ();}
bool TDialog_ReportParamsValueFormat :: GetPRS3_Legend_Plot   () {return ui->chkPRS3_Plot_Legend->isChecked ();}
TReportPlotLegendPosition TDialog_ReportParamsValueFormat :: GetPRS3_LegendPos_Plot ()
{
    TReportPlotLegendPosition pos;
    int pos_int;
    pos_int = ui->cmbPRS3_Plot_LegendPos->itemData (ui->cmbPRS3_Plot_LegendPos->currentIndex()).toInt();
    pos = (TReportPlotLegendPosition) pos_int;
    return pos;
}



TReportValueFormat TDialog_ReportParamsValueFormat :: GetCMPRS_Format_P  ()
{
    TReportValueFormat f;
    f.UnitName  = UnitNameForInternalView (ui->cmbCMPRS_UnitName_P ->currentText ());
    f.Precision = ui->spnCMPRS_Precision_P->value ();
    return f;
}
TReportValueFormat TDialog_ReportParamsValueFormat :: GetCMPRS_Format_Epsylon   ()
{
    TReportValueFormat f;
    f.UnitName  = UnitNameForInternalView (ui->cmbCMPRS_UnitName_Epsylon ->currentText ());
    f.Precision = ui->spnCMPRS_Precision_Epsylon->value ();
    return f;
}
TReportValueFormat TDialog_ReportParamsValueFormat :: GetCMPRS_Format_Eoed ()
{
    TReportValueFormat f;
    f.UnitName  = UnitNameForInternalView (ui->cmbCMPRS_UnitName_Eoed->currentText ());
    f.Precision = ui->spnCMPRS_Precision_Eoed->value ();
    return f;
}
TReportValueFormat TDialog_ReportParamsValueFormat :: GetCMPRS_Format_m0 ()
{
    TReportValueFormat f;
    f.UnitName  = UnitNameForInternalView (ui->cmbCMPRS_UnitName_m0->currentText ());
    f.Precision = ui->spnCMPRS_Precision_m0->value ();
    return f;
}
TReportValueFormat TDialog_ReportParamsValueFormat :: GetCMPRS_Format_m ()
{
    TReportValueFormat f;
//  f.UnitName  = UnitNameForInternalView (ui->cmbCMPRS_UnitName_m->currentText ());
    f.UnitName  = "";
    f.Precision = ui->spnCMPRS_Precision_m->value ();
    return f;
}
TReportValueFormat TDialog_ReportParamsValueFormat :: GetCMPRS_Format_DeltaH ()
{
    TReportValueFormat f;
    f.UnitName  = UnitNameForInternalView (ui->cmbCMPRS_UnitName_DeltaH->currentText ());
    f.Precision = ui->spnCMPRS_Precision_DeltaH->value ();
    return f;
}
TReportValueFormat TDialog_ReportParamsValueFormat :: GetCMPRS_Format_e_porist ()
{
    TReportValueFormat f;
    f.UnitName  = UnitNameForInternalView (ui->cmbCMPRS_UnitName_e_porist->currentText ());
    f.Precision = ui->spnCMPRS_Precision_e_porist->value ();
    return f;
}


TReportValueFormat TDialog_ReportParamsValueFormat :: GetCMPRS_Format_Plot_Pressure ()
{
    TReportValueFormat f;
    f.UnitName  = UnitNameForInternalView (ui->cmbCMPRS_Plot_UnitName_Pressure->currentText ());
    f.Precision = ui->spnCMPRS_Plot_Precision_Pressure->value ();
    return f;
}
TReportPlotAxisDirection TDialog_ReportParamsValueFormat :: GetCMPRS_AxisDir_Plot_Epsylon ()
{
    TReportPlotAxisDirection dir;
    int dir_int;
    dir_int = ui->cmbCMPRS_Plot_Direction_Epsylon->itemData (ui->cmbCMPRS_Plot_Direction_Epsylon->currentIndex()).toInt();
    dir = (TReportPlotAxisDirection) dir_int;
    return dir;
}
TReportPlotAxisDirection TDialog_ReportParamsValueFormat :: GetCMPRS_AxisDir_Plot_e_porist ()
{
    TReportPlotAxisDirection dir;
    int dir_int;
    dir_int = ui->cmbCMPRS_Plot_Direction_e_porist->itemData (ui->cmbCMPRS_Plot_Direction_e_porist->currentIndex()).toInt();
    dir = (TReportPlotAxisDirection) dir_int;
    return dir;
}

bool TDialog_ReportParamsValueFormat :: GetCMPRS_GraphPLogarithm () {return ui->chkCMPRS_GraphPLogarithm->isChecked ();}
bool TDialog_ReportParamsValueFormat :: GetCMPRS_Legend_Plot     () {return ui->chkCMPRS_Plot_Legend->isChecked ();}
TReportPlotLegendPosition TDialog_ReportParamsValueFormat :: GetCMPRS_LegendPos_Plot ()
{
    TReportPlotLegendPosition pos;
    int pos_int;
    pos_int = ui->cmbCMPRS_Plot_LegendPos->itemData (ui->cmbCMPRS_Plot_LegendPos->currentIndex()).toInt();
    pos = (TReportPlotLegendPosition) pos_int;
    return pos;
}





TReportValueFormat TDialog_ReportParamsValueFormat :: GetSHEAR_Format_Fi  ()
{
    TReportValueFormat f;
    f.UnitName  = UnitNameForInternalView (ui->cmbSHEAR_UnitName_Fi ->currentText ());
    f.Precision = ui->spnSHEAR_Precision_Fi->value ();
    return f;
}
TReportValueFormat TDialog_ReportParamsValueFormat :: GetSHEAR_Format_C   ()
{
    TReportValueFormat f;
    f.UnitName  = UnitNameForInternalView (ui->cmbSHEAR_UnitName_C ->currentText ());
    f.Precision = ui->spnSHEAR_Precision_C->value ();
    return f;
}

TReportValueFormat TDialog_ReportParamsValueFormat :: GetSHEAR_Format_ExperimentData_Pressure ()
{
    TReportValueFormat f;
    f.UnitName  = UnitNameForInternalView (ui->cmbSHEAR_UnitName_ExperimentData_Pressure->currentText ());
    f.Precision = ui->spnSHEAR_Precision_ExperimentData_Pressure->value ();
    return f;
}

TReportValueFormat TDialog_ReportParamsValueFormat :: GetSHEAR_Format_Plot_Pressure ()
{
    TReportValueFormat f;
    f.UnitName  = UnitNameForInternalView (ui->cmbSHEAR_Plot_UnitName_Pressure->currentText ());
    f.Precision = ui->spnSHEAR_Plot_Precision_Pressure->value ();
    return f;
}
TReportPlotAxisDirection TDialog_ReportParamsValueFormat :: GetSHEAR_AxisDir_Plot_Epsylon ()
{
    TReportPlotAxisDirection dir;
    int dir_int;
    dir_int = ui->cmbSHEAR_Plot_Direction_Epsylon->itemData (ui->cmbSHEAR_Plot_Direction_Epsylon->currentIndex()).toInt();
    dir = (TReportPlotAxisDirection) dir_int;
    return dir;
}
bool TDialog_ReportParamsValueFormat :: GetSHEAR_Legend_Plot     () {return ui->chkSHEAR_Plot_Legend->isChecked ();}
TReportPlotLegendPosition TDialog_ReportParamsValueFormat :: GetSHEAR_LegendPos_Plot ()
{
    TReportPlotLegendPosition pos;
    int pos_int;
    pos_int = ui->cmbSHEAR_Plot_LegendPos->itemData (ui->cmbSHEAR_Plot_LegendPos->currentIndex()).toInt();
    pos = (TReportPlotLegendPosition) pos_int;
    return pos;
}



TReportValueFormat TDialog_ReportParamsValueFormat :: GetFROZENCMPRS_Format_P  ()
{
    TReportValueFormat f;
    f.UnitName  = UnitNameForInternalView (ui->cmbFROZENCMPRS_UnitName_P ->currentText ());
    f.Precision = ui->spnFROZENCMPRS_Precision_P->value ();
    return f;
}
TReportValueFormat TDialog_ReportParamsValueFormat :: GetFROZENCMPRS_Format_Epsylon   ()
{
    TReportValueFormat f;
    f.UnitName  = UnitNameForInternalView (ui->cmbFROZENCMPRS_UnitName_Epsylon ->currentText ());
    f.Precision = ui->spnFROZENCMPRS_Precision_Epsylon->value ();
    return f;
}
TReportValueFormat TDialog_ReportParamsValueFormat :: GetFROZENCMPRS_Format_DeltaH ()
{
    TReportValueFormat f;
    f.UnitName  = UnitNameForInternalView (ui->cmbFROZENCMPRS_UnitName_DeltaH->currentText ());
    f.Precision = ui->spnFROZENCMPRS_Precision_DeltaH->value ();
    return f;
}
TReportValueFormat TDialog_ReportParamsValueFormat :: GetFROZENCMPRS_Format_Ef ()
{
    TReportValueFormat f;
    f.UnitName  = UnitNameForInternalView (ui->cmbFROZENCMPRS_UnitName_Ef->currentText ());
    f.Precision = ui->spnFROZENCMPRS_Precision_Ef->value ();
    return f;
}
TReportValueFormat TDialog_ReportParamsValueFormat :: GetFROZENCMPRS_Format_mf ()
{
    TReportValueFormat f;
    f.UnitName  = UnitNameForInternalView (ui->cmbFROZENCMPRS_UnitName_mf->currentText ());
    f.Precision = ui->spnFROZENCMPRS_Precision_mf->value ();
    return f;
}
TReportValueFormat TDialog_ReportParamsValueFormat :: GetFROZENCMPRS_Format_Ath ()
{
    TReportValueFormat f;
    f.UnitName  = UnitNameForInternalView (ui->cmbFROZENCMPRS_UnitName_Ath->currentText ());
    f.Precision = ui->spnFROZENCMPRS_Precision_Ath->value ();
    return f;
}
TReportValueFormat TDialog_ReportParamsValueFormat :: GetFROZENCMPRS_Format_mth ()
{
    TReportValueFormat f;
    f.UnitName  = UnitNameForInternalView (ui->cmbFROZENCMPRS_UnitName_mth->currentText ());
    f.Precision = ui->spnFROZENCMPRS_Precision_mth->value ();
    return f;
}
TReportValueFormat TDialog_ReportParamsValueFormat :: GetFROZENCMPRS_Format_H ()
{
    TReportValueFormat f;
    f.UnitName  = UnitNameForInternalView (ui->cmbFROZENCMPRS_UnitName_H->currentText ());
    f.Precision = ui->spnFROZENCMPRS_Precision_H->value ();
    return f;
}
TReportValueFormat TDialog_ReportParamsValueFormat :: GetFROZENCMPRS_Format_e_porist ()
{
    TReportValueFormat f;
    f.UnitName  = UnitNameForInternalView (ui->cmbFROZENCMPRS_UnitName_e_porist->currentText ());
    f.Precision = ui->spnFROZENCMPRS_Precision_e_porist->value ();
    return f;
}

TReportValueFormat TDialog_ReportParamsValueFormat :: GetFROZENCMPRS_Format_Plot_Pressure ()
{
    TReportValueFormat f;
    f.UnitName  = UnitNameForInternalView (ui->cmbFROZENCMPRS_Plot_UnitName_Pressure->currentText ());
    f.Precision = ui->spnFROZENCMPRS_Plot_Precision_Pressure->value ();
    return f;
}
TReportPlotAxisDirection TDialog_ReportParamsValueFormat :: GetFROZENCMPRS_AxisDir_Plot_Epsylon ()
{
    TReportPlotAxisDirection dir;
    int dir_int;
    dir_int = ui->cmbFROZENCMPRS_Plot_Direction_Epsylon->itemData (ui->cmbFROZENCMPRS_Plot_Direction_Epsylon->currentIndex()).toInt();
    dir = (TReportPlotAxisDirection) dir_int;
    return dir;
}
bool TDialog_ReportParamsValueFormat :: GetFROZENCMPRS_Legend_Plot     () {return ui->chkFROZENCMPRS_Plot_Legend->isChecked ();}
TReportPlotLegendPosition TDialog_ReportParamsValueFormat :: GetFROZENCMPRS_LegendPos_Plot ()
{
    TReportPlotLegendPosition pos;
    int pos_int;
    pos_int = ui->cmbFROZENCMPRS_Plot_LegendPos->itemData (ui->cmbFROZENCMPRS_Plot_LegendPos->currentIndex()).toInt();
    pos = (TReportPlotLegendPosition) pos_int;
    return pos;
}


TReportValueFormat TDialog_ReportParamsValueFormat :: GetSLUMP_Format_P  ()
{
    TReportValueFormat f;
    f.UnitName  = UnitNameForInternalView (ui->cmbSLUMP_UnitName_P ->currentText ());
    f.Precision = ui->spnSLUMP_Precision_P->value ();
    return f;
}
TReportValueFormat TDialog_ReportParamsValueFormat :: GetSLUMP_Format_Epsylon   ()
{
    TReportValueFormat f;
    f.UnitName  = UnitNameForInternalView (ui->cmbSLUMP_UnitName_Epsylon ->currentText ());
    f.Precision = ui->spnSLUMP_Precision_Epsylon->value ();
    return f;
}
TReportValueFormat TDialog_ReportParamsValueFormat :: GetSLUMP_Format_Eoed ()
{
    TReportValueFormat f;
    f.UnitName  = UnitNameForInternalView (ui->cmbSLUMP_UnitName_Eoed->currentText ());
    f.Precision = ui->spnSLUMP_Precision_Eoed->value ();
    return f;
}
TReportValueFormat TDialog_ReportParamsValueFormat :: GetSLUMP_Format_m0 ()
{
    TReportValueFormat f;
    f.UnitName  = UnitNameForInternalView (ui->cmbSLUMP_UnitName_m0->currentText ());
    f.Precision = ui->spnSLUMP_Precision_m0->value ();
    return f;
}
TReportValueFormat TDialog_ReportParamsValueFormat :: GetSLUMP_Format_m ()
{
    TReportValueFormat f;
//  f.UnitName  = UnitNameForInternalView (ui->cmbSLUMP_UnitName_m->currentText ());
    f.UnitName  = "";
    f.Precision = ui->spnSLUMP_Precision_m->value ();
    return f;
}
TReportValueFormat TDialog_ReportParamsValueFormat :: GetSLUMP_Format_DeltaH ()
{
    TReportValueFormat f;
    f.UnitName  = UnitNameForInternalView (ui->cmbSLUMP_UnitName_DeltaH->currentText ());
    f.Precision = ui->spnSLUMP_Precision_DeltaH->value ();
    return f;
}
TReportValueFormat TDialog_ReportParamsValueFormat :: GetSLUMP_Format_e_porist ()
{
    TReportValueFormat f;
    f.UnitName  = UnitNameForInternalView (ui->cmbSLUMP_UnitName_e_porist->currentText ());
    f.Precision = ui->spnSLUMP_Precision_e_porist->value ();
    return f;
}


TReportValueFormat TDialog_ReportParamsValueFormat :: GetSLUMP_Format_Plot_Pressure ()
{
    TReportValueFormat f;
    f.UnitName  = UnitNameForInternalView (ui->cmbSLUMP_Plot_UnitName_Pressure->currentText ());
    f.Precision = ui->spnSLUMP_Plot_Precision_Pressure->value ();
    return f;
}
TReportPlotAxisDirection TDialog_ReportParamsValueFormat :: GetSLUMP_AxisDir_Plot_Epsylon ()
{
    TReportPlotAxisDirection dir;
    int dir_int;
    dir_int = ui->cmbSLUMP_Plot_Direction_Epsylon->itemData (ui->cmbSLUMP_Plot_Direction_Epsylon->currentIndex()).toInt();
    dir = (TReportPlotAxisDirection) dir_int;
    return dir;
}
TReportPlotAxisDirection TDialog_ReportParamsValueFormat :: GetSLUMP_AxisDir_Plot_e_porist ()
{
    TReportPlotAxisDirection dir;
    int dir_int;
    dir_int = ui->cmbSLUMP_Plot_Direction_e_porist->itemData (ui->cmbSLUMP_Plot_Direction_e_porist->currentIndex()).toInt();
    dir = (TReportPlotAxisDirection) dir_int;
    return dir;
}

bool TDialog_ReportParamsValueFormat :: GetSLUMP_GraphPLogarithm () {return ui->chkSLUMP_GraphPLogarithm->isChecked ();}
bool TDialog_ReportParamsValueFormat :: GetSLUMP_Legend_Plot     () {return ui->chkSLUMP_Plot_Legend->isChecked ();}
TReportPlotLegendPosition TDialog_ReportParamsValueFormat :: GetSLUMP_LegendPos_Plot ()
{
    TReportPlotLegendPosition pos;
    int pos_int;
    pos_int = ui->cmbSLUMP_Plot_LegendPos->itemData (ui->cmbSLUMP_Plot_LegendPos->currentIndex()).toInt();
    pos = (TReportPlotLegendPosition) pos_int;
    return pos;
}



QString TDialog_ReportParamsValueFormat :: UnitNameForUserText     (QString InternalName)
{
    if (0);

    else if (InternalName == "MPa"   ) return "МПа";
    else if (InternalName == "MPA"   ) return "МПа";
    else if (InternalName == "mpa"   ) return "МПа";

    else if (InternalName == "kPa"   ) return "кПа";
    else if (InternalName == "KPA"   ) return "кПа";
    else if (InternalName == "kpa"   ) return "кПа";

    else if (InternalName == "degree") return "град";
    else if (InternalName == "DEGREE") return "град";
    else if (InternalName == "GRAD"  ) return "град";
    else if (InternalName == "grad"  ) return "град";
    else if (InternalName == "градус") return "град";

    else if (InternalName == "u.f."  ) return "д.е.";
    else if (InternalName == "д.е."  ) return "д.е.";
    else if (InternalName == "д.ед." ) return "д.е.";

    else if (InternalName == "%"     ) return "%";
    else if (InternalName == "perc." ) return "%";
    else if (InternalName == "проц." ) return "%";

    else if (InternalName == "mm"    ) return "мм";
    else if (InternalName == "мм"    ) return "мм";
    else if (InternalName == "мм."   ) return "мм";

    else if (InternalName == "m"     ) return "м";
    else if (InternalName == "м"     ) return "м";
    else if (InternalName == "м."    ) return "м";

    else if (InternalName == "MPa-1" ) return "МПа-1";
    else if (InternalName == "MPA-1" ) return "МПа-1";
    else if (InternalName == "mpa-1" ) return "МПа-1";

    else if (InternalName == "kPa-1" ) return "кПа-1";
    else if (InternalName == "KPA-1" ) return "кПа-1";
    else if (InternalName == "kpa-1" ) return "кПа-1";

    else if (InternalName == "cm2/kgs"   ) return "см2 / кгс";
    else if (InternalName == "cm2 / kgs" ) return "см2 / кгс";
    else if (InternalName == "см2/кгс"   ) return "см2 / кгс";
    else if (InternalName == "см2 / кгс" ) return "см2 / кгс";

    else                         return InternalName;
}
QString TDialog_ReportParamsValueFormat :: UnitNameForInternalView (QString UserText    )
{
    if (0);

    else if (UserText == "МПа"   ) return "MPa";
    else if (UserText == "мПа"   ) return "MPa";
    else if (UserText == "МПА"   ) return "MPa";
    else if (UserText == "мпа"   ) return "MPa";

    else if (UserText == "кПа"   ) return "kPa";
    else if (UserText == "КПа"   ) return "kPa";
    else if (UserText == "КПА"   ) return "kPa";
    else if (UserText == "кпа"   ) return "kPa";

    else if (UserText == "град"  ) return "degree";
    else if (UserText == "DEGREE") return "degree";
    else if (UserText == "GRAD"  ) return "degree";
    else if (UserText == "grad"  ) return "degree";
    else if (UserText == "градус") return "degree";

    else if (UserText == "д.е."  ) return "u.f.";
    else if (UserText == "u.f."  ) return "u.f.";
    else if (UserText == "д.ед." ) return "u.f.";

    else if (UserText == "%"     ) return "%";
    else if (UserText == "perc." ) return "%";
    else if (UserText == "проц." ) return "%";

    else if (UserText == "mm"    ) return "mm";
    else if (UserText == "мм"    ) return "mm";
    else if (UserText == "мм."   ) return "mm";

    else if (UserText == "m"     ) return "m";
    else if (UserText == "м"     ) return "m";
    else if (UserText == "м."    ) return "m";

    else if (UserText == "MPa-1" ) return "MPa-1";
    else if (UserText == "MPA-1" ) return "MPa-1";
    else if (UserText == "mpa-1" ) return "MPa-1";
    else if (UserText == "МПа-1" ) return "MPa-1";
    else if (UserText == "МПА-1" ) return "MPa-1";
    else if (UserText == "мпа-1" ) return "MPa-1";

    else if (UserText == "kPa-1" ) return "kPa-1";
    else if (UserText == "KPA-1" ) return "kPa-1";
    else if (UserText == "kpa-1" ) return "kPa-1";
    else if (UserText == "кПа-1" ) return "kPa-1";
    else if (UserText == "КПА-1" ) return "kPa-1";
    else if (UserText == "кпа-1" ) return "kPa-1";

    else if (UserText == "cm2/kgs"   ) return "cm2/kgs";
    else if (UserText == "cm2 / kgs" ) return "cm2/kgs";
    else if (UserText == "см2/кгс"   ) return "cm2/kgs";
    else if (UserText == "см2 / кгс" ) return "cm2/kgs";

    else                          return UserText;
}
