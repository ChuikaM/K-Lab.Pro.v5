/** *****************************************************************
 ** @file    reportparamsdialog_v2.cpp
 ** @author  ProgressGeo
 ** @version 0.2
 ** @date    first commit: 02.11.2018
 ** @date    last update : 15.03.2021
 ** @brief   LigaProc: implementations for dialog to choice report
 **          parameters
 ** @details Данный диалог работы с параметрами отчёта является
 **          устаревшим.
 **          В будущем вместо него везде должен использоваться диалог
 **          из файлов reportparamsdialog_v3.h / cpp
 ** @todo D будущем нужно везде заменить использование диалога
 **          ReportParamsDialog_v2 на диалог ReportParamsDialog_v3
 ********************************************************************
 ** @attention
 **
 ** <h2><center>&copy; COPYRIGHT 2017-2021 ProgressGeo</center></h2>
 ** All rights reserved
 **
 *******************************************************************/

#include "reportparamsdialog_v2.h"
#include "ui_reportparamsdialog_v2.h"
#include <QFileDialog>
#include <QXmlStreamWriter>
#include <QXmlStreamReader>
#include <QXmlStreamAttribute>
#include <QMessageBox>
#include <QFile>


#include "report.h"
#include "reportparamsgruntparamnamedialog.h"
#include "dlg_reportparamsvalueformat.h"
#include "dlg_reportparamsfileformat.h"

#include "dlg_processprs3fce.h"
#include "dlg_processprs3e50.h"
#include "dlg_processprs3enu.h"
#include "dlg_processprs3cu.h"
#include "dlg_processcmprs.h"
#include "dlg_processhear.h"


/*------------------------------------------------------------------*/
ReportParamsDialog_v2 :: ReportParamsDialog_v2 (QWidget *parent) :
    QDialog(parent),
    ui(new Ui::ReportParamsDialog_v2)
{
    ui->setupUi(this);

    setWindowTitle ("Параметы отчёта");

//  QObject :: connect (ui->btnMakeReport          , SIGNAL(clicked()), this, SLOT(SlotMakeReport     ()));
    QObject :: connect (ui->buttonBox             , SIGNAL(clicked(QAbstractButton*)), this, SLOT(SlotOkPressed(QAbstractButton*)));
    QObject :: connect (ui->btnReportFileNameSelect, SIGNAL(clicked()), this, SLOT(SlotFileNameSelect ()));
    QObject :: connect (ui->btnLogoImagePathSelect, SIGNAL(clicked()), this, SLOT(SlotLogoImagePathSelect()));

    QObject :: connect (ui->btnGruntParamName01, SIGNAL(clicked()), this, SLOT(SlotParamName01Change()));
    QObject :: connect (ui->btnGruntParamName02, SIGNAL(clicked()), this, SLOT(SlotParamName02Change()));
    QObject :: connect (ui->btnGruntParamName03, SIGNAL(clicked()), this, SLOT(SlotParamName03Change()));
    QObject :: connect (ui->btnGruntParamName04, SIGNAL(clicked()), this, SLOT(SlotParamName04Change()));
    QObject :: connect (ui->btnGruntParamName05, SIGNAL(clicked()), this, SLOT(SlotParamName05Change()));
    QObject :: connect (ui->btnGruntParamName06, SIGNAL(clicked()), this, SLOT(SlotParamName06Change()));
    QObject :: connect (ui->btnGruntParamName07, SIGNAL(clicked()), this, SLOT(SlotParamName07Change()));
    QObject :: connect (ui->btnGruntParamName08, SIGNAL(clicked()), this, SLOT(SlotParamName08Change()));
    QObject :: connect (ui->btnGruntParamName09, SIGNAL(clicked()), this, SLOT(SlotParamName09Change()));
    QObject :: connect (ui->btnGruntParamName10, SIGNAL(clicked()), this, SLOT(SlotParamName10Change()));

    ui->btnGruntParamName01->setVisible (false);
    ui->btnGruntParamName02->setVisible (false);
    ui->btnGruntParamName03->setVisible (false);
    ui->btnGruntParamName04->setVisible (false);
    ui->btnGruntParamName05->setVisible (false);
    ui->btnGruntParamName06->setVisible (false);
    ui->btnGruntParamName07->setVisible (false);
    ui->btnGruntParamName08->setVisible (false);
    ui->btnGruntParamName09->setVisible (false);
    ui->btnGruntParamName10->setVisible (false);

    ui->spnGruntParamValue01->setVisible (false);
    ui->spnGruntParamValue02->setVisible (false);
    ui->spnGruntParamValue03->setVisible (false);
    ui->spnGruntParamValue04->setVisible (false);
    ui->spnGruntParamValue05->setVisible (false);
    ui->spnGruntParamValue06->setVisible (false);
    ui->spnGruntParamValue07->setVisible (false);
    ui->spnGruntParamValue08->setVisible (false);
    ui->spnGruntParamValue09->setVisible (false);
    ui->spnGruntParamValue10->setVisible (false);
/*
    ui->lblGruntParamValue01->setVisible (false);
    ui->lblGruntParamValue02->setVisible (false);
    ui->lblGruntParamValue03->setVisible (false);
    ui->lblGruntParamValue04->setVisible (false);
    ui->lblGruntParamValue05->setVisible (false);
    ui->lblGruntParamValue06->setVisible (false);
    ui->lblGruntParamValue07->setVisible (false);
    ui->lblGruntParamValue08->setVisible (false);
    ui->lblGruntParamValue09->setVisible (false);
    ui->lblGruntParamValue10->setVisible (false);
*/
    ui->edtSkvazhinaName   ->setVisible (false);
    ui->spnDeep            ->setVisible (false);
    ui->edtGruntName       ->setVisible (false);
    ui->edtGruntState      ->setVisible (false);
    ui->edtIGE             ->setVisible (false);
    ui->edtExperimentSchema->setVisible (false);
    ui->edtExperimentMode  ->setVisible (false);
    ui->spnObrazecDiameter ->setVisible (false);
    ui->spnObrazecHeight   ->setVisible (false);
//  ui->spnVolumePressMpa  ->setVisible (false);
    ui->spnVolumePressMpa_FiC->setVisible (false);
    ui->spnVolumePressMpa_E50->setVisible (false);
    ui->edtEquipmentName   ->setVisible (false);
/*
    ui->lblSkvazhinaName   ->setVisible (false);
    ui->lblDeep            ->setVisible (false);
    ui->lblGruntName       ->setVisible (false);
    ui->lblGruntState      ->setVisible (false);
    ui->lblIGE             ->setVisible (false);
    ui->lblExperimentSchema->setVisible (false);
    ui->lblExperimentMode  ->setVisible (false);
    ui->lblObrazecDiameter ->setVisible (false);
    ui->lblObrazecHeight   ->setVisible (false);
//  ui->lblVolumePressMpa  ->setVisible (false);
    ui->lblVolumePressMpa_FiC->setVisible (false);
    ui->lblVolumePressMpa_E50->setVisible (false);
    ui->lblEquipmentName   ->setVisible (false);
*/
    ui->edtLaborNo         ->setVisible (false);
//  ui->edtZakazchik       ->setVisible (false);
    ui->edtObjectName      ->setVisible (false);

//  ui->lblLaborNo         ->setVisible (false);
    ui->lblZakazchik       ->setVisible (false);
//  ui->lblObjectName      ->setVisible (false);

    ui->lblSigma3->setVisible (false);
//  ui->lytSigma3->setVisible (false);
    ui->lblSigma3_01->setVisible (false);
    ui->lblSigma3_02->setVisible (false);
    ui->lblVolumePressMpa_FiC->setVisible (false);
    ui->lblVolumePressMpa_E50->setVisible (false);
    ui->spnVolumePressMpa_FiC->setVisible (false);
    ui->spnVolumePressMpa_E50->setVisible (false);

#ifdef __DELETED_FRAGMENT__
    // Ro_s
    TDataManager :: ReportParamsCommon.GruntParam[0].Name     = "<p><b>&rho;</b><sub>S</sub>, г/см<sup>3</sup></p>";
//  TDataManager :: ReportParamsCommon.GruntParam[0].Value    = 0.0;
    TDataManager :: ReportParamsCommon.GruntParam[0].ValueUse = true;
    // Ro
    TDataManager :: ReportParamsCommon.GruntParam[1].Name     = "<b>&rho;</b><FONT size=\"+1\"></FONT>, г/см<sup>3</sup>";
//  TDataManager :: ReportParamsCommon.GruntParam[1].Value    = 0.0;
    TDataManager :: ReportParamsCommon.GruntParam[1].ValueUse = true;
    // Ro_d
    TDataManager :: ReportParamsCommon.GruntParam[2].Name     = "<p><b>&rho;</b><sub>d</sub>, г/см<sup>3</sup></p>";
//  TDataManager :: ReportParamsCommon.GruntParam[2].Value    = 0.0;
    TDataManager :: ReportParamsCommon.GruntParam[2].ValueUse = true;
    // n
    TDataManager :: ReportParamsCommon.GruntParam[3].Name     = "<FONT size=\"+1\"><b><pre> n,%</pre></b></FONT>";
//  TDataManager :: ReportParamsCommon.GruntParam[3].Value    = 0.0;
    TDataManager :: ReportParamsCommon.GruntParam[3].ValueUse = true;
    // e
    TDataManager :: ReportParamsCommon.GruntParam[4].Name     = "<FONT size=\"+1\"><b><pre> e</pre></b></FONT>";
//  TDataManager :: ReportParamsCommon.GruntParam[4].Value    = 0.0;
    TDataManager :: ReportParamsCommon.GruntParam[4].ValueUse = true;
    // W
    TDataManager :: ReportParamsCommon.GruntParam[5].Name     = "<FONT size=\"+1\"><b><pre> W, %</pre></b></FONT>";
//  TDataManager :: ReportParamsCommon.GruntParam[5].Value    = 0.0;
    TDataManager :: ReportParamsCommon.GruntParam[5].ValueUse = true;
    // S_r
    TDataManager :: ReportParamsCommon.GruntParam[6].Name     = "<b>S<sub> r</sub></b>, д.е.";
//  TDataManager :: ReportParamsCommon.GruntParam[6].Value    = 0.0;
    TDataManager :: ReportParamsCommon.GruntParam[6].ValueUse = true;
    // I_r
    TDataManager :: ReportParamsCommon.GruntParam[7].Name     = "<b>I<sub> r</sub>, % </b>";
//  TDataManager :: ReportParamsCommon.GruntParam[7].Value    = 0.0;
    TDataManager :: ReportParamsCommon.GruntParam[7].ValueUse = true;
    // I_L
    TDataManager :: ReportParamsCommon.GruntParam[8].Name     = "<b>I<sub> L</sub></b>";
//  TDataManager :: ReportParamsCommon.GruntParam[8].Value    = 0.0;
    TDataManager :: ReportParamsCommon.GruntParam[8].ValueUse = true;
    // I_om
    TDataManager :: ReportParamsCommon.GruntParam[9].Name     = "<b>I<sub> om</sub></b>, %";
//  TDataManager :: ReportParamsCommon.GruntParam[9].Value    = 0.0;
    TDataManager :: ReportParamsCommon.GruntParam[9].ValueUse = true;
#endif /*__DELETED_FRAGMENT__*/
/*
    SetDataCommon (TDataManager :: ReportParamsCommon);
    SetData_Prs3  (TDataManager :: ReportParamsPrs3  );
    SetData_Cmprs (TDataManager :: ReportParamsCmprs );
    SetData_Shear (TDataManager :: ReportParamsShear );
*/
    ShowDataCommon ();

    // в новом варианте название имени файла отчёта формируется автоматически, а не выбирается пользователем
    ui->edtReportFileName      ->setEnabled (false);
    ui->btnReportFileNameSelect->setVisible (false);
    ReportFileExtension = "pdf"; //GetExtensionFromFileFormat ();
    ReportFileName = MakeNewReportFileName ();
    ui->edtReportFileName->setText (ReportFullFileName ());

    // По умолчанию отчёт имеет тип CMPRS
    ReportType = reptypeCMPRS;

    QMetaObject :: invokeMethod (this, "SlotAdjustSize"    , Qt::QueuedConnection);
}

