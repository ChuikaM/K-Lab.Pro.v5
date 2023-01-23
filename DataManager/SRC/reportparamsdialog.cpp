/** *****************************************************************
 ** @file    reportparamsdialog.cpp
 ** @author  ProgressGeo
 ** @version 0.2
 ** @date    first commit: 02.11.2018
 ** @date    last update : 15.03.2021
 ** @brief   LigaProc: implementations for dialog to choice report
 **          parameters
 ** @details Данный диалог работает с превоервоначальным (устаревшим)
 **          вариантом формирования отчёта. Пока
 **          ещё используется в некоторых видах отчётов по трёхосному
 **          сжатию.
 **          В будущем вместо него везде должен использоваться диалог
 **          из файлов reportparamsdialog_v3.h / cpp
 ** @todo D будущем нужно везде заменить использование диалога
 **          ReportParamsDialog_OLD на диалог ReportParamsDialog_v3
 ********************************************************************
 ** @attention
 **
 ** <h2><center>&copy; COPYRIGHT 2017-2021 ProgressGeo</center></h2>
 ** All rights reserved
 **
 *******************************************************************/

#include "reportparamsdialog.h"
#include "ui_reportparamsdialog.h"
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



/*------------------------------------------------------------------*/
ReportParamsDialog_OLD :: ReportParamsDialog_OLD (QWidget *parent) :
    QDialog(parent),
    ui(new Ui::ReportParamsDialog_OLD)
{
    ui->setupUi(this);

    setWindowTitle ("Параметы отчёта");

//  QObject :: connect (ui->btnMakeReport          , SIGNAL(clicked()), this, SLOT(SlotMakeReport         ()));
    QObject :: connect (ui->buttonBox              , SIGNAL(clicked(QAbstractButton*)), this, SLOT(SlotOkPressed(QAbstractButton*)));
    QObject :: connect (ui->btnReportFileNameSelect, SIGNAL(clicked()), this, SLOT(SlotFileNameSelect     ()));
    QObject :: connect (ui->btnLogoImagePathSelect , SIGNAL(clicked()), this, SLOT(SlotLogoImagePathSelect()));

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

    // Ro_s
    TDataManager :: ReportParams_OLD.GruntParam[0].Name     = "<p><b>&rho;</b><sub>S</sub>, г/см<sup>3</sup></p>";
//  TDataManager :: ReportParams_OLD.GruntParam[0].Value    = 0.0;
    TDataManager :: ReportParams_OLD.GruntParam[0].ValueUse = true;
    // Ro
    TDataManager :: ReportParams_OLD.GruntParam[1].Name     = "<b>&rho;</b><FONT size=\"+1\"></FONT>, г/см<sup>3</sup>";
//  TDataManager :: ReportParams_OLD.GruntParam[1].Value    = 0.0;
    TDataManager :: ReportParams_OLD.GruntParam[1].ValueUse = true;
    // Ro_d
    TDataManager :: ReportParams_OLD.GruntParam[2].Name     = "<p><b>&rho;</b><sub>d</sub>, г/см<sup>3</sup></p>";
//  TDataManager :: ReportParams_OLD.GruntParam[2].Value    = 0.0;
    TDataManager :: ReportParams_OLD.GruntParam[2].ValueUse = true;
    // n
    TDataManager :: ReportParams_OLD.GruntParam[3].Name     = "<FONT size=\"+1\"><b><pre> n,%</pre></b></FONT>";
//  TDataManager :: ReportParams_OLD.GruntParam[3].Value    = 0.0;
    TDataManager :: ReportParams_OLD.GruntParam[3].ValueUse = true;
    // e
    TDataManager :: ReportParams_OLD.GruntParam[4].Name     = "<FONT size=\"+1\"><b><pre> e</pre></b></FONT>";
//  TDataManager :: ReportParams_OLD.GruntParam[4].Value    = 0.0;
    TDataManager :: ReportParams_OLD.GruntParam[4].ValueUse = true;
    // W
    TDataManager :: ReportParams_OLD.GruntParam[5].Name     = "<FONT size=\"+1\"><b><pre> W, %</pre></b></FONT>";
//  TDataManager :: ReportParams_OLD.GruntParam[5].Value    = 0.0;
    TDataManager :: ReportParams_OLD.GruntParam[5].ValueUse = true;
    // S_r
    TDataManager :: ReportParams_OLD.GruntParam[6].Name     = "<b>S<sub> r</sub></b>, д.е.";
//  TDataManager :: ReportParams_OLD.GruntParam[6].Value    = 0.0;
    TDataManager :: ReportParams_OLD.GruntParam[6].ValueUse = true;
    // I_r
    TDataManager :: ReportParams_OLD.GruntParam[7].Name     = "<b>I<sub> r</sub>, % </b>";
//  TDataManager :: ReportParams_OLD.GruntParam[7].Value    = 0.0;
    TDataManager :: ReportParams_OLD.GruntParam[7].ValueUse = true;
    // I_L
    TDataManager :: ReportParams_OLD.GruntParam[8].Name     = "<b>I<sub> L</sub></b>";
//  TDataManager :: ReportParams_OLD.GruntParam[8].Value    = 0.0;
    TDataManager :: ReportParams_OLD.GruntParam[8].ValueUse = true;
    // I_om
    TDataManager :: ReportParams_OLD.GruntParam[9].Name     = "<b>I<sub> om</sub></b>, %";
//  TDataManager :: ReportParams_OLD.GruntParam[9].Value    = 0.0;
    TDataManager :: ReportParams_OLD.GruntParam[9].ValueUse = true;

    SetData (TDataManager :: ReportParams_OLD);

    FileFormat_Name = "Pdf";
    FileFormat_MSWordTemplateFile  = "";
    FileFormat_MSExcelTemplateFile = "";

    // в новом варианте название имени файла отчёта формируется автоматически, а не выбирается пользователем
    ui->edtReportFileName      ->setEnabled (false);
    ui->btnReportFileNameSelect->setVisible (false);
    ReportFileExtension = "pdf"; //GetExtensionFromFileFormat ();
    ReportFileName = MakeNewReportFileName ();
    ShowReportFileName ();

    // если возможность выбора страниц отчёта отключена, то скрывается соответствующая панель
    if (TDataManager :: ReportParams_OLD.PagesByUserChoice == true ) ui->grpPRS3Params->setVisible (true );
    else                                                             ui->grpPRS3Params->setVisible (false);

    QMetaObject :: invokeMethod (this, "SlotAdjustSize"    , Qt::QueuedConnection);
}

