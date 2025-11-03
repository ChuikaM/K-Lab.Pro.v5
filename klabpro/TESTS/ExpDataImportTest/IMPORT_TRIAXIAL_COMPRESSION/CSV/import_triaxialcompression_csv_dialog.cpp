#include <QFileDialog>
#include <QMessageBox>
#include "import_triaxialcompression_csv_dialog.h"
#include "ui_import_triaxialcompression_csv_dialog.h"

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
Dialog_Import_TriaxialCompression_CSV::Dialog_Import_TriaxialCompression_CSV(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Dialog_Import_TriaxialCompression_CSV)
{
    ui->setupUi(this);

    QObject :: connect (ui->btnFileSelect , SIGNAL(clicked(bool)), this, SLOT(SelectVygruzkaFileName   ()));
    QObject :: connect (ui->btnFile2Select, SIGNAL(clicked(bool)), this, SLOT(SelectImportParamFileName()));
    QObject :: connect (ui->btnFile2New   , SIGNAL(clicked(bool)), this, SLOT(NewImportParamFileName   ()));
    QObject :: connect (ui->btnFile2Change, SIGNAL(clicked(bool)), this, SLOT(ChangeImportParamFileName()));
    QObject :: connect (ui->btnFile2Save  , SIGNAL(clicked(bool)), this, SLOT(SaveImportParamFileName  ()));
    QObject :: connect (ui->btnFile2SaveAs, SIGNAL(clicked(bool)), this, SLOT(SaveAsImportParamFileName()));
    QObject :: connect (ui->btnFile2Cancel, SIGNAL(clicked(bool)), this, SLOT(CancelImportParamFileName()));

    QObject :: connect (ui->chkParam01_dH  , SIGNAL(stateChanged(int)), this, SLOT(SlotCheckValues()));
    QObject :: connect (ui->chkParam02_e1  , SIGNAL(stateChanged(int)), this, SLOT(SlotCheckValues()));
    QObject :: connect (ui->chkParam03_dV  , SIGNAL(stateChanged(int)), this, SLOT(SlotCheckValues()));
    QObject :: connect (ui->chkParam04_ev  , SIGNAL(stateChanged(int)), this, SLOT(SlotCheckValues()));
    QObject :: connect (ui->chkParam05_s1  , SIGNAL(stateChanged(int)), this, SLOT(SlotCheckValues()));
    QObject :: connect (ui->chkParam06_s3  , SIGNAL(stateChanged(int)), this, SLOT(SlotCheckValues()));
    QObject :: connect (ui->chkParam07_dev , SIGNAL(stateChanged(int)), this, SLOT(SlotCheckValues()));
    QObject :: connect (ui->chkParam08_Ppor, SIGNAL(stateChanged(int)), this, SLOT(SlotCheckValues()));
    QObject :: connect (ui->chkParam09_No  , SIGNAL(stateChanged(int)), this, SLOT(SlotCheckValues()));
    QObject :: connect (ui->chkParam10_Time, SIGNAL(stateChanged(int)), this, SLOT(SlotCheckValues()));
    QObject :: connect (ui->chkParam11_H   , SIGNAL(stateChanged(int)), this, SLOT(SlotCheckValues()));
    QObject :: connect (ui->chkParam12_D   , SIGNAL(stateChanged(int)), this, SLOT(SlotCheckValues()));
    QObject :: connect (ui->chkParam13_CV  , SIGNAL(stateChanged(int)), this, SLOT(SlotCheckValues()));
    QObject :: connect (ui->chkParam14_PV  , SIGNAL(stateChanged(int)), this, SLOT(SlotCheckValues()));

    QObject :: connect (ui->rbnStartNo     , SIGNAL(toggled    (bool)), this, SLOT(SlotCheckValues()));
    QObject :: connect (ui->rbnFinishNo    , SIGNAL(toggled    (bool)), this, SLOT(SlotCheckValues()));
    QObject :: connect (ui->chkUseFilter   , SIGNAL(stateChanged(int)), this, SLOT(SlotCheckValues()));
/*
    XMLFileName = XML_FILENAME_BY_DEFAULT;
    ReadSaveParamsObject.SetXMLFileName (XMLFileName);
    ReadSaveParamsObject.Read (ParamsProfiles);
*/
//  EditMode = false;
    VygruzkaFileName    = "";
    ImportParamFileName = "";
    EditModeOff ();
    ShowImportParams ();
    OkEnableDisable ();
    EditButtonsEnableDisable ();
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
Dialog_Import_TriaxialCompression_CSV::~Dialog_Import_TriaxialCompression_CSV()
{
    delete ui;
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void Dialog_Import_TriaxialCompression_CSV :: OkEnableDisable ()
{
    if      (EditMode                 ) ui->btnOk->setDisabled (true);
    else if (VygruzkaFileName    == "") ui->btnOk->setDisabled (true);
    else if (ImportParamFileName == "") ui->btnOk->setDisabled (true);
    else                                ui->btnOk->setEnabled  (true);

    return;
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void Dialog_Import_TriaxialCompression_CSV :: EditButtonsEnableDisable ()
{
    if (EditMode)
    {
        ui->btnFile2Select->setEnabled (false);
        ui->btnFile2New   ->setEnabled (false);
        ui->btnFile2Change->setEnabled (false);
        ui->btnFile2Save  ->setEnabled ((ImportParamFileName != ""));
        ui->btnFile2SaveAs->setEnabled (true );
        ui->btnFile2Cancel->setEnabled (true );
    }
    else
    {
        ui->btnFile2Select->setEnabled (true );
        ui->btnFile2New   ->setEnabled (true );
        ui->btnFile2Change->setEnabled ((ImportParamFileName != ""));
        ui->btnFile2Save  ->setEnabled (false);
        ui->btnFile2SaveAs->setEnabled (false);
        ui->btnFile2Cancel->setEnabled (false);
    }

    return;
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void Dialog_Import_TriaxialCompression_CSV :: ShowImportParams ()
{
//  ui->lblParamProfileName->setText (CurrParamsProfile.Name);
    ui->edtParamProfileName->setText (CurrParamsProfile.Name);

    ui->chkParam09_No  ->setChecked (CurrParamsProfile.PointNo            .Use);
    ui->chkParam10_Time->setChecked (CurrParamsProfile.Time               .Use);
    ui->chkParam11_H   ->setChecked (CurrParamsProfile.SampleHeight       .Use);
    ui->chkParam12_D   ->setChecked (CurrParamsProfile.SampleDiameter     .Use);
    ui->chkParam07_dev ->setChecked (CurrParamsProfile.Deviator           .Use);
    ui->chkParam01_dH  ->setChecked (CurrParamsProfile.VerticalDeformation.Use);
    ui->chkParam06_s3  ->setChecked (CurrParamsProfile.CellPress          .Use);
    ui->chkParam13_CV  ->setChecked (CurrParamsProfile.CellVolume         .Use);
    ui->chkParam08_Ppor->setChecked (CurrParamsProfile.PorePress          .Use);
    ui->chkParam14_PV  ->setChecked (CurrParamsProfile.PoreVolume         .Use);
    ui->chkParam05_s1  ->setChecked (CurrParamsProfile.VerticalPress      .Use);
    ui->chkParam02_e1  ->setChecked (CurrParamsProfile.RelVerticalDeform  .Use);
    ui->chkParam03_dV  ->setChecked (CurrParamsProfile.VolumeDeformation  .Use);
    ui->chkParam04_ev  ->setChecked (CurrParamsProfile.RelVolumeDeform    .Use);

    ui->spnParam09_No  ->setValue (CurrParamsProfile.PointNo            .Column);
    ui->spnParam10_Time->setValue (CurrParamsProfile.Time               .Column);
    ui->spnParam11_H   ->setValue (CurrParamsProfile.SampleHeight       .Column);
    ui->spnParam12_D   ->setValue (CurrParamsProfile.SampleDiameter     .Column);
    ui->spnParam07_dev ->setValue (CurrParamsProfile.Deviator           .Column);
    ui->spnParam01_dH  ->setValue (CurrParamsProfile.VerticalDeformation.Column);
    ui->spnParam06_s3  ->setValue (CurrParamsProfile.CellPress          .Column);
    ui->spnParam13_CV  ->setValue (CurrParamsProfile.CellVolume         .Column);
    ui->spnParam08_Ppor->setValue (CurrParamsProfile.PorePress          .Column);
    ui->spnParam14_PV  ->setValue (CurrParamsProfile.PoreVolume         .Column);
    ui->spnParam05_s1  ->setValue (CurrParamsProfile.VerticalPress      .Column);
    ui->spnParam02_e1  ->setValue (CurrParamsProfile.RelVerticalDeform  .Column);
    ui->spnParam03_dV  ->setValue (CurrParamsProfile.VolumeDeformation  .Column);
    ui->spnParam04_ev  ->setValue (CurrParamsProfile.RelVolumeDeform    .Column);

    ui->cmbParam09_No  ->setCurrentIndex (CurrParamsProfile.PointNo            .UnitsIdx);
    ui->cmbParam10_Time->setCurrentIndex (CurrParamsProfile.Time               .UnitsIdx);
    ui->cmbParam11_H   ->setCurrentIndex (CurrParamsProfile.SampleHeight       .UnitsIdx);
    ui->cmbParam12_D   ->setCurrentIndex (CurrParamsProfile.SampleDiameter     .UnitsIdx);
    ui->cmbParam07_dev ->setCurrentIndex (CurrParamsProfile.Deviator           .UnitsIdx);
    ui->cmbParam01_dH  ->setCurrentIndex (CurrParamsProfile.VerticalDeformation.UnitsIdx);
    ui->cmbParam06_s3  ->setCurrentIndex (CurrParamsProfile.CellPress          .UnitsIdx);
    ui->cmbParam13_CV  ->setCurrentIndex (CurrParamsProfile.CellVolume         .UnitsIdx);
    ui->cmbParam08_Ppor->setCurrentIndex (CurrParamsProfile.PorePress          .UnitsIdx);
    ui->cmbParam14_PV  ->setCurrentIndex (CurrParamsProfile.PoreVolume         .UnitsIdx);
    ui->cmbParam05_s1  ->setCurrentIndex (CurrParamsProfile.VerticalPress      .UnitsIdx);
    ui->cmbParam02_e1  ->setCurrentIndex (CurrParamsProfile.RelVerticalDeform  .UnitsIdx);
    ui->cmbParam03_dV  ->setCurrentIndex (CurrParamsProfile.VolumeDeformation  .UnitsIdx);
    ui->cmbParam04_ev  ->setCurrentIndex (CurrParamsProfile.RelVolumeDeform    .UnitsIdx);

    ui->rbnDelimiterTab      ->setChecked (CurrParamsProfile.Delimiter == TDataImportParams::delimTAB      );
    ui->rbnDelimiterSemicolon->setChecked (CurrParamsProfile.Delimiter == TDataImportParams::delimSEMICOLON);

    ui->rbnDecPointPoint     ->setChecked (CurrParamsProfile.DecimalPoint == TDataImportParams::decpointPOINT);
    ui->rbnDecPointComma     ->setChecked (CurrParamsProfile.DecimalPoint == TDataImportParams::decpointCOMMA);

    ui->rbnStartBOF->setChecked (CurrParamsProfile.UseLineFromType == TDataImportParams::usefromBOF   );
    ui->rbnStartNo ->setChecked (CurrParamsProfile.UseLineFromType == TDataImportParams::usefromLINENO);
    ui->spnStartNo ->setValue   (CurrParamsProfile.UseLineFromIndex);

    ui->rbnFinishEOF->setChecked (CurrParamsProfile.UseLineToType == TDataImportParams::usetoEOF   );
    ui->rbnFinishNo ->setChecked (CurrParamsProfile.UseLineToType == TDataImportParams::usetoLINENO);
    ui->spnFinishNo ->setValue   (CurrParamsProfile.UseLineToIndex);

    ui->chkUseFilter->setChecked (CurrParamsProfile.UseLineWithFiltrFlag  );
    ui->edtFilter   ->setText    (CurrParamsProfile.UseLineWithFiltrText  );
    ui->spnFilterCol->setValue   (CurrParamsProfile.UseLineWithFiltrColumn);
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void Dialog_Import_TriaxialCompression_CSV :: GetImportParams  ()
{
    CurrParamsProfile.Name = ui->edtParamProfileName->text ();

    CurrParamsProfile.PointNo            .Use = ui->chkParam09_No  ->isChecked ();
    CurrParamsProfile.Time               .Use = ui->chkParam10_Time->isChecked ();
    CurrParamsProfile.SampleHeight       .Use = ui->chkParam11_H   ->isChecked ();
    CurrParamsProfile.SampleDiameter     .Use = ui->chkParam12_D   ->isChecked ();
    CurrParamsProfile.Deviator           .Use = ui->chkParam07_dev ->isChecked ();
    CurrParamsProfile.VerticalDeformation.Use = ui->chkParam01_dH  ->isChecked ();
    CurrParamsProfile.CellPress          .Use = ui->chkParam06_s3  ->isChecked ();
    CurrParamsProfile.CellVolume         .Use = ui->chkParam13_CV  ->isChecked ();
    CurrParamsProfile.PorePress          .Use = ui->chkParam08_Ppor->isChecked ();
    CurrParamsProfile.PoreVolume         .Use = ui->chkParam14_PV  ->isChecked ();
    CurrParamsProfile.VerticalPress      .Use = ui->chkParam05_s1  ->isChecked ();
    CurrParamsProfile.RelVerticalDeform  .Use = ui->chkParam02_e1  ->isChecked ();
    CurrParamsProfile.VolumeDeformation  .Use = ui->chkParam03_dV  ->isChecked ();
    CurrParamsProfile.RelVolumeDeform    .Use = ui->chkParam04_ev  ->isChecked ();

    CurrParamsProfile.PointNo            .Column = ui->spnParam09_No  ->value ();
    CurrParamsProfile.Time               .Column = ui->spnParam10_Time->value ();
    CurrParamsProfile.SampleHeight       .Column = ui->spnParam11_H   ->value ();
    CurrParamsProfile.SampleDiameter     .Column = ui->spnParam12_D   ->value ();
    CurrParamsProfile.Deviator           .Column = ui->spnParam07_dev ->value ();
    CurrParamsProfile.VerticalDeformation.Column = ui->spnParam01_dH  ->value ();
    CurrParamsProfile.CellPress          .Column = ui->spnParam06_s3  ->value ();
    CurrParamsProfile.CellVolume         .Column = ui->spnParam13_CV  ->value ();
    CurrParamsProfile.PorePress          .Column = ui->spnParam08_Ppor->value ();
    CurrParamsProfile.PoreVolume         .Column = ui->spnParam14_PV  ->value ();
    CurrParamsProfile.VerticalPress      .Column = ui->spnParam05_s1  ->value ();
    CurrParamsProfile.RelVerticalDeform  .Column = ui->spnParam02_e1  ->value ();
    CurrParamsProfile.VolumeDeformation  .Column = ui->spnParam03_dV  ->value ();
    CurrParamsProfile.RelVolumeDeform    .Column = ui->spnParam04_ev  ->value ();

    CurrParamsProfile.PointNo            .UnitsIdx = ui->cmbParam09_No  ->currentIndex ();
    CurrParamsProfile.Time               .UnitsIdx = ui->cmbParam10_Time->currentIndex ();
    CurrParamsProfile.SampleHeight       .UnitsIdx = ui->cmbParam11_H   ->currentIndex ();
    CurrParamsProfile.SampleDiameter     .UnitsIdx = ui->cmbParam12_D   ->currentIndex ();
    CurrParamsProfile.Deviator           .UnitsIdx = ui->cmbParam07_dev ->currentIndex ();
    CurrParamsProfile.VerticalDeformation.UnitsIdx = ui->cmbParam01_dH  ->currentIndex ();
    CurrParamsProfile.CellPress          .UnitsIdx = ui->cmbParam06_s3  ->currentIndex ();
    CurrParamsProfile.CellVolume         .UnitsIdx = ui->cmbParam13_CV  ->currentIndex ();
    CurrParamsProfile.PorePress          .UnitsIdx = ui->cmbParam08_Ppor->currentIndex ();
    CurrParamsProfile.PoreVolume         .UnitsIdx = ui->cmbParam14_PV  ->currentIndex ();
    CurrParamsProfile.VerticalPress      .UnitsIdx = ui->cmbParam05_s1  ->currentIndex ();
    CurrParamsProfile.RelVerticalDeform  .UnitsIdx = ui->cmbParam02_e1  ->currentIndex ();
    CurrParamsProfile.VolumeDeformation  .UnitsIdx = ui->cmbParam03_dV  ->currentIndex ();
    CurrParamsProfile.RelVolumeDeform    .UnitsIdx = ui->cmbParam04_ev  ->currentIndex ();

    if      (ui->rbnDelimiterTab      ->isChecked()) CurrParamsProfile.Delimiter = TDataImportParams::delimTAB      ;
    else if (ui->rbnDelimiterSemicolon->isChecked()) CurrParamsProfile.Delimiter = TDataImportParams::delimSEMICOLON;
    else                                             CurrParamsProfile.Delimiter = TDataImportParams::delimTAB      ;

    if      (ui->rbnDecPointPoint     ->isChecked()) CurrParamsProfile.DecimalPoint = TDataImportParams::decpointPOINT;
    else if (ui->rbnDecPointComma     ->isChecked()) CurrParamsProfile.DecimalPoint = TDataImportParams::decpointCOMMA;
    else                                             CurrParamsProfile.DecimalPoint = TDataImportParams::decpointPOINT;

    if      (ui->rbnStartBOF->isChecked()) CurrParamsProfile.UseLineFromType = TDataImportParams::usefromBOF   ;
    else if (ui->rbnStartNo ->isChecked()) CurrParamsProfile.UseLineFromType = TDataImportParams::usefromLINENO;
    else                                   CurrParamsProfile.UseLineFromType = TDataImportParams::usefromBOF   ;
    CurrParamsProfile.UseLineFromIndex = ui->spnStartNo->value ();

    if      (ui->rbnFinishEOF->isChecked()) CurrParamsProfile.UseLineToType = TDataImportParams::usetoEOF   ;
    else if (ui->rbnFinishNo ->isChecked()) CurrParamsProfile.UseLineToType = TDataImportParams::usetoLINENO;
    else                                    CurrParamsProfile.UseLineToType = TDataImportParams::usetoEOF   ;
    CurrParamsProfile.UseLineToIndex = ui->spnFinishNo->value ();

    CurrParamsProfile.UseLineWithFiltrFlag   = ui->chkUseFilter->isChecked ();
    CurrParamsProfile.UseLineWithFiltrText   = ui->edtFilter   ->text      ();
    CurrParamsProfile.UseLineWithFiltrColumn = ui->spnFilterCol->value     ();
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void Dialog_Import_TriaxialCompression_CSV :: SelectVygruzkaFileName ()
{
    /* выбор файла с выгрузкой данных эксперимента */
    VygruzkaFileName = QFileDialog :: getOpenFileName (this, tr("Open file with experiment-data"),
                                               QDir::currentPath(),
                                               tr("CSV-files (*.csv *.txt)"));
//  if (VygruzkaFileName.isEmpty()) goto END;
    ui->edtFileName->setText (VygruzkaFileName);
    OkEnableDisable ();
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void Dialog_Import_TriaxialCompression_CSV :: SelectImportParamFileName ()
{
    /* выбор файла с параметрами импорта данных эксперимента */
    ImportParamFileName = QFileDialog :: getOpenFileName (this, tr("Open file with import-parameters"),
                                               QDir::currentPath(),
                                               tr("XML-files (*.xml)"));
//  if (ImportParamFileName.isEmpty()) goto END;
    ui->edtFile2Name->setText (ImportParamFileName);

    if (!ImportParamFileName.isEmpty())
    {
        ReadSaveParamsObject.SetXMLFileName    (ImportParamFileName);
        ReadSaveParamsObject.ReadParamsProfile (CurrParamsProfile);
    }
    ShowImportParams ();
    EditModeOff ();
    OkEnableDisable ();
    EditButtonsEnableDisable ();
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void Dialog_Import_TriaxialCompression_CSV :: NewImportParamFileName ()
{
    /* сброс имени файла с параметрами импорта данных эксперимента */
    ImportParamFileName = "";
    ui->edtFile2Name->setText (ImportParamFileName);

    ShowImportParams ();
    EditModeOn ();
    OkEnableDisable ();
    EditButtonsEnableDisable ();
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void Dialog_Import_TriaxialCompression_CSV :: ChangeImportParamFileName ()
{
    ShowImportParams ();
    EditModeOn ();
    OkEnableDisable ();
    EditButtonsEnableDisable ();
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void Dialog_Import_TriaxialCompression_CSV :: SaveImportParamFileName ()
{
    GetImportParams ();

    if (ImportParamFileName.isEmpty())
    {
        /* выбор файла с параметрами импорта данных эксперимента */
        ImportParamFileName = QFileDialog :: getSaveFileName (this, tr("Save file with import-parameters"),
                                                   QDir::currentPath(),
                                                   tr("XML-files (*.xml)"));
        if (ImportParamFileName.isEmpty()) return;
    }
    else
    {
        QMessageBox msgBox;
        msgBox.setText ("Файл с параметрами импорта будет перезаписан");
        msgBox.setInformativeText ("Вы уверены, что хотите сделать изменения в существующем файле?");
        msgBox.setStandardButtons (QMessageBox::Yes | QMessageBox::Cancel);
        msgBox.setDefaultButton   (QMessageBox::Yes);
        int ret = msgBox.exec ();
        if (ret != QMessageBox::Yes) return;
    }

    ui->edtFile2Name->setText (ImportParamFileName);
    ReadSaveParamsObject.SetXMLFileName    (ImportParamFileName);
    ReadSaveParamsObject.SaveParamsProfile (CurrParamsProfile);

    EditModeOff ();
    OkEnableDisable ();
    EditButtonsEnableDisable ();
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void Dialog_Import_TriaxialCompression_CSV :: SaveAsImportParamFileName ()
{
    ImportParamFileName = "";
    ui->edtFile2Name->setText (ImportParamFileName);
    SaveImportParamFileName ();
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void Dialog_Import_TriaxialCompression_CSV :: CancelImportParamFileName ()
{
    ShowImportParams ();
    EditModeOff ();
    OkEnableDisable ();
    EditButtonsEnableDisable ();
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void Dialog_Import_TriaxialCompression_CSV :: EditModeOn  () {EditModeOnOff (true );}
void Dialog_Import_TriaxialCompression_CSV :: EditModeOff () {EditModeOnOff (false);}
void Dialog_Import_TriaxialCompression_CSV :: EditModeOnOff (bool ModeOn)
{
    EditMode = ModeOn;

    bool enable = ModeOn;

    ui->edtParamProfileName->setEnabled (enable);
    ui->grpParams          ->setEnabled (enable);

#ifdef __DELETED_FRAGMENT__
    ui->rbnStartBOF ->setEnabled (enable);
    ui->rbnStartNo  ->setEnabled (enable);
    ui->grpDecPoint ->setEnabled (enable);
    ui->grpDelimiter->setEnabled (enable);


    ui->chkParam01_dH      ->setEnabled (enable);
    ui->lblTitleParam01_dH ->setEnabled (enable);
    ui->spnParam01_dH      ->setEnabled (enable);
    ui->lblTitle2Param01_dH->setEnabled (enable);
    ui->cmbParam01_dH      ->setEnabled (enable);

    ui->chkParam02_e1      ->setEnabled (enable);
    ui->lblTitleParam02_e1 ->setEnabled (enable);
    ui->spnParam02_e1      ->setEnabled (enable);
    ui->lblTitle2Param02_e1->setEnabled (enable);
    ui->cmbParam02_e1      ->setEnabled (enable);

    ui->chkParam03_dV      ->setEnabled (enable);
    ui->lblTitleParam03_dV ->setEnabled (enable);
    ui->spnParam03_dV      ->setEnabled (enable);
    ui->lblTitle2Param03_dV->setEnabled (enable);
    ui->cmbParam03_dV      ->setEnabled (enable);

    ui->chkParam04_ev      ->setEnabled (enable);
    ui->lblTitleParam04_ev ->setEnabled (enable);
    ui->spnParam04_ev      ->setEnabled (enable);
    ui->lblTitle2Param04_ev->setEnabled (enable);
    ui->cmbParam04_ev      ->setEnabled (enable);

    ui->chkParam05_s1      ->setEnabled (enable);
    ui->lblTitleParam05_s1 ->setEnabled (enable);
    ui->spnParam05_s1      ->setEnabled (enable);
    ui->lblTitle2Param05_s1->setEnabled (enable);
    ui->cmbParam05_s1      ->setEnabled (enable);

    ui->chkParam06_s3      ->setEnabled (enable);
    ui->lblTitleParam06_s3 ->setEnabled (enable);
    ui->spnParam06_s3      ->setEnabled (enable);
    ui->lblTitle2Param06_s3->setEnabled (enable);
    ui->cmbParam06_s3      ->setEnabled (enable);

    ui->chkParam07_dev      ->setEnabled (enable);
    ui->lblTitleParam07_dev ->setEnabled (enable);
    ui->spnParam07_dev      ->setEnabled (enable);
    ui->lblTitle2Param07_dev->setEnabled (enable);
    ui->cmbParam07_dev      ->setEnabled (enable);

    ui->chkParam08_Ppor      ->setEnabled (enable);
    ui->lblTitleParam08_Ppor ->setEnabled (enable);
    ui->spnParam08_Ppor      ->setEnabled (enable);
    ui->lblTitle2Param08_Ppor->setEnabled (enable);
    ui->cmbParam08_Ppor      ->setEnabled (enable);

    ui->chkParam09_No      ->setEnabled (enable);
    ui->lblTitleParam09_No ->setEnabled (enable);
    ui->spnParam09_No      ->setEnabled (enable);
    ui->lblTitle2Param09_No->setEnabled (enable);
    ui->cmbParam09_No      ->setEnabled (enable);

    ui->chkParam10_Time      ->setEnabled (enable);
    ui->lblTitleParam10_Time ->setEnabled (enable);
    ui->spnParam10_Time      ->setEnabled (enable);
    ui->lblTitle2Param10_Time->setEnabled (enable);
    ui->cmbParam10_Time      ->setEnabled (enable);

    ui->chkParam11_H      ->setEnabled (enable);
    ui->lblTitleParam11_H ->setEnabled (enable);
    ui->spnParam11_H      ->setEnabled (enable);
    ui->lblTitle2Param11_H->setEnabled (enable);
    ui->cmbParam11_H      ->setEnabled (enable);

    ui->chkParam12_D      ->setEnabled (enable);
    ui->lblTitleParam12_D ->setEnabled (enable);
    ui->spnParam12_D      ->setEnabled (enable);
    ui->lblTitle2Param12_D->setEnabled (enable);
    ui->cmbParam12_D      ->setEnabled (enable);

    ui->chkParam13_CV      ->setEnabled (enable);
    ui->lblTitleParam13_CV ->setEnabled (enable);
    ui->spnParam13_CV      ->setEnabled (enable);
    ui->lblTitle2Param13_CV->setEnabled (enable);
    ui->cmbParam13_CV      ->setEnabled (enable);

    ui->chkParam14_PV      ->setEnabled (enable);
    ui->lblTitleParam14_PV ->setEnabled (enable);
    ui->spnParam14_PV      ->setEnabled (enable);
    ui->lblTitle2Param14_PV->setEnabled (enable);
    ui->cmbParam14_PV      ->setEnabled (enable);
#endif /*__DELETED_FRAGMENT__*/

    OkEnableDisable ();
    EditButtonsEnableDisable ();
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void Dialog_Import_TriaxialCompression_CSV :: SlotCheckValues ()
{
    bool visible;

    visible = ui->chkParam01_dH->isChecked ();
    ui->lblTitleParam01_dH ->setVisible (visible);
    ui->spnParam01_dH      ->setVisible (visible);
    ui->lblTitle2Param01_dH->setVisible (visible);
    ui->cmbParam01_dH      ->setVisible (visible);

    visible = ui->chkParam02_e1->isChecked ();
    ui->lblTitleParam02_e1 ->setVisible (visible);
    ui->spnParam02_e1      ->setVisible (visible);
    ui->lblTitle2Param02_e1->setVisible (visible);
    ui->cmbParam02_e1      ->setVisible (visible);

    visible = ui->chkParam03_dV->isChecked ();
    ui->lblTitleParam03_dV ->setVisible (visible);
    ui->spnParam03_dV      ->setVisible (visible);
    ui->lblTitle2Param03_dV->setVisible (visible);
    ui->cmbParam03_dV      ->setVisible (visible);

    visible = ui->chkParam04_ev->isChecked ();
    ui->lblTitleParam04_ev ->setVisible (visible);
    ui->spnParam04_ev      ->setVisible (visible);
    ui->lblTitle2Param04_ev->setVisible (visible);
    ui->cmbParam04_ev      ->setVisible (visible);

    visible = ui->chkParam05_s1->isChecked ();
    ui->lblTitleParam05_s1 ->setVisible (visible);
    ui->spnParam05_s1      ->setVisible (visible);
    ui->lblTitle2Param05_s1->setVisible (visible);
    ui->cmbParam05_s1      ->setVisible (visible);

    visible = ui->chkParam06_s3->isChecked ();
    ui->lblTitleParam06_s3 ->setVisible (visible);
    ui->spnParam06_s3      ->setVisible (visible);
    ui->lblTitle2Param06_s3->setVisible (visible);
    ui->cmbParam06_s3      ->setVisible (visible);

    visible = ui->chkParam07_dev->isChecked ();
    ui->lblTitleParam07_dev ->setVisible (visible);
    ui->spnParam07_dev      ->setVisible (visible);
    ui->lblTitle2Param07_dev->setVisible (visible);
    ui->cmbParam07_dev      ->setVisible (visible);

    visible = ui->chkParam08_Ppor->isChecked ();
    ui->lblTitleParam08_Ppor ->setVisible (visible);
    ui->spnParam08_Ppor      ->setVisible (visible);
    ui->lblTitle2Param08_Ppor->setVisible (visible);
    ui->cmbParam08_Ppor      ->setVisible (visible);

    visible = ui->chkParam09_No->isChecked ();
    ui->lblTitleParam09_No ->setVisible (visible);
    ui->spnParam09_No      ->setVisible (visible);
    ui->lblTitle2Param09_No->setVisible (visible);
    ui->cmbParam09_No      ->setVisible (visible);

    visible = ui->chkParam10_Time->isChecked ();
    ui->lblTitleParam10_Time ->setVisible (visible);
    ui->spnParam10_Time      ->setVisible (visible);
    ui->lblTitle2Param10_Time->setVisible (visible);
    ui->cmbParam10_Time      ->setVisible (visible);

    visible = ui->chkParam11_H->isChecked ();
    ui->lblTitleParam11_H ->setVisible (visible);
    ui->spnParam11_H      ->setVisible (visible);
    ui->lblTitle2Param11_H->setVisible (visible);
    ui->cmbParam11_H      ->setVisible (visible);

    visible = ui->chkParam12_D->isChecked ();
    ui->lblTitleParam12_D ->setVisible (visible);
    ui->spnParam12_D      ->setVisible (visible);
    ui->lblTitle2Param12_D->setVisible (visible);
    ui->cmbParam12_D      ->setVisible (visible);

    visible = ui->chkParam13_CV->isChecked ();
    ui->lblTitleParam13_CV ->setVisible (visible);
    ui->spnParam13_CV      ->setVisible (visible);
    ui->lblTitle2Param13_CV->setVisible (visible);
    ui->cmbParam13_CV      ->setVisible (visible);

    visible = ui->chkParam14_PV->isChecked ();
    ui->lblTitleParam14_PV ->setVisible (visible);
    ui->spnParam14_PV      ->setVisible (visible);
    ui->lblTitle2Param14_PV->setVisible (visible);
    ui->cmbParam14_PV      ->setVisible (visible);

    visible = ui->rbnStartNo ->isChecked ();
    ui->spnStartNo ->setVisible (visible);
    visible = ui->rbnFinishNo->isChecked ();
    ui->spnFinishNo->setVisible (visible);

    visible = ui->chkUseFilter->isChecked ();
    ui->edtFilter        ->setVisible (visible);
    ui->lblTitleFilterCol->setVisible (visible);
    ui->spnFilterCol     ->setVisible (visible);
}
/*------------------------------------------------------------------*/