/*------------------------------------------------------------------*/
ReportParamsDialog_v2 :: ~ReportParamsDialog_v2 ()
{
    delete ui;
}

/*------------------------------------------------------------------*/
bool ReportParamsDialog_v2 :: MakeReport ()
{
/*
    GetData       (TDataManager :: ReportParamsCommon);
    GetData_Prs3  (TDataManager :: ReportParamsPrs3  );
    GetData_Cmprs (TDataManager :: ReportParamsCmprs );
    GetData_Shear (TDataManager :: ReportParamsShear );
*/
    StoreUsersChoice_ParamsCommon ();

    ReportFileName = "";

    QString filename;
    filename = ui->edtReportFileName->text ();

    if ((filename == "") || (filename.isEmpty ())) {TDataManager::ShowWrn ("Не выбрано имя для файла с отчётом (формат pdf)"); return false;}

    bool tmp_result;
/*
//  tmp_result = ReportToFile (TDataManager::ReportParams, filename, TDataManager::ReportParams.MakePageFiC, TDataManager::ReportParams.MakePageE50);
    tmp_result = ReportToFile_Cmprs (Params, filename, TDataManager::ReportParamsCmprs);
*/
    TReportToFile report;
    report.SetFileName (filename);
/*
    report.SetReportParamsCommon (&(TDataManager::ReportParamsCommon));
    report.SetReportParamsPrs3   (&(TDataManager::ReportParamsPrs3  ));
    report.SetReportParamsCmprs  (&(TDataManager::ReportParamsCmprs ));
    report.SetReportParamsShear  (&(TDataManager::ReportParamsShear ));
*/
    report.SetReportParamsCommon (&(ParamsCommon));
    report.SetReportParamsPrs3   (&(ParamsPrs3  ));
    report.SetReportParamsCmprs  (&(ParamsCmprs ));
    report.SetReportParamsShear  (&(ParamsShear ));
    report.SetParentWidget (this);

    switch (ReportType)
    {
//    case reptypePRS3:
//      tmp_result = report.Prs3_FCE ();
//      break;
      case reptypePRS3_FCE:
        tmp_result = report.Prs3_FCE ();
        break;
      case reptypePRS3_FC:
        tmp_result = report.Prs3_FC  ();
        break;
      case reptypePRS3_E:
        tmp_result = report.Prs3_E   ();
        break;
      case reptypeCMPRS:
        tmp_result = report.Cmprs ();
        break;
      case reptypeSHEAR:
        tmp_result = report.Shear ();
        break;
      default:
        tmp_result = report.Cmprs ();
        break;
    }

    if (tmp_result)
    {
        ReportFileName = filename;
        QDesktopServices :: openUrl (QUrl(QString("file:///") + ReportFileName, QUrl::TolerantMode));
    }

    return tmp_result;
}

/*------------------------------------------------------------------*/
void ReportParamsDialog_v2 :: SlotFileNameSelect ()
{
    QString filename = QFileDialog::getSaveFileName
                       (
                           this,
                           QString::fromUtf8 ("Выбрать файл для сохранения отчёта"),
//                         ParamsCommon.DefaultReportDir,
                           "",
                           "Pdf (*.pdf);;All files (*.*)"
                       );
    ui->edtReportFileName->setText (filename);

    // полный путь файла, приведённый к единому виду Qt (разделители вида "/")
    QString full_file_path = QDir::fromNativeSeparators (filename);
    // выделение имени файла из полного пути
    QString only_file_name = full_file_path.section ('/', -1);
    // путь без имени файла
    QString dir_path = full_file_path;
    dir_path.remove (only_file_name);
//  ParamsCommon.DefaultReportDir = dir_path;

}
/*------------------------------------------------------------------*/