/*------------------------------------------------------------------*/
ReportParamsDialog_OLD :: ~ReportParamsDialog_OLD ()
{
    delete ui;
}

/*------------------------------------------------------------------*/
bool ReportParamsDialog_OLD :: MakeReport ()
{
    GetData (TDataManager :: ReportParams_OLD);

    ReportFileName = "";

    QString filename;
    filename = ui->edtReportFileName->text ();

    if ((filename == "") || (filename.isEmpty ())) {TDataManager::ShowWrn ("Не выбрано имя для файла с отчётом (формат pdf)"); return false;}

    bool tmp_result;
    TDataManager::ReportParams_OLD.ParentWidget = this;
    tmp_result = ReportToFile (TDataManager::ReportParams_OLD, filename, TDataManager::ReportParams_OLD.MakePageFiC, TDataManager::ReportParams_OLD.MakePageE50);
    if (tmp_result)
    {
        ReportFileName = filename;
        QDesktopServices :: openUrl (QUrl(QString("file:///") + ReportFileName, QUrl::TolerantMode));
    }
    TDataManager::ReportParams_OLD.ParentWidget = 0;

    return tmp_result;
}

/*------------------------------------------------------------------*/
void ReportParamsDialog_OLD :: SlotFileNameSelect ()
{
    QString filename = QFileDialog::getSaveFileName
                       (
                           this,
                           QString::fromUtf8 ("Выбрать файл для сохранения отчёта"),
//                         Params.DefaultReportDir,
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
//  Params.DefaultReportDir = dir_path;

}
/*------------------------------------------------------------------*/



void ReportParamsDialog_OLD :: SetData (TReportParams_OLD &argParams)
{
    Params = argParams;

    ui->edtLogoImagePath   ->setText (Params.LogoImagePath);
    ui->edtProtocolNo      ->setText (Params.ProtocolNo   );
    ui->edtLaborNo         ->setText (Params.LaborNo      );
    ui->edtZakazchik       ->setText (Params.Zakazchik    );
    ui->edtObjectName      ->setText (Params.ObjectName   );

    ui->lblLaborNo         ->setText (Params.LaborNo      );
    ui->lblZakazchik       ->setText (Params.Zakazchik    );
    ui->lblObjectName      ->setText (Params.ObjectName   );

    ui->edtSkvazhinaName   ->setText (Params.SkvazhinaName);
    ui->spnDeep            ->setValue (Params.Deep        );
    ui->edtGruntName       ->setText (Params.GruntName    );
    ui->edtGruntState      ->setText (Params.GruntState   );
    ui->edtIGE             ->setText (Params.IGE          );
    ui->edtExperimentSchema->setText (Params.ExperimentSchema);
    ui->edtExperimentMode  ->setText (Params.ExperimentMode  );
    ui->spnObrazecDiameter ->setValue (Params.ObrazecDiameter );
    ui->spnObrazecHeight   ->setValue (Params.ObrazecHeight   );
//  ui->spnVolumePressMpa  ->setValue (Params.ConsPressMpa);
    ui->spnVolumePressMpa_FiC  ->setValue (Params.ConsPressMpa_FiC);
    ui->spnVolumePressMpa_E50  ->setValue (Params.ConsPressMpa_E50);
    ui->edtEquipmentName   ->setText (Params.EquipmentName);

    ui->lblSkvazhinaName   ->setText (Params.SkvazhinaName);
    ui->lblDeep            ->setText (QString::number (Params.Deep));
    ui->lblGruntName       ->setText (Params.GruntName    );
    ui->lblGruntState      ->setText (Params.GruntState   );
    ui->lblIGE             ->setText (Params.IGE          );
    ui->lblExperimentSchema->setText (Params.ExperimentSchema);
    ui->lblExperimentMode  ->setText (Params.ExperimentMode  );
    ui->lblObrazecDiameter ->setText (QString::number (Params.ObrazecDiameter));
    ui->lblObrazecHeight   ->setText (QString::number (Params.ObrazecHeight  ));
//  ui->lblVolumePressMpa  ->setText (QString::number (Params.ConsPressMpa));
    ui->lblVolumePressMpa_FiC  ->setText (QString::number (Params.ConsPressMpa_FiC));
    ui->lblVolumePressMpa_E50  ->setText (QString::number (Params.ConsPressMpa_E50));
    ui->lblEquipmentName   ->setText (Params.EquipmentName);

    ui->lblGruntParamName01->setText (Params.GruntParam[0].Name );    ui->lblGruntParamName01->setText (Params.GruntParam[0].Name );
    ui->lblGruntParamName02->setText (Params.GruntParam[1].Name );
    ui->lblGruntParamName03->setText (Params.GruntParam[2].Name );
    ui->lblGruntParamName04->setText (Params.GruntParam[3].Name );
    ui->lblGruntParamName05->setText (Params.GruntParam[4].Name );
    ui->lblGruntParamName06->setText (Params.GruntParam[5].Name );
    ui->lblGruntParamName07->setText (Params.GruntParam[6].Name );
    ui->lblGruntParamName08->setText (Params.GruntParam[7].Name );
    ui->lblGruntParamName09->setText (Params.GruntParam[8].Name );
    ui->lblGruntParamName10->setText (Params.GruntParam[9].Name );

    ui->spnGruntParamValue01->setValue (Params.GruntParam[0].Value.toDouble());
    ui->spnGruntParamValue02->setValue (Params.GruntParam[1].Value.toDouble());
    ui->spnGruntParamValue03->setValue (Params.GruntParam[2].Value.toDouble());
    ui->spnGruntParamValue04->setValue (Params.GruntParam[3].Value.toDouble());
    ui->spnGruntParamValue05->setValue (Params.GruntParam[4].Value.toDouble());
    ui->spnGruntParamValue06->setValue (Params.GruntParam[5].Value.toDouble());
    ui->spnGruntParamValue07->setValue (Params.GruntParam[6].Value.toDouble());
    ui->spnGruntParamValue08->setValue (Params.GruntParam[7].Value.toDouble());
    ui->spnGruntParamValue09->setValue (Params.GruntParam[8].Value.toDouble());
    ui->spnGruntParamValue10->setValue (Params.GruntParam[9].Value.toDouble());

    ui->lblGruntParamValue01->setText (QString::number (Params.GruntParam[0].Value.toDouble()));
    ui->lblGruntParamValue02->setText (QString::number (Params.GruntParam[1].Value.toDouble()));
    ui->lblGruntParamValue03->setText (QString::number (Params.GruntParam[2].Value.toDouble()));
    ui->lblGruntParamValue04->setText (QString::number (Params.GruntParam[3].Value.toDouble()));
    ui->lblGruntParamValue05->setText (QString::number (Params.GruntParam[4].Value.toDouble()));
    ui->lblGruntParamValue06->setText (QString::number (Params.GruntParam[5].Value.toDouble()));
    ui->lblGruntParamValue07->setText (QString::number (Params.GruntParam[6].Value.toDouble()));
    ui->lblGruntParamValue08->setText (QString::number (Params.GruntParam[7].Value.toDouble()));
    ui->lblGruntParamValue09->setText (QString::number (Params.GruntParam[8].Value.toDouble()));
    ui->lblGruntParamValue10->setText (QString::number (Params.GruntParam[9].Value.toDouble()));

    ui->chkGruntParamValue01->setChecked (Params.GruntParam[0].ValueUse);
    ui->chkGruntParamValue02->setChecked (Params.GruntParam[1].ValueUse);
    ui->chkGruntParamValue03->setChecked (Params.GruntParam[2].ValueUse);
    ui->chkGruntParamValue04->setChecked (Params.GruntParam[3].ValueUse);
    ui->chkGruntParamValue05->setChecked (Params.GruntParam[4].ValueUse);
    ui->chkGruntParamValue06->setChecked (Params.GruntParam[5].ValueUse);
    ui->chkGruntParamValue07->setChecked (Params.GruntParam[6].ValueUse);
    ui->chkGruntParamValue08->setChecked (Params.GruntParam[7].ValueUse);
    ui->chkGruntParamValue09->setChecked (Params.GruntParam[8].ValueUse);
    ui->chkGruntParamValue10->setChecked (Params.GruntParam[9].ValueUse);

    ui->chkPodpisEnabled01->setChecked (Params.Podpis[0].Enabled);
    ui->chkPodpisEnabled02->setChecked (Params.Podpis[1].Enabled);
    ui->chkPodpisEnabled03->setChecked (Params.Podpis[2].Enabled);
    ui->chkPodpisEnabled04->setChecked (Params.Podpis[3].Enabled);

    ui->edtPodpisLeftPart01->setText (Params.Podpis[0].LeftPart);
    ui->edtPodpisLeftPart02->setText (Params.Podpis[1].LeftPart);
    ui->edtPodpisLeftPart03->setText (Params.Podpis[2].LeftPart);
    ui->edtPodpisLeftPart04->setText (Params.Podpis[3].LeftPart);

    ui->edtPodpisRightPart01->setText (Params.Podpis[0].RightPart);
    ui->edtPodpisRightPart02->setText (Params.Podpis[1].RightPart);
    ui->edtPodpisRightPart03->setText (Params.Podpis[2].RightPart);
    ui->edtPodpisRightPart04->setText (Params.Podpis[3].RightPart);
}

void ReportParamsDialog_OLD :: GetData (TReportParams_OLD &argParams)
{
    argParams = Params;
}

void ReportParamsDialog_OLD :: SlotOkPressed (QAbstractButton *argBut)
{
    if (ui->buttonBox->standardButton(argBut) == QDialogButtonBox::Ok)
    {
        SaveData ();
        if (MakeReport ()) accept ();
    }
    else
    {
        reject ();
    }
}

void ReportParamsDialog_OLD :: SaveData ()
{
    Params.LogoImagePath    = ui->edtLogoImagePath   ->text  ();
    Params.ProtocolNo       = ui->edtProtocolNo      ->text  ();
    Params.LaborNo          = ui->edtLaborNo         ->text  ();
    Params.Zakazchik        = ui->edtZakazchik       ->text  ();
    Params.ObjectName       = ui->edtObjectName      ->text  ();

    Params.SkvazhinaName    = ui->edtSkvazhinaName   ->text  ();
    Params.Deep             = ui->spnDeep            ->value ();
    Params.GruntName        = ui->edtGruntName       ->text  ();
    Params.GruntState       = ui->edtGruntState      ->text  ();
    Params.IGE              = ui->edtIGE             ->text  ();
    Params.ExperimentSchema = ui->edtExperimentSchema->text  ();
    Params.ExperimentMode   = ui->edtExperimentMode  ->text  ();
    Params.ObrazecDiameter  = ui->spnObrazecDiameter ->value ();
    Params.ObrazecHeight    = ui->spnObrazecHeight   ->value ();
//  Params.ConsPressMpa     = ui->spnVolumePressMpa  ->value ();
    Params.ConsPressMpa_FiC = ui->spnVolumePressMpa_FiC ->value ();
    Params.ConsPressMpa_E50 = ui->spnVolumePressMpa_E50 ->value ();
    Params.EquipmentName    = ui->edtEquipmentName   ->text  ();

    Params.GruntParam[0].Name  = ui->lblGruntParamName01->text ();
    Params.GruntParam[1].Name  = ui->lblGruntParamName02->text ();
    Params.GruntParam[2].Name  = ui->lblGruntParamName03->text ();
    Params.GruntParam[3].Name  = ui->lblGruntParamName04->text ();
    Params.GruntParam[4].Name  = ui->lblGruntParamName05->text ();
    Params.GruntParam[5].Name  = ui->lblGruntParamName06->text ();
    Params.GruntParam[6].Name  = ui->lblGruntParamName07->text ();
    Params.GruntParam[7].Name  = ui->lblGruntParamName08->text ();
    Params.GruntParam[8].Name  = ui->lblGruntParamName09->text ();
    Params.GruntParam[9].Name  = ui->lblGruntParamName10->text ();

    Params.GruntParam[0].Value = QString :: number (ui->spnGruntParamValue01->value ());
    Params.GruntParam[1].Value = QString :: number (ui->spnGruntParamValue02->value ());
    Params.GruntParam[2].Value = QString :: number (ui->spnGruntParamValue03->value ());
    Params.GruntParam[3].Value = QString :: number (ui->spnGruntParamValue04->value ());
    Params.GruntParam[4].Value = QString :: number (ui->spnGruntParamValue05->value ());
    Params.GruntParam[5].Value = QString :: number (ui->spnGruntParamValue06->value ());
    Params.GruntParam[6].Value = QString :: number (ui->spnGruntParamValue07->value ());
    Params.GruntParam[7].Value = QString :: number (ui->spnGruntParamValue08->value ());
    Params.GruntParam[8].Value = QString :: number (ui->spnGruntParamValue09->value ());
    Params.GruntParam[9].Value = QString :: number (ui->spnGruntParamValue10->value ());

    Params.GruntParam[0].ValueUse = ui->chkGruntParamValue01->isChecked ();
    Params.GruntParam[1].ValueUse = ui->chkGruntParamValue02->isChecked ();
    Params.GruntParam[2].ValueUse = ui->chkGruntParamValue03->isChecked ();
    Params.GruntParam[3].ValueUse = ui->chkGruntParamValue04->isChecked ();
    Params.GruntParam[4].ValueUse = ui->chkGruntParamValue05->isChecked ();
    Params.GruntParam[5].ValueUse = ui->chkGruntParamValue06->isChecked ();
    Params.GruntParam[6].ValueUse = ui->chkGruntParamValue07->isChecked ();
    Params.GruntParam[7].ValueUse = ui->chkGruntParamValue08->isChecked ();
    Params.GruntParam[8].ValueUse = ui->chkGruntParamValue09->isChecked ();
    Params.GruntParam[9].ValueUse = ui->chkGruntParamValue10->isChecked ();

    Params.Podpis[0].Enabled = ui->chkPodpisEnabled01->isChecked ();
    Params.Podpis[1].Enabled = ui->chkPodpisEnabled02->isChecked ();
    Params.Podpis[2].Enabled = ui->chkPodpisEnabled03->isChecked ();
    Params.Podpis[3].Enabled = ui->chkPodpisEnabled04->isChecked ();

    Params.Podpis[0].LeftPart = ui->edtPodpisLeftPart01->text ();
    Params.Podpis[1].LeftPart = ui->edtPodpisLeftPart02->text ();
    Params.Podpis[2].LeftPart = ui->edtPodpisLeftPart03->text ();
    Params.Podpis[3].LeftPart = ui->edtPodpisLeftPart04->text ();

    Params.Podpis[0].RightPart = ui->edtPodpisRightPart01->text ();
    Params.Podpis[1].RightPart = ui->edtPodpisRightPart02->text ();
    Params.Podpis[2].RightPart = ui->edtPodpisRightPart03->text ();
    Params.Podpis[3].RightPart = ui->edtPodpisRightPart04->text ();

    Params.Format_PRS3_Fi  = Format_PRS3_Fi ;
    Params.Format_PRS3_C   = Format_PRS3_C  ;
    Params.Format_PRS3_E50 = Format_PRS3_E50;
    Params.Format_PRS3_Cu  = Format_PRS3_Cu ;

    Params.Format_PRS3_PUASSON  = Format_PRS3_PUASSON;
    Params.Format_PRS3_DILATAN  = Format_PRS3_DILATAN;

    Params.Format_PRS3_ConsPressMpa_FiC = Format_PRS3_ConsPressMpa_FiC;
    Params.Format_PRS3_ConsPressMpa_E50 = Format_PRS3_ConsPressMpa_E50;

    Params.Format_PRS3_ExperimentData_Pressure = Format_PRS3_ExperimentData_Pressure;

    Params.Format_CMPRS_P       = Format_CMPRS_P      ;
    Params.Format_CMPRS_Epsylon = Format_CMPRS_Epsylon;
    Params.Format_CMPRS_Eoed    = Format_CMPRS_Eoed   ;

    Params.FileFormat_Name                = FileFormat_Name              ;
    Params.FileFormat_MSWordTemplateFile  = FileFormat_MSWordTemplateFile;
    Params.FileFormat_MSExcelTemplateFile = FileFormat_MSExcelTemplateFile;

    Params.UserChoiceUsePage_FiC      = ui->chkPRS3ParamsUsePage_FiC     ->isChecked ();
    Params.UserChoiceUsePage_E50      = ui->chkPRS3ParamsUsePage_E50     ->isChecked ();
    Params.UserChoiceUsePage_Etangent = ui->chkPRS3ParamsUsePage_Etangent->isChecked ();
    Params.UserChoiceUsePage_Cu       = ui->chkPRS3ParamsUsePage_Cu      ->isChecked ();
    Params.UserChoiceUsePage_Eur      = ui->chkPRS3ParamsUsePage_Eur     ->isChecked ();
    Params.UserChoiceUsePage_Puasson  = ui->chkPRS3ParamsUsePage_Puasson ->isChecked ();
    Params.UserChoiceUsePage_Dilatan  = ui->chkPRS3ParamsUsePage_Dilatan ->isChecked ();
}

void ReportParamsDialog_OLD :: SlotLogoImagePathSelect ()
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
void ReportParamsDialog_OLD::on_btnOpen_clicked()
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
                    if (attr.name().toString() == "unit_name") {Format_PRS3_Fi.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {Format_PRS3_Fi.Precision = attr.value().toString ().toInt ();}
                }
            }
            else if (xmlReader.name () == "ValueFormat_PRS3_C")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "unit_name") {Format_PRS3_C.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {Format_PRS3_C.Precision = attr.value().toString ().toInt ();}
                }
            }
            else if (xmlReader.name () == "ValueFormat_PRS3_E50")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "unit_name") {Format_PRS3_E50.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {Format_PRS3_E50.Precision = attr.value().toString ().toInt ();}
                }
            }
            else if (xmlReader.name () == "ValueFormat_PRS3_Cu")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "unit_name") {Format_PRS3_Cu.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {Format_PRS3_Cu.Precision = attr.value().toString ().toInt ();}
                }
            }
            else if (xmlReader.name () == "ValueFormat_PRS3_PUASSON")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "unit_name") {Format_PRS3_PUASSON.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {Format_PRS3_PUASSON.Precision = attr.value().toString ().toInt ();}
                }
            }
            else if (xmlReader.name () == "ValueFormat_PRS3_ConsPressMpa_FiC")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "unit_name") {Format_PRS3_ConsPressMpa_FiC.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {Format_PRS3_ConsPressMpa_FiC.Precision = attr.value().toString ().toInt ();}
                }
            }
            else if (xmlReader.name () == "ValueFormat_PRS3_ConsPressMpa_E50")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "unit_name") {Format_PRS3_ConsPressMpa_E50.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {Format_PRS3_ConsPressMpa_E50.Precision = attr.value().toString ().toInt ();}
                }
            }
            else if (xmlReader.name () == "ValueFormat_PRS3_ExperimentData_Pressure")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "unit_name") {Format_PRS3_ExperimentData_Pressure.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {Format_PRS3_ExperimentData_Pressure.Precision = attr.value().toString ().toInt ();}
                }
            }
            else if (xmlReader.name () == "ValueFormat_PRS3_DILATAN")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "unit_name") {Format_PRS3_DILATAN.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {Format_PRS3_DILATAN.Precision = attr.value().toString ().toInt ();}
                }
            }

            // Считываеются теги с форматами вывода величин данных CMPRS
            else if (xmlReader.name () == "ValueFormat_CMPRS_P")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "unit_name") {Format_CMPRS_P.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {Format_CMPRS_P.Precision = attr.value().toString ().toInt ();}
                }
            }
            else if (xmlReader.name () == "ValueFormat_CMPRS_Epsylon")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "unit_name") {Format_CMPRS_Epsylon.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {Format_CMPRS_Epsylon.Precision = attr.value().toString ().toInt ();}
                }
            }
            else if (xmlReader.name () == "ValueFormat_CMPRS_Eoed")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "unit_name") {Format_CMPRS_Eoed.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {Format_CMPRS_Eoed.Precision = attr.value().toString ().toInt ();}
                }
            }

            // Считываеются теги с описаниями формата результирующего файла отчёта