void ReportParamsDialog_v2 :: ShowDataCommon (/*TReportParamsCommon &argParams*/)
{
//  Params = argParams;

    ui->edtLogoImagePath   ->setText (ParamsCommon.LogoImagePath);
    ui->edtProtocolNo      ->setText (ParamsCommon.ProtocolNo   );
    ui->edtLaborNo         ->setText (ParamsCommon.LaborNo      );
    ui->edtZakazchik       ->setText (ParamsCommon.Zakazchik    );
    ui->edtObjectName      ->setText (ParamsCommon.ObjectName   );

    ui->lblLaborNo         ->setText (ParamsCommon.LaborNo      );
    ui->lblZakazchik       ->setText (ParamsCommon.Zakazchik    );
    ui->lblObjectName      ->setText (ParamsCommon.ObjectName   );

    ui->edtSkvazhinaName   ->setText  (ParamsCommon.SkvazhinaName);
    ui->spnDeep            ->setValue (ParamsCommon.Deep        );
    ui->edtGruntName       ->setText  (ParamsCommon.GruntName    );
    ui->edtGruntState      ->setText  (ParamsCommon.GruntState   );
    ui->edtIGE             ->setText  (ParamsCommon.IGE          );
//  ui->edtExperimentSchema->setText  (ParamsCommon.ExperimentSchema);
    ui->edtExperimentSchema->setText  ("?????");
    ui->edtExperimentMode  ->setText  (ParamsCommon.ExperimentMode  );
//  ui->spnObrazecDiameter ->setValue (ParamsCommon.ObrazecDiameter );
//  ui->spnObrazecHeight   ->setValue (ParamsCommon.ObrazecHeight   );
//  ui->spnVolumePressMpa  ->setValue (ParamsCommon.ConsPressMpa);
//  ui->spnVolumePressMpa_FiC  ->setValue (ParamsCommon.ConsPressMpa_FiC);
//  ui->spnVolumePressMpa_E50  ->setValue (ParamsCommon.ConsPressMpa_E50);
//  ui->edtEquipmentName   ->setText (ParamsCommon.EquipmentName);

    ui->lblSkvazhinaName   ->setText (ParamsCommon.SkvazhinaName);
    ui->lblDeep            ->setText (QString::number (ParamsCommon.Deep));
    ui->lblGruntName       ->setText (ParamsCommon.GruntName    );
    ui->lblGruntState      ->setText (ParamsCommon.GruntState   );
    ui->lblIGE             ->setText (ParamsCommon.IGE          );
//  ui->lblExperimentSchema->setText (ParamsCommon.ExperimentSchema);
    ui->lblExperimentSchema->setText ("?????");
    ui->lblExperimentMode  ->setText (ParamsCommon.ExperimentMode  );
//  ui->lblObrazecDiameter ->setText (QString::number (ParamsCommon.ObrazecDiameter));
//  ui->lblObrazecHeight   ->setText (QString::number (ParamsCommon.ObrazecHeight  ));
//  ui->lblVolumePressMpa  ->setText (QString::number (ParamsCommon.ConsPressMpa));
//  ui->lblVolumePressMpa_FiC  ->setText (QString::number (ParamsCommon.ConsPressMpa_FiC));
//  ui->lblVolumePressMpa_E50  ->setText (QString::number (ParamsCommon.ConsPressMpa_E50));
//  ui->lblEquipmentName   ->setText (ParamsCommon.EquipmentName);

    ui->lblGruntParamName01->setText (ParamsCommon.GruntParam[0].Name );    ui->lblGruntParamName01->setText (ParamsCommon.GruntParam[0].Name );
    ui->lblGruntParamName02->setText (ParamsCommon.GruntParam[1].Name );
    ui->lblGruntParamName03->setText (ParamsCommon.GruntParam[2].Name );
    ui->lblGruntParamName04->setText (ParamsCommon.GruntParam[3].Name );
    ui->lblGruntParamName05->setText (ParamsCommon.GruntParam[4].Name );
    ui->lblGruntParamName06->setText (ParamsCommon.GruntParam[5].Name );
    ui->lblGruntParamName07->setText (ParamsCommon.GruntParam[6].Name );
    ui->lblGruntParamName08->setText (ParamsCommon.GruntParam[7].Name );
    ui->lblGruntParamName09->setText (ParamsCommon.GruntParam[8].Name );
    ui->lblGruntParamName10->setText (ParamsCommon.GruntParam[9].Name );

    ui->spnGruntParamValue01->setValue (ParamsCommon.GruntParam[0].Value.toDouble());
    ui->spnGruntParamValue02->setValue (ParamsCommon.GruntParam[1].Value.toDouble());
    ui->spnGruntParamValue03->setValue (ParamsCommon.GruntParam[2].Value.toDouble());
    ui->spnGruntParamValue04->setValue (ParamsCommon.GruntParam[3].Value.toDouble());
    ui->spnGruntParamValue05->setValue (ParamsCommon.GruntParam[4].Value.toDouble());
    ui->spnGruntParamValue06->setValue (ParamsCommon.GruntParam[5].Value.toDouble());
    ui->spnGruntParamValue07->setValue (ParamsCommon.GruntParam[6].Value.toDouble());
    ui->spnGruntParamValue08->setValue (ParamsCommon.GruntParam[7].Value.toDouble());
    ui->spnGruntParamValue09->setValue (ParamsCommon.GruntParam[8].Value.toDouble());
    ui->spnGruntParamValue10->setValue (ParamsCommon.GruntParam[9].Value.toDouble());

    ui->lblGruntParamValue01->setText (QString::number (ParamsCommon.GruntParam[0].Value.toDouble()));
    ui->lblGruntParamValue02->setText (QString::number (ParamsCommon.GruntParam[1].Value.toDouble()));
    ui->lblGruntParamValue03->setText (QString::number (ParamsCommon.GruntParam[2].Value.toDouble()));
    ui->lblGruntParamValue04->setText (QString::number (ParamsCommon.GruntParam[3].Value.toDouble()));
    ui->lblGruntParamValue05->setText (QString::number (ParamsCommon.GruntParam[4].Value.toDouble()));
    ui->lblGruntParamValue06->setText (QString::number (ParamsCommon.GruntParam[5].Value.toDouble()));
    ui->lblGruntParamValue07->setText (QString::number (ParamsCommon.GruntParam[6].Value.toDouble()));
    ui->lblGruntParamValue08->setText (QString::number (ParamsCommon.GruntParam[7].Value.toDouble()));
    ui->lblGruntParamValue09->setText (QString::number (ParamsCommon.GruntParam[8].Value.toDouble()));
    ui->lblGruntParamValue10->setText (QString::number (ParamsCommon.GruntParam[9].Value.toDouble()));

    ui->chkGruntParamValue01->setChecked (ParamsCommon.GruntParam[0].ValueUse);
    ui->chkGruntParamValue02->setChecked (ParamsCommon.GruntParam[1].ValueUse);
    ui->chkGruntParamValue03->setChecked (ParamsCommon.GruntParam[2].ValueUse);
    ui->chkGruntParamValue04->setChecked (ParamsCommon.GruntParam[3].ValueUse);
    ui->chkGruntParamValue05->setChecked (ParamsCommon.GruntParam[4].ValueUse);
    ui->chkGruntParamValue06->setChecked (ParamsCommon.GruntParam[5].ValueUse);
    ui->chkGruntParamValue07->setChecked (ParamsCommon.GruntParam[6].ValueUse);
    ui->chkGruntParamValue08->setChecked (ParamsCommon.GruntParam[7].ValueUse);
    ui->chkGruntParamValue09->setChecked (ParamsCommon.GruntParam[8].ValueUse);
    ui->chkGruntParamValue10->setChecked (ParamsCommon.GruntParam[9].ValueUse);

    ui->chkPodpisEnabled01->setChecked (ParamsCommon.Podpis[0].Enabled);
    ui->chkPodpisEnabled02->setChecked (ParamsCommon.Podpis[1].Enabled);
    ui->chkPodpisEnabled03->setChecked (ParamsCommon.Podpis[2].Enabled);
    ui->chkPodpisEnabled04->setChecked (ParamsCommon.Podpis[3].Enabled);

    ui->edtPodpisLeftPart01->setText (ParamsCommon.Podpis[0].LeftPart);
    ui->edtPodpisLeftPart02->setText (ParamsCommon.Podpis[1].LeftPart);
    ui->edtPodpisLeftPart03->setText (ParamsCommon.Podpis[2].LeftPart);
    ui->edtPodpisLeftPart04->setText (ParamsCommon.Podpis[3].LeftPart);

    ui->edtPodpisRightPart01->setText (ParamsCommon.Podpis[0].RightPart);
    ui->edtPodpisRightPart02->setText (ParamsCommon.Podpis[1].RightPart);
    ui->edtPodpisRightPart03->setText (ParamsCommon.Podpis[2].RightPart);
    ui->edtPodpisRightPart04->setText (ParamsCommon.Podpis[3].RightPart);
}
/*
void ReportParamsDialog_v2 :: GetData (TReportParamsCommon &argParams)
{
    argParams = Params;
}
void ReportParamsDialog_v2 :: SetData_Prs3 (TReportParamsPrs3 &argParams)
{
    ParamsPrs3 = argParams;
}
void ReportParamsDialog_v2 :: GetData_Prs3 (TReportParamsPrs3 &argParams)
{
    argParams = ParamsPrs3;
}

void ReportParamsDialog_v2 :: SetData_Cmprs (TReportParamsCmprs &argParams)
{
    ParamsCmprs = argParams;
}
void ReportParamsDialog_v2 :: GetData_Cmprs (TReportParamsCmprs &argParams)
{
    argParams = ParamsCmprs;
}

void ReportParamsDialog_v2 :: SetData_Shear (TReportParamsShear &argParams)
{
    ParamsShear = argParams;
}
void ReportParamsDialog_v2 :: GetData_Shear (TReportParamsShear &argParams)
{
    argParams = ParamsShear;
}
*/
void ReportParamsDialog_v2 :: SlotOkPressed (QAbstractButton *argBut)
{
    if (ui->buttonBox->standardButton(argBut) == QDialogButtonBox::Ok)
    {
        StoreUsersChoice_ParamsCommon ();
        if (MakeReport ()) accept ();
    }
    else
    {
        reject ();
    }
}

void ReportParamsDialog_v2 :: StoreUsersChoice_ParamsCommon ()
{
    ParamsCommon.LogoImagePath    = ui->edtLogoImagePath   ->text  ();
    ParamsCommon.ProtocolNo       = ui->edtProtocolNo      ->text  ();
    ParamsCommon.LaborNo          = ui->edtLaborNo         ->text  ();
    ParamsCommon.Zakazchik        = ui->edtZakazchik       ->text  ();
    ParamsCommon.ObjectName       = ui->edtObjectName      ->text  ();

    ParamsCommon.SkvazhinaName    = ui->edtSkvazhinaName   ->text  ();
    ParamsCommon.Deep             = ui->spnDeep            ->value ();
    ParamsCommon.GruntName        = ui->edtGruntName       ->text  ();
    ParamsCommon.GruntState       = ui->edtGruntState      ->text  ();
    ParamsCommon.IGE              = ui->edtIGE             ->text  ();
//  ParamsCommon.ExperimentSchema = ui->edtExperimentSchema->text  ();
    ParamsCommon.ExperimentMode   = ui->edtExperimentMode  ->text  ();
//  ParamsCommon.ObrazecDiameter  = ui->spnObrazecDiameter ->value ();
//  ParamsCommon.ObrazecHeight    = ui->spnObrazecHeight   ->value ();
//  ParamsCommon.ConsPressMpa     = ui->spnVolumePressMpa  ->value ();
//  ParamsCommon.ConsPressMpa_FiC = ui->spnVolumePressMpa_FiC ->value ();
//  ParamsCommon.ConsPressMpa_E50 = ui->spnVolumePressMpa_E50 ->value ();
//  ParamsCommon.EquipmentName    = ui->edtEquipmentName   ->text  ();

    ParamsCommon.GruntParam[0].Name  = ui->lblGruntParamName01->text ();
    ParamsCommon.GruntParam[1].Name  = ui->lblGruntParamName02->text ();
    ParamsCommon.GruntParam[2].Name  = ui->lblGruntParamName03->text ();
    ParamsCommon.GruntParam[3].Name  = ui->lblGruntParamName04->text ();
    ParamsCommon.GruntParam[4].Name  = ui->lblGruntParamName05->text ();
    ParamsCommon.GruntParam[5].Name  = ui->lblGruntParamName06->text ();
    ParamsCommon.GruntParam[6].Name  = ui->lblGruntParamName07->text ();
    ParamsCommon.GruntParam[7].Name  = ui->lblGruntParamName08->text ();
    ParamsCommon.GruntParam[8].Name  = ui->lblGruntParamName09->text ();
    ParamsCommon.GruntParam[9].Name  = ui->lblGruntParamName10->text ();

    ParamsCommon.GruntParam[0].Value = QString :: number (ui->spnGruntParamValue01->value ());
    ParamsCommon.GruntParam[1].Value = QString :: number (ui->spnGruntParamValue02->value ());
    ParamsCommon.GruntParam[2].Value = QString :: number (ui->spnGruntParamValue03->value ());
    ParamsCommon.GruntParam[3].Value = QString :: number (ui->spnGruntParamValue04->value ());
    ParamsCommon.GruntParam[4].Value = QString :: number (ui->spnGruntParamValue05->value ());
    ParamsCommon.GruntParam[5].Value = QString :: number (ui->spnGruntParamValue06->value ());
    ParamsCommon.GruntParam[6].Value = QString :: number (ui->spnGruntParamValue07->value ());
    ParamsCommon.GruntParam[7].Value = QString :: number (ui->spnGruntParamValue08->value ());
    ParamsCommon.GruntParam[8].Value = QString :: number (ui->spnGruntParamValue09->value ());
    ParamsCommon.GruntParam[9].Value = QString :: number (ui->spnGruntParamValue10->value ());

    ParamsCommon.GruntParam[0].ValueUse = ui->chkGruntParamValue01->isChecked ();
    ParamsCommon.GruntParam[1].ValueUse = ui->chkGruntParamValue02->isChecked ();
    ParamsCommon.GruntParam[2].ValueUse = ui->chkGruntParamValue03->isChecked ();
    ParamsCommon.GruntParam[3].ValueUse = ui->chkGruntParamValue04->isChecked ();
    ParamsCommon.GruntParam[4].ValueUse = ui->chkGruntParamValue05->isChecked ();
    ParamsCommon.GruntParam[5].ValueUse = ui->chkGruntParamValue06->isChecked ();
    ParamsCommon.GruntParam[6].ValueUse = ui->chkGruntParamValue07->isChecked ();
    ParamsCommon.GruntParam[7].ValueUse = ui->chkGruntParamValue08->isChecked ();
    ParamsCommon.GruntParam[8].ValueUse = ui->chkGruntParamValue09->isChecked ();
    ParamsCommon.GruntParam[9].ValueUse = ui->chkGruntParamValue10->isChecked ();

    ParamsCommon.Podpis[0].Enabled = ui->chkPodpisEnabled01->isChecked ();
    ParamsCommon.Podpis[1].Enabled = ui->chkPodpisEnabled02->isChecked ();
    ParamsCommon.Podpis[2].Enabled = ui->chkPodpisEnabled03->isChecked ();
    ParamsCommon.Podpis[3].Enabled = ui->chkPodpisEnabled04->isChecked ();

    ParamsCommon.Podpis[0].LeftPart = ui->edtPodpisLeftPart01->text ();
    ParamsCommon.Podpis[1].LeftPart = ui->edtPodpisLeftPart02->text ();
    ParamsCommon.Podpis[2].LeftPart = ui->edtPodpisLeftPart03->text ();
    ParamsCommon.Podpis[3].LeftPart = ui->edtPodpisLeftPart04->text ();

    ParamsCommon.Podpis[0].RightPart = ui->edtPodpisRightPart01->text ();
    ParamsCommon.Podpis[1].RightPart = ui->edtPodpisRightPart02->text ();
    ParamsCommon.Podpis[2].RightPart = ui->edtPodpisRightPart03->text ();
    ParamsCommon.Podpis[3].RightPart = ui->edtPodpisRightPart04->text ();
}

void ReportParamsDialog_v2 :: SlotLogoImagePathSelect ()
{
    // каталог по умолчанию для поиска открываемого файла
    QString default_path_to_find_file = QDir::currentPath();
    QSettings settings(QDir(qApp->applicationDirPath()).filePath("options.ini"));
    if (settings.contains ("LogoImageFilePath"))
    {
        default_path_to_find_file = settings.value("LogoImageFilePath").toString();
    }

    QString fileName = QFileDialog :: getOpenFileName
                       (
                           this,
                           QString::fromUtf8 ("Выбрать файл с логотипом"),
//                         QDir::currentPath (),
                           default_path_to_find_file,
                           "Images (*.jpg *.png *.gif *.bmp);;All files (*.*)"
                       );
    ui->edtLogoImagePath->setText (fileName);

    // запоминаем каталог, в котором был открыт файл, как каталог по умолчанию для следующего открытия файла
    if (!fileName.isEmpty ())
    {
        QFileInfo file_info (fileName);
        default_path_to_find_file = file_info.absolutePath ();
        settings.setValue ("LogoImageFilePath", default_path_to_find_file);
    }
}



/*------------------------------------------------------------------*/
/*         Считывание настроек отчёта из файла формата XML          */
/*------------------------------------------------------------------*/
void ReportParamsDialog_v2::on_btnOpen_clicked()
{
    // Выбор имени для файла из которого будут считываться параметры отчёта

    // каталог по умолчанию для поиска открываемого файла
    QString default_path_to_find_file = QDir::currentPath();
    QSettings settings(QDir(qApp->applicationDirPath()).filePath("options.ini"));
    if (settings.contains ("ReportParamsFilePath"))
    {
        default_path_to_find_file = settings.value("ReportParamsFilePath").toString();
    }

    QString filename = QFileDialog::getOpenFileName
                       (
                           this,
                           QString::fromUtf8 ("Выбрать файл для считывания параметров отчёта"),
//                         QDir::currentPath (),
                           default_path_to_find_file,
                           "XML (*.xml);;All files (*.*)"
                       );
    if ((filename == "") || (filename == 0) || (filename == QString())) return;

    // запоминаем каталог, в котором был открыт файл, как каталог по умолчанию для следующего открытия файла
    if (!filename.isEmpty ())
    {
        QFileInfo file_info (filename);
        default_path_to_find_file = file_info.absolutePath ();
        settings.setValue ("ReportParamsFilePath", default_path_to_find_file);
    }

//  SaveData ();

    QFile file (filename);
    bool  tmp_result;

    /* открытие читаемого XML-файла */
    tmp_result = file.open (QFile::ReadOnly | QFile::Text);

    if (!tmp_result)
    {
        QMessageBox::warning (this,
                              "Ошибка файла",
                              "Не удалось открыть файл",
                              QMessageBox::Ok);
        return;
    }

    /* Создаётся объект, с помощью которого осуществляется чтение из файла */
    QXmlStreamReader xmlReader;
    xmlReader.setDevice (&file);
    xmlReader.readNext ();   // Переход к первому элементу в файле

    /* Цикл до тех пор, пока не будет достигнут конец документа */
    while (!xmlReader.atEnd ())
    {
        /* Проверка, является ли данный элемент началом тега */
        if (xmlReader.isStartElement ())
        {
            bool already_found = true;

            // Считывается тег первого элемента
            if (xmlReader.name () == "ReportParams")
            {
            }

            // Считывается тег с именем файла, содержащего логотип
            else if (xmlReader.name () == "LogoImagePath")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "value") {ui->edtLogoImagePath->setText (attr.value().toString ());}
                }
            }

            // Считываеются теги с форматами вывода величин данных PRS3
            else if (xmlReader.name () == "ValueFormat_PRS3_Fi")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "unit_name") {ParamsPrs3.Format_Fi.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {ParamsPrs3.Format_Fi.Precision = attr.value().toString ().toInt ();}
                }
            }
            else if (xmlReader.name () == "ValueFormat_PRS3_C")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "unit_name") {ParamsPrs3.Format_C.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {ParamsPrs3.Format_C.Precision = attr.value().toString ().toInt ();}
                }
            }
            else if (xmlReader.name () == "ValueFormat_PRS3_E50")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "unit_name") {ParamsPrs3.Format_E50.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {ParamsPrs3.Format_E50.Precision = attr.value().toString ().toInt ();}
                }
            }
            else if (xmlReader.name () == "ValueFormat_PRS3_Cu")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "unit_name") {ParamsPrs3.Format_Cu.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {ParamsPrs3.Format_Cu.Precision = attr.value().toString ().toInt ();}
                }
            }
            else if (xmlReader.name () == "ValueFormat_PRS3_PUASSON")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "unit_name") {ParamsPrs3.Format_PUASSON.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {ParamsPrs3.Format_PUASSON.Precision = attr.value().toString ().toInt ();}
                }
            }
            else if (xmlReader.name () == "ValueFormat_PRS3_ConsPressMpa_FiC")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "unit_name") {ParamsPrs3.Format_ConsPressMpa_FiC.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {ParamsPrs3.Format_ConsPressMpa_FiC.Precision = attr.value().toString ().toInt ();}
                }
            }
            else if (xmlReader.name () == "ValueFormat_PRS3_ConsPressMpa_E50")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "unit_name") {ParamsPrs3.Format_ConsPressMpa_E50.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {ParamsPrs3.Format_ConsPressMpa_E50.Precision = attr.value().toString ().toInt ();}
                }
            }
            else if (xmlReader.name () == "ValueFormat_PRS3_ExperimentData_Pressure")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "unit_name") {ParamsPrs3.Format_ExperimentData_Pressure.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {ParamsPrs3.Format_ExperimentData_Pressure.Precision = attr.value().toString ().toInt ();}
                }
            }
            else if (xmlReader.name () == "ValueFormat_PRS3_DILATAN")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "unit_name") {ParamsPrs3.Format_DILATAN.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {ParamsPrs3.Format_DILATAN.Precision = attr.value().toString ().toInt ();}
                }
            }

            // Считываеются теги с форматами вывода величин данных CMPRS
            else if (xmlReader.name () == "ValueFormat_CMPRS_P")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "unit_name") {ParamsCmprs.Format_P.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {ParamsCmprs.Format_P.Precision = attr.value().toString ().toInt ();}
                }
            }
            else if (xmlReader.name () == "ValueFormat_CMPRS_Epsylon")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "unit_name") {ParamsCmprs.Format_Epsylon.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {ParamsCmprs.Format_Epsylon.Precision = attr.value().toString ().toInt ();}
                }
            }
            else if (xmlReader.name () == "ValueFormat_CMPRS_Eoed")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "unit_name") {ParamsCmprs.Format_Eoed.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {ParamsCmprs.Format_Eoed.Precision = attr.value().toString ().toInt ();}
                }
            }
            else if (xmlReader.name () == "ValueFormat_CMPRS_m")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "unit_name") {ParamsCmprs.Format_m.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {ParamsCmprs.Format_m.Precision = attr.value().toString ().toInt ();}
                }
            }

            // Считываеются теги с форматами вывода величин данных SHEAR
            else if (xmlReader.name () == "ValueFormat_SHEAR_Fi")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "unit_name") {ParamsShear.Format_Fi.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {ParamsShear.Format_Fi.Precision = attr.value().toString ().toInt ();}
                }
            }
            else if (xmlReader.name () == "ValueFormat_SHEAR_C")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "unit_name") {ParamsShear.Format_C.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {ParamsShear.Format_C.Precision = attr.value().toString ().toInt ();}
                }
            }
            else if (xmlReader.name () == "ValueFormat_SHEAR_ExperimentData_Pressure")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "unit_name") {ParamsShear.Format_ExperimentData_Pressure.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {ParamsShear.Format_ExperimentData_Pressure.Precision = attr.value().toString ().toInt ();}
                }
            }

            // Считываеются теги с описаниями формата результирующего файла отчёта
            else if (xmlReader.name () == "FileFormat_PRS3")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "name"                 ) {ParamsPrs3.FileFormat_Name                = attr.value().toString ();}
                    if (attr.name().toString() == "msword_template_file" ) {ParamsPrs3.FileFormat_MSWordTemplateFile  = attr.value().toString ();}
                    if (attr.name().toString() == "msexcel_template_file") {ParamsPrs3.FileFormat_MSExcelTemplateFile = attr.value().toString ();}
                }
            }
            else if (xmlReader.name () == "FileFormat_CMPRS")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "name"                 ) {ParamsCmprs.FileFormat_Name                = attr.value().toString ();}
                    if (attr.name().toString() == "msword_template_file" ) {ParamsCmprs.FileFormat_MSWordTemplateFile  = attr.value().toString ();}
                    if (attr.name().toString() == "msexcel_template_file") {ParamsCmprs.FileFormat_MSExcelTemplateFile = attr.value().toString ();}
                }
            }
            else if (xmlReader.name () == "FileFormat_SHEAR")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "name"                 ) {ParamsShear.FileFormat_Name                = attr.value().toString ();}
                    if (attr.name().toString() == "msword_template_file" ) {ParamsShear.FileFormat_MSWordTemplateFile  = attr.value().toString ();}
                    if (attr.name().toString() == "msexcel_template_file") {ParamsShear.FileFormat_MSExcelTemplateFile = attr.value().toString ();}
                }
            }