//          else if (xmlReader.name () == "FileFormat")
            else if (xmlReader.name () == "FileFormat_PRS3")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "name"                 ) {FileFormat_Name                = attr.value().toString ();}
                    if (attr.name().toString() == "msword_template_file" ) {FileFormat_MSWordTemplateFile  = attr.value().toString ();}
                    if (attr.name().toString() == "msexcel_template_file") {FileFormat_MSExcelTemplateFile = attr.value().toString ();}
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

//  ReportFileExtension = GetExtensionFromFileFormat (FileFormat_Name, FileFormat_MSWordTemplateFile);
    ReportFileExtension = GetExtensionFromFileFormat ();
    ReportFileName = MakeNewReportFileName ();
    ShowReportFileName ();
}

/*------------------------------------------------------------------*/
/*           Сохранение настроек отчёта в файл формата XML          */
/*------------------------------------------------------------------*/
void ReportParamsDialog_OLD :: on_btnSave_clicked ()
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

    SaveData ();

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
    xmlWriter.writeAttribute    ("value", Params.LogoImagePath);
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("ProtocolNo"   );  // Записывается тег с номером протокола
    xmlWriter.writeAttribute    ("value", Params.ProtocolNo);
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("LaborNo");        // Записывается тег с лабораторным номером
    xmlWriter.writeAttribute    ("value", Params.LaborNo);
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("Zakazchik");      // Записывается тег с наименованием заказчика
    xmlWriter.writeAttribute    ("value", Params.Zakazchik);
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("ObjectName");     // Записывается тег с названием объекта
    xmlWriter.writeAttribute    ("value", Params.ObjectName);
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("SkvazhinaName");  // Записывается тег с названием скважины
    xmlWriter.writeAttribute    ("value", Params.SkvazhinaName);
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("GruntName");      // Записывается тег с названием типа грунта
    xmlWriter.writeAttribute    ("value", Params.GruntName);
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("GruntState");     // Записывается тег с описанием состояния грунта
    xmlWriter.writeAttribute    ("value", Params.GruntState);
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("EquipmentName");  // Записывается тег с названием оборудования
    xmlWriter.writeAttribute    ("value", Params.EquipmentName);
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("ConsPressMpa");   // Записывается тег со значением давления консолидации
    xmlWriter.writeAttribute    ("value", QString ("for FiC: ") + QString :: number (Params.ConsPressMpa_FiC) + " , for E50: " + QString :: number (Params.ConsPressMpa_E50));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("Deep"        );   // Записывается тег со значением глубины взятия пробы
    xmlWriter.writeAttribute    ("value", QString :: number (Params.Deep));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    // записываем теги с форматами вывода величин данных PRS3
    xmlWriter.writeStartElement ("ValueFormat_PRS3_Fi");
    xmlWriter.writeAttribute    ("unit_name", Params.Format_PRS3_Fi.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (Params.Format_PRS3_Fi.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("ValueFormat_PRS3_C");
    xmlWriter.writeAttribute    ("unit_name", Params.Format_PRS3_C.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (Params.Format_PRS3_C.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("ValueFormat_PRS3_E50");
    xmlWriter.writeAttribute    ("unit_name", Params.Format_PRS3_E50.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (Params.Format_PRS3_E50.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("ValueFormat_PRS3_Cu");
    xmlWriter.writeAttribute    ("unit_name", Params.Format_PRS3_Cu.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (Params.Format_PRS3_Cu.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("ValueFormat_PRS3_PUASSON");
    xmlWriter.writeAttribute    ("unit_name", Params.Format_PRS3_PUASSON.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (Params.Format_PRS3_PUASSON.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("ValueFormat_PRS3_ConsPressMpa_FiC");
    xmlWriter.writeAttribute    ("unit_name", Params.Format_PRS3_ConsPressMpa_FiC.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (Params.Format_PRS3_ConsPressMpa_FiC.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("ValueFormat_PRS3_ConsPressMpa_E50");
    xmlWriter.writeAttribute    ("unit_name", Params.Format_PRS3_ConsPressMpa_E50.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (Params.Format_PRS3_ConsPressMpa_E50.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("ValueFormat_PRS3_ExperimentData_Pressure");
    xmlWriter.writeAttribute    ("unit_name", Params.Format_PRS3_ExperimentData_Pressure.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (Params.Format_PRS3_ExperimentData_Pressure.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("ValueFormat_PRS3_DILATAN");
    xmlWriter.writeAttribute    ("unit_name", Params.Format_PRS3_DILATAN.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (Params.Format_PRS3_DILATAN.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    // записываем теги с форматами вывода величин данных CMPRS
    xmlWriter.writeStartElement ("ValueFormat_CMPRS_Fi");
    xmlWriter.writeAttribute    ("unit_name", Params.Format_CMPRS_P.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (Params.Format_CMPRS_P.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("ValueFormat_CMPRS_C");
    xmlWriter.writeAttribute    ("unit_name", Params.Format_CMPRS_Epsylon.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (Params.Format_CMPRS_Epsylon.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("ValueFormat_CMPRS_E50");
    xmlWriter.writeAttribute    ("unit_name", Params.Format_CMPRS_Eoed.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (Params.Format_CMPRS_Eoed.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    // записываем теги с описаниями формата результирующего файла отчёта
//  xmlWriter.writeStartElement ("FileFormat");
    xmlWriter.writeStartElement ("FileFormat_PRS3");
    xmlWriter.writeAttribute    ("name"                 , Params.FileFormat_Name               );
    xmlWriter.writeAttribute    ("msword_template_file" , Params.FileFormat_MSWordTemplateFile );
    xmlWriter.writeAttribute    ("msexcel_template_file", Params.FileFormat_MSExcelTemplateFile);
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    // Записываются теги числовых параметров грунта (всего 10 параметров в отчёте)
    for (int i=0; i<10; i++)
    {
        xmlWriter.writeStartElement (QString ("GruntParam") + QString::number(i));
        xmlWriter.writeAttribute    ("name" , Params.GruntParam[i].Name );
        xmlWriter.writeAttribute    ("value", Params.GruntParam[i].Value);
        xmlWriter.writeAttribute    ("value_use", ((Params.GruntParam[i].ValueUse) ? "true" : "false"));
        xmlWriter.writeEndElement   ();                 // Тег закрывается
    }

    // Записываются теги параметров подписи (всего максимум 4 подписи в отчёте)
    for (int i=0; i<4; i++)
    {
        xmlWriter.writeStartElement (QString ("Podpis") + QString::number(i));
        xmlWriter.writeAttribute    ("enabled"   , ((Params.Podpis[i].Enabled) ? "true" : "false"));
        xmlWriter.writeAttribute    ("left_part" , Params.Podpis[i].LeftPart );
        xmlWriter.writeAttribute    ("right_part", Params.Podpis[i].RightPart);
        xmlWriter.writeEndElement   ();                 // Тег закрывается
    }

    /* Закрывается тег первого элемента */
    xmlWriter.writeEndElement ();
    /* Завершается запись в алемент */
    xmlWriter.writeEndDocument ();
    file.close ();   // Закрывается файл
}






/*------------------------------------------------------------------*/
void ReportParamsDialog_OLD :: SlotParamName01Change ()
{
    ReportParamsGruntParamNameDialog *pDlg = new ReportParamsGruntParamNameDialog (this);
    pDlg->SetParamName (ui->lblGruntParamName01->text());
    if (pDlg->exec() == QDialog :: Accepted)
    {
        ui->lblGruntParamName01->setText (pDlg->GetParamName());
    }
}
void ReportParamsDialog_OLD :: SlotParamName02Change ()
{
    ReportParamsGruntParamNameDialog *pDlg = new ReportParamsGruntParamNameDialog (this);
    pDlg->SetParamName (ui->lblGruntParamName02->text());
    if (pDlg->exec() == QDialog :: Accepted)
    {
        ui->lblGruntParamName02->setText (pDlg->GetParamName());
    }
}
void ReportParamsDialog_OLD :: SlotParamName03Change ()
{
    ReportParamsGruntParamNameDialog *pDlg = new ReportParamsGruntParamNameDialog (this);
    pDlg->SetParamName (ui->lblGruntParamName03->text());
    if (pDlg->exec() == QDialog :: Accepted)
    {
        ui->lblGruntParamName03->setText (pDlg->GetParamName());
    }
}
void ReportParamsDialog_OLD :: SlotParamName04Change ()
{
    ReportParamsGruntParamNameDialog *pDlg = new ReportParamsGruntParamNameDialog (this);
    pDlg->SetParamName (ui->lblGruntParamName04->text());
    if (pDlg->exec() == QDialog :: Accepted)
    {
        ui->lblGruntParamName04->setText (pDlg->GetParamName());
    }
}
void ReportParamsDialog_OLD :: SlotParamName05Change ()
{
    ReportParamsGruntParamNameDialog *pDlg = new ReportParamsGruntParamNameDialog (this);
    pDlg->SetParamName (ui->lblGruntParamName05->text());
    if (pDlg->exec() == QDialog :: Accepted)
    {
        ui->lblGruntParamName05->setText (pDlg->GetParamName());
    }
}
void ReportParamsDialog_OLD :: SlotParamName06Change ()
{
    ReportParamsGruntParamNameDialog *pDlg = new ReportParamsGruntParamNameDialog (this);
    pDlg->SetParamName (ui->lblGruntParamName06->text());
    if (pDlg->exec() == QDialog :: Accepted)
    {
        ui->lblGruntParamName06->setText (pDlg->GetParamName());
    }
}
void ReportParamsDialog_OLD :: SlotParamName07Change ()
{
    ReportParamsGruntParamNameDialog *pDlg = new ReportParamsGruntParamNameDialog (this);
    pDlg->SetParamName (ui->lblGruntParamName07->text());
    if (pDlg->exec() == QDialog :: Accepted)
    {
        ui->lblGruntParamName07->setText (pDlg->GetParamName());
    }
}
void ReportParamsDialog_OLD :: SlotParamName08Change ()
{
    ReportParamsGruntParamNameDialog *pDlg = new ReportParamsGruntParamNameDialog (this);
    pDlg->SetParamName (ui->lblGruntParamName08->text());
    if (pDlg->exec() == QDialog :: Accepted)
    {
        ui->lblGruntParamName08->setText (pDlg->GetParamName());
    }
}
void ReportParamsDialog_OLD :: SlotParamName09Change ()
{
    ReportParamsGruntParamNameDialog *pDlg = new ReportParamsGruntParamNameDialog (this);
    pDlg->SetParamName (ui->lblGruntParamName09->text());
    if (pDlg->exec() == QDialog :: Accepted)
    {
        ui->lblGruntParamName09->setText (pDlg->GetParamName());
    }
}
void ReportParamsDialog_OLD :: SlotParamName10Change ()
{
    ReportParamsGruntParamNameDialog *pDlg = new ReportParamsGruntParamNameDialog (this);
    pDlg->SetParamName (ui->lblGruntParamName10->text());
    if (pDlg->exec() == QDialog :: Accepted)
    {
        ui->lblGruntParamName10->setText (pDlg->GetParamName());
    }
}
/*------------------------------------------------------------------*/
QString ReportParamsDialog_OLD :: MakeNewReportFileName ()
{
//  ClearError ();

//  QFileInfo src_file_info (ExtSourceName);

    // нахождение имени, под которым будет сохранён файл
    // имена файлов имеют вид YYYYMMDDNNNN.xxx.zzz, где
    // YYYY - текущий год
    // MM   - текущий месяц
    // DD   - текущий день
    // NNNN - порядковый номер файла среди файлов, добавленных в текущем дне
    // xxx  - расширение исходного файла (например, csv)
    // zzz  - расширение документа (pdf, docx, doc, xlsx, xls и т.д.)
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
    if (TDataManager::ReportParams.ReportsDirName.isEmpty())
    {
//      SetError ("Не удалось сформировать имя файла отчёта\nКод ошибки: 1800:0001");
        return QString ();
    }
    QString db_dir = TDataManager::ReportParams.ReportsDirName;
*/
    // первоначально порядковый номер устанавливаем в 1
    number = 1;
    // получаем текущий путь и "открываем" папку
    QDir        dir (TDataManager::ReportParams_OLD.ReportsDir);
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

    // окончательно формируем имя нового файла в хранилище отчётов
    // (включая полный путь и расширение pdf, docx, doc, xlsx, xls и т.д.)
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
QString ReportParamsDialog_OLD :: ReportFullFileName ()
{
    QString report_dir_name = TDataManager::ReportParams_OLD.ReportsDir.absolutePath ();
    if (report_dir_name.right(1) != "/") report_dir_name = report_dir_name + "/";
    return report_dir_name + ReportFileName;
}
/*------------------------------------------------------------------*/
QString ReportParamsDialog_OLD :: GetReportFileName ()
{
    QFileInfo file_info (ReportFileName);
    QString filename = file_info.fileName();
    return filename;
}
/*------------------------------------------------------------------*/


void ReportParamsDialog_OLD :: on_btnTest_clicked ()
{
    TReportParams_OLD report_params;

    SaveData ();
    GetData (report_params);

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
    report_params.ParentWidget = this;
    tmp_result = ReportToFile (report_params, filename, TDataManager::ReportParams_OLD.MakePageFiC, TDataManager::ReportParams_OLD.MakePageE50);
    if (tmp_result) QDesktopServices::openUrl(QUrl(QString("file:///") + filename, QUrl::TolerantMode));
//  return tmp_result;
}

/*------------------------------------------------------------------*/
void ReportParamsDialog_OLD::on_btnValueFormat_clicked()
{
    TDialog_ReportParamsValueFormat *p_dlg = new TDialog_ReportParamsValueFormat (this);

    p_dlg->SetPRS3_Format_Fi  (Format_PRS3_Fi );
    p_dlg->SetPRS3_Format_C   (Format_PRS3_C  );
    p_dlg->SetPRS3_Format_E50 (Format_PRS3_E50);
    p_dlg->SetPRS3_Format_Cu  (Format_PRS3_Cu );
    p_dlg->SetPRS3_Format_PUASSON  (Format_PRS3_PUASSON);
    p_dlg->SetPRS3_Format_DILATAN  (Format_PRS3_DILATAN);

    p_dlg->SetPRS3_Format_ConsPressMpa_FiC (Format_PRS3_ConsPressMpa_FiC);
    p_dlg->SetPRS3_Format_ConsPressMpa_E50 (Format_PRS3_ConsPressMpa_E50);

    p_dlg->SetPRS3_Format_ExperimentData_Pressure (Format_PRS3_ExperimentData_Pressure);

    p_dlg->HideAllGroups ();
    p_dlg->SetVisibleGroup_Prs3  (true );

    if (p_dlg->exec() == QDialog :: Accepted)
    {
        Format_PRS3_Fi  = p_dlg->GetPRS3_Format_Fi  ();
        Format_PRS3_C   = p_dlg->GetPRS3_Format_C   ();
        Format_PRS3_E50 = p_dlg->GetPRS3_Format_E50 ();
        Format_PRS3_Cu  = p_dlg->GetPRS3_Format_Cu  ();
        Format_PRS3_PUASSON = p_dlg->GetPRS3_Format_PUASSON ();
        Format_PRS3_DILATAN = p_dlg->GetPRS3_Format_DILATAN ();

        Format_PRS3_ConsPressMpa_FiC = p_dlg->GetPRS3_Format_ConsPressMpa_FiC ();
        Format_PRS3_ConsPressMpa_E50 = p_dlg->GetPRS3_Format_ConsPressMpa_E50 ();

        Format_PRS3_ExperimentData_Pressure = p_dlg->GetPRS3_Format_ExperimentData_Pressure ();
    }
}
/*------------------------------------------------------------------*/

void ReportParamsDialog_OLD::on_btnFileFormat_clicked()
{
    TDialog_ReportParamsFileFormat *p_dlg = new TDialog_ReportParamsFileFormat (this);

    p_dlg->SetSelectedFormat      (FileFormat_Name               );
    p_dlg->SetMSWordTemplateFile  (FileFormat_MSWordTemplateFile );
    p_dlg->SetMSExcelTemplateFile (FileFormat_MSExcelTemplateFile);

    if (p_dlg->exec() == QDialog :: Accepted)
    {
        FileFormat_Name                = p_dlg->GetSelectedFormat      ();
        FileFormat_MSWordTemplateFile  = p_dlg->GetMSWordTemplateFile  ();
        FileFormat_MSExcelTemplateFile = p_dlg->GetMSExcelTemplateFile ();

//      ReportFileExtension = p_dlg->GetExtensionFromFileFormat ();
        ReportFileExtension = GetExtensionFromFileFormat ();
        ReportFileName = MakeNewReportFileName ();
        ShowReportFileName ();
    }
//  qDebug () << "file_format = " << FileFormat_Name << ", ms_word_template_file = " << FileFormat_MSWordTemplateFile;
}
/*------------------------------------------------------------------*/
QString ReportParamsDialog_OLD :: GetExtensionFromFileFormat (/*QString FormatName, QString TemplateFileName*/)
{
    QString extension = "";

    QString format_name = FileFormat_Name;
    QString template_filename = "";

    // расширение файла в зависимости от выбранного формата
    if (0);
    else if (format_name == QString ("Pdf"   )) extension = "pdf";
    else if (format_name == QString ("MSWord"))
    {
        template_filename = FileFormat_MSWordTemplateFile;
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
        template_filename = FileFormat_MSExcelTemplateFile;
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
void ReportParamsDialog_OLD :: ShowReportFileName ()
{
    ui->edtReportFileName->setText (ReportFullFileName ());
    ui->grpFile->setTitle (QString ("Файл с отчётом (формат ") + FileFormat_Name + QString (")"));
}
/*------------------------------------------------------------------*/