#ifdef __DELETED_FRAGMENT__
            // Считывается тег с номером протокола
            else if (xmlReader.name () == "ProtocolNo")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "value") {ui->edtProtocolNo->setText (attr.value().toString ());}
                }
            }
            // Считывается тег с лабораторным номером
            else if (xmlReader.name () == "LaborNo")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "value") {ui->edtLaborNo->setText (attr.value().toString ());}
                }
            }
            // Считывается тег с наименованием заказчика
            else if (xmlReader.name () == "Zakazchik")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "value") {ui->edtZakazchik->setText (attr.value().toString ());}
                }
            }
            // Считывается тег с названием объекта
            else if (xmlReader.name () == "ObjectName")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "value") {ui->edtObjectName->setText (attr.value().toString ());}
                }
            }
            // Считывается тег с названием скважины
            else if (xmlReader.name () == "SkvazhinaName")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "value") {ui->edtSkvazhinaName->setText (attr.value().toString ());}
                }
            }
            // Считывается тег с названием типа грунта
            else if (xmlReader.name () == "GruntName")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "value") {ui->edtGruntName->setText (attr.value().toString ());}
                }
            }
            // Считывается тег с описанием состояния грунта
            else if (xmlReader.name () == "GruntState")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "value") {ui->edtGruntState->setText (attr.value().toString ());}
                }
            }
            // Считывается тег с названием оборудования
            else if (xmlReader.name () == "EquipmentName")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "value") {ui->edtEquipmentName->setText (attr.value().toString ());}
                }
            }
            // Считывается тег со значением давления консолидации
            else if (xmlReader.name () == "ConsPressMpa")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "value") {ui->spnVolumePressMpa->setValue (attr.value().toString ().toDouble());}
                }
            }
            // Считывается тег со значением глубины взятия пробы
            else if (xmlReader.name () == "Deep")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "value") {ui->spnDeep->setValue (attr.value().toString ().toDouble());}
                }
            }
#endif /*__DELETED_FRAGMENT__*/
            else
            {
                already_found = false;
            }


#ifdef __DELETED_FRAGMENT__
            if (!already_found)
            {
                // Считываются теги числовых параметров грунта (всего 10 параметров в отчёте)
                for (int i=0; i<10; i++)
                {
                    if (xmlReader.name () == (QString ("GruntParam") + QString::number(i)))
                    {
                        already_found = true;

                        // считываются все атрибуты и перебираются для выделения тех, которые нужны
                        foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                        {
                            // получение значений, когда найдены нужные атрибуты
                            if (attr.name().toString() == "name")
                            {
                                switch (i)
                                {
                                    case 0: ui->lblGruntParamName01->setText (attr.value().toString ()); break;
                                    case 1: ui->lblGruntParamName02->setText (attr.value().toString ()); break;
                                    case 2: ui->lblGruntParamName03->setText (attr.value().toString ()); break;
                                    case 3: ui->lblGruntParamName04->setText (attr.value().toString ()); break;
                                    case 4: ui->lblGruntParamName05->setText (attr.value().toString ()); break;
                                    case 5: ui->lblGruntParamName06->setText (attr.value().toString ()); break;
                                    case 6: ui->lblGruntParamName07->setText (attr.value().toString ()); break;
                                    case 7: ui->lblGruntParamName08->setText (attr.value().toString ()); break;
                                    case 8: ui->lblGruntParamName09->setText (attr.value().toString ()); break;
                                    case 9: ui->lblGruntParamName10->setText (attr.value().toString ()); break;
                                }
                            }
                            else if (attr.name().toString() == "value")
                            {
                                switch (i)
                                {
                                    case 0: ui->spnGruntParamValue01->setValue (attr.value().toString ().toDouble()); break;
                                    case 1: ui->spnGruntParamValue02->setValue (attr.value().toString ().toDouble()); break;
                                    case 2: ui->spnGruntParamValue03->setValue (attr.value().toString ().toDouble()); break;
                                    case 3: ui->spnGruntParamValue04->setValue (attr.value().toString ().toDouble()); break;
                                    case 4: ui->spnGruntParamValue05->setValue (attr.value().toString ().toDouble()); break;
                                    case 5: ui->spnGruntParamValue06->setValue (attr.value().toString ().toDouble()); break;
                                    case 6: ui->spnGruntParamValue07->setValue (attr.value().toString ().toDouble()); break;
                                    case 7: ui->spnGruntParamValue08->setValue (attr.value().toString ().toDouble()); break;
                                    case 8: ui->spnGruntParamValue09->setValue (attr.value().toString ().toDouble()); break;
                                    case 9: ui->spnGruntParamValue10->setValue (attr.value().toString ().toDouble()); break;
                                }
                            }
                            else if (attr.name().toString() == "value_use")
                            {
                                switch (i)
                                {
                                    case 0: ui->chkGruntParamValue01->setChecked ((attr.value().toString () == "true")); break;
                                    case 1: ui->chkGruntParamValue02->setChecked ((attr.value().toString () == "true")); break;
                                    case 2: ui->chkGruntParamValue03->setChecked ((attr.value().toString () == "true")); break;
                                    case 3: ui->chkGruntParamValue04->setChecked ((attr.value().toString () == "true")); break;
                                    case 4: ui->chkGruntParamValue05->setChecked ((attr.value().toString () == "true")); break;
                                    case 5: ui->chkGruntParamValue06->setChecked ((attr.value().toString () == "true")); break;
                                    case 6: ui->chkGruntParamValue07->setChecked ((attr.value().toString () == "true")); break;
                                    case 7: ui->chkGruntParamValue08->setChecked ((attr.value().toString () == "true")); break;
                                    case 8: ui->chkGruntParamValue09->setChecked ((attr.value().toString () == "true")); break;
                                    case 9: ui->chkGruntParamValue10->setChecked ((attr.value().toString () == "true")); break;
                                }
                            }
                        }

                    } // end if GruntParam
                } // end for 1..10
            }
#endif /*__DELETED_FRAGMENT__*/

            if (!already_found)
            {
                // Считываются теги параметров подписи (всего максимум 4 подписи в отчёте)
                for (int i=0; i<4; i++)
                {
                    if (xmlReader.name () == (QString ("Podpis") + QString::number(i)))
                    {
                        already_found = true;

                        // считываются все атрибуты и перебираются для выделения тех, которые нужны
                        foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                        {
                            // получение значений, когда найдены нужные атрибуты
                            if (attr.name().toString() == "enabled")
                            {
                                switch (i)
                                {
                                    case 0: ui->chkPodpisEnabled01->setChecked ((attr.value().toString () == "true")); break;
                                    case 1: ui->chkPodpisEnabled02->setChecked ((attr.value().toString () == "true")); break;
                                    case 2: ui->chkPodpisEnabled03->setChecked ((attr.value().toString () == "true")); break;
                                    case 3: ui->chkPodpisEnabled04->setChecked ((attr.value().toString () == "true")); break;
                                }
                            }
                            else if (attr.name().toString() == "left_part")
                            {
                                switch (i)
                                {
                                    case 0: ui->edtPodpisLeftPart01->setText (attr.value().toString ()); break;
                                    case 1: ui->edtPodpisLeftPart02->setText (attr.value().toString ()); break;
                                    case 2: ui->edtPodpisLeftPart03->setText (attr.value().toString ()); break;
                                    case 3: ui->edtPodpisLeftPart04->setText (attr.value().toString ()); break;
                                }
                            }
                            else if (attr.name().toString() == "right_part")
                            {
                                switch (i)
                                {
                                    case 0: ui->edtPodpisRightPart01->setText (attr.value().toString ()); break;
                                    case 1: ui->edtPodpisRightPart02->setText (attr.value().toString ()); break;
                                    case 2: ui->edtPodpisRightPart03->setText (attr.value().toString ()); break;
                                    case 3: ui->edtPodpisRightPart04->setText (attr.value().toString ()); break;
                                }
                            }
                        }

                    } // end if Podpis
                } // end for 1..4
            }


        }

        xmlReader.readNext (); // Переход к следующему элементу XML-файла
    }

    file.close (); // Закрытие файла

    ReportFileExtension = GetExtensionFromFileFormat ();
    ReportFileName = MakeNewReportFileName ();
    ShowReportFileName ();
}

/*------------------------------------------------------------------*/
/*           Сохранение настроек отчёта в файл формата XML          */
/*------------------------------------------------------------------*/
void ReportParamsDialog_v2::on_btnSave_clicked ()
{
    // Выбор имени для файла, в который будут сохраняться параметры отчёта
    QString default_path_to_save_file;
    QSettings settings(QDir(qApp->applicationDirPath()).filePath("options.ini"));
    if (settings.contains ("ReportParamsFilePath"))
    {
        default_path_to_save_file = settings.value("ReportParamsFilePath").toString();
    }

    QString filename = QFileDialog::getSaveFileName
                       (
                           this,
                           QString::fromUtf8 ("Выбрать файл для сохранения параметров отчёта"),
//                         QDir::currentPath (),
                           default_path_to_save_file,
                           "XML (*.xml);;All files (*.*)"
                       );
    if ((filename == "") || (filename == 0) || (filename == QString())) return;

    // запоминаем каталог, в котором был открыт файл, как каталог по умолчанию для следующего открытия файла
    if (!filename.isEmpty ())
    {
        QFileInfo file_info (filename);
        default_path_to_save_file = file_info.absolutePath ();
        settings.setValue ("ReportParamsFilePath", default_path_to_save_file);
    }
    else return;

    StoreUsersChoice_ParamsCommon ();

    /* Открываем файл для Записи с помощью пути, указанного в filename */
    QFile file (filename);
    file.open (QIODevice::WriteOnly);

    /* Создаем объект, с помощью которого осуществляется запись в файл XML */
    QXmlStreamWriter xmlWriter   (&file);
    xmlWriter.setAutoFormatting  (true);  // Устанавливается автоформатирование текста
    xmlWriter.writeStartDocument ();      // Запускается запись в документ
    xmlWriter.writeStartElement  ("ReportParams");   // Записывается первый элемент с его именем

    // записываем имена и значения параметров в виде тегов и их атрибутов
    xmlWriter.writeStartElement ("LogoImagePath");  // Записывается тег с именем файла, содержащего логотип
    xmlWriter.writeAttribute    ("value", ParamsCommon.LogoImagePath);
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("ProtocolNo"   );  // Записывается тег с номером протокола
    xmlWriter.writeAttribute    ("value", ParamsCommon.ProtocolNo);
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("LaborNo");        // Записывается тег с лабораторным номером
    xmlWriter.writeAttribute    ("value", ParamsCommon.LaborNo);
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("Zakazchik");      // Записывается тег с наименованием заказчика
    xmlWriter.writeAttribute    ("value", ParamsCommon.Zakazchik);
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("ObjectName");     // Записывается тег с названием объекта
    xmlWriter.writeAttribute    ("value", ParamsCommon.ObjectName);
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("SkvazhinaName");  // Записывается тег с названием скважины
    xmlWriter.writeAttribute    ("value", ParamsCommon.SkvazhinaName);
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("GruntName");      // Записывается тег с названием типа грунта
    xmlWriter.writeAttribute    ("value", ParamsCommon.GruntName);
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("GruntState");     // Записывается тег с описанием состояния грунта
    xmlWriter.writeAttribute    ("value", ParamsCommon.GruntState);
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("EquipmentName");  // Записывается тег с названием оборудования
//  xmlWriter.writeAttribute    ("value", ParamsCommon.EquipmentName);
    xmlWriter.writeEndElement   ();                 // Тег закрывается

//  xmlWriter.writeStartElement ("ConsPressMpa");   // Записывается тег со значением давления консолидации
//  xmlWriter.writeAttribute    ("value", QString ("for FiC: ") + QString :: number (ParamsCommon.ConsPressMpa_FiC) + " , for E50: " + QString :: number (ParamsCommon.ConsPressMpa_E50));
//  xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("Deep"        );   // Записывается тег со значением глубины взятия пробы
    xmlWriter.writeAttribute    ("value", QString :: number (ParamsCommon.Deep));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    // записываем теги с форматами вывода величин данных PRS3
    xmlWriter.writeStartElement ("ValueFormat_PRS3_Fi");
    xmlWriter.writeAttribute    ("unit_name", ParamsPrs3.Format_Fi.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (ParamsPrs3.Format_Fi.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("ValueFormat_PRS3_C");
    xmlWriter.writeAttribute    ("unit_name", ParamsPrs3.Format_C.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (ParamsPrs3.Format_C.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("ValueFormat_PRS3_E50");
    xmlWriter.writeAttribute    ("unit_name", ParamsPrs3.Format_E50.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (ParamsPrs3.Format_E50.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("ValueFormat_PRS3_Cu");
    xmlWriter.writeAttribute    ("unit_name", ParamsPrs3.Format_Cu.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (ParamsPrs3.Format_Cu.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("ValueFormat_PRS3_PUASSON");
    xmlWriter.writeAttribute    ("unit_name", ParamsPrs3.Format_PUASSON.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (ParamsPrs3.Format_PUASSON.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("ValueFormat_PRS3_ConsPressMpa_FiC");
    xmlWriter.writeAttribute    ("unit_name", ParamsPrs3.Format_ConsPressMpa_FiC.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (ParamsPrs3.Format_ConsPressMpa_FiC.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("ValueFormat_PRS3_ConsPressMpa_E50");
    xmlWriter.writeAttribute    ("unit_name", ParamsPrs3.Format_ConsPressMpa_E50.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (ParamsPrs3.Format_ConsPressMpa_E50.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("ValueFormat_PRS3_ExperimentData_Pressure");
    xmlWriter.writeAttribute    ("unit_name", ParamsPrs3.Format_ExperimentData_Pressure.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (ParamsPrs3.Format_ExperimentData_Pressure.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("ValueFormat_PRS3_DILATAN");
    xmlWriter.writeAttribute    ("unit_name", ParamsPrs3.Format_DILATAN.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (ParamsPrs3.Format_DILATAN.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    // записываем теги с форматами вывода величин данных CMPRS
    xmlWriter.writeStartElement ("ValueFormat_CMPRS_P");
    xmlWriter.writeAttribute    ("unit_name", ParamsCmprs.Format_P.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (ParamsCmprs.Format_P.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("ValueFormat_CMPRS_Epsylon");
    xmlWriter.writeAttribute    ("unit_name", ParamsCmprs.Format_Epsylon.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (ParamsCmprs.Format_Epsylon.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("ValueFormat_CMPRS_Eoed");
    xmlWriter.writeAttribute    ("unit_name", ParamsCmprs.Format_Eoed.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (ParamsCmprs.Format_Eoed.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("ValueFormat_CMPRS_m");
    xmlWriter.writeAttribute    ("unit_name", ParamsCmprs.Format_m.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (ParamsCmprs.Format_m.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    // записываем теги с форматами вывода величин данных SHEAR
    xmlWriter.writeStartElement ("ValueFormat_SHEAR_Fi");
    xmlWriter.writeAttribute    ("unit_name", ParamsShear.Format_Fi.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (ParamsShear.Format_Fi.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("ValueFormat_SHEAR_C");
    xmlWriter.writeAttribute    ("unit_name", ParamsShear.Format_C.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (ParamsShear.Format_C.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("ValueFormat_SHEAR_ExperimentData_Pressure");
    xmlWriter.writeAttribute    ("unit_name", ParamsShear.Format_ExperimentData_Pressure.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (ParamsShear.Format_ExperimentData_Pressure.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    // записываем теги с описаниями формата результирующего файла отчёта
    xmlWriter.writeStartElement ("FileFormat_PRS3");
    xmlWriter.writeAttribute    ("name"                 , ParamsPrs3.FileFormat_Name               );
    xmlWriter.writeAttribute    ("msword_template_file" , ParamsPrs3.FileFormat_MSWordTemplateFile );
    xmlWriter.writeAttribute    ("msexcel_template_file", ParamsPrs3.FileFormat_MSExcelTemplateFile);
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("FileFormat_CMPRS");
    xmlWriter.writeAttribute    ("name"                 , ParamsCmprs.FileFormat_Name               );
    xmlWriter.writeAttribute    ("msword_template_file" , ParamsCmprs.FileFormat_MSWordTemplateFile );
    xmlWriter.writeAttribute    ("msexcel_template_file", ParamsCmprs.FileFormat_MSExcelTemplateFile);
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("FileFormat_SHEAR");
    xmlWriter.writeAttribute    ("name"                 , ParamsShear.FileFormat_Name               );
    xmlWriter.writeAttribute    ("msword_template_file" , ParamsShear.FileFormat_MSWordTemplateFile );
    xmlWriter.writeAttribute    ("msexcel_template_file", ParamsShear.FileFormat_MSExcelTemplateFile);
    xmlWriter.writeEndElement   ();                 // Тег закрывается


    // Записываются теги числовых параметров грунта (всего 10 параметров в отчёте)
    for (int i=0; i<10; i++)
    {
        xmlWriter.writeStartElement (QString ("GruntParam") + QString::number(i));
        xmlWriter.writeAttribute    ("name" , ParamsCommon.GruntParam[i].Name );
        xmlWriter.writeAttribute    ("value", ParamsCommon.GruntParam[i].Value);
        xmlWriter.writeAttribute    ("value_use", ((ParamsCommon.GruntParam[i].ValueUse) ? "true" : "false"));
        xmlWriter.writeEndElement   ();                 // Тег закрывается
    }

    // Записываются теги параметров подписи (всего максимум 4 подписи в отчёте)
    for (int i=0; i<4; i++)
    {
        xmlWriter.writeStartElement (QString ("Podpis") + QString::number(i));
        xmlWriter.writeAttribute    ("enabled"   , ((ParamsCommon.Podpis[i].Enabled) ? "true" : "false"));
        xmlWriter.writeAttribute    ("left_part" , ParamsCommon.Podpis[i].LeftPart );
        xmlWriter.writeAttribute    ("right_part", ParamsCommon.Podpis[i].RightPart);
        xmlWriter.writeEndElement   ();                 // Тег закрывается
    }

    /* Закрывается тег первого элемента */
    xmlWriter.writeEndElement ();
    /* Завершается запись в алемент */
    xmlWriter.writeEndDocument ();
    file.close ();   // Закрывается файл
}






/*------------------------------------------------------------------*/
void ReportParamsDialog_v2 :: SlotParamName01Change ()
{
    ReportParamsGruntParamNameDialog *pDlg = new ReportParamsGruntParamNameDialog (this);
    pDlg->SetParamName (ui->lblGruntParamName01->text());
    if (pDlg->exec() == QDialog :: Accepted)
    {
        ui->lblGruntParamName01->setText (pDlg->GetParamName());
    }
}
void ReportParamsDialog_v2 :: SlotParamName02Change ()
{
    ReportParamsGruntParamNameDialog *pDlg = new ReportParamsGruntParamNameDialog (this);
    pDlg->SetParamName (ui->lblGruntParamName02->text());
    if (pDlg->exec() == QDialog :: Accepted)
    {
        ui->lblGruntParamName02->setText (pDlg->GetParamName());
    }
}
void ReportParamsDialog_v2 :: SlotParamName03Change ()
{
    ReportParamsGruntParamNameDialog *pDlg = new ReportParamsGruntParamNameDialog (this);
    pDlg->SetParamName (ui->lblGruntParamName03->text());
    if (pDlg->exec() == QDialog :: Accepted)
    {
        ui->lblGruntParamName03->setText (pDlg->GetParamName());
    }
}
void ReportParamsDialog_v2 :: SlotParamName04Change ()
{
    ReportParamsGruntParamNameDialog *pDlg = new ReportParamsGruntParamNameDialog (this);
    pDlg->SetParamName (ui->lblGruntParamName04->text());
    if (pDlg->exec() == QDialog :: Accepted)
    {
        ui->lblGruntParamName04->setText (pDlg->GetParamName());
    }
}
void ReportParamsDialog_v2 :: SlotParamName05Change ()
{
    ReportParamsGruntParamNameDialog *pDlg = new ReportParamsGruntParamNameDialog (this);
    pDlg->SetParamName (ui->lblGruntParamName05->text());
    if (pDlg->exec() == QDialog :: Accepted)
    {
        ui->lblGruntParamName05->setText (pDlg->GetParamName());
    }
}
void ReportParamsDialog_v2 :: SlotParamName06Change ()
{
    ReportParamsGruntParamNameDialog *pDlg = new ReportParamsGruntParamNameDialog (this);
    pDlg->SetParamName (ui->lblGruntParamName06->text());
    if (pDlg->exec() == QDialog :: Accepted)
    {
        ui->lblGruntParamName06->setText (pDlg->GetParamName());
    }
}
void ReportParamsDialog_v2 :: SlotParamName07Change ()
{
    ReportParamsGruntParamNameDialog *pDlg = new ReportParamsGruntParamNameDialog (this);
    pDlg->SetParamName (ui->lblGruntParamName07->text());
    if (pDlg->exec() == QDialog :: Accepted)
    {
        ui->lblGruntParamName07->setText (pDlg->GetParamName());
    }
}
void ReportParamsDialog_v2 :: SlotParamName08Change ()
{
    ReportParamsGruntParamNameDialog *pDlg = new ReportParamsGruntParamNameDialog (this);
    pDlg->SetParamName (ui->lblGruntParamName08->text());
    if (pDlg->exec() == QDialog :: Accepted)
    {
        ui->lblGruntParamName08->setText (pDlg->GetParamName());
    }
}
void ReportParamsDialog_v2 :: SlotParamName09Change ()
{
    ReportParamsGruntParamNameDialog *pDlg = new ReportParamsGruntParamNameDialog (this);
    pDlg->SetParamName (ui->lblGruntParamName09->text());
    if (pDlg->exec() == QDialog :: Accepted)
    {
        ui->lblGruntParamName09->setText (pDlg->GetParamName());
    }
}
void ReportParamsDialog_v2 :: SlotParamName10Change ()
{
    ReportParamsGruntParamNameDialog *pDlg = new ReportParamsGruntParamNameDialog (this);
    pDlg->SetParamName (ui->lblGruntParamName10->text());
    if (pDlg->exec() == QDialog :: Accepted)
    {
        ui->lblGruntParamName10->setText (pDlg->GetParamName());
    }
}
/*------------------------------------------------------------------*/
QString ReportParamsDialog_v2 :: MakeNewReportFileName ()
{
//  ClearError ();

//  QFileInfo src_file_info (ExtSourceName);

    // нахождение имени, под которым будет сохранён файл
    // имена файлов имеют вид YYYYMMDDNNNN.xxx.zip, где
    // YYYY - текущий год
    // MM   - текущий месяц
    // DD   - текущий день
    // NNNN - порядковый номер файла среди файлов, добавленных в текущем дне
    // xxx  - расширение исходного файла (например, csv)
    // pdf  - расширение документа pdf
    // Соответственно, для формирования имени нужно установить текущую дату,
    // после чего получить список всех файлов, в названии которых указана
    // текущая дата и найти максимальный порядковый номер. Номер нового файла
    // будет на 1 больше.
    QString dest_file;
    QString yyyy, mm, dd;
    int number;
    QString number_str;
    yyyy = QString :: number (QDateTime::currentDateTime().date().year ());
    mm   = QString :: number (QDateTime::currentDateTime().date().month()); if (mm.size() < 2) mm = QString("0") + mm;
    dd   = QString :: number (QDateTime::currentDateTime().date().day  ()); if (dd.size() < 2) dd = QString("0") + dd;
/*
    if (TDataManager::ReportParamsCommon.ReportsDirName.isEmpty())
    {
//      SetError ("Не удалось сформировать имя файла отчёта\nКод ошибки: 1800:0001");
        return QString ();
    }
    QString db_dir = TDataManager::ReportParamsCommon.ReportsDirName;
*/
    // первоначально порядковый номер устанавливаем в 1
    number = 1;
    // получаем текущий путь и "открываем" папку
//  QDir        dir (TDataManager::ReportParamsCommon.ReportsDir);
//  QDir        dir (ParamsCommon.ReportsDir);
    QDir        dir (ReportsDir);
    QStringList file_filter ; // имя фильтра
    file_filter << (yyyy + mm + dd + QString("*.*")); // фильтруем файлы, добавленные только за текущий день
    QFileInfoList list = dir.entryInfoList (file_filter, QDir::Files); // указываем что нас интересуют только файлы
    for (int i=0; i<list.count(); i++)
    {
        QFileInfo fileinfo; // сюда будем считывать элементы
        fileinfo = list [i];
        QString curr_base_name = fileinfo.baseName ();
        QString curr_num_str = "";
        // проходим по всем символам имени файла, которые идут после даты,
        // до тех пор, пока эти символы - цифры. Копируем эти символы в
        // строку для дальнейшего получения из неё порядкового номера
        // текущего файла
        for (int j=8; j<curr_base_name.size(); j++)
        {
            QChar c = curr_base_name.at(j);
            if (c.isDigit()) curr_num_str = curr_num_str + QString(c);
            else             break; // если символ не цифра, то завершается выбор порядкового номера из имени текущего файла
        }
        // если какой-то порядковый номер удалось выявить, то
        if (curr_num_str.size() > 0)
        {
            // переводим строку с порядковым номером в число
            bool convert_result;
            int curr_num = curr_num_str.toInt (&convert_result, 10);
            // если число больше того порядкового номера, который сейчас считается максимальным, меняем максимальный
            if (convert_result)
            {
                if (curr_num >= number) number = curr_num + 1;
            }
        }
    }
    // переводим найденный порядковый номер в строку
    number_str = QString :: number (number);
    if (number_str.size() < 2) number_str = QString("0") + number_str;
    if (number_str.size() < 3) number_str = QString("0") + number_str;
    if (number_str.size() < 4) number_str = QString("0") + number_str;

    // окончательно формируем имя нового файла в хранилище отчётов (включая полный путь и расширение pdf)
    dest_file = yyyy + mm + dd + number_str;
//  dest_file = dest_file + "." + src_file_info.completeSuffix ();
/* !!!ATT!!! вариант хранения абсолютных путей в БД
    if (db_dir.right(1) == "/") dest_file = db_dir       + dest_file;
    else                        dest_file = db_dir + "/" + dest_file;
*/
//  dest_file = dest_file + ".pdf";
    dest_file = dest_file + "." + ReportFileExtension;

    return dest_file;
}
/*------------------------------------------------------------------*/
QString ReportParamsDialog_v2 :: ReportFullFileName ()
{
//  QString report_dir_name = TDataManager::ReportParams.ReportsDir.absolutePath ();
//  QString report_dir_name = ParamsCommon.ReportsDir.absolutePath ();
    QString report_dir_name = ReportsDir.absolutePath ();
    if (report_dir_name.right(1) != "/") report_dir_name = report_dir_name + "/";
    return report_dir_name + ReportFileName;
}
/*------------------------------------------------------------------*/
QString ReportParamsDialog_v2 :: GetReportFileName ()
{
    QFileInfo file_info (ReportFileName);
    QString filename = file_info.fileName();
    return filename;
}
/*------------------------------------------------------------------*/


void ReportParamsDialog_v2 :: on_btnTest_clicked ()
{
    TReportParamsCommon report_params;
    TReportParamsCmprs  cmprs_params ;
    TReportParamsPrs3   prs3_params  ;
    TReportParamsShear  shear_params ;

    StoreUsersChoice_ParamsCommon ();
//  GetData (report_params);
    report_params = ParamsCommon;

    QString tmpfile_name;
    QTemporaryFile *p_tmp_file = new QTemporaryFile ();
    p_tmp_file->open ();
//  tmpfile_name = p_tmp_file->fileName() + ".pdf";
    tmpfile_name = p_tmp_file->fileName() + "." + ReportFileExtension;
    p_tmp_file->close ();
    delete p_tmp_file;

    QString filename;
    filename = tmpfile_name;

    bool tmp_result;
/*
//  tmp_result = ReportToFile (report_params, filename, TDataManager::ReportParams.MakePageFiC, TDataManager::ReportParams.MakePageE50);
//  tmp_result = ReportToFile (report_params, filename, true, true);
    tmp_result = ReportToFile_Cmprs (report_params, filename, cmprs_params);
*/
    TReportToFile report;
    report.SetFileName (filename);
    report.SetReportParamsCommon (&report_params                     );
/*
    report.SetReportParamsCmprs  (&(TDataManager::ReportParamsCmprs ));
    report.SetReportParamsPrs3   (&(TDataManager::ReportParamsPrs3  ));
    report.SetReportParamsShear  (&(TDataManager::ReportParamsPrs3  ));
*/
    report.SetReportParamsCmprs  (&(ParamsCmprs ));
    report.SetReportParamsPrs3   (&(ParamsPrs3  ));
    report.SetReportParamsShear  (&(ParamsShear ));
    report.SetParentWidget (this);

    switch (ReportType)
    {
//    case reptypePRS3:
//      tmp_result = report.Prs3_FCE ();
//      break;
      case reptypePRS3_FCE:
        tmp_result = report.Prs3_FCE ();
        break;
      case reptypePRS3_FC:
        tmp_result = report.Prs3_FC  ();
        break;
      case reptypePRS3_E:
        tmp_result = report.Prs3_E   ();
        break;
      case reptypeCMPRS:
        tmp_result = report.Cmprs ();
        break;
      case reptypeSHEAR:
        {
        TDBTableProcess_Shear proc_data;
        DialogProcessShear *p_dlg = new DialogProcessShear (this);
        p_dlg->SetMainObject (pMainObject);
        p_dlg->SetProbaDataModel (pProbaDataModel);
        p_dlg->SetData (proc_data);
        p_dlg->show ();
        p_dlg->MakeDataForReport (/*report_params, */ParamsShear);
        p_dlg->hide ();
        delete (p_dlg);
        p_dlg = 0;
        report.SetReportParamsCommon (&report_params );
        report.SetReportParamsShear  (&(ParamsShear ));
        }
        tmp_result = report.Shear ();
        break;

      default:
        tmp_result = report.Cmprs ();
        break;
    }

    if (tmp_result) QDesktopServices::openUrl(QUrl(QString("file:///") + filename, QUrl::TolerantMode));
//  return tmp_result;
}

/*------------------------------------------------------------------*/
void ReportParamsDialog_v2 :: on_btnValueFormat_clicked ()
{
    TDialog_ReportParamsValueFormat *p_dlg = new TDialog_ReportParamsValueFormat (this);

    p_dlg->SetPRS3_Format_Fi  (ParamsPrs3.Format_Fi );
    p_dlg->SetPRS3_Format_C   (ParamsPrs3.Format_C  );
    p_dlg->SetPRS3_Format_E50 (ParamsPrs3.Format_E50);
    p_dlg->SetPRS3_Format_Cu  (ParamsPrs3.Format_Cu );
    p_dlg->SetPRS3_Format_PUASSON (ParamsPrs3.Format_PUASSON);
    p_dlg->SetPRS3_Format_DILATAN (ParamsPrs3.Format_DILATAN);

    p_dlg->SetPRS3_Format_ConsPressMpa_FiC (ParamsPrs3.Format_ConsPressMpa_FiC);
    p_dlg->SetPRS3_Format_ConsPressMpa_E50 (ParamsPrs3.Format_ConsPressMpa_E50);

    p_dlg->SetPRS3_Format_ExperimentData_Pressure (ParamsPrs3.Format_ExperimentData_Pressure);

    p_dlg->SetCMPRS_Format_P       (ParamsCmprs.Format_P      );
    p_dlg->SetCMPRS_Format_Epsylon (ParamsCmprs.Format_Epsylon);
    p_dlg->SetCMPRS_Format_Eoed    (ParamsCmprs.Format_Eoed   );
    p_dlg->SetCMPRS_Format_m       (ParamsCmprs.Format_m      );

    p_dlg->SetSHEAR_Format_Fi  (ParamsShear.Format_Fi );
    p_dlg->SetSHEAR_Format_C   (ParamsShear.Format_C  );

    p_dlg->SetSHEAR_Format_ExperimentData_Pressure (ParamsShear.Format_ExperimentData_Pressure);

    p_dlg->HideAllGroups ();
    if (0);
    else if (ReportType == reptypeCMPRS      ) p_dlg->SetVisibleGroup_Cmprs       (true);
    else if (ReportType == reptypeSHEAR      ) p_dlg->SetVisibleGroup_Shear       (true);
//  else if (ReportType == reptypeFROZENCMPRS) p_dlg->SetVisibleGroup_FrozenCmprs (true);
    else if (ReportType == reptypePRS3_FCE   ) p_dlg->SetVisibleGroup_Prs3        (true);
    else if (ReportType == reptypePRS3_FC    ) p_dlg->SetVisibleGroup_Prs3        (true);
    else if (ReportType == reptypePRS3_E     ) p_dlg->SetVisibleGroup_Prs3        (true);

    if (p_dlg->exec() == QDialog :: Accepted)
    {
        ParamsPrs3.Format_Fi  = p_dlg->GetPRS3_Format_Fi  ();
        ParamsPrs3.Format_C   = p_dlg->GetPRS3_Format_C   ();
        ParamsPrs3.Format_E50 = p_dlg->GetPRS3_Format_E50 ();
        ParamsPrs3.Format_Cu  = p_dlg->GetPRS3_Format_Cu  ();
        ParamsPrs3.Format_PUASSON = p_dlg->GetPRS3_Format_PUASSON ();
        ParamsPrs3.Format_DILATAN = p_dlg->GetPRS3_Format_DILATAN ();

        ParamsPrs3.Format_ConsPressMpa_FiC = p_dlg->GetPRS3_Format_ConsPressMpa_FiC ();
        ParamsPrs3.Format_ConsPressMpa_E50 = p_dlg->GetPRS3_Format_ConsPressMpa_E50 ();

        ParamsPrs3.Format_ExperimentData_Pressure = p_dlg->GetPRS3_Format_ExperimentData_Pressure ();

        ParamsCmprs.Format_P       = p_dlg->GetCMPRS_Format_P       ();
        ParamsCmprs.Format_Epsylon = p_dlg->GetCMPRS_Format_Epsylon ();
        ParamsCmprs.Format_Eoed    = p_dlg->GetCMPRS_Format_Eoed    ();
        ParamsCmprs.Format_m       = p_dlg->GetCMPRS_Format_m       ();

        ParamsShear.Format_Fi  = p_dlg->GetSHEAR_Format_Fi  ();
        ParamsShear.Format_C   = p_dlg->GetSHEAR_Format_C   ();

        ParamsShear.Format_ExperimentData_Pressure = p_dlg->GetSHEAR_Format_ExperimentData_Pressure ();
    }
}
/*------------------------------------------------------------------*/

void ReportParamsDialog_v2::on_btnFileFormat_clicked()
{
    TDialog_ReportParamsFileFormat *p_dlg = new TDialog_ReportParamsFileFormat (this);

    if (0);
    else if ((ReportType == reptypePRS3_FCE) || (ReportType == reptypePRS3_E) || (ReportType == reptypePRS3_FC))
    {
        p_dlg->SetSelectedFormat      (ParamsPrs3.FileFormat_Name               );
        p_dlg->SetMSWordTemplateFile  (ParamsPrs3.FileFormat_MSWordTemplateFile );
        p_dlg->SetMSExcelTemplateFile (ParamsPrs3.FileFormat_MSExcelTemplateFile);
    }
    else if (ReportType == reptypeCMPRS)
    {
        p_dlg->SetSelectedFormat      (ParamsCmprs.FileFormat_Name               );
        p_dlg->SetMSWordTemplateFile  (ParamsCmprs.FileFormat_MSWordTemplateFile );
        p_dlg->SetMSExcelTemplateFile (ParamsCmprs.FileFormat_MSExcelTemplateFile);
    }
    else if (ReportType == reptypeSHEAR)
    {
        p_dlg->SetSelectedFormat      (ParamsShear.FileFormat_Name               );
        p_dlg->SetMSWordTemplateFile  (ParamsShear.FileFormat_MSWordTemplateFile );
        p_dlg->SetMSExcelTemplateFile (ParamsShear.FileFormat_MSExcelTemplateFile);
    }
    else return;

    if (p_dlg->exec() == QDialog :: Accepted)
    {
        if (0);
        else if ((ReportType == reptypePRS3_FCE) || (ReportType == reptypePRS3_E) || (ReportType == reptypePRS3_FC))
        {
            ParamsPrs3.FileFormat_Name                 = p_dlg->GetSelectedFormat      ();
            ParamsPrs3.FileFormat_MSWordTemplateFile   = p_dlg->GetMSWordTemplateFile  ();
            ParamsPrs3.FileFormat_MSExcelTemplateFile  = p_dlg->GetMSExcelTemplateFile ();
        }
        else if (ReportType == reptypeCMPRS)
        {
            ParamsCmprs.FileFormat_Name                = p_dlg->GetSelectedFormat      ();
            ParamsCmprs.FileFormat_MSWordTemplateFile  = p_dlg->GetMSWordTemplateFile  ();
            ParamsCmprs.FileFormat_MSExcelTemplateFile = p_dlg->GetMSExcelTemplateFile ();
        }
        else if (ReportType == reptypeSHEAR)
        {
            ParamsShear.FileFormat_Name                = p_dlg->GetSelectedFormat      ();
            ParamsShear.FileFormat_MSWordTemplateFile  = p_dlg->GetMSWordTemplateFile  ();
            ParamsShear.FileFormat_MSExcelTemplateFile = p_dlg->GetMSExcelTemplateFile ();
        }
        else return;


//      ReportFileExtension = p_dlg->GetExtensionFromFileFormat ();
        ReportFileExtension = GetExtensionFromFileFormat ();
        ReportFileName = MakeNewReportFileName ();
        ShowReportFileName ();
    }
}
/*------------------------------------------------------------------*/
QString ReportParamsDialog_v2 :: GetExtensionFromFileFormat (/*QString FormatName, QString TemplateFileName*/)
{
    QString extension = "";

//  QString format_name = FileFormat_Name;
    QString format_name       = "";
    QString template_filename = "";
    QString template_filename_msword  = "";
    QString template_filename_msexcel = "";

    if (0);
    else if ((ReportType == reptypePRS3_FCE) || (ReportType == reptypePRS3_E) || (ReportType == reptypePRS3_FC))
    {
        format_name               = ParamsPrs3.FileFormat_Name ;
        template_filename_msword  = ParamsPrs3.FileFormat_MSWordTemplateFile ;
        template_filename_msexcel = ParamsPrs3.FileFormat_MSExcelTemplateFile;
    }
    else if (ReportType == reptypeCMPRS)
    {
        format_name               = ParamsCmprs.FileFormat_Name ;
        template_filename_msword  = ParamsCmprs.FileFormat_MSWordTemplateFile ;
        template_filename_msexcel = ParamsCmprs.FileFormat_MSExcelTemplateFile;
    }
    else if (ReportType == reptypeSHEAR)
    {
        format_name               = ParamsShear.FileFormat_Name ;
        template_filename_msword  = ParamsShear.FileFormat_MSWordTemplateFile ;
        template_filename_msexcel = ParamsShear.FileFormat_MSExcelTemplateFile;
    }
    else return QString ("");

    // расширение файла в зависимости от выбранного формата
    if (0);
    else if (format_name == QString ("Pdf"   )) extension = "pdf";
    else if (format_name == QString ("MSWord"))
    {
        template_filename = template_filename_msword;
        QFileInfo fi (template_filename);
        QString ext = fi.suffix ();
        if (0);
        else if ((ext == QString("doc" )) || (ext == QString("dot" )))
            extension = "doc" ;
        else if ((ext == QString("docx")) || (ext == QString("dotx")))
            extension = "docx";
    }
    else if (format_name == QString ("MSExcel"))
    {
        template_filename = template_filename_msexcel;
        QFileInfo fi (template_filename);
        QString ext = fi.suffix ();
        if (0);
        else if ((ext == QString("xls" )) || (ext == QString("xlt" )))
            extension = "xls" ;
        else if ((ext == QString("xlsx")) || (ext == QString("xltx")))
            extension = "xlsx";
    }
    else extension = "pdf";

    return extension;
}
/*------------------------------------------------------------------*/
void ReportParamsDialog_v2 :: ShowReportFileName ()
{
    QString format_name       = "";
    if (0);
    else if ((ReportType == reptypePRS3_FCE) || (ReportType == reptypePRS3_E) || (ReportType == reptypePRS3_FC))
    {
        format_name               = ParamsPrs3.FileFormat_Name ;
    }
    else if (ReportType == reptypeCMPRS)
    {
        format_name               = ParamsCmprs.FileFormat_Name ;
    }
    else if (ReportType == reptypeSHEAR)
    {
        format_name               = ParamsShear.FileFormat_Name ;
    }
    else return;

    ui->edtReportFileName->setText (ReportFullFileName ());
    ui->grpFile->setTitle (QString ("Файл с отчётом (формат ") + format_name + QString (")"));
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void ReportParamsDialog_v2 :: SetMainObject (TDataManager *argpMainObject)
{
    // инициализируется ссылка на DataManager (она пригодится много раз)
    pMainObject = argpMainObject;
    if (pMainObject == 0) return;

    return;
}
/*------------------------------------------------------------------*/
void ReportParamsDialog_v2 :: SetProbaDataModel (QAbstractItemModel *pModel)
{
    pProbaDataModel = pModel;
    if (pProbaDataModel == 0) return;
}
/*------------------------------------------------------------------*/
