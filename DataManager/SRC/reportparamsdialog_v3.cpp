/** ************************************MakeReport*****************************
 ** @file    reportparamsdialog_v3.cpp
 ** @author  Kamenika-Lab
 ** @version 0.2
 ** @date    first commit: 02.11.2018
 ** @date    last update : 17.02.2022
 ** @brief   K-Lab.Pro: implementations for dialog to choice report
 **          parameters
 ** @details Данный диалог работает с новым вариантом выбора
 **          параметров отчёта. Данный диалог предназначен для
 **          замены старых вариантов, которые представлены в файлах
 **          reportparamsdialog.h / cpp и reportparamsdialog_v2.h / cpp,
 **          которые всё ещё используются в некоторых видах отчётов.
 **          В будущем вместо них везде должен использоваться диалог
 **          из данного файла (reportparamsdialog_v3.h / cpp).
 ** @todo D будущем нужно везде заменить использование диалогов
 **          ReportParamsDialog_OLD и ReportParamsDialog_v2 на диалог
 **          ReportParamsDialog_v3
 ********************************************************************
 ** @attention
 **
 ** <h2><center>&copy; COPYRIGHT 2017-2021 ProgressGeo</center></h2>
 ** All rights reserved
 **
 *******************************************************************/

#include "reportparamsdialog_v3.h"
#include "ui_reportparamsdialog_v3.h"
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
#include "dlg_processprs3eur.h"
#include "dlg_processprs3cu.h"
#include "dlg_processprs3dilatan.h"
#include "dlg_processcmprs.h"
#include "dlg_processhear.h"
#include "dlg_processfrozencmprs.h"
#include "dlg_processslump.h"

/*------------------------------------------------------------------*/
ReportParamsDialog_v3 :: ReportParamsDialog_v3 (QWidget *parent) :
    QDialog(parent),
    ui(new Ui::ReportParamsDialog_v3)
{
    ui->setupUi(this);
    qDebug() << Q_FUNC_INFO << "***************";

    setWindowTitle ("Параметы отчёта");

//  QObject :: connect (ui->btnMakeReport          , SIGNAL(clicked()), this, SLOT(SlotMakeReport     ()));
    QObject :: connect (ui->buttonBox             , SIGNAL(clicked(QAbstractButton*)), this, SLOT(SlotOkPressed(QAbstractButton*)));

#if 0
    QObject :: connect (ui->btnReportFileNameSelect, SIGNAL(clicked()), this, SLOT(SlotFileNameSelect ()));
#endif

    /////    QObject :: connect (ui->btnLogoImagePathSelect, SIGNAL(clicked()), this, SLOT(SlotLogoImagePathSelect()));
    QObject :: connect (ui->btnLogoImagePathSelect_2, SIGNAL(clicked()), this, SLOT(SlotLogoImagePathSelect()));

///    btnLogoImagePathSelect_2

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
//  ui->edtExperimentSchema->setVisible (false);
    ui->edtExperimentMode  ->setVisible (false);
//  ui->spnObrazecDiameter ->setVisible (false);
//  ui->spnObrazecHeight   ->setVisible (false);
//  ui->spnVolumePressMpa  ->setVisible (false);
    ui->spnVolumePressMpa_FiC->setVisible (false);
    ui->spnVolumePressMpa_E50->setVisible (false);
//  ui->edtEquipmentName   ->setVisible (false);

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

    ui->lblGruntState_Title->setVisible (false);
    ui->lblGruntState->setVisible (false);
    ui->edtGruntState->setVisible (false);

    ui->lblExperimentMode_Title->setVisible (false);
    ui->lblExperimentMode->setVisible (false);
    ui->edtExperimentMode->setVisible (false);

    ParamsCommon     .ClearData ();
    ParamsPrs3       .ClearData ();
    ParamsCmprs      .ClearData ();
    ParamsShear      .ClearData ();
    ParamsFrozenCmprs.ClearData ();
    ParamsSlump      .ClearData ();

    ShowDataCommon ();
#if 0

    // в новом варианте название имени файла отчёта формируется автоматически, а не выбирается пользователем
    ui->edtReportFileName      ->setEnabled (false);

    ui->btnReportFileNameSelect->setVisible (false);
#endif

    ReportFileExtension = "pdf"; //GetExtensionFromFileFormat ();
    ReportFileName = MakeNewReportFileName ();

#if 0

    ui->edtReportFileName->setText (ReportFullFileName ());
#endif

    // По умолчанию отчёт имеет тип CMPRS
    ReportType = reptypeCMPRS;

    QMetaObject :: invokeMethod (this, "SlotAdjustSize"    , Qt::QueuedConnection);
}

/*------------------------------------------------------------------*/
ReportParamsDialog_v3 :: ~ReportParamsDialog_v3 ()
{
    delete ui;
}

/*------------------------------------------------------------------*/
void ReportParamsDialog_v3 :: SetMainObject (TDataManager *argpMainObject)
{
    // инициализируется ссылка на DataManager (она пригодится много раз)
    pMainObject = argpMainObject;
    if (pMainObject == 0) return;
    ReportsDir = pMainObject->GetReportsDir ();

#if 0
    ui->edtReportFileName->setText (ReportFullFileName ());
#endif

    return;
}
/*------------------------------------------------------------------*/
void ReportParamsDialog_v3 :: SetProbaDataModel (QAbstractItemModel *pModel)
{
    pProbaDataModel = pModel;
    if (pProbaDataModel == 0) return;

    // считывание из модели данных по пробе (монолиту)
    TDBTableRecordProba proba;
    QVariant v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROBA_DATA);
    proba = v.value <TDBTableRecordProba> ();

    // заполнение общих параметров по данным пробы
    ParamsCommon.LaborNo       = proba.PROBA_NAME;
    ParamsCommon.Zakazchik     = proba.SKVAZHINA_DATA.OBJECT_DATA.DESCRIPTION; // !!!ATT!!! временно вместо названия Заказчика по умолчанию используется описание объекта
//  ParamsCommon.ObjectName    = proba.SKVAZHINA_DATA.OBJECT_DATA.NAME;
//  ParamsCommon.SkvazhinaName = proba.SKVAZHINA_DATA.NAME;
    ParamsCommon.ObjectName    = proba.SKVAZHINA_DATA.OBJECT_DATA.NAME + "    " + proba.SKVAZHINA_DATA.OBJECT_DATA.DESCRIPTION;
    ParamsCommon.SkvazhinaName = proba.SKVAZHINA_DATA.NAME             + "    " + proba.SKVAZHINA_DATA.DESCRIPTION;
    ParamsCommon.Deep          = proba.DEEP;
    ParamsCommon.GruntName     = Soil::nameByTypeID (proba.GRUNT_TYPE);
//  ParamsCommon.GruntState    = ProcessDataForObrazcy[0].GruntState;
    ParamsCommon.IGE           = QString::number (proba.IGE_NO);
    // Ro_s
    ParamsCommon.GruntParam[0].Value    = QString::number (proba.RO_S).replace (".", ",");
    // Ro
    ParamsCommon.GruntParam[1].Value    = QString::number (proba.RO  ).replace (".", ",");
    // Ro_d
    ParamsCommon.GruntParam[2].Value    = QString::number (proba.RO_D).replace (".", ",");
    // n
    ParamsCommon.GruntParam[3].Value    = QString::number (proba.PORIST_N).replace (".", ",");
    // e
    ParamsCommon.GruntParam[4].Value    = QString::number (proba.PORIST_E).replace (".", ",");
    // W
    ParamsCommon.GruntParam[5].Value    = QString::number (proba.WLAZHN_W).replace (".", ",");
    // S_r
//  ParamsCommon.GruntParam[6].Value    = "";
//  ParamsCommon.GruntParam[6].Value    = QString::number (proba.GetS_r(), 'g', 2).replace (".", ",");
    ParamsCommon.GruntParam[6].Value    = (TVoidValueWork::HasValue (proba.GetS_r())) ? QString::number (proba.GetS_r(), 'g', 2).replace (".", ",") : "-";
    // I_r
    ParamsCommon.GruntParam[7].Value    = QString::number (proba.PLAST_IP).replace (".", ",");
    // I_L
    // Для данного параметра требуется выводить текст "<0" еслм значение отрицательное (заказчик Анна из Анапы, 23.07.2021 г.)
//  ParamsCommon.GruntParam[8].Value    = QString::number (proba.PLAST_IL).replace (".", ",");
    ParamsCommon.GruntParam[8].Value    = (proba.PLAST_IL >= 0.0) ? QString::number (proba.PLAST_IL).replace (".", ",") : "<0";
    // I_om
    ParamsCommon.GruntParam[9].Value    = "";

    ParamsCommon.RO       = (proba.RO       > 0.0) ? QString::number (proba.RO      ).replace (".", ",") : QString ("");
    ParamsCommon.RO_S     = (proba.RO_S     > 0.0) ? QString::number (proba.RO_S    ).replace (".", ",") : QString ("");
    ParamsCommon.RO_D     = (proba.RO_D     > 0.0) ? QString::number (proba.RO_D    ).replace (".", ",") : QString ("");

    ParamsCommon.PORIST_E = (proba.PORIST_E > 0.0) ? QString::number (proba.PORIST_E).replace (".", ",") : QString ("");
    ParamsCommon.PORIST_N = (proba.PORIST_N > 0.0) ? QString::number (proba.PORIST_N).replace (".", ",") : QString ("");
    ParamsCommon.PORIST_E = (proba.PORIST_E > 0.0) ? QString::number (proba.PORIST_E).replace (".", ",") : QString ("");
/*
//  ParamsCommon.GruntParam_Sr           .Value = QString ("");
    ParamsCommon.GruntParam_Sr           .Value = (proba.GetS_r()      > 0.0) ? QString::number (proba.GetS_r()     ) : QString ("");
    ParamsCommon.WLAZHN_NATUR     .Value = (proba.WLAZHN_W      > 0.0) ? QString::number (proba.WLAZHN_W     ) : QString ("");
    ParamsCommon.GruntParam_Wlazhn_Wl    .Value = QString ("");
    ParamsCommon.GruntParam_Wlazhn_Wp    .Value = QString ("");
*/
    // !!!ATT!!! По сведениям Евгения Ерёмина (Горизонт), влажность на границах текучести и раскатывания -
    //           это и есть пределы пластичности на соответствующих границах
    ParamsCommon.WLAZHN_NATUR  = (proba.WLAZHN_W     > 0.0) ? QString::number (proba.WLAZHN_W    ).replace (".", ",") : QString ("");
    ParamsCommon.WLAZHN_TEKUCH = (proba.PLAST_GR_TEK > 0.0) ? QString::number (proba.PLAST_GR_TEK).replace (".", ",") : QString ("");
    ParamsCommon.WLAZHN_RASKAT = (proba.PLAST_GR_RAS > 0.0) ? QString::number (proba.PLAST_GR_RAS).replace (".", ",") : QString ("");

    ParamsCommon.PLAST_IP = (proba.PLAST_IP > 0.0) ? QString::number (proba.PLAST_IP).replace (".", ",") : QString ("");
    ParamsCommon.PLAST_IL = (proba.PLAST_IL > 0.0) ? QString::number (proba.PLAST_IL).replace (".", ",") : QString ("");

    ParamsCommon.SKALN_SIGMA_SZH  = (proba.SKALN_SIGMA_SZH  > 0.0) ? QString::number (proba.SKALN_SIGMA_SZH ).replace (".", ",") : QString ("");
    ParamsCommon.SKALN_SIGMA_RAST = (proba.SKALN_SIGMA_RAST > 0.0) ? QString::number (proba.SKALN_SIGMA_RAST).replace (".", ",") : QString ("");

    ParamsCommon.GRAN_P10      = (proba.GRAN_P10      > 0.0) ? QString::number (proba.GRAN_P10     ).replace (".", ",") : QString ("");
    ParamsCommon.GRAN_10_5     = (proba.GRAN_10_5     > 0.0) ? QString::number (proba.GRAN_10_5    ).replace (".", ",") : QString ("");
    ParamsCommon.GRAN_5_2      = (proba.GRAN_5_2      > 0.0) ? QString::number (proba.GRAN_5_2     ).replace (".", ",") : QString ("");
    ParamsCommon.GRAN_2_1      = (proba.GRAN_2_1      > 0.0) ? QString::number (proba.GRAN_2_1     ).replace (".", ",") : QString ("");
    ParamsCommon.GRAN_1_05     = (proba.GRAN_1_05     > 0.0) ? QString::number (proba.GRAN_1_05    ).replace (".", ",") : QString ("");
    ParamsCommon.GRAN_05_025   = (proba.GRAN_05_025   > 0.0) ? QString::number (proba.GRAN_05_025  ).replace (".", ",") : QString ("");
    ParamsCommon.GRAN_025_01   = (proba.GRAN_025_01   > 0.0) ? QString::number (proba.GRAN_025_01  ).replace (".", ",") : QString ("");
    ParamsCommon.GRAN_01_005   = (proba.GRAN_01_005   > 0.0) ? QString::number (proba.GRAN_01_005  ).replace (".", ",") : QString ("");
    ParamsCommon.GRAN_005_001  = (proba.GRAN_005_001  > 0.0) ? QString::number (proba.GRAN_005_001 ).replace (".", ",") : QString ("");
    ParamsCommon.GRAN_001_0005 = (proba.GRAN_001_0005 > 0.0) ? QString::number (proba.GRAN_001_0005).replace (".", ",") : QString ("");
    ParamsCommon.GRAN_m0005    = (proba.GRAN_m0005    > 0.0) ? QString::number (proba.GRAN_m0005   ).replace (".", ",") : QString ("");

    ShowDataCommon ();
}
/*------------------------------------------------------------------*/



void ReportParamsDialog_v3 :: ShowDataCommon (/*TReportParamsCommon &argParams*/)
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
//  ui->edtExperimentSchema->setText  ("?????");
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
//  ui->lblExperimentSchema->setText ("?????");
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

    ui->spnGruntParamValue01->setValue (ParamsCommon.GruntParam[0].Value.replace(",", ".").toDouble());
    ui->spnGruntParamValue02->setValue (ParamsCommon.GruntParam[1].Value.replace(",", ".").toDouble());
    ui->spnGruntParamValue03->setValue (ParamsCommon.GruntParam[2].Value.replace(",", ".").toDouble());
    ui->spnGruntParamValue04->setValue (ParamsCommon.GruntParam[3].Value.replace(",", ".").toDouble());
    ui->spnGruntParamValue05->setValue (ParamsCommon.GruntParam[4].Value.replace(",", ".").toDouble());
    ui->spnGruntParamValue06->setValue (ParamsCommon.GruntParam[5].Value.replace(",", ".").toDouble());
    ui->spnGruntParamValue07->setValue (ParamsCommon.GruntParam[6].Value.replace(",", ".").toDouble());
    ui->spnGruntParamValue08->setValue (ParamsCommon.GruntParam[7].Value.replace(",", ".").toDouble());
    ui->spnGruntParamValue09->setValue (ParamsCommon.GruntParam[8].Value.replace(",", ".").toDouble());
    ui->spnGruntParamValue10->setValue (ParamsCommon.GruntParam[9].Value.replace(",", ".").toDouble());

    ui->lblGruntParamValue01->setText (QString::number (ParamsCommon.GruntParam[0].Value.replace(",", ".").toDouble()));
    ui->lblGruntParamValue02->setText (QString::number (ParamsCommon.GruntParam[1].Value.replace(",", ".").toDouble()));
    ui->lblGruntParamValue03->setText (QString::number (ParamsCommon.GruntParam[2].Value.replace(",", ".").toDouble()));
    ui->lblGruntParamValue04->setText (QString::number (ParamsCommon.GruntParam[3].Value.replace(",", ".").toDouble()));
    ui->lblGruntParamValue05->setText (QString::number (ParamsCommon.GruntParam[4].Value.replace(",", ".").toDouble()));
    ui->lblGruntParamValue06->setText (QString::number (ParamsCommon.GruntParam[5].Value.replace(",", ".").toDouble()));
    ui->lblGruntParamValue07->setText (QString::number (ParamsCommon.GruntParam[6].Value.replace(",", ".").toDouble()));
    ui->lblGruntParamValue08->setText (QString::number (ParamsCommon.GruntParam[7].Value.replace(",", ".").toDouble()));
    ui->lblGruntParamValue09->setText (QString::number (ParamsCommon.GruntParam[8].Value.replace(",", ".").toDouble()));
    ui->lblGruntParamValue10->setText (QString::number (ParamsCommon.GruntParam[9].Value.replace(",", ".").toDouble()));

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
/*------------------------------------------------------------------*/
bool ReportParamsDialog_v3 :: MakeReport ()
{

#if 0

//  qDebug () << "ReportParamsDialog_v3 / MakeReport / 1.0.0";

    StoreUsersChoice_ParamsCommon ();

//  qDebug () << "ReportParamsDialog_v3 / MakeReport / 2.0.0";

    ReportFileName = "";

    QString filename;
    filename = ui->edtReportFileName->text ();


//  qDebug () << "ReportParamsDialog_v3 / MakeReport / 3.0.0";

    if ((filename == "") || (filename.isEmpty ())) {TDataManager::ShowWrn ("Не выбрано имя для файла с отчётом (формат pdf)"); return false;}

//  qDebug () << "ReportParamsDialog_v3 / MakeReport / 4.0.0";

    PrepareReportParamsPrs3        ();
    PrepareReportParamsCmprs       ();
    PrepareReportParamsShear       ();
    PrepareReportParamsFrozenCmprs ();
    PrepareReportParamsSlump       ();

//  qDebug () << "ReportParamsDialog_v3 / MakeReport / 5.0.0";

    // установка признаков включения в отчёт различных страниц (для формата pdf)
    ParamsPrs3.UserChoiceUsePage_FiC      = ui->chkPRS3ParamsUsePage_FiC     ->isChecked ();
    ParamsPrs3.UserChoiceUsePage_Etangent = ui->chkPRS3ParamsUsePage_Etangent->isChecked ();
    ParamsPrs3.UserChoiceUsePage_E50      = ui->chkPRS3ParamsUsePage_E50     ->isChecked ();
    ParamsPrs3.UserChoiceUsePage_Eur      = ui->chkPRS3ParamsUsePage_Eur     ->isChecked ();
    ParamsPrs3.UserChoiceUsePage_Cu       = ui->chkPRS3ParamsUsePage_Cu      ->isChecked ();
    ParamsPrs3.UserChoiceUsePage_Puasson  = ui->chkPRS3ParamsUsePage_Puasson ->isChecked ();
    ParamsPrs3.UserChoiceUsePage_Dilatan  = ui->chkPRS3ParamsUsePage_Dilatan ->isChecked ();

//  qDebug () << "ReportParamsDialog_v3 / MakeReport / 6.0.0";

    bool tmp_result = false;

    TReportToFile report;
    report.SetFileName (filename);
    report.SetReportParamsCommon      (&(ParamsCommon     ));
    report.SetReportParamsPrs3        (&(ParamsPrs3       ));
    report.SetReportParamsCmprs       (&(ParamsCmprs      ));
    report.SetReportParamsShear       (&(ParamsShear      ));
    report.SetReportParamsFrozenCmprs (&(ParamsFrozenCmprs));
    report.SetReportParamsSlump       (&(ParamsSlump      ));
    report.SetParentWidget (this);

//  qDebug () << "ReportParamsDialog_v3 / MakeReport / 7.0.0";

    switch (ReportType)
    {
//    case reptypePRS3:
//      tmp_result = report.Prs3_FCE ();
//      break;
      case reptypePRS3_FCE:

//      qDebug () << "ReportParamsDialog_v3 / MakeReport / 7.1.0";

        tmp_result = report.Prs3_FCE ();

//      qDebug () << "ReportParamsDialog_v3 / MakeReport / 7.1.1" << "tmp_result = " << tmp_result;

        break;
      case reptypePRS3_FC:

//      qDebug () << "ReportParamsDialog_v3 / MakeReport / 7.2.0";

        tmp_result = report.Prs3_FC  ();

//      qDebug () << "ReportParamsDialog_v3 / MakeReport / 7.2.1" << "tmp_result = " << tmp_result;

        break;
      case reptypePRS3_E:

//      qDebug () << "ReportParamsDialog_v3 / MakeReport / 7.3.0";

        tmp_result = report.Prs3_E   ();

//      qDebug () << "ReportParamsDialog_v3 / MakeReport / 7.3.1" << "tmp_result = " << tmp_result;

        break;
      case reptypePRS3:

//      qDebug () << "ReportParamsDialog_v3 / MakeReport / 7.4.0";
        {
        bool chk_prs3_pdf_page_selected = CheckForPrs3PdfSomePageSelected ();
        if (!chk_prs3_pdf_page_selected) break;
        }
//      qDebug () << "ReportParamsDialog_v3 / MakeReport / 7.4.1";

        tmp_result = report.Prs3 ();

//      qDebug () << "ReportParamsDialog_v3 / MakeReport / 7.4.4" << "tmp_result = " << tmp_result;

        break;
      case reptypePRS3_COMBO:

//      qDebug () << "ReportParamsDialog_v3 / MakeReport / 7.5.0";
        {
        bool chk_prs3_pdf_page_selected = CheckForPrs3PdfSomePageSelected ();
        if (!chk_prs3_pdf_page_selected) break;
        }
//      qDebug () << "ReportParamsDialog_v3 / MakeReport / 7.5.1";

        tmp_result = report.Prs3 ();

//      qDebug () << "ReportParamsDialog_v3 / MakeReport / 7.5.5" << "tmp_result = " << tmp_result;

        break;
      case reptypeCMPRS:

//      qDebug () << "ReportParamsDialog_v3 / MakeReport / 7.6.0";

        tmp_result = report.Cmprs ();

//      qDebug () << "ReportParamsDialog_v3 / MakeReport / 7.6.1" << "tmp_result = " << tmp_result;

        break;
      case reptypeSHEAR:

//      qDebug () << "ReportParamsDialog_v3 / MakeReport / 7.7.0";

        tmp_result = report.Shear ();

//      qDebug () << "ReportParamsDialog_v3 / MakeReport / 7.7.1" << "tmp_result = " << tmp_result;

        break;
      case reptypeFROZENCMPRS:

//      qDebug () << "ReportParamsDialog_v3 / MakeReport / 7.8.0";

        tmp_result = report.FrozenCmprs ();

//      qDebug () << "ReportParamsDialog_v3 / MakeReport / 7.8.1" << "tmp_result = " << tmp_result;

        break;
      case reptypeSLUMP:

//      qDebug () << "ReportParamsDialog_v3 / MakeReport / 7.9.0";

        tmp_result = report.Slump ();

//      qDebug () << "ReportParamsDialog_v3 / MakeReport / 7.9.1" << "tmp_result = " << tmp_result;

        break;
      default:

//      qDebug () << "ReportParamsDialog_v3 / MakeReport / 7.10.0";

        tmp_result = report.Cmprs ();

//      qDebug () << "ReportParamsDialog_v3 / MakeReport / 7.10.1" << "tmp_result = " << tmp_result;

        break;
    }

//  qDebug () << "ReportParamsDialog_v3 / MakeReport / 8.0.0";

    if (tmp_result)
    {

//      qDebug () << "ReportParamsDialog_v3 / MakeReport / 9.0.0";

        ReportFileName = filename;

//      qDebug () << "ReportParamsDialog_v3 / MakeReport / 9.1.0" << ", ReportFileName = " << ReportFileName;

        QDesktopServices :: openUrl (QUrl(QString("file:///") + ReportFileName, QUrl::TolerantMode));

//      qDebug () << "ReportParamsDialog_v3 / MakeReport / 9.2.0" << ", ReportFileName = " << ReportFileName;

    }

//  qDebug () << "ReportParamsDialog_v3 / MakeReport / 10.0.0";

    return tmp_result;
#else
    return false;
#endif

}

/*------------------------------------------------------------------*/

#if 0
void ReportParamsDialog_v3 :: SlotFileNameSelect ()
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
#endif

/*------------------------------------------------------------------*/
// реакция на ОК Cancel
void ReportParamsDialog_v3 :: SlotOkPressed (QAbstractButton *argBut)
{

#if 0
//  qDebug () << "ReportParamsDialog_v3 / SlotOkPressed / 1.0.0";

    if (ui->buttonBox->standardButton(argBut) == QDialogButtonBox::Ok)
    {

//      qDebug () << "ReportParamsDialog_v3 / SlotOkPressed / 2.0.0";

        StoreUsersChoice_ParamsCommon ();

//      qDebug () << "ReportParamsDialog_v3 / SlotOkPressed / 2.1.0";

//      if (MakeReport ()) accept ();
        bool make_report_result = MakeReport ();

//      qDebug () << "ReportParamsDialog_v3 / SlotOkPressed / 2.1.1" << ", make_report_result = " << (make_report_result ? "true " : "false");

        if (make_report_result) accept ();

//      qDebug () << "ReportParamsDialog_v3 / SlotOkPressed / 2.2.0";

    }
    else
    {

//      qDebug () << "ReportParamsDialog_v3 / SlotOkPressed / 3.0.0";

        reject ();
    }
#else
////    reject ();
    accept ();
#endif

}

void ReportParamsDialog_v3 :: StoreUsersChoice_ParamsCommon ()
{

//  qDebug () << "ReportParamsDialog_v3 / StoreUsersChoice_ParamsCommon / 1.0.0";

    ParamsCommon.LogoImagePath    = ui->edtLogoImagePath   ->text  ();
    ParamsCommon.ProtocolNo       = ui->edtProtocolNo      ->text  ();
    ParamsCommon.LaborNo          = ui->edtLaborNo         ->text  ();
    ParamsCommon.Zakazchik        = ui->edtZakazchik       ->text  ();
    ParamsCommon.ObjectName       = ui->edtObjectName      ->text  ();

//  qDebug () << "ReportParamsDialog_v3 / StoreUsersChoice_ParamsCommon / 1.0.1";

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

//  qDebug () << "ReportParamsDialog_v3 / StoreUsersChoice_ParamsCommon / 1.0.2";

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
/*
    ParamsCommon.GruntParam[0].Value = QString :: number (ui->spnGruntParamValue01->value ()).replace (".", ",");
    ParamsCommon.GruntParam[1].Value = QString :: number (ui->spnGruntParamValue02->value ()).replace (".", ",");
    ParamsCommon.GruntParam[2].Value = QString :: number (ui->spnGruntParamValue03->value ()).replace (".", ",");
    ParamsCommon.GruntParam[3].Value = QString :: number (ui->spnGruntParamValue04->value ()).replace (".", ",");
    ParamsCommon.GruntParam[4].Value = QString :: number (ui->spnGruntParamValue05->value ()).replace (".", ",");
    ParamsCommon.GruntParam[5].Value = QString :: number (ui->spnGruntParamValue06->value ()).replace (".", ",");
    ParamsCommon.GruntParam[6].Value = QString :: number (ui->spnGruntParamValue07->value ()).replace (".", ",");
    ParamsCommon.GruntParam[7].Value = QString :: number (ui->spnGruntParamValue08->value ()).replace (".", ",");
    ParamsCommon.GruntParam[8].Value = QString :: number (ui->spnGruntParamValue09->value ()).replace (".", ",");
    ParamsCommon.GruntParam[9].Value = QString :: number (ui->spnGruntParamValue10->value ()).replace (".", ",");
*/
//  qDebug () << "ReportParamsDialog_v3 / StoreUsersChoice_ParamsCommon / 1.0.3";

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

//  qDebug () << "ReportParamsDialog_v3 / StoreUsersChoice_ParamsCommon / 1.0.4";

    ParamsCommon.Podpis[0].Enabled = ui->chkPodpisEnabled01->isChecked ();
    ParamsCommon.Podpis[1].Enabled = ui->chkPodpisEnabled02->isChecked ();
    ParamsCommon.Podpis[2].Enabled = ui->chkPodpisEnabled03->isChecked ();
    ParamsCommon.Podpis[3].Enabled = ui->chkPodpisEnabled04->isChecked ();

//  qDebug () << "ReportParamsDialog_v3 / StoreUsersChoice_ParamsCommon / 1.0.5";

    ParamsCommon.Podpis[0].LeftPart = ui->edtPodpisLeftPart01->text ();
    ParamsCommon.Podpis[1].LeftPart = ui->edtPodpisLeftPart02->text ();
    ParamsCommon.Podpis[2].LeftPart = ui->edtPodpisLeftPart03->text ();
    ParamsCommon.Podpis[3].LeftPart = ui->edtPodpisLeftPart04->text ();

//  qDebug () << "ReportParamsDialog_v3 / StoreUsersChoice_ParamsCommon / 1.0.6";

    ParamsCommon.Podpis[0].RightPart = ui->edtPodpisRightPart01->text ();
    ParamsCommon.Podpis[1].RightPart = ui->edtPodpisRightPart02->text ();
    ParamsCommon.Podpis[2].RightPart = ui->edtPodpisRightPart03->text ();
    ParamsCommon.Podpis[3].RightPart = ui->edtPodpisRightPart04->text ();

//  qDebug () << "ReportParamsDialog_v3 / StoreUsersChoice_ParamsCommon / 1.0.7";

}

void ReportParamsDialog_v3 :: SlotLogoImagePathSelect ()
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
       // ui->edtLogoImagePath->setText (fileName);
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
void ReportParamsDialog_v3 :: on_btnOpen_clicked()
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
            else if (xmlReader.name () == "ValueFormat_PRS3_Plot_Pressure")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "unit_name") {ParamsPrs3.Format_Plot_Pressure.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {ParamsPrs3.Format_Plot_Pressure.Precision = attr.value().toString ().toInt ();}
                }
            }
            else if (xmlReader.name () == "AxisDirection_PRS3_Plot_Epsylon")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "direction")
                    {
                        if (0);
                        else if (attr.value().toString().toUpper() == "UP"   ) ParamsPrs3.AxisDir_Plot_Epsylon = reppltaxisdirUp   ;
                        else if (attr.value().toString().toUpper() == "DOWN" ) ParamsPrs3.AxisDir_Plot_Epsylon = reppltaxisdirDown ;
                        else if (attr.value().toString().toUpper() == "LEFT" ) ParamsPrs3.AxisDir_Plot_Epsylon = reppltaxisdirLeft ;
                        else if (attr.value().toString().toUpper() == "RIGHT") ParamsPrs3.AxisDir_Plot_Epsylon = reppltaxisdirRight;
                        else                                                   ParamsPrs3.AxisDir_Plot_Epsylon = reppltaxisdirStub ;
                    }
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
            else if (xmlReader.name () == "PRS3_UseSchemaFullName")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "value") {ParamsPrs3.UseSchemaFullName = (attr.value().toString() == "true" );}
                }
            }
            else if (xmlReader.name () == "PRS3_Legend_Plot")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "value") {ParamsPrs3.Legend_Plot = (attr.value().toString() == "true" );}
                }
            }
            else if (xmlReader.name () == "PRS3_LegendPosition_Plot")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "position")
                    {
                        if (0);
                        else if (attr.value().toString().toUpper() == "UP_LEFT"   ) ParamsPrs3.LegendPos_Plot = reppltlegendposUpLeft   ;
                        else if (attr.value().toString().toUpper() == "UP_RIGHT"  ) ParamsPrs3.LegendPos_Plot = reppltlegendposUpRight  ;
                        else if (attr.value().toString().toUpper() == "DOWN_LEFT" ) ParamsPrs3.LegendPos_Plot = reppltlegendposDownLeft ;
                        else if (attr.value().toString().toUpper() == "DOWN_RIGHT") ParamsPrs3.LegendPos_Plot = reppltlegendposDownRight;
                        else                                                        ParamsPrs3.LegendPos_Plot = reppltlegendposStub     ;
                    }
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
            else if (xmlReader.name () == "ValueFormat_CMPRS_m0")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "unit_name") {ParamsCmprs.Format_m0.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {ParamsCmprs.Format_m0.Precision = attr.value().toString ().toInt ();}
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
            else if (xmlReader.name () == "ValueFormat_CMPRS_DeltaH")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "unit_name") {ParamsCmprs.Format_DeltaH.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {ParamsCmprs.Format_DeltaH.Precision = attr.value().toString ().toInt ();}
                }
            }
            else if (xmlReader.name () == "ValueFormat_CMPRS_e_porist")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "unit_name") {ParamsCmprs.Format_e_porist.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {ParamsCmprs.Format_e_porist.Precision = attr.value().toString ().toInt ();}
                }
            }
            else if (xmlReader.name () == "ValueFormat_CMPRS_Plot_Pressure")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "unit_name") {ParamsCmprs.Format_Plot_Pressure.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {ParamsCmprs.Format_Plot_Pressure.Precision = attr.value().toString ().toInt ();}
                }
            }
            else if (xmlReader.name () == "AxisDirection_CMPRS_Plot_Epsylon")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "direction")
                    {
                        if (0);
                        else if (attr.value().toString().toUpper() == "UP"   ) ParamsCmprs.AxisDir_Plot_Epsylon = reppltaxisdirUp   ;
                        else if (attr.value().toString().toUpper() == "DOWN" ) ParamsCmprs.AxisDir_Plot_Epsylon = reppltaxisdirDown ;
                        else if (attr.value().toString().toUpper() == "LEFT" ) ParamsCmprs.AxisDir_Plot_Epsylon = reppltaxisdirLeft ;
                        else if (attr.value().toString().toUpper() == "RIGHT") ParamsCmprs.AxisDir_Plot_Epsylon = reppltaxisdirRight;
                        else                                                   ParamsCmprs.AxisDir_Plot_Epsylon = reppltaxisdirStub ;
                    }
                }
            }
            else if (xmlReader.name () == "AxisDirection_CMPRS_Plot_e_porist")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "direction")
                    {
                        if (0);
                        else if (attr.value().toString().toUpper() == "UP"   ) ParamsCmprs.AxisDir_Plot_e_porist = reppltaxisdirUp   ;
                        else if (attr.value().toString().toUpper() == "DOWN" ) ParamsCmprs.AxisDir_Plot_e_porist = reppltaxisdirDown ;
                        else if (attr.value().toString().toUpper() == "LEFT" ) ParamsCmprs.AxisDir_Plot_e_porist = reppltaxisdirLeft ;
                        else if (attr.value().toString().toUpper() == "RIGHT") ParamsCmprs.AxisDir_Plot_e_porist = reppltaxisdirRight;
                        else                                                   ParamsCmprs.AxisDir_Plot_e_porist = reppltaxisdirStub ;
                    }
                }
            }
            else if (xmlReader.name () == "CMPRS_GraphPLogarithm")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "value") {ParamsCmprs.GraphPLogarithm = (attr.value().toString() == "true" );}
                }
            }
            else if (xmlReader.name () == "CMPRS_Legend_Plot")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "value") {ParamsCmprs.Legend_Plot = (attr.value().toString() == "true" );}
                }
            }
            else if (xmlReader.name () == "CMPRS_LegendPosition_Plot")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "position")
                    {
                        if (0);
                        else if (attr.value().toString().toUpper() == "UP_LEFT"   ) ParamsCmprs.LegendPos_Plot = reppltlegendposUpLeft   ;
                        else if (attr.value().toString().toUpper() == "UP_RIGHT"  ) ParamsCmprs.LegendPos_Plot = reppltlegendposUpRight  ;
                        else if (attr.value().toString().toUpper() == "DOWN_LEFT" ) ParamsCmprs.LegendPos_Plot = reppltlegendposDownLeft ;
                        else if (attr.value().toString().toUpper() == "DOWN_RIGHT") ParamsCmprs.LegendPos_Plot = reppltlegendposDownRight;
                        else                                                        ParamsCmprs.LegendPos_Plot = reppltlegendposStub     ;
                    }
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
            else if (xmlReader.name () == "ValueFormat_SHEAR_Plot_Pressure")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "unit_name") {ParamsShear.Format_Plot_Pressure.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {ParamsShear.Format_Plot_Pressure.Precision = attr.value().toString ().toInt ();}
                }
            }
            else if (xmlReader.name () == "AxisDirection_SHEAR_Plot_Epsylon")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "direction")
                    {
                        if (0);
                        else if (attr.value().toString().toUpper() == "UP"   ) ParamsShear.AxisDir_Plot_Epsylon = reppltaxisdirUp   ;
                        else if (attr.value().toString().toUpper() == "DOWN" ) ParamsShear.AxisDir_Plot_Epsylon = reppltaxisdirDown ;
                        else if (attr.value().toString().toUpper() == "LEFT" ) ParamsShear.AxisDir_Plot_Epsylon = reppltaxisdirLeft ;
                        else if (attr.value().toString().toUpper() == "RIGHT") ParamsShear.AxisDir_Plot_Epsylon = reppltaxisdirRight;
                        else                                                   ParamsShear.AxisDir_Plot_Epsylon = reppltaxisdirStub ;
                    }
                }
            }
            else if (xmlReader.name () == "SHEAR_Legend_Plot")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "value") {ParamsShear.Legend_Plot = (attr.value().toString() == "true" );}
                }
            }
            else if (xmlReader.name () == "SHEAR_LegendPosition_Plot")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "position")
                    {
                        if (0);
                        else if (attr.value().toString().toUpper() == "UP_LEFT"   ) ParamsShear.LegendPos_Plot = reppltlegendposUpLeft   ;
                        else if (attr.value().toString().toUpper() == "UP_RIGHT"  ) ParamsShear.LegendPos_Plot = reppltlegendposUpRight  ;
                        else if (attr.value().toString().toUpper() == "DOWN_LEFT" ) ParamsShear.LegendPos_Plot = reppltlegendposDownLeft ;
                        else if (attr.value().toString().toUpper() == "DOWN_RIGHT") ParamsShear.LegendPos_Plot = reppltlegendposDownRight;
                        else                                                        ParamsShear.LegendPos_Plot = reppltlegendposStub     ;
                    }
                }
            }


            // Считываеются теги с форматами вывода величин данных FROZENCMPRS
            else if (xmlReader.name () == "ValueFormat_FROZENCMPRS_P")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "unit_name") {ParamsFrozenCmprs.Format_P.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {ParamsFrozenCmprs.Format_P.Precision = attr.value().toString ().toInt ();}
                }
            }
            else if (xmlReader.name () == "ValueFormat_FROZENCMPRS_Epsylon")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "unit_name") {ParamsFrozenCmprs.Format_Epsylon.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {ParamsFrozenCmprs.Format_Epsylon.Precision = attr.value().toString ().toInt ();}
                }
            }
            else if (xmlReader.name () == "ValueFormat_FROZENCMPRS_DeltaH")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "unit_name") {ParamsFrozenCmprs.Format_DeltaH.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {ParamsFrozenCmprs.Format_DeltaH.Precision = attr.value().toString ().toInt ();}
                }
            }
            else if (xmlReader.name () == "ValueFormat_FROZENCMPRS_Ef")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "unit_name") {ParamsFrozenCmprs.Format_Ef.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {ParamsFrozenCmprs.Format_Ef.Precision = attr.value().toString ().toInt ();}
                }
            }
            else if (xmlReader.name () == "ValueFormat_FROZENCMPRS_mf")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "unit_name") {ParamsFrozenCmprs.Format_mf.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {ParamsFrozenCmprs.Format_mf.Precision = attr.value().toString ().toInt ();}
                }
            }
            else if (xmlReader.name () == "ValueFormat_FROZENCMPRS_Ath")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "unit_name") {ParamsFrozenCmprs.Format_Ath.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {ParamsFrozenCmprs.Format_Ath.Precision = attr.value().toString ().toInt ();}
                }
            }
            else if (xmlReader.name () == "ValueFormat_FROZENCMPRS_mth")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "unit_name") {ParamsFrozenCmprs.Format_mth.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {ParamsFrozenCmprs.Format_mth.Precision = attr.value().toString ().toInt ();}
                }
            }
            else if (xmlReader.name () == "ValueFormat_FROZENCMPRS_H")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "unit_name") {ParamsFrozenCmprs.Format_H.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {ParamsFrozenCmprs.Format_H.Precision = attr.value().toString ().toInt ();}
                }
            }
            else if (xmlReader.name () == "ValueFormat_FROZENCMPRS_e_porist")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "unit_name") {ParamsFrozenCmprs.Format_e_porist.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {ParamsFrozenCmprs.Format_e_porist.Precision = attr.value().toString ().toInt ();}
                }
            }
            else if (xmlReader.name () == "ValueFormat_FROZENCMPRS_Plot_Pressure")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "unit_name") {ParamsFrozenCmprs.Format_Plot_Pressure.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {ParamsFrozenCmprs.Format_Plot_Pressure.Precision = attr.value().toString ().toInt ();}
                }
            }
            else if (xmlReader.name () == "AxisDirection_FROZENCMPRS_Plot_Epsylon")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "direction")
                    {
                        if (0);
                        else if (attr.value().toString().toUpper() == "UP"   ) ParamsFrozenCmprs.AxisDir_Plot_Epsylon = reppltaxisdirUp   ;
                        else if (attr.value().toString().toUpper() == "DOWN" ) ParamsFrozenCmprs.AxisDir_Plot_Epsylon = reppltaxisdirDown ;
                        else if (attr.value().toString().toUpper() == "LEFT" ) ParamsFrozenCmprs.AxisDir_Plot_Epsylon = reppltaxisdirLeft ;
                        else if (attr.value().toString().toUpper() == "RIGHT") ParamsFrozenCmprs.AxisDir_Plot_Epsylon = reppltaxisdirRight;
                        else                                                   ParamsFrozenCmprs.AxisDir_Plot_Epsylon = reppltaxisdirStub ;
                    }
                }
            }
            else if (xmlReader.name () == "FROZENCMPRS_Legend_Plot")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "value") {ParamsFrozenCmprs.Legend_Plot = (attr.value().toString() == "true" );}
                }
            }
            else if (xmlReader.name () == "FROZENCMPRS_LegendPosition_Plot")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "position")
                    {
                        if (0);
                        else if (attr.value().toString().toUpper() == "UP_LEFT"   ) ParamsFrozenCmprs.LegendPos_Plot = reppltlegendposUpLeft   ;
                        else if (attr.value().toString().toUpper() == "UP_RIGHT"  ) ParamsFrozenCmprs.LegendPos_Plot = reppltlegendposUpRight  ;
                        else if (attr.value().toString().toUpper() == "DOWN_LEFT" ) ParamsFrozenCmprs.LegendPos_Plot = reppltlegendposDownLeft ;
                        else if (attr.value().toString().toUpper() == "DOWN_RIGHT") ParamsFrozenCmprs.LegendPos_Plot = reppltlegendposDownRight;
                        else                                                        ParamsFrozenCmprs.LegendPos_Plot = reppltlegendposStub     ;
                    }
                }
            }


            // Считываеются теги с форматами вывода величин данных SLUMP
            else if (xmlReader.name () == "ValueFormat_SLUMP_P")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "unit_name") {ParamsSlump.Format_P.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {ParamsSlump.Format_P.Precision = attr.value().toString ().toInt ();}
                }
            }
            else if (xmlReader.name () == "ValueFormat_SLUMP_Epsylon")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "unit_name") {ParamsSlump.Format_Epsylon.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {ParamsSlump.Format_Epsylon.Precision = attr.value().toString ().toInt ();}
                }
            }
            else if (xmlReader.name () == "ValueFormat_SLUMP_Eoed")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "unit_name") {ParamsSlump.Format_Eoed.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {ParamsSlump.Format_Eoed.Precision = attr.value().toString ().toInt ();}
                }
            }
            else if (xmlReader.name () == "ValueFormat_SLUMP_m0")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "unit_name") {ParamsSlump.Format_m0.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {ParamsSlump.Format_m0.Precision = attr.value().toString ().toInt ();}
                }
            }
            else if (xmlReader.name () == "ValueFormat_SLUMP_m")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "unit_name") {ParamsSlump.Format_m.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {ParamsSlump.Format_m.Precision = attr.value().toString ().toInt ();}
                }
            }
            else if (xmlReader.name () == "ValueFormat_SLUMP_DeltaH")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "unit_name") {ParamsSlump.Format_DeltaH.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {ParamsSlump.Format_DeltaH.Precision = attr.value().toString ().toInt ();}
                }
            }
            else if (xmlReader.name () == "ValueFormat_SLUMP_e_porist")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "unit_name") {ParamsSlump.Format_e_porist.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {ParamsSlump.Format_e_porist.Precision = attr.value().toString ().toInt ();}
                }
            }
            else if (xmlReader.name () == "ValueFormat_SLUMP_Plot_Pressure")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "unit_name") {ParamsSlump.Format_Plot_Pressure.UnitName  = attr.value().toString ();}
                    if (attr.name().toString() == "precision") {ParamsSlump.Format_Plot_Pressure.Precision = attr.value().toString ().toInt ();}
                }
            }
            else if (xmlReader.name () == "AxisDirection_SLUMP_Plot_Epsylon")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "direction")
                    {
                        if (0);
                        else if (attr.value().toString().toUpper() == "UP"   ) ParamsSlump.AxisDir_Plot_Epsylon = reppltaxisdirUp   ;
                        else if (attr.value().toString().toUpper() == "DOWN" ) ParamsSlump.AxisDir_Plot_Epsylon = reppltaxisdirDown ;
                        else if (attr.value().toString().toUpper() == "LEFT" ) ParamsSlump.AxisDir_Plot_Epsylon = reppltaxisdirLeft ;
                        else if (attr.value().toString().toUpper() == "RIGHT") ParamsSlump.AxisDir_Plot_Epsylon = reppltaxisdirRight;
                        else                                                   ParamsSlump.AxisDir_Plot_Epsylon = reppltaxisdirStub ;
                    }
                }
            }
//          else if (xmlReader.name () == "AxisDirection_SLUMP_Plot_e_porist")
//          {
//              // считываются все атрибуты и перебираются для выделения тех, которые нужны
//              foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
//              {
//                  // получение значений, когда найдены нужные атрибуты
//                  if (attr.name().toString() == "direction")
//                  {
//                      if (0);
//                      else if (attr.value().toString().toUpper() == "UP"   ) ParamsSlump.AxisDir_Plot_e_porist = reppltaxisdirUp   ;
//                      else if (attr.value().toString().toUpper() == "DOWN" ) ParamsSlump.AxisDir_Plot_e_porist = reppltaxisdirDown ;
//                      else if (attr.value().toString().toUpper() == "LEFT" ) ParamsSlump.AxisDir_Plot_e_porist = reppltaxisdirLeft ;
//                      else if (attr.value().toString().toUpper() == "RIGHT") ParamsSlump.AxisDir_Plot_e_porist = reppltaxisdirRight;
//                      else                                                   ParamsSlump.AxisDir_Plot_e_porist = reppltaxisdirStub ;
//                  }
//              }
//          }
//          else if (xmlReader.name () == "SLUMP_GraphPLogarithm")
//          {
//              // считываются все атрибуты и перебираются для выделения тех, которые нужны
//              foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
//              {
//                  // получение значений, когда найдены нужные атрибуты
//                  if (attr.name().toString() == "value") {ParamsSlump.GraphPLogarithm = (attr.value().toString() == "true" );}
//              }
//          }
            else if (xmlReader.name () == "SLUMP_Legend_Plot")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "value") {ParamsSlump.Legend_Plot = (attr.value().toString() == "true" );}
                }
            }
            else if (xmlReader.name () == "SLUMP_LegendPosition_Plot")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "direction")
                    {
                        if (0);
                        else if (attr.value().toString().toUpper() == "UP_LEFT"   ) ParamsSlump.LegendPos_Plot = reppltlegendposUpLeft   ;
                        else if (attr.value().toString().toUpper() == "UP_RIGHT"  ) ParamsSlump.LegendPos_Plot = reppltlegendposUpRight  ;
                        else if (attr.value().toString().toUpper() == "DOWN_LEFT" ) ParamsSlump.LegendPos_Plot = reppltlegendposDownLeft ;
                        else if (attr.value().toString().toUpper() == "DOWN_RIGHT") ParamsSlump.LegendPos_Plot = reppltlegendposDownRight;
                        else                                                        ParamsSlump.LegendPos_Plot = reppltlegendposStub     ;
                    }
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
            else if (xmlReader.name () == "FileFormat_FROZENCMPRS")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "name"                 ) {ParamsFrozenCmprs.FileFormat_Name                = attr.value().toString ();}
                    if (attr.name().toString() == "msword_template_file" ) {ParamsFrozenCmprs.FileFormat_MSWordTemplateFile  = attr.value().toString ();}
                    if (attr.name().toString() == "msexcel_template_file") {ParamsFrozenCmprs.FileFormat_MSExcelTemplateFile = attr.value().toString ();}
                }
            }
            else if (xmlReader.name () == "FileFormat_SLUMP")
            {
                // считываются все атрибуты и перебираются для выделения тех, которые нужны
                foreach (const QXmlStreamAttribute &attr, xmlReader.attributes())
                {
                    // получение значений, когда найдены нужные атрибуты
                    if (attr.name().toString() == "name"                 ) {ParamsSlump.FileFormat_Name                = attr.value().toString ();}
                    if (attr.name().toString() == "msword_template_file" ) {ParamsSlump.FileFormat_MSWordTemplateFile  = attr.value().toString ();}
                    if (attr.name().toString() == "msexcel_template_file") {ParamsSlump.FileFormat_MSExcelTemplateFile = attr.value().toString ();}
                }
            }

            else
            {
                already_found = false;
            }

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
void ReportParamsDialog_v3 :: on_btnSave_clicked ()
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

    xmlWriter.writeStartElement ("ValueFormat_PRS3_Plot_Pressure");
    xmlWriter.writeAttribute    ("unit_name", ParamsPrs3.Format_Plot_Pressure.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (ParamsPrs3.Format_Plot_Pressure.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("AxisDirection_PRS3_Plot_Epsylon");
    {
        QString s = "???";
        if (0);
        else if (ParamsPrs3.AxisDir_Plot_Epsylon == reppltaxisdirUp   ) s = "UP"   ;
        else if (ParamsPrs3.AxisDir_Plot_Epsylon == reppltaxisdirDown ) s = "DOWN" ;
        else if (ParamsPrs3.AxisDir_Plot_Epsylon == reppltaxisdirLeft ) s = "LEFT" ;
        else if (ParamsPrs3.AxisDir_Plot_Epsylon == reppltaxisdirRight) s = "RIGHT";
        xmlWriter.writeAttribute    ("direction",  s);
    }
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("ValueFormat_PRS3_DILATAN");
    xmlWriter.writeAttribute    ("unit_name", ParamsPrs3.Format_DILATAN.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (ParamsPrs3.Format_DILATAN.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("PRS3_UseSchemaFullName");
    xmlWriter.writeAttribute    ("value", (ParamsPrs3.UseSchemaFullName ? "true" : "false"));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("PRS3_Legend_Plot");
    xmlWriter.writeAttribute    ("value", (ParamsPrs3.Legend_Plot ? "true" : "false"));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("PRS3_LegendPosition_Plot");
    {
        QString s = "???";
        if (0);
        else if (ParamsPrs3.LegendPos_Plot == reppltlegendposUpLeft   ) s = "UP_LEFT"   ;
        else if (ParamsPrs3.LegendPos_Plot == reppltlegendposUpRight  ) s = "UP_RIGHT"  ;
        else if (ParamsPrs3.LegendPos_Plot == reppltlegendposDownLeft ) s = "DOWN_LEFT" ;
        else if (ParamsPrs3.LegendPos_Plot == reppltlegendposDownRight) s = "DOWN_RIGHT";
        xmlWriter.writeAttribute    ("direction",  s);
    }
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

    xmlWriter.writeStartElement ("ValueFormat_CMPRS_m0");
    xmlWriter.writeAttribute    ("unit_name", ParamsCmprs.Format_m0.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (ParamsCmprs.Format_m0.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("ValueFormat_CMPRS_m");
    xmlWriter.writeAttribute    ("unit_name", ParamsCmprs.Format_m.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (ParamsCmprs.Format_m.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("ValueFormat_CMPRS_DeltaH");
    xmlWriter.writeAttribute    ("unit_name", ParamsCmprs.Format_DeltaH.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (ParamsCmprs.Format_DeltaH.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("ValueFormat_CMPRS_e_porist");
    xmlWriter.writeAttribute    ("unit_name", ParamsCmprs.Format_e_porist.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (ParamsCmprs.Format_e_porist.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("ValueFormat_CMPRS_Plot_Pressure");
    xmlWriter.writeAttribute    ("unit_name", ParamsCmprs.Format_Plot_Pressure.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (ParamsCmprs.Format_Plot_Pressure.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("AxisDirection_CMPRS_Plot_Epsylon");
    {
        QString s = "???";
        if (0);
        else if (ParamsCmprs.AxisDir_Plot_Epsylon == reppltaxisdirUp   ) s = "UP"   ;
        else if (ParamsCmprs.AxisDir_Plot_Epsylon == reppltaxisdirDown ) s = "DOWN" ;
        else if (ParamsCmprs.AxisDir_Plot_Epsylon == reppltaxisdirLeft ) s = "LEFT" ;
        else if (ParamsCmprs.AxisDir_Plot_Epsylon == reppltaxisdirRight) s = "RIGHT";
        xmlWriter.writeAttribute    ("direction",  s);
    }
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("AxisDirection_CMPRS_Plot_e_porist");
    {
        QString s = "???";
        if (0);
        else if (ParamsCmprs.AxisDir_Plot_e_porist == reppltaxisdirUp   ) s = "UP"   ;
        else if (ParamsCmprs.AxisDir_Plot_e_porist == reppltaxisdirDown ) s = "DOWN" ;
        else if (ParamsCmprs.AxisDir_Plot_e_porist == reppltaxisdirLeft ) s = "LEFT" ;
        else if (ParamsCmprs.AxisDir_Plot_e_porist == reppltaxisdirRight) s = "RIGHT";
        xmlWriter.writeAttribute    ("direction",  s);
    }
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("CMPRS_GraphPLogarithm");
    xmlWriter.writeAttribute    ("value", (ParamsCmprs.GraphPLogarithm ? "true" : "false"));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("CMPRS_Legend_Plot");
    xmlWriter.writeAttribute    ("value", (ParamsCmprs.Legend_Plot ? "true" : "false"));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("CMPRS_LegendPosition_Plot");
    {
        QString s = "???";
        if (0);
        else if (ParamsCmprs.LegendPos_Plot == reppltlegendposUpLeft   ) s = "UP_LEFT"   ;
        else if (ParamsCmprs.LegendPos_Plot == reppltlegendposUpRight  ) s = "UP_RIGHT"  ;
        else if (ParamsCmprs.LegendPos_Plot == reppltlegendposDownLeft ) s = "DOWN_LEFT" ;
        else if (ParamsCmprs.LegendPos_Plot == reppltlegendposDownRight) s = "DOWN_RIGHT";
        xmlWriter.writeAttribute    ("direction",  s);
    }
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

    xmlWriter.writeStartElement ("ValueFormat_SHEAR_Plot_Pressure");
    xmlWriter.writeAttribute    ("unit_name", ParamsShear.Format_Plot_Pressure.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (ParamsShear.Format_Plot_Pressure.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("AxisDirection_SHEAR_Plot_Epsylon");
    {
        QString s = "???";
        if (0);
        else if (ParamsShear.AxisDir_Plot_Epsylon == reppltaxisdirUp   ) s = "UP"   ;
        else if (ParamsShear.AxisDir_Plot_Epsylon == reppltaxisdirDown ) s = "DOWN" ;
        else if (ParamsShear.AxisDir_Plot_Epsylon == reppltaxisdirLeft ) s = "LEFT" ;
        else if (ParamsShear.AxisDir_Plot_Epsylon == reppltaxisdirRight) s = "RIGHT";
        xmlWriter.writeAttribute    ("direction",  s);
    }
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("SHEAR_Legend_Plot");
    xmlWriter.writeAttribute    ("value", (ParamsShear.Legend_Plot ? "true" : "false"));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("SHEAR_LegendPosition_Plot");
    {
        QString s = "???";
        if (0);
        else if (ParamsShear.LegendPos_Plot == reppltlegendposUpLeft   ) s = "UP_LEFT"   ;
        else if (ParamsShear.LegendPos_Plot == reppltlegendposUpRight  ) s = "UP_RIGHT"  ;
        else if (ParamsShear.LegendPos_Plot == reppltlegendposDownLeft ) s = "DOWN_LEFT" ;
        else if (ParamsShear.LegendPos_Plot == reppltlegendposDownRight) s = "DOWN_RIGHT";
        xmlWriter.writeAttribute    ("direction",  s);
    }
    xmlWriter.writeEndElement   ();                 // Тег закрывается


    // записываем теги с форматами вывода величин данных FROZENCMPRS
    xmlWriter.writeStartElement ("ValueFormat_FROZENCMPRS_P");
    xmlWriter.writeAttribute    ("unit_name", ParamsFrozenCmprs.Format_P.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (ParamsFrozenCmprs.Format_P.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("ValueFormat_FROZENCMPRS_Epsylon");
    xmlWriter.writeAttribute    ("unit_name", ParamsFrozenCmprs.Format_Epsylon.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (ParamsFrozenCmprs.Format_Epsylon.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("ValueFormat_FROZENCMPRS_DeltaH");
    xmlWriter.writeAttribute    ("unit_name", ParamsFrozenCmprs.Format_DeltaH.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (ParamsFrozenCmprs.Format_DeltaH.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("ValueFormat_FROZENCMPRS_Ef");
    xmlWriter.writeAttribute    ("unit_name", ParamsFrozenCmprs.Format_Ef.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (ParamsFrozenCmprs.Format_Ef.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("ValueFormat_FROZENCMPRS_mf");
    xmlWriter.writeAttribute    ("unit_name", ParamsFrozenCmprs.Format_mf.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (ParamsFrozenCmprs.Format_mf.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("ValueFormat_FROZENCMPRS_Ath");
    xmlWriter.writeAttribute    ("unit_name", ParamsFrozenCmprs.Format_Ath.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (ParamsFrozenCmprs.Format_Ath.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("ValueFormat_FROZENCMPRS_mth");
    xmlWriter.writeAttribute    ("unit_name", ParamsFrozenCmprs.Format_mth.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (ParamsFrozenCmprs.Format_mth.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("ValueFormat_FROZENCMPRS_H");
    xmlWriter.writeAttribute    ("unit_name", ParamsFrozenCmprs.Format_H.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (ParamsFrozenCmprs.Format_H.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("ValueFormat_FROZENCMPRS_e_porist");
    xmlWriter.writeAttribute    ("unit_name", ParamsFrozenCmprs.Format_e_porist.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (ParamsFrozenCmprs.Format_e_porist.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("ValueFormat_FROZENCMPRS_Plot_Pressure");
    xmlWriter.writeAttribute    ("unit_name", ParamsFrozenCmprs.Format_Plot_Pressure.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (ParamsFrozenCmprs.Format_Plot_Pressure.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("AxisDirection_FROZENCMPRS_Plot_Epsylon");
    {
        QString s = "???";
        if (0);
        else if (ParamsFrozenCmprs.AxisDir_Plot_Epsylon == reppltaxisdirUp   ) s = "UP"   ;
        else if (ParamsFrozenCmprs.AxisDir_Plot_Epsylon == reppltaxisdirDown ) s = "DOWN" ;
        else if (ParamsFrozenCmprs.AxisDir_Plot_Epsylon == reppltaxisdirLeft ) s = "LEFT" ;
        else if (ParamsFrozenCmprs.AxisDir_Plot_Epsylon == reppltaxisdirRight) s = "RIGHT";
        xmlWriter.writeAttribute    ("direction",  s);
    }
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("FROZENCMPRS_Legend_Plot");
    xmlWriter.writeAttribute    ("value", (ParamsFrozenCmprs.Legend_Plot ? "true" : "false"));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("FROZENCMPRS_LegendPosition_Plot");
    {
        QString s = "???";
        if (0);
        else if (ParamsFrozenCmprs.LegendPos_Plot == reppltlegendposUpLeft   ) s = "UP_LEFT"   ;
        else if (ParamsFrozenCmprs.LegendPos_Plot == reppltlegendposUpRight  ) s = "UP_RIGHT"  ;
        else if (ParamsFrozenCmprs.LegendPos_Plot == reppltlegendposDownLeft ) s = "DOWN_LEFT" ;
        else if (ParamsFrozenCmprs.LegendPos_Plot == reppltlegendposDownRight) s = "DOWN_RIGHT";
        xmlWriter.writeAttribute    ("direction",  s);
    }
    xmlWriter.writeEndElement   ();                 // Тег закрывается



    // записываем теги с форматами вывода величин данных SLUMP
    xmlWriter.writeStartElement ("ValueFormat_SLUMP_P");
    xmlWriter.writeAttribute    ("unit_name", ParamsSlump.Format_P.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (ParamsSlump.Format_P.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("ValueFormat_SLUMP_Epsylon");
    xmlWriter.writeAttribute    ("unit_name", ParamsSlump.Format_Epsylon.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (ParamsSlump.Format_Epsylon.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("ValueFormat_SLUMP_Eoed");
    xmlWriter.writeAttribute    ("unit_name", ParamsSlump.Format_Eoed.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (ParamsSlump.Format_Eoed.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("ValueFormat_SLUMP_m0");
    xmlWriter.writeAttribute    ("unit_name", ParamsSlump.Format_m0.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (ParamsSlump.Format_m0.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("ValueFormat_SLUMP_m");
    xmlWriter.writeAttribute    ("unit_name", ParamsSlump.Format_m.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (ParamsSlump.Format_m.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("ValueFormat_SLUMP_DeltaH");
    xmlWriter.writeAttribute    ("unit_name", ParamsSlump.Format_DeltaH.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (ParamsSlump.Format_DeltaH.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("ValueFormat_SLUMP_e_porist");
    xmlWriter.writeAttribute    ("unit_name", ParamsSlump.Format_e_porist.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (ParamsSlump.Format_e_porist.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("ValueFormat_SLUMP_Plot_Pressure");
    xmlWriter.writeAttribute    ("unit_name", ParamsSlump.Format_Plot_Pressure.UnitName );
    xmlWriter.writeAttribute    ("precision", QString::number (ParamsSlump.Format_Plot_Pressure.Precision));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("AxisDirection_SLUMP_Plot_Epsylon");
    {
        QString s = "???";
        if (0);
        else if (ParamsSlump.AxisDir_Plot_Epsylon == reppltaxisdirUp   ) s = "UP"   ;
        else if (ParamsSlump.AxisDir_Plot_Epsylon == reppltaxisdirDown ) s = "DOWN" ;
        else if (ParamsSlump.AxisDir_Plot_Epsylon == reppltaxisdirLeft ) s = "LEFT" ;
        else if (ParamsSlump.AxisDir_Plot_Epsylon == reppltaxisdirRight) s = "RIGHT";
        xmlWriter.writeAttribute    ("direction",  s);
    }
    xmlWriter.writeEndElement   ();                 // Тег закрывается

//  xmlWriter.writeStartElement ("AxisDirection_SLUMP_Plot_e_porist");
//  {
//      QString s = "???";
//      if (0);
//      else if (ParamsSlump.AxisDir_Plot_e_porist == reppltaxisdirUp   ) s = "UP"   ;
//      else if (ParamsSlump.AxisDir_Plot_e_porist == reppltaxisdirDown ) s = "DOWN" ;
//      else if (ParamsSlump.AxisDir_Plot_e_porist == reppltaxisdirLeft ) s = "LEFT" ;
//      else if (ParamsSlump.AxisDir_Plot_e_porist == reppltaxisdirRight) s = "RIGHT";
//      xmlWriter.writeAttribute    ("direction",  s);
//  }
//  xmlWriter.writeEndElement   ();                 // Тег закрывается

//  xmlWriter.writeStartElement ("SLUMP_GraphPLogarithm");
//  xmlWriter.writeAttribute    ("value", (ParamsSlump.GraphPLogarithm ? "true" : "false"));
//  xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("SLUMP_Legend_Plot");
    xmlWriter.writeAttribute    ("value", (ParamsSlump.Legend_Plot ? "true" : "false"));
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("SLUMP_LegendPosition_Plot");
    {
        QString s = "???";
        if (0);
        else if (ParamsSlump.LegendPos_Plot == reppltlegendposUpLeft   ) s = "UP_LEFT"   ;
        else if (ParamsSlump.LegendPos_Plot == reppltlegendposUpRight  ) s = "UP_RIGHT"  ;
        else if (ParamsSlump.LegendPos_Plot == reppltlegendposDownLeft ) s = "DOWN_LEFT" ;
        else if (ParamsSlump.LegendPos_Plot == reppltlegendposDownRight) s = "DOWN_RIGHT";
        xmlWriter.writeAttribute    ("direction",  s);
    }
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

    xmlWriter.writeStartElement ("FileFormat_FROZENCMPRS");
    xmlWriter.writeAttribute    ("name"                 , ParamsFrozenCmprs.FileFormat_Name               );
    xmlWriter.writeAttribute    ("msword_template_file" , ParamsFrozenCmprs.FileFormat_MSWordTemplateFile );
    xmlWriter.writeAttribute    ("msexcel_template_file", ParamsFrozenCmprs.FileFormat_MSExcelTemplateFile);
    xmlWriter.writeEndElement   ();                 // Тег закрывается

    xmlWriter.writeStartElement ("FileFormat_SLUMP");
    xmlWriter.writeAttribute    ("name"                 , ParamsSlump.FileFormat_Name               );
    xmlWriter.writeAttribute    ("msword_template_file" , ParamsSlump.FileFormat_MSWordTemplateFile );
    xmlWriter.writeAttribute    ("msexcel_template_file", ParamsSlump.FileFormat_MSExcelTemplateFile);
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
void ReportParamsDialog_v3 :: SlotParamName01Change ()
{
    ReportParamsGruntParamNameDialog *pDlg = new ReportParamsGruntParamNameDialog (this);
    pDlg->SetParamName (ui->lblGruntParamName01->text());
    if (pDlg->exec() == QDialog :: Accepted)
    {
        ui->lblGruntParamName01->setText (pDlg->GetParamName());
    }
}
void ReportParamsDialog_v3 :: SlotParamName02Change ()
{
    ReportParamsGruntParamNameDialog *pDlg = new ReportParamsGruntParamNameDialog (this);
    pDlg->SetParamName (ui->lblGruntParamName02->text());
    if (pDlg->exec() == QDialog :: Accepted)
    {
        ui->lblGruntParamName02->setText (pDlg->GetParamName());
    }
}
void ReportParamsDialog_v3 :: SlotParamName03Change ()
{
    ReportParamsGruntParamNameDialog *pDlg = new ReportParamsGruntParamNameDialog (this);
    pDlg->SetParamName (ui->lblGruntParamName03->text());
    if (pDlg->exec() == QDialog :: Accepted)
    {
        ui->lblGruntParamName03->setText (pDlg->GetParamName());
    }
}
void ReportParamsDialog_v3 :: SlotParamName04Change ()
{
    ReportParamsGruntParamNameDialog *pDlg = new ReportParamsGruntParamNameDialog (this);
    pDlg->SetParamName (ui->lblGruntParamName04->text());
    if (pDlg->exec() == QDialog :: Accepted)
    {
        ui->lblGruntParamName04->setText (pDlg->GetParamName());
    }
}
void ReportParamsDialog_v3 :: SlotParamName05Change ()
{
    ReportParamsGruntParamNameDialog *pDlg = new ReportParamsGruntParamNameDialog (this);
    pDlg->SetParamName (ui->lblGruntParamName05->text());
    if (pDlg->exec() == QDialog :: Accepted)
    {
        ui->lblGruntParamName05->setText (pDlg->GetParamName());
    }
}
void ReportParamsDialog_v3 :: SlotParamName06Change ()
{
    ReportParamsGruntParamNameDialog *pDlg = new ReportParamsGruntParamNameDialog (this);
    pDlg->SetParamName (ui->lblGruntParamName06->text());
    if (pDlg->exec() == QDialog :: Accepted)
    {
        ui->lblGruntParamName06->setText (pDlg->GetParamName());
    }
}
void ReportParamsDialog_v3 :: SlotParamName07Change ()
{
    ReportParamsGruntParamNameDialog *pDlg = new ReportParamsGruntParamNameDialog (this);
    pDlg->SetParamName (ui->lblGruntParamName07->text());
    if (pDlg->exec() == QDialog :: Accepted)
    {
        ui->lblGruntParamName07->setText (pDlg->GetParamName());
    }
}
void ReportParamsDialog_v3 :: SlotParamName08Change ()
{
    ReportParamsGruntParamNameDialog *pDlg = new ReportParamsGruntParamNameDialog (this);
    pDlg->SetParamName (ui->lblGruntParamName08->text());
    if (pDlg->exec() == QDialog :: Accepted)
    {
        ui->lblGruntParamName08->setText (pDlg->GetParamName());
    }
}
void ReportParamsDialog_v3 :: SlotParamName09Change ()
{
    ReportParamsGruntParamNameDialog *pDlg = new ReportParamsGruntParamNameDialog (this);
    pDlg->SetParamName (ui->lblGruntParamName09->text());
    if (pDlg->exec() == QDialog :: Accepted)
    {
        ui->lblGruntParamName09->setText (pDlg->GetParamName());
    }
}
void ReportParamsDialog_v3 :: SlotParamName10Change ()
{
    ReportParamsGruntParamNameDialog *pDlg = new ReportParamsGruntParamNameDialog (this);
    pDlg->SetParamName (ui->lblGruntParamName10->text());
    if (pDlg->exec() == QDialog :: Accepted)
    {
        ui->lblGruntParamName10->setText (pDlg->GetParamName());
    }
}
/*------------------------------------------------------------------*/
QString ReportParamsDialog_v3 :: MakeNewReportFileName ()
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
QString ReportParamsDialog_v3 :: ReportFullFileName ()
{
//  QString report_dir_name = TDataManager::ReportParams.ReportsDir.absolutePath ();
//  QString report_dir_name = ParamsCommon.ReportsDir.absolutePath ();
    QString report_dir_name = ReportsDir.absolutePath ();
    if (report_dir_name.right(1) != "/") report_dir_name = report_dir_name + "/";
    return report_dir_name + ReportFileName;
}
/*------------------------------------------------------------------*/
QString ReportParamsDialog_v3 :: GetReportFileName ()
{
    QFileInfo file_info (ReportFileName);
    QString filename = file_info.fileName();
    return filename;
}
/*------------------------------------------------------------------*/
bool ReportParamsDialog_v3 :: PrepareReportParamsPrs3 ()
{
    // предварительная очистка данных ParamsPrs3

//  ParamsPrs3.ClearData ();


    // заполнение данных ParamsPrs3 в зависимости от того, с
    // каким видом расчёта работает данный диалог

    if (0);

    // если тип расчёта, для которого формируется отчёт - PRS3

    if (ReportType == reptypePRS3)
    {
        // считывание текущей обработки PRS3 для указанной пробы
        TDBTableRecordProba proba;
        QVariant v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROBA_DATA);
        proba = v.value <TDBTableRecordProba> ();

        // считывание текущей обработки для указанной пробы
        bool proc_read_result = false;
        TDBTableProcess_Prs3 proc_data;

        proc_read_result = pMainObject->DBGetProcessByProba_Prs3  (proba, &proc_data);
        if (!proc_read_result)
        {
            pMainObject->ShowErr ("Ошибка при считывании записи из БД!\nКод ошибки E0R70");
            return false;
        }

        // для каждого параметра, по которому имеется расчёт, производится
        // занесение значений (и графиков) в структуру данных отчёта

        // параметры Fi, C
        if (proc_data.IsProcessed_Fi () || proc_data.IsProcessed_C ())
        {
            DialogProcessPrs3FCE *p_dlg = new DialogProcessPrs3FCE (this);
            p_dlg->SetMainObject (pMainObject);
            p_dlg->SetProbaDataModel (pProbaDataModel);
            p_dlg->SetData (proc_data);
            p_dlg->SetModeView ();
            p_dlg->SetFCE_FC_E (DialogProcessPrs3FCE::fce_fc_eMODE_FC);
            p_dlg->show ();
            p_dlg->MakeDataForReport (/*ParamsCommon, */ParamsPrs3);
            p_dlg->hide ();
        }
        // параметр E50
        if (proc_data.IsProcessed_E50 ())
        {
            DialogProcessPrs3E50 *p_dlg = new DialogProcessPrs3E50 (this);
            p_dlg->SetMainObject (pMainObject);
            p_dlg->SetProbaDataModel (pProbaDataModel);
            p_dlg->SetData (proc_data);
            p_dlg->SetModeView ();
            p_dlg->show ();
            p_dlg->MakeDataForReport (/*ParamsCommon, */ParamsPrs3);
            p_dlg->hide ();
        }
        // параметры Etangent, Nu
        if (proc_data.IsProcessed_Etangent () || proc_data.IsProcessed_Puasson ())
        {
            DialogProcessPrs3ENU *p_dlg = new DialogProcessPrs3ENU (this);
            p_dlg->SetMainObject (pMainObject);
            p_dlg->SetProbaDataModel (pProbaDataModel);
            proc_data.Set_E50 ( -proc_data.Get_Etangent () );
            proc_data.USED_EXP_E50.ExpID = proc_data.USED_EXP_ETANGENT.ExpID;
            p_dlg->SetData (proc_data);
            p_dlg->SetModeView ();
            p_dlg->show ();
            p_dlg->MakeDataForReport (/*ParamsCommon, */ParamsPrs3);
            p_dlg->hide ();
        }
        // параметр Cu
        if (proc_data.IsProcessed_Cu ())
        {
            DialogProcessPrs3CU *p_dlg = new DialogProcessPrs3CU (this);
            p_dlg->SetMainObject (pMainObject);
            p_dlg->SetProbaDataModel (pProbaDataModel);
            p_dlg->SetData (proc_data);
            p_dlg->SetModeView ();
            p_dlg->show ();
            p_dlg->MakeDataForReport (/*ParamsCommon, */ParamsPrs3);
            p_dlg->hide ();
        }
        // параметр Eur
        if (proc_data.IsProcessed_Eur ())
        {
            DialogProcessPrs3EUR *p_dlg = new DialogProcessPrs3EUR (this);
            p_dlg->SetMainObject (pMainObject);
            p_dlg->SetProbaDataModel (pProbaDataModel);
            p_dlg->SetData (proc_data);
            p_dlg->SetModeView ();
            p_dlg->show ();
            p_dlg->MakeDataForReport (/*ParamsCommon, */ParamsPrs3);
            p_dlg->hide ();
        }
        // параметр Dilatan
        if (proc_data.IsProcessed_Dilatan ())
        {
            DialogProcessPrs3DILATAN *p_dlg = new DialogProcessPrs3DILATAN (this);
            p_dlg->SetMainObject (pMainObject);
            p_dlg->SetProbaDataModel (pProbaDataModel);
            p_dlg->SetData (proc_data);
            p_dlg->SetModeView ();
            p_dlg->show ();
            p_dlg->MakeDataForReport (/*ParamsCommon, */ParamsPrs3);
            p_dlg->hide ();
        }
    }

    // если тип расчёта, для которого формируется отчёт - PRS3 Combined

    else if (ReportType == reptypePRS3_COMBO)
    {
        // считывание текущей обработки для указанной пробы
        bool curr_record_result = false;
        QVariant             all_process_v;
        TDBAllProcessOfProba all_process;
        all_process_v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROCESS_DATA_OF_PROBA);
        all_process   = all_process_v.value <TDBAllProcessOfProba> ();

        TDBTableProcess_Prs3 proc_data;

        // параметры Fi, C
        proc_data = all_process.GetProcess_PRS3_FromCombined (PARAM_SHORT_NAME_COMBINED_PRS3_FI);
        if ((proc_data.ID > 0) && (proc_data.IsProcessed_Fi () || proc_data.IsProcessed_C ()))
        {
            DialogProcessPrs3FCE *p_dlg = new DialogProcessPrs3FCE (this);
            p_dlg->SetMainObject (pMainObject);
            p_dlg->SetProbaDataModel (pProbaDataModel);
            p_dlg->SetData (proc_data);
            p_dlg->SetModeView ();
            p_dlg->SetFCE_FC_E (DialogProcessPrs3FCE::fce_fc_eMODE_FC);
            p_dlg->show ();
            p_dlg->MakeDataForReport (/*ParamsCommon, */ParamsPrs3);
            p_dlg->hide ();
        }
        // параметр E50
        proc_data = all_process.GetProcess_PRS3_FromCombined (PARAM_SHORT_NAME_COMBINED_PRS3_E50);
        if ((proc_data.ID > 0) && (proc_data.IsProcessed_E50 ()))
        {
            DialogProcessPrs3E50 *p_dlg = new DialogProcessPrs3E50 (this);
            p_dlg->SetMainObject (pMainObject);
            p_dlg->SetProbaDataModel (pProbaDataModel);
            p_dlg->SetData (proc_data);
            p_dlg->SetModeView ();
            p_dlg->show ();
            p_dlg->MakeDataForReport (/*ParamsCommon, */ParamsPrs3);
            p_dlg->hide ();
        }
        // параметры Etangent, Nu
        proc_data = all_process.GetProcess_PRS3_FromCombined (PARAM_SHORT_NAME_COMBINED_PRS3_E);
        if ((proc_data.ID > 0) && (proc_data.IsProcessed_Etangent () || proc_data.IsProcessed_Puasson ()))
        {
            DialogProcessPrs3ENU *p_dlg = new DialogProcessPrs3ENU (this);
            p_dlg->SetMainObject (pMainObject);
            p_dlg->SetProbaDataModel (pProbaDataModel);
            proc_data.Set_E50 ( -proc_data.Get_Etangent () );
    // !!!ATT!!! Удалить когда произойдёт полный переход к TExperimentInProcessUsingDescription USED_EXP_XXXX вместо int USED_EXP_ID_XXXX
//          proc_data.USED_EXP_ID_E50 = proc_data.USED_EXP_ID_ETANGENT;
            proc_data.USED_EXP_E50.ExpID = proc_data.USED_EXP_ETANGENT.ExpID;
            p_dlg->SetData (proc_data);
            p_dlg->SetModeView ();
            p_dlg->show ();
            p_dlg->MakeDataForReport (/*ParamsCommon, */ParamsPrs3);
            p_dlg->hide ();
        }
        // параметр Cu
        proc_data = all_process.GetProcess_PRS3_FromCombined (PARAM_SHORT_NAME_COMBINED_PRS3_CU);
        if ((proc_data.ID > 0) && (proc_data.IsProcessed_Cu ()))
        {
            DialogProcessPrs3CU *p_dlg = new DialogProcessPrs3CU (this);
            p_dlg->SetMainObject (pMainObject);
            p_dlg->SetProbaDataModel (pProbaDataModel);
            p_dlg->SetData (proc_data);
            p_dlg->SetModeView ();
            p_dlg->show ();
            p_dlg->MakeDataForReport (/*ParamsCommon, */ParamsPrs3);
            p_dlg->hide ();
        }
        // параметр Eur
        proc_data = all_process.GetProcess_PRS3_FromCombined (PARAM_SHORT_NAME_COMBINED_PRS3_EUR);
        if ((proc_data.ID > 0) && (proc_data.IsProcessed_Eur ()))
        {
            DialogProcessPrs3EUR *p_dlg = new DialogProcessPrs3EUR (this);
            p_dlg->SetMainObject (pMainObject);
            p_dlg->SetProbaDataModel (pProbaDataModel);
            p_dlg->SetData (proc_data);
            p_dlg->SetModeView ();
            p_dlg->show ();
            p_dlg->MakeDataForReport (/*ParamsCommon, */ParamsPrs3);
            p_dlg->hide ();
        }
        // параметры Dilatan
        proc_data = all_process.GetProcess_PRS3_FromCombined (PARAM_SHORT_NAME_COMBINED_PRS3_DILATAN);
        if ((proc_data.ID > 0) && (proc_data.IsProcessed_Dilatan ()))
        {
            DialogProcessPrs3DILATAN *p_dlg = new DialogProcessPrs3DILATAN (this);
            p_dlg->SetMainObject (pMainObject);
            p_dlg->SetProbaDataModel (pProbaDataModel);
            p_dlg->SetData (proc_data);
            p_dlg->SetModeView ();
            p_dlg->show ();
            p_dlg->MakeDataForReport (/*ParamsCommon, */ParamsPrs3);
            p_dlg->hide ();
        }
    }

    return true;
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
bool ReportParamsDialog_v3 :: PrepareReportParamsCmprs ()
{
    // предварительная очистка данных ParamsCmprs

//  ParamsCmprs.ClearData ();


    // заполнение данных ParamsCmprs в зависимости от того, с
    // каким видом расчёта работает данный диалог

    if (0);

    // если тип расчёта, для которого формируется отчёт - CMPRS

    if (ReportType == reptypeCMPRS)
    {
        // считывание текущей обработки CMPRS для указанной пробы
        TDBTableRecordProba proba;
        QVariant v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROBA_DATA);
        proba = v.value <TDBTableRecordProba> ();

        // считывание текущей обработки для указанной пробы
        bool proc_read_result = false;
        TDBTableProcess_Cmprs proc_data;

        proc_read_result = pMainObject->DBGetProcessByProba_Cmprs (proba, &proc_data);
        if (!proc_read_result)
        {
            pMainObject->ShowErr ("Ошибка при считывании записи из БД!\nКод ошибки E0R70");
            return false;
        }

        // производится
        // занесение значений (и графиков) в структуру данных отчёта

        {
            DialogProcessCmprs *p_dlg = new DialogProcessCmprs (this);
            p_dlg->SetMainObject (pMainObject);
            p_dlg->SetProbaDataModel (pProbaDataModel);
            p_dlg->SetData (proc_data);
            p_dlg->SetModeView ();
            p_dlg->show ();
            p_dlg->MakeDataForReport (/*ParamsCommon, */ParamsCmprs);
            p_dlg->hide ();
        }
    }

    return true;
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
bool ReportParamsDialog_v3 :: PrepareReportParamsShear ()
{
    // предварительная очистка данных ParamsShear

//  ParamsShear.ClearData ();


    // заполнение данных ParamsShear в зависимости от того, с
    // каким видом расчёта работает данный диалог

    if (0);

    // если тип расчёта, для которого формируется отчёт - SHEAR

    if (ReportType == reptypeSHEAR)
    {
        // считывание текущей обработки SHEAR для указанной пробы
        TDBTableRecordProba proba;
        QVariant v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROBA_DATA);
        proba = v.value <TDBTableRecordProba> ();

        // считывание текущей обработки для указанной пробы
        bool proc_read_result = false;
        TDBTableProcess_Shear proc_data;

        proc_read_result = pMainObject->DBGetProcessByProba_Shear (proba, &proc_data);
        if (!proc_read_result)
        {
            pMainObject->ShowErr ("Ошибка при считывании записи из БД!\nКод ошибки E0R70");
            return false;
        }

        // производится
        // занесение значений (и графиков) в структуру данных отчёта

        {
            DialogProcessShear *p_dlg = new DialogProcessShear (this);
            p_dlg->SetMainObject (pMainObject);
            p_dlg->SetProbaDataModel (pProbaDataModel);
            p_dlg->SetData (proc_data);
            p_dlg->SetModeView ();
            p_dlg->show ();
            p_dlg->MakeDataForReport (/*ParamsCommon, */ParamsShear);
            p_dlg->hide ();
        }
    }

    return true;
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
bool ReportParamsDialog_v3 :: PrepareReportParamsFrozenCmprs ()
{
    // предварительная очистка данных ParamsFrozenCmprs

//  ParamsFrozenCmprs.ClearData ();


    // заполнение данных Params в зависимости от того, с
    // каким видом расчёта работает данный диалог

    if (0);

    // если тип расчёта, для которого формируется отчёт - FROZENCMPRS

    if (ReportType == reptypeFROZENCMPRS)
    {
        // считывание текущей обработки FROZENCMPRS для указанной пробы
        TDBTableRecordProba proba;
        QVariant v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROBA_DATA);
        proba = v.value <TDBTableRecordProba> ();

        // считывание текущей обработки для указанной пробы
        bool proc_read_result = false;
        TDBTableProcess_FrozenCmprs proc_data;

        proc_read_result = pMainObject->DBGetProcessByProba_FrozenCmprs (proba, &proc_data);
        if (!proc_read_result)
        {
            pMainObject->ShowErr ("Ошибка при считывании записи из БД!\nКод ошибки E0R70");
            return false;
        }

        // производится
        // занесение значений (и графиков) в структуру данных отчёта

        {
            DialogProcessFrozenCmprs *p_dlg = new DialogProcessFrozenCmprs (this);
            p_dlg->SetMainObject (pMainObject);
            p_dlg->SetProbaDataModel (pProbaDataModel);
            p_dlg->SetData (proc_data);
            p_dlg->SetModeView ();
            p_dlg->show ();
            p_dlg->MakeDataForReport (/*ParamsCommon, */ParamsFrozenCmprs);
            p_dlg->hide ();
        }
    }

    return true;
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
bool ReportParamsDialog_v3 :: PrepareReportParamsSlump ()
{
    // предварительная очистка данных ParamsSlump

//  ParamsSlump.ClearData ();


    // заполнение данных Params в зависимости от того, с
    // каким видом расчёта работает данный диалог

    if (0);

    // если тип расчёта, для которого формируется отчёт - SLUMP

    if (ReportType == reptypeSLUMP)
    {
/*
        // считывание текущей обработки SLUMP для указанной пробы
        TDBTableRecordProba proba;
        QVariant v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROBA_DATA);
        proba = v.value <TDBTableRecordProba> ();

        // считывание текущей обработки для указанной пробы
        bool proc_read_result = false;
        TDBTableProcess_Universal proc_data;

        proc_read_result = pMainObject->DBGetProcessByProba_Slump (proba, &proc_data);
        if (!proc_read_result)
        {
            pMainObject->ShowErr ("Ошибка при считывании записи из БД!\nКод ошибки E0R70");
            return false;
        }
*/
        // считывание из модели данных по пробе (монолиту)
        TDBTableRecordProba proba;
        QVariant v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROBA_DATA);
        proba = v.value <TDBTableRecordProba> ();

        // считывание из модели данных по образцам, относящимся к пробе
        // и считывание данных экспериментов по ним
        QList <spcExpType_SLUMP::TObrazecAndExperimentData> obrazcy;
        obrazcy.clear ();
        int obrazcy_count = pProbaDataModel->data (QModelIndex(), pdrltypeGET_OBRAZCY_COUNT).toInt();
        for (int i=0; i<obrazcy_count; i++)
        {
            // считывание данных, описывающих образец
            spcExpType_SLUMP::TObrazecAndExperimentData obrazec;

            TDBTableRecordObrazec universal_obrazec;
            QModelIndex obrazec_pointer = pProbaDataModel->index (i, 0);
            v = pProbaDataModel->data (obrazec_pointer, pdrltypeGET_OBRAZEC_DATA);
            universal_obrazec = v.value <TDBTableRecordObrazec> ();

            // считывание данных эксперимента, проведённого над данным образцом
            obrazec.ReadObrazecDataFromDBStruct (&universal_obrazec);
            TDBTableExperimentMetaData_Universal meta_data;
            meta_data.CDATA.OBRAZEC_DATA.ID = universal_obrazec.ID;
            bool db_result = false;
            db_result = pMainObject->DBGetRecExperimentMetaDataByObrazec_Slump (&meta_data);
            if (!db_result)
            {
                continue;
            }
            obrazec.ReadExperimentDataFromDBStruct (&meta_data, pMainObject->GetFileArchieveDirPath ());

            obrazcy.append (obrazec);
        }

        // считывание текущей обработки для указанной пробы
        bool curr_record_result = false;
        TDBTableProcess_Universal proc_data_in_db_format;
        curr_record_result = pMainObject->DBGetProcessByProba_Slump (proba, &proc_data_in_db_format);
        if (!curr_record_result)
        {
            pMainObject->ShowErr ("Ошибка при считывании записи из БД!\nКод ошибки E0R70");
            return false;
        }
        spcExpType_SLUMP::TProcessData_Slump proc_data;
        proc_data.ReadFromDBStruct (&proc_data_in_db_format);

        // производится
        // занесение значений (и графиков) в структуру данных отчёта

        {
/*
            DialogProcessSlump *p_dlg = new DialogProcessSlump (this);
            p_dlg->SetMainObject (pMainObject);
            p_dlg->SetModeView ();
            p_dlg->SetProbaDataModel (pProbaDataModel);
            p_dlg->SetData (proc_data);
            p_dlg->show ();
            p_dlg->MakeDataForReport (/ * ParamsCommon, * / ParamsFrozenCmprs);
            p_dlg->hide ();
*/
            // вызов диалога обработки результатов экспериментов
            DialogProcessSlump *p_dlg = new DialogProcessSlump (this);
            p_dlg->SetModeView     ();
            p_dlg->SetMonolithData (&proba);
            p_dlg->SetObrazcyList  (&obrazcy);
            p_dlg->SetProcessData  (proc_data);
            p_dlg->show ();
            p_dlg->MakeDataForReport (ParamsSlump);
            p_dlg->hide ();
        }
    }

    // занесение данных по образцам, которые использованы в обработке
    // - получаем ID используемых в расчёте образцов
    int obrazec_id_soak_at_end   = ParamsSlump.ObrazecID_SoakAtEnd  ;
    int obrazec_id_soak_at_begin = ParamsSlump.ObrazecID_SoakAtBegin;
    // - выбирается тот образец, из которого будут браться общие данные
    int obrazec_id_for_common_data = obrazec_id_soak_at_end;
    // - для используемых образцов считываются данные
    TDBTableRecordObrazec obrazec_for_common_data;
    obrazec_for_common_data.ID = obrazec_id_for_common_data;
    pMainObject->DBGetRecObrazec (&obrazec_for_common_data);
    // - считываем данные описателя эксперимента, проведённого над этим образцом
    TDBTableExperimentMetaData_Universal experiment_metadata;
    experiment_metadata.CDATA.OBRAZEC_DATA = obrazec_for_common_data;
    bool get_metadata_result = pMainObject->DBGetRecExperimentMetaDataByObrazec_Slump (&experiment_metadata);
    if (get_metadata_result)
    {
//      ParamsSlump.ExperimentCommonParams.Mode             = experiment_metadata.CDATA.
        ParamsSlump.ExperimentCommonParams.ObrazecDiameter  = obrazec_for_common_data.BEGIN_SIZE_DIAM * 1000.0; // перевод из м в мм
        ParamsSlump.ExperimentCommonParams.ObrazecHeight    = obrazec_for_common_data.BEGIN_SIZE_H   * 1000.0; // перевод из м в мм
        ParamsSlump.ExperimentCommonParams.EquipmentName    = experiment_metadata.CDATA.EQUIPMENT;
        ParamsSlump.ExperimentCommonParams.DATE             = experiment_metadata.CDATA.DATE;
        ParamsSlump.ExperimentCommonParams.SoilState        = experiment_metadata.CDATA.GRUNT_STATE;
    }


    return true;
}
/*------------------------------------------------------------------*/

void ReportParamsDialog_v3 :: on_btnTest_clicked ()
{
    TReportParamsCommon report_params;

    StoreUsersChoice_ParamsCommon ();
//  GetData (report_params);
    report_params = ParamsCommon;

    QString tmpfile_name;
    QTemporaryFile *p_tmp_file = new QTemporaryFile ();
    p_tmp_file->open ();
//  tmpfile_name = p_tmp_file->fileName() + ".pdf";
//  tmpfile_name = p_tmp_file->fileName() + "1111." + ReportFileExtension;
    tmpfile_name = p_tmp_file->fileName() + "." + ReportFileExtension;
    p_tmp_file->close ();
    delete p_tmp_file;

    QString filename;
    filename = tmpfile_name;


    PrepareReportParamsPrs3        ();
    PrepareReportParamsCmprs       ();
    PrepareReportParamsShear       ();
    PrepareReportParamsFrozenCmprs ();
    PrepareReportParamsSlump       ();

    // установка признаков включения в отчёт различных страниц (для формата pdf)
    ParamsPrs3.UserChoiceUsePage_FiC      = ui->chkPRS3ParamsUsePage_FiC     ->isChecked ();
    ParamsPrs3.UserChoiceUsePage_Etangent = ui->chkPRS3ParamsUsePage_Etangent->isChecked ();
    ParamsPrs3.UserChoiceUsePage_E50      = ui->chkPRS3ParamsUsePage_E50     ->isChecked ();
    ParamsPrs3.UserChoiceUsePage_Eur      = ui->chkPRS3ParamsUsePage_Eur     ->isChecked ();
    ParamsPrs3.UserChoiceUsePage_Cu       = ui->chkPRS3ParamsUsePage_Cu      ->isChecked ();
    ParamsPrs3.UserChoiceUsePage_Puasson  = ui->chkPRS3ParamsUsePage_Puasson ->isChecked ();
    ParamsPrs3.UserChoiceUsePage_Dilatan  = ui->chkPRS3ParamsUsePage_Dilatan ->isChecked ();

    bool tmp_result;

    TReportToFile report;
    report.SetFileName (filename);
    report.SetReportParamsCommon      (&report_params      );
    report.SetReportParamsCmprs       (&(ParamsCmprs      ));
    report.SetReportParamsPrs3        (&(ParamsPrs3       ));
    report.SetReportParamsShear       (&(ParamsShear      ));
    report.SetReportParamsFrozenCmprs (&(ParamsFrozenCmprs));
    report.SetReportParamsSlump       (&(ParamsSlump      ));
    report.SetParentWidget (this);

 //   qDebug()<<"ReportType========================="<<ReportType; // ReportType ==  25  reptypePRS3_COMBO - pdf
                                                                 //
 //   qDebug()<<"ReportType=========================ReportFileExtension <<ParamsPrs3.FileFormat_Name"<<ReportType << ReportFileExtension <<ParamsPrs3.FileFormat_Name  ;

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
      case reptypePRS3:
        {
        bool chk_prs3_pdf_page_selected = CheckForPrs3PdfSomePageSelected ();
        if (!chk_prs3_pdf_page_selected) break;
        }
        tmp_result = report.Prs3 ();
        break;
      case reptypePRS3_COMBO:
        {
        bool chk_prs3_pdf_page_selected = CheckForPrs3PdfSomePageSelected ();

        if (!chk_prs3_pdf_page_selected) break;
        }
        tmp_result = report.Prs3 ();
        break;
      case reptypeCMPRS:
        tmp_result = report.Cmprs ();
        break;
      case reptypeSHEAR:
        tmp_result = report.Shear ();
        break;
      case reptypeFROZENCMPRS:
        tmp_result = report.FrozenCmprs ();
        break;
      case reptypeSLUMP:
        tmp_result = report.Slump ();
        break;
      default:
        tmp_result = report.Cmprs ();
        break;
    }

    if (tmp_result) QDesktopServices::openUrl(QUrl(QString("file:///") + filename, QUrl::TolerantMode));
//  return tmp_result;
}

/*------------------------------------------------------------------*/
void ReportParamsDialog_v3 :: on_btnValueFormat_clicked ()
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

    p_dlg->SetPRS3_Format_Plot_Pressure (ParamsPrs3.Format_Plot_Pressure);
    p_dlg->SetPRS3_AxisDir_Plot_Epsylon (ParamsPrs3.AxisDir_Plot_Epsylon);

    p_dlg->SetPRS3_NN_KN_KD_Full (ParamsPrs3.UseSchemaFullName);

//  p_dlg->SetPRS3_Legend (ParamsPrs3.Legend);
    p_dlg->SetPRS3_Legend_Plot    (ParamsPrs3.Legend_Plot);
    p_dlg->SetPRS3_LegendPos_Plot (ParamsPrs3.LegendPos_Plot);

    p_dlg->SetCMPRS_Format_P        (ParamsCmprs.Format_P       );
    p_dlg->SetCMPRS_Format_Epsylon  (ParamsCmprs.Format_Epsylon );
    p_dlg->SetCMPRS_Format_Eoed     (ParamsCmprs.Format_Eoed    );
    p_dlg->SetCMPRS_Format_m0       (ParamsCmprs.Format_m0      );
    p_dlg->SetCMPRS_Format_m        (ParamsCmprs.Format_m       );
    p_dlg->SetCMPRS_Format_DeltaH   (ParamsCmprs.Format_DeltaH  );
    p_dlg->SetCMPRS_Format_e_porist (ParamsCmprs.Format_e_porist);

    p_dlg->SetCMPRS_Format_Plot_Pressure  (ParamsCmprs.Format_Plot_Pressure );
    p_dlg->SetCMPRS_AxisDir_Plot_Epsylon  (ParamsCmprs.AxisDir_Plot_Epsylon );
    p_dlg->SetCMPRS_AxisDir_Plot_e_porist (ParamsCmprs.AxisDir_Plot_e_porist);

    p_dlg->SetCMPRS_GraphPLogarithm (ParamsCmprs.GraphPLogarithm);
    p_dlg->SetCMPRS_Legend_Plot    (ParamsCmprs.Legend_Plot);
    p_dlg->SetCMPRS_LegendPos_Plot (ParamsCmprs.LegendPos_Plot);


    p_dlg->SetSHEAR_Format_Fi  (ParamsShear.Format_Fi );
    p_dlg->SetSHEAR_Format_C   (ParamsShear.Format_C  );

    p_dlg->SetSHEAR_Format_ExperimentData_Pressure (ParamsShear.Format_ExperimentData_Pressure);

    p_dlg->SetSHEAR_Format_Plot_Pressure (ParamsShear.Format_Plot_Pressure);
    p_dlg->SetSHEAR_AxisDir_Plot_Epsylon (ParamsShear.AxisDir_Plot_Epsylon);

    p_dlg->SetSHEAR_Legend_Plot    (ParamsShear.Legend_Plot);
    p_dlg->SetSHEAR_LegendPos_Plot (ParamsShear.LegendPos_Plot);

    p_dlg->SetFROZENCMPRS_Format_P        (ParamsFrozenCmprs.Format_P       );
    p_dlg->SetFROZENCMPRS_Format_Epsylon  (ParamsFrozenCmprs.Format_Epsylon );
    p_dlg->SetFROZENCMPRS_Format_DeltaH   (ParamsFrozenCmprs.Format_DeltaH  );
    p_dlg->SetFROZENCMPRS_Format_Ef       (ParamsFrozenCmprs.Format_Ef      );
    p_dlg->SetFROZENCMPRS_Format_mf       (ParamsFrozenCmprs.Format_mf      );
    p_dlg->SetFROZENCMPRS_Format_Ath      (ParamsFrozenCmprs.Format_Ath     );
    p_dlg->SetFROZENCMPRS_Format_mth      (ParamsFrozenCmprs.Format_mth     );
    p_dlg->SetFROZENCMPRS_Format_H        (ParamsFrozenCmprs.Format_H       );
    p_dlg->SetFROZENCMPRS_Format_e_porist (ParamsFrozenCmprs.Format_e_porist);

    p_dlg->SetFROZENCMPRS_Format_Plot_Pressure (ParamsFrozenCmprs.Format_Plot_Pressure);
    p_dlg->SetFROZENCMPRS_AxisDir_Plot_Epsylon (ParamsFrozenCmprs.AxisDir_Plot_Epsylon);

    p_dlg->SetFROZENCMPRS_Legend_Plot    (ParamsFrozenCmprs.Legend_Plot);
    p_dlg->SetFROZENCMPRS_LegendPos_Plot (ParamsFrozenCmprs.LegendPos_Plot);

    p_dlg->SetSLUMP_Format_P        (ParamsSlump.Format_P       );
    p_dlg->SetSLUMP_Format_Epsylon  (ParamsSlump.Format_Epsylon );
//  p_dlg->SetSLUMP_Format_Eoed     (ParamsSlump.Format_Eoed    );
//  p_dlg->SetSLUMP_Format_m0       (ParamsSlump.Format_m0      );
//  p_dlg->SetSLUMP_Format_m        (ParamsSlump.Format_m       );
    p_dlg->SetSLUMP_Format_DeltaH   (ParamsSlump.Format_DeltaH  );
    p_dlg->SetSLUMP_Format_e_porist (ParamsSlump.Format_e_porist);

    p_dlg->SetSLUMP_Format_Plot_Pressure  (ParamsSlump.Format_Plot_Pressure );
    p_dlg->SetSLUMP_AxisDir_Plot_Epsylon  (ParamsSlump.AxisDir_Plot_Epsylon );
//  p_dlg->SetSLUMP_AxisDir_Plot_e_porist (ParamsSlump.AxisDir_Plot_e_porist);

//  p_dlg->SetSLUMP_GraphPLogarithm (ParamsSlump.GraphPLogarithm);
    p_dlg->SetSLUMP_Legend_Plot     (ParamsSlump.Legend_Plot);
    p_dlg->SetSLUMP_LegendPos_Plot  (ParamsSlump.LegendPos_Plot);




    p_dlg->HideAllGroups ();
    if (0);
    else if (ReportType == reptypePRS3_FCE   ) p_dlg->SetVisibleGroup_Prs3        (true);
    else if (ReportType == reptypePRS3_FC    ) p_dlg->SetVisibleGroup_Prs3        (true);
    else if (ReportType == reptypePRS3_E     ) p_dlg->SetVisibleGroup_Prs3        (true);
    else if (ReportType == reptypePRS3       ) p_dlg->SetVisibleGroup_Prs3        (true);
    else if (ReportType == reptypePRS3_COMBO ) p_dlg->SetVisibleGroup_Prs3        (true);
    else if (ReportType == reptypeCMPRS      ) p_dlg->SetVisibleGroup_Cmprs       (true);
    else if (ReportType == reptypeSHEAR      ) p_dlg->SetVisibleGroup_Shear       (true);
    else if (ReportType == reptypeFROZENCMPRS) p_dlg->SetVisibleGroup_FrozenCmprs (true);
    else if (ReportType == reptypeSLUMP      ) p_dlg->SetVisibleGroup_Slump       (true);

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

        ParamsPrs3.Format_Plot_Pressure = p_dlg->GetPRS3_Format_Plot_Pressure ();
        ParamsPrs3.AxisDir_Plot_Epsylon = p_dlg->GetPRS3_AxisDir_Plot_Epsylon ();

        ParamsPrs3.UseSchemaFullName = p_dlg->GetPRS3_NN_KN_KD_Full ();
        ParamsPrs3.Legend_Plot       = p_dlg->GetPRS3_Legend_Plot ();
        ParamsPrs3.LegendPos_Plot    = p_dlg->GetPRS3_LegendPos_Plot ();

        ParamsCmprs.Format_P        = p_dlg->GetCMPRS_Format_P        ();
        ParamsCmprs.Format_Epsylon  = p_dlg->GetCMPRS_Format_Epsylon  ();
        ParamsCmprs.Format_Eoed     = p_dlg->GetCMPRS_Format_Eoed     ();
        ParamsCmprs.Format_m0       = p_dlg->GetCMPRS_Format_m0       ();
        ParamsCmprs.Format_m        = p_dlg->GetCMPRS_Format_m        ();
        ParamsCmprs.Format_DeltaH   = p_dlg->GetCMPRS_Format_DeltaH   ();
        ParamsCmprs.Format_e_porist = p_dlg->GetCMPRS_Format_e_porist ();

        ParamsCmprs.Format_Plot_Pressure = p_dlg->GetCMPRS_Format_Plot_Pressure ();
        ParamsCmprs.AxisDir_Plot_Epsylon = p_dlg->GetCMPRS_AxisDir_Plot_Epsylon ();
        ParamsCmprs.AxisDir_Plot_e_porist = p_dlg->GetCMPRS_AxisDir_Plot_e_porist ();

        ParamsCmprs.GraphPLogarithm   = p_dlg->GetCMPRS_GraphPLogarithm ();
        ParamsCmprs.Legend_Plot       = p_dlg->GetCMPRS_Legend_Plot ();
        ParamsCmprs.LegendPos_Plot    = p_dlg->GetCMPRS_LegendPos_Plot ();

        ParamsShear.Format_Fi  = p_dlg->GetSHEAR_Format_Fi  ();
        ParamsShear.Format_C   = p_dlg->GetSHEAR_Format_C   ();

        ParamsShear.Format_ExperimentData_Pressure = p_dlg->GetSHEAR_Format_ExperimentData_Pressure ();

        ParamsShear.Format_Plot_Pressure = p_dlg->GetSHEAR_Format_Plot_Pressure ();
        ParamsShear.AxisDir_Plot_Epsylon = p_dlg->GetSHEAR_AxisDir_Plot_Epsylon ();

        ParamsShear.Legend_Plot       = p_dlg->GetSHEAR_Legend_Plot ();
        ParamsShear.LegendPos_Plot    = p_dlg->GetSHEAR_LegendPos_Plot ();


        ParamsFrozenCmprs.Format_P        = p_dlg->GetFROZENCMPRS_Format_P        ();
        ParamsFrozenCmprs.Format_Epsylon  = p_dlg->GetFROZENCMPRS_Format_Epsylon  ();
        ParamsFrozenCmprs.Format_DeltaH   = p_dlg->GetFROZENCMPRS_Format_DeltaH   ();
        ParamsFrozenCmprs.Format_Ef       = p_dlg->GetFROZENCMPRS_Format_Ef       ();
        ParamsFrozenCmprs.Format_mf       = p_dlg->GetFROZENCMPRS_Format_mf       ();
        ParamsFrozenCmprs.Format_Ath      = p_dlg->GetFROZENCMPRS_Format_Ath      ();
        ParamsFrozenCmprs.Format_mth      = p_dlg->GetFROZENCMPRS_Format_mth      ();
        ParamsFrozenCmprs.Format_H        = p_dlg->GetFROZENCMPRS_Format_H        ();
        ParamsFrozenCmprs.Format_e_porist = p_dlg->GetFROZENCMPRS_Format_e_porist ();

        ParamsFrozenCmprs.Format_Plot_Pressure = p_dlg->GetFROZENCMPRS_Format_Plot_Pressure ();
        ParamsFrozenCmprs.AxisDir_Plot_Epsylon = p_dlg->GetFROZENCMPRS_AxisDir_Plot_Epsylon ();

        ParamsFrozenCmprs.Legend_Plot     = p_dlg->GetFROZENCMPRS_Legend_Plot ();
        ParamsFrozenCmprs.LegendPos_Plot  = p_dlg->GetFROZENCMPRS_LegendPos_Plot ();

        ParamsSlump.Format_P        = p_dlg->GetSLUMP_Format_P        ();
        ParamsSlump.Format_Epsylon  = p_dlg->GetSLUMP_Format_Epsylon  ();
//      ParamsSlump.Format_Eoed     = p_dlg->GetSLUMP_Format_Eoed     ();
//      ParamsSlump.Format_m0       = p_dlg->GetSLUMP_Format_m0       ();
//      ParamsSlump.Format_m        = p_dlg->GetSLUMP_Format_m        ();
        ParamsSlump.Format_DeltaH   = p_dlg->GetSLUMP_Format_DeltaH   ();
        ParamsSlump.Format_e_porist = p_dlg->GetSLUMP_Format_e_porist ();

        ParamsSlump.Format_Plot_Pressure  = p_dlg->GetSLUMP_Format_Plot_Pressure ();
        ParamsSlump.AxisDir_Plot_Epsylon  = p_dlg->GetSLUMP_AxisDir_Plot_Epsylon ();
//      ParamsSlump.AxisDir_Plot_e_porist = p_dlg->GetSLUMP_AxisDir_Plot_e_porist ();

//      ParamsSlump.GraphPLogarithm   = p_dlg->GetSLUMP_GraphPLogarithm ();
        ParamsSlump.Legend_Plot       = p_dlg->GetSLUMP_Legend_Plot ();
        ParamsSlump.LegendPos_Plot    = p_dlg->GetSLUMP_LegendPos_Plot ();

    }
}
/*------------------------------------------------------------------*/

void ReportParamsDialog_v3 :: on_btnFileFormat_clicked()
{
    TDialog_ReportParamsFileFormat *p_dlg = new TDialog_ReportParamsFileFormat (this);

    if (0);
    else if ((ReportType == reptypePRS3) || (ReportType == reptypePRS3_FCE) || (ReportType == reptypePRS3_E) || (ReportType == reptypePRS3_FC) || (ReportType == reptypePRS3_COMBO))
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
    else if (ReportType == reptypeFROZENCMPRS)
    {
        p_dlg->SetSelectedFormat      (ParamsFrozenCmprs.FileFormat_Name               );
        p_dlg->SetMSWordTemplateFile  (ParamsFrozenCmprs.FileFormat_MSWordTemplateFile );
        p_dlg->SetMSExcelTemplateFile (ParamsFrozenCmprs.FileFormat_MSExcelTemplateFile);
    }
    else if (ReportType == reptypeSLUMP)
    {
        p_dlg->SetSelectedFormat      (ParamsSlump.FileFormat_Name               );
        p_dlg->SetMSWordTemplateFile  (ParamsSlump.FileFormat_MSWordTemplateFile );
        p_dlg->SetMSExcelTemplateFile (ParamsSlump.FileFormat_MSExcelTemplateFile);
    }
    else return;

    if (p_dlg->exec() == QDialog :: Accepted)
    {
        qDebug()<<"hera_____________________________________";

        if (0);
        else if ((ReportType == reptypePRS3) || (ReportType == reptypePRS3_FCE) || (ReportType == reptypePRS3_E) || (ReportType == reptypePRS3_FC) || (ReportType == reptypePRS3_COMBO))
        { // dbf
            ParamsPrs3.FileFormat_Name                 = p_dlg->GetSelectedFormat      ();
            ParamsPrs3.FileFormat_MSWordTemplateFile   = p_dlg->GetMSWordTemplateFile  ();
            ParamsPrs3.FileFormat_MSExcelTemplateFile  = p_dlg->GetMSExcelTemplateFile ();
            qDebug()<<"hera1111111111_____________________________________"<<ParamsPrs3.FileFormat_Name;

        }
        else if (ReportType == reptypeCMPRS)
        {
            ParamsCmprs.FileFormat_Name                = p_dlg->GetSelectedFormat      ();
            ParamsCmprs.FileFormat_MSWordTemplateFile  = p_dlg->GetMSWordTemplateFile  ();
            ParamsCmprs.FileFormat_MSExcelTemplateFile = p_dlg->GetMSExcelTemplateFile ();
            qDebug()<<"hera2222222_____________________________________"<<ParamsPrs3.FileFormat_Name;

        }
        else if (ReportType == reptypeSHEAR)
        {
            ParamsShear.FileFormat_Name                = p_dlg->GetSelectedFormat      ();
            ParamsShear.FileFormat_MSWordTemplateFile  = p_dlg->GetMSWordTemplateFile  ();
            ParamsShear.FileFormat_MSExcelTemplateFile = p_dlg->GetMSExcelTemplateFile ();
            qDebug()<<"hera333333333_____________________________________";

        }
        else if (ReportType == reptypeFROZENCMPRS)
        {
            ParamsFrozenCmprs.FileFormat_Name                = p_dlg->GetSelectedFormat      ();
            ParamsFrozenCmprs.FileFormat_MSWordTemplateFile  = p_dlg->GetMSWordTemplateFile  ();
            ParamsFrozenCmprs.FileFormat_MSExcelTemplateFile = p_dlg->GetMSExcelTemplateFile ();
            qDebug()<<"hera4444444444_____________________________________";

        }
        else if (ReportType == reptypeSLUMP)
        {
            ParamsSlump.FileFormat_Name                = p_dlg->GetSelectedFormat      ();
            ParamsSlump.FileFormat_MSWordTemplateFile  = p_dlg->GetMSWordTemplateFile  ();
            ParamsSlump.FileFormat_MSExcelTemplateFile = p_dlg->GetMSExcelTemplateFile ();
            qDebug()<<"hera555555555555_____________________________________";

        }
        else return;


//      ReportFileExtension = p_dlg->GetExtensionFromFileFormat ();
        ReportFileExtension = GetExtensionFromFileFormat ();
        ReportFileName = MakeNewReportFileName ();
        ShowReportFileName ();
    }
}
/*------------------------------------------------------------------*/
QString ReportParamsDialog_v3 :: GetExtensionFromFileFormat (/*QString FormatName, QString TemplateFileName*/)
{
    QString extension = "";

//  QString format_name = FileFormat_Name;
    QString format_name       = "";
    QString template_filename = "";
    QString template_filename_msword  = "";
    QString template_filename_msexcel = "";

    if (0);
    else if ((ReportType == reptypePRS3) || (ReportType == reptypePRS3_FCE) || (ReportType == reptypePRS3_E) || (ReportType == reptypePRS3_FC) || (ReportType == reptypePRS3_COMBO))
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
    else if (ReportType == reptypeFROZENCMPRS)
    {
        format_name               = ParamsFrozenCmprs.FileFormat_Name ;
        template_filename_msword  = ParamsFrozenCmprs.FileFormat_MSWordTemplateFile ;
        template_filename_msexcel = ParamsFrozenCmprs.FileFormat_MSExcelTemplateFile;
    }
    else if (ReportType == reptypeSLUMP)
    {
        format_name               = ParamsSlump.FileFormat_Name ;
        template_filename_msword  = ParamsSlump.FileFormat_MSWordTemplateFile ;
        template_filename_msexcel = ParamsSlump.FileFormat_MSExcelTemplateFile;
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
void ReportParamsDialog_v3 :: ShowReportFileName ()
{
    QString format_name       = "";
    if (0);
    else if ((ReportType == reptypePRS3) || (ReportType == reptypePRS3_FCE) || (ReportType == reptypePRS3_E) || (ReportType == reptypePRS3_FC) || (ReportType == reptypePRS3_COMBO))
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
    else if (ReportType == reptypeFROZENCMPRS)
    {
        format_name               = ParamsFrozenCmprs.FileFormat_Name ;
    }
    else if (ReportType == reptypeSLUMP)
    {
        format_name               = ParamsSlump.FileFormat_Name ;
    }
    else return;

#if 0
    ui->edtReportFileName->setText (ReportFullFileName ());
    ui->grpFile->setTitle (QString ("Файл с отчётом (формат ") + format_name + QString (")"));
#endif

}
/*------------------------------------------------------------------*/

void ReportParamsDialog_v3::on_chkPRS3ParamsUsePage_FiC_clicked()
{
    // реакция на выбор параметров Fi, C
/*
    if (!ui->chkPRS3ParamsUsePage_FiC->isChecked()) return;

    // считывание текущей обработки для указанной пробы
    bool curr_record_result = false;
    QVariant             all_process_v;
    TDBAllProcessOfProba all_process;
    all_process_v = pProbaDataModel->data (QModelIndex(), pdrltypeGET_PROCESS_DATA_OF_PROBA);
    all_process   = all_process_v.value <TDBAllProcessOfProba> ();
    TDBTableProcess_Prs3 proc_data;
    proc_data = all_process.GetProcess_PRS3_FromCombined (PARAM_SHORT_NAME_COMBINED_PRS3_FI);
//  TDBAllProcessOfProba :: TProcType proc_type = all_process.GetProcType_PRS3_FromCombined (PARAM_SHORT_NAME_COMBINED_PRS3_FI);

    // если значение не рассчитано, то выход
    if (!proc_data.IsProcessed_Fi ()) return;

    DialogProcessPrs3FCE *p_dlg = new DialogProcessPrs3FCE (this);
    p_dlg->SetMainObject (pMainObject);
    p_dlg->SetProbaDataModel (pProbaDataModel);
    p_dlg->SetData (proc_data);
    p_dlg->SetModeView ();
//  p_dlg->exec ();
    p_dlg->show ();
    p_dlg->MakeDataForReport ();
    p_dlg->hide ();

    SetData_Prs3 (TDataManager::ReportParamsPrs3);
*/
}


/*------------------------------------------------------------------*/
bool ReportParamsDialog_v3 :: CheckForPrs3PdfSomePageSelected ()
{
    bool result = true ;

    if ( ((ReportType == reptypePRS3) || (ReportType == reptypePRS3_COMBO)) &&
         !ParamsPrs3.UserChoiceUsePage_FiC                                  &&
         !ParamsPrs3.UserChoiceUsePage_Etangent                             &&
         !ParamsPrs3.UserChoiceUsePage_E50                                  &&
         !ParamsPrs3.UserChoiceUsePage_Eur                                  &&
         !ParamsPrs3.UserChoiceUsePage_Cu                                   &&
         !ParamsPrs3.UserChoiceUsePage_Puasson                              &&
         !ParamsPrs3.UserChoiceUsePage_Dilatan                              &&
         (ParamsPrs3.FileFormat_Name != QString ("MSWord" ))                &&
         (ParamsPrs3.FileFormat_Name != QString ("MSExcel"))                &&
         true
       )
    {
        QMessageBox msgBox (QMessageBox::Warning,
                            QString::fromUtf8("Предупреждение"),
                            QString::fromUtf8("Не выбрано ни одного листа pdf-отчёта по трёхосному сжатию.\n"
                                              "Для формирования отчёта откройте вкладку \"PDF-выбор параметров\"\n"
                                              "и в группе \"Параметры отчёта по эксперименту трёхосного сжатия\""
                                              "отметьте нужные листы"
                                             ),
                            0, this);
        msgBox.exec ();
        result = false;
    }

    return result;
}
/*------------------------------------------------------------------*/

void ReportParamsDialog_v3::on_btnTest_3_clicked()
{

}
//***********************************************************************************************
// Нажатие кнопки Тест pdf
void ReportParamsDialog_v3::on_btnTestPdf_clicked()
{
    MkMakeTest(0);
 #if 0
    TReportParamsCommon report_params;

    StoreUsersChoice_ParamsCommon ();
//  GetData (report_params);
    report_params = ParamsCommon;

    QString tmpfile_name;
    QTemporaryFile *p_tmp_file = new QTemporaryFile ();
     p_tmp_file->open ();
      tmpfile_name = p_tmp_file->fileName() + ".pdf";
//  tmpfile_name = p_tmp_file->fileName() + "1111." + ReportFileExtension;
/////    tmpfile_name = p_tmp_file->fileName() + "." + ReportFileExtension;
///ParamsPrs3.FileFormat_Name != QString ("MSWord" )

     p_tmp_file->close ();
    delete p_tmp_file;

//*****************************************************
// не забыть восстановление
//     QString ReportFileExtension_old=ReportFileExtension;
//     QString ParamsPrs3_FileFormat_Name_old=ParamsPrs3.FileFormat_Name;
//     ReportFileExtension="pdf";
//     ParamsPrs3.FileFormat_Name="Pdf";
     MkSetParamReport("pdf","Pdf" );
//*************************************************8
     QString filename;
     filename = tmpfile_name;


     PrepareReportParamsPrs3        ();
     PrepareReportParamsCmprs       ();
     PrepareReportParamsShear       ();
     PrepareReportParamsFrozenCmprs ();
     PrepareReportParamsSlump       ();

    // установка признаков включения в отчёт различных страниц (для формата pdf)
     ParamsPrs3.UserChoiceUsePage_FiC      = ui->chkPRS3ParamsUsePage_FiC     ->isChecked ();
     ParamsPrs3.UserChoiceUsePage_Etangent = ui->chkPRS3ParamsUsePage_Etangent->isChecked ();
     ParamsPrs3.UserChoiceUsePage_E50      = ui->chkPRS3ParamsUsePage_E50     ->isChecked ();
     ParamsPrs3.UserChoiceUsePage_Eur      = ui->chkPRS3ParamsUsePage_Eur     ->isChecked ();
     ParamsPrs3.UserChoiceUsePage_Cu       = ui->chkPRS3ParamsUsePage_Cu      ->isChecked ();
     ParamsPrs3.UserChoiceUsePage_Puasson  = ui->chkPRS3ParamsUsePage_Puasson ->isChecked ();
     ParamsPrs3.UserChoiceUsePage_Dilatan  = ui->chkPRS3ParamsUsePage_Dilatan ->isChecked ();

     bool tmp_result=false;

     TReportToFile report;
     report.SetFileName (filename);
     report.SetReportParamsCommon      (&report_params      );
     report.SetReportParamsCmprs       (&(ParamsCmprs      ));
     report.SetReportParamsPrs3        (&(ParamsPrs3       ));
     report.SetReportParamsShear       (&(ParamsShear      ));
     report.SetReportParamsFrozenCmprs (&(ParamsFrozenCmprs));
     report.SetReportParamsSlump       (&(ParamsSlump      ));
     report.SetParentWidget (this);

//     if (
//          !ParamsPrs3.UserChoiceUsePage_FiC                                  &&
//          !ParamsPrs3.UserChoiceUsePage_Etangent                             &&
//          !ParamsPrs3.UserChoiceUsePage_E50                                  &&
//          !ParamsPrs3.UserChoiceUsePage_Eur                                  &&
//          !ParamsPrs3.UserChoiceUsePage_Cu                                   &&
//          !ParamsPrs3.UserChoiceUsePage_Puasson                              &&
//          !ParamsPrs3.UserChoiceUsePage_Dilatan                              &&
//          true
//        )
//      {
//         QMessageBox msgBox (QMessageBox::Warning,
//                             QString::fromUtf8("Предупреждение"),
//                             QString::fromUtf8("Не выбрано ни одного листа pdf-отчёта по трёхосному сжатию.\n"
//                                               "Для формирования отчёта откройте вкладку \"PDF-выбор параметров\"\n"
//                                               "и в группе \"Параметры отчёта по эксперименту трёхосного сжатия\""
//                                               "отметьте нужные листы"
//                                              ),
//                             0, this);
//         msgBox.exec ();
//         //*****************************************************
//         //  восстановление
////          ReportFileExtension=ReportFileExtension_old;
////          ParamsPrs3.FileFormat_Name=ParamsPrs3_FileFormat_Name_old;
//        MkRestoreParamReport();

//         return;
//      }


//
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
       case reptypePRS3:
         {
         bool chk_prs3_pdf_page_selected = CheckForPrs3PdfSomePageSelected ();
         if (!chk_prs3_pdf_page_selected) break;
         }
         tmp_result = report.Prs3 ();
         break;
       case reptypePRS3_COMBO:
         {
               bool chk_prs3_pdf_page_selected = CheckForPrs3PdfSomePageSelected ();

              if (!chk_prs3_pdf_page_selected)
              {
                  MkRestoreParamReport();

                  return;
              }

         }
         tmp_result = report.Prs3 ();
         break;
       case reptypeCMPRS:
         tmp_result = report.Cmprs ();
         break;
       case reptypeSHEAR:
         tmp_result = report.Shear ();
         break;
       case reptypeFROZENCMPRS:
         tmp_result = report.FrozenCmprs ();
         break;
       case reptypeSLUMP:
         tmp_result = report.Slump ();
         break;
       default:
         tmp_result = report.Cmprs ();
         break;
     }




/////      tmp_result = report.Prs3 ();
      if (tmp_result) QDesktopServices::openUrl(QUrl(QString("file:///") + filename, QUrl::TolerantMode));
      //*****************************************************
      //  восстановление
//       ReportFileExtension=ReportFileExtension_old;
//       ParamsPrs3.FileFormat_Name=ParamsPrs3_FileFormat_Name_old;
       MkRestoreParamReport();
#endif
}

void ReportParamsDialog_v3::on_btnMSExcel_clicked()
{
    // каталог по умолчанию для поиска открываемого файла
    QString default_path_to_find_file = QDir::currentPath();
    QSettings settings(QDir(qApp->applicationDirPath()).filePath("options.ini"));
    if (settings.contains ("MSExcelTemplateFilePath"))
    {
        default_path_to_find_file = settings.value("MSExcelTemplateFilePath").toString();
    }

    QString fileName = QFileDialog :: getOpenFileName
                       (
                           this,
                           QString::fromUtf8 ("Выбрать файл с шаблоном документа MS Excel"),
//                         QDir::currentPath (),
                           default_path_to_find_file,
                           "MS Excel (*.xlsx *.xltx *.xls *.xlt);;All files (*.*)"
                       );
    ui->edtMSExcel->setText (fileName);

    // запоминаем каталог, в котором был открыт файл, как каталог по умолчанию для следующего открытия файла
    if (!fileName.isEmpty ())
    {
        QFileInfo file_info (fileName);
        default_path_to_find_file = file_info.absolutePath ();
        settings.setValue ("MSExcelTemplateFilePath", default_path_to_find_file);
    }

}
//***************************************************************************
// Нажатие кнопки редактирования файла шаблона
//***************************************************************************
//#define TEMPLATE_MSEXCEL_EDIT_PROGRAMM_NAME  "/ReportTemplateEdit.exe --noopen --msexcel"
#define TEMPLATE_EDIT_PROGRAMM_NAME            "ReportTemplateEdit.exe"
#define TEMPLATE_EDIT_PROGRAMM_OPTIONS_COMMON  "--noopen"
#define TEMPLATE_EDIT_PROGRAMM_OPTIONS_MSEXCEL "--msexcel"

void ReportParamsDialog_v3::on_btnMSExcel_EditTags_clicked()
{
    QString filename = ui->edtMSExcel->text ();

    if ((filename == "") || (filename == 0) || (filename == QString()))
    {
        QMessageBox :: warning     (this,
                                    QString::fromUtf8("Предупреждение")  ,
                                    QString::fromUtf8("Не выбран файл шаблона!")  );
        return;
    }

    // запуск программы редактирования шаблона

    QString programm_name = TEMPLATE_EDIT_PROGRAMM_NAME;
    QString programm_path = MkGetPathToTemplateEditProgramm (programm_name); // нхождение пути по которому расположена программа редактирования шаблона
    QString programm_full_name = programm_path + "/" + programm_name;

    programm_full_name = QDir::cleanPath (programm_full_name);
    programm_full_name = QString ("\"") + QDir::toNativeSeparators (programm_full_name) + QString ("\"");
    QStringList arguments;
    arguments << TEMPLATE_EDIT_PROGRAMM_OPTIONS_COMMON;
    arguments << TEMPLATE_EDIT_PROGRAMM_OPTIONS_MSEXCEL;

    filename = QDir::cleanPath (filename);
    //filename.replace (" ", "%20");
    filename = QString ("\"") + QDir::toNativeSeparators (filename) + QString ("\"");
    arguments << filename;

    QProcess template_edit_process;
    bool template_editor_start_result;

    template_editor_start_result = template_edit_process.startDetached (programm_full_name, arguments);
    if (!template_editor_start_result)
    {
        QString title = QString::fromUtf8 ("Ошибка!");
        QString text  = QString::fromUtf8 ("Не удалось запустить программу редактирования шаблона отчёта") +
//                                         QString ("\n") + filename +
                                           QString ("\n") + programm_full_name +
                                           QString ("\n") + template_edit_process.errorString ();
//                                         QString ("\n") + template_edit_process.errorString () +
//                                         QString ("\n") + command_line;

        QMessageBox :: critical (0, title, text);
    }

}
QString ReportParamsDialog_v3::MkGetPathToTemplateEditProgramm (QString argFileName)
{
    bool    find_result = false;
    QString dir_path    = ""   ;
//  find_result = SearchDirectoryPath (argFileName, dir_path);
    QDir cur_dir;
    dir_path = cur_dir.absolutePath ();
    find_result = MkSearchFilePath (dir_path, argFileName, dir_path, true);
    if (find_result)
    {
        return dir_path;
    }
    else
    {
        return QString (".");
    }
}

bool ReportParamsDialog_v3::MkSearchFilePath (QString StartDirAbsolutePath, QString FileNameToFind, QString &Path, bool IsStartSearch)
{

    Q_UNUSED (IsStartSearch);

    QDir dir (StartDirAbsolutePath);

    QDirIterator it (StartDirAbsolutePath, QStringList() << FileNameToFind, QDir::NoFilter, QDirIterator::Subdirectories);
    while (it.hasNext())
    {
        QFile f (it.next());
        QFileInfo file_info (f.fileName());
        Path = file_info.absolutePath ();
//      qDebug() << "File find: " << f.fileName () << ", Path = " << Path;
        return true;
    }

    {
        if (!dir.cdUp()) {Path = ""; return false;}
        bool result_in_subdir = MkSearchFilePath (dir.absolutePath(), FileNameToFind, Path, false);
        if (result_in_subdir) return true ;
        else                  return false;
    }
}

// Выдача в Excel
void ReportParamsDialog_v3::on_btnTestExcel_clicked()
{
//    ParamsPrs3.FileFormat_Name                 = p_dlg->GetSelectedFormat      ();
//    ParamsPrs3.FileFormat_MSWordTemplateFile   = p_dlg->GetMSWordTemplateFile  ();
//    ParamsPrs3.FileFormat_MSExcelTemplateFile  = p_dlg->GetMSExcelTemplateFile ();
    QString strTmp= ui->edtMSExcel->text();
    if (strTmp.length()==0)
     QMessageBox::warning (this,
                           "Ошибка ",
                           "Выберите файл шаблона Excel\n кнопка ...",
                            QMessageBox::Ok);
     else
       MkMakeTest(1);
}
// par==0 pdf
//      1 - Excel
//      2 - Word
void ReportParamsDialog_v3::MkMakeTest(int par,bool UseReportsDir)
{
    TReportParamsCommon report_params;

    StoreUsersChoice_ParamsCommon ();
//  GetData (report_params);
    report_params = ParamsCommon;

    //     QString ReportFileExtension_old=ReportFileExtension;
    //     QString ParamsPrs3_FileFormat_Name_old=ParamsPrs3.FileFormat_Name;
    //     ReportFileExtension="pdf";
    //     ParamsPrs3.FileFormat_Name="Pdf";

    if (par==0)   MkSetParamReport("pdf","Pdf" );
    if (par==1)   MkSetParamReport("xls","MSExcel" );
    if (par==2)   MkSetParamReport("docx","MSWord" );


    QString tmpfile_name;  //

    if (!UseReportsDir)  // используем временный файл
    {
        QTemporaryFile *p_tmp_file = new QTemporaryFile ();
         p_tmp_file->open ();

         tmpfile_name = p_tmp_file->fileName()  + "." +ReportFileExtension;

         p_tmp_file->close ();
        delete p_tmp_file;

    }
    else   // файл в директории отчётов
    {
           ReportFileName = MakeNewReportFileName ();
           tmpfile_name= ReportFullFileName ();

    }
///     ParamsPrs3.FileFormat_Name                 = p_dlg->GetSelectedFormat      ();
//     ParamsPrs3.FileFormat_MSWordTemplateFile   = p_dlg->GetMSWordTemplateFile  ();
//     ParamsPrs3.FileFormat_MSExcelTemplateFile  = p_dlg->GetMSExcelTemplateFile ();

//*****************************************************
// не забыть восстановление
//     QString ReportFileExtension_old=ReportFileExtension;
//     QString ParamsPrs3_FileFormat_Name_old=ParamsPrs3.FileFormat_Name;
//     ReportFileExtension="pdf";
//     ParamsPrs3.FileFormat_Name="Pdf";
     ParamsPrs3.FileFormat_MSExcelTemplateFile  = ui->edtMSExcel->text ();
     ParamsCmprs.FileFormat_MSExcelTemplateFile  = ui->edtMSExcel->text ();
     ParamsShear.FileFormat_MSExcelTemplateFile  = ui->edtMSExcel->text ();
     ParamsFrozenCmprs.FileFormat_MSExcelTemplateFile  = ui->edtMSExcel->text ();
     ParamsSlump.FileFormat_MSExcelTemplateFile  = ui->edtMSExcel->text ();
     // edtMSWord
     ParamsPrs3.FileFormat_MSWordTemplateFile = ui->edtMSWord->text ();
     ParamsCmprs.FileFormat_MSWordTemplateFile = ui->edtMSWord->text ();
     ParamsShear.FileFormat_MSWordTemplateFile = ui->edtMSWord->text ();
     ParamsFrozenCmprs.FileFormat_MSWordTemplateFile = ui->edtMSWord->text ();
     ParamsSlump.FileFormat_MSWordTemplateFile = ui->edtMSWord->text ();

  ///   if (par==0)   MkSetParamReport("pdf","Pdf" );
  ///   if (par==1)   MkSetParamReport("xls","MSExcel" );

//*************************************************8
     QString filename;
     filename = tmpfile_name;
     //  tmpfile_name = p_tmp_file->fileName() + "1111." + ReportFileExtension;


     PrepareReportParamsPrs3        ();
     PrepareReportParamsCmprs       ();
     PrepareReportParamsShear       ();
     PrepareReportParamsFrozenCmprs ();
     PrepareReportParamsSlump       ();

    // установка признаков включения в отчёт различных страниц (для формата pdf)
     ParamsPrs3.UserChoiceUsePage_FiC      = ui->chkPRS3ParamsUsePage_FiC     ->isChecked ();
     ParamsPrs3.UserChoiceUsePage_Etangent = ui->chkPRS3ParamsUsePage_Etangent->isChecked ();
     ParamsPrs3.UserChoiceUsePage_E50      = ui->chkPRS3ParamsUsePage_E50     ->isChecked ();
     ParamsPrs3.UserChoiceUsePage_Eur      = ui->chkPRS3ParamsUsePage_Eur     ->isChecked ();
     ParamsPrs3.UserChoiceUsePage_Cu       = ui->chkPRS3ParamsUsePage_Cu      ->isChecked ();
     ParamsPrs3.UserChoiceUsePage_Puasson  = ui->chkPRS3ParamsUsePage_Puasson ->isChecked ();
     ParamsPrs3.UserChoiceUsePage_Dilatan  = ui->chkPRS3ParamsUsePage_Dilatan ->isChecked ();

     bool tmp_result=false;

     TReportToFile report;
     report.SetFileName (filename);
     report.SetReportParamsCommon      (&report_params      );
     report.SetReportParamsCmprs       (&(ParamsCmprs      ));
     report.SetReportParamsPrs3        (&(ParamsPrs3       ));
     report.SetReportParamsShear       (&(ParamsShear      ));
     report.SetReportParamsFrozenCmprs (&(ParamsFrozenCmprs));
     report.SetReportParamsSlump       (&(ParamsSlump      ));
     report.SetParentWidget (this);



//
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
       case reptypePRS3:
         {
         bool chk_prs3_pdf_page_selected = CheckForPrs3PdfSomePageSelected ();
         if (!chk_prs3_pdf_page_selected) break;
         }
         tmp_result = report.Prs3 ();
         break;
       case reptypePRS3_COMBO:
         {
               bool chk_prs3_pdf_page_selected = CheckForPrs3PdfSomePageSelected ();

              if (!chk_prs3_pdf_page_selected)
              {
                  MkRestoreParamReport();

                  return;
              }

         }
         tmp_result = report.Prs3 ();
         break;
       case reptypeCMPRS:
         tmp_result = report.Cmprs ();
         break;
       case reptypeSHEAR:
         tmp_result = report.Shear ();
         break;
       case reptypeFROZENCMPRS:
         tmp_result = report.FrozenCmprs ();
         break;
       case reptypeSLUMP:
         tmp_result = report.Slump ();
         break;
       default:
         tmp_result = report.Cmprs ();
         break;
     }




/////      tmp_result = report.Prs3 ();
      if (tmp_result) QDesktopServices::openUrl(QUrl(QString("file:///") + filename, QUrl::TolerantMode));
      //*****************************************************
      //  восстановление
       MkRestoreParamReport();

}
//Выбор шаблона Word
void ReportParamsDialog_v3::on_btnMSWord_clicked()
{
    // каталог по умолчанию для поиска открываемого файла
    QString default_path_to_find_file = QDir::currentPath();
    QSettings settings(QDir(qApp->applicationDirPath()).filePath("options.ini"));
    if (settings.contains ("MSWordTemplateFilePath"))
    {
        default_path_to_find_file = settings.value("MSWordTemplateFilePath").toString();
    }

    QString fileName = QFileDialog :: getOpenFileName
                       (
                           this,
                           QString::fromUtf8 ("Выбрать файл с шаблоном документа MS Word"),
//                         QDir::currentPath (),
                           default_path_to_find_file,
                           "MS Word (*.docx *.dotx *.doc *.dot);;All files (*.*)"
                       );
    ui->edtMSWord->setText (fileName);

    // запоминаем каталог, в котором был открыт файл, как каталог по умолчанию для следующего открытия файла
    if (!fileName.isEmpty ())
    {
        QFileInfo file_info (fileName);
        default_path_to_find_file = file_info.absolutePath ();
        settings.setValue ("MSWordTemplateFilePath", default_path_to_find_file);
    }

}
#define TEMPLATE_EDIT_PROGRAMM_OPTIONS_MSWORD  "--msword"

void ReportParamsDialog_v3::on_btnMSWord_EditTags_clicked()
{
    //
    QString filename = ui->edtMSWord->text ();

    if ((filename == "") || (filename == 0) || (filename == QString()))
    {
        QMessageBox :: warning     (this,
                                    QString::fromUtf8("Предупреждение")  ,
                                    QString::fromUtf8("Не выбран файл шаблона!")  );
        return;
    }

    // запуск программы редактирования шаблона

    QString programm_name = TEMPLATE_EDIT_PROGRAMM_NAME;
    QString programm_path = MkGetPathToTemplateEditProgramm (programm_name); // нхождение пути по которому расположена программа редактирования шаблона
    QString programm_full_name = programm_path + "/" + programm_name;

    programm_full_name = QDir::cleanPath (programm_full_name);
    programm_full_name = QString ("\"") + QDir::toNativeSeparators (programm_full_name) + QString ("\"");
    QStringList arguments;
    arguments << TEMPLATE_EDIT_PROGRAMM_OPTIONS_COMMON;
    arguments << TEMPLATE_EDIT_PROGRAMM_OPTIONS_MSWORD;

    filename = QDir::cleanPath (filename);
    //filename.replace (" ", "%20");
    filename = QString ("\"") + QDir::toNativeSeparators (filename) + QString ("\"");
    arguments << filename;

    QProcess template_edit_process;
    bool template_editor_start_result;

    template_editor_start_result = template_edit_process.startDetached (programm_full_name, arguments);
    if (!template_editor_start_result)
    {
        QString title = QString::fromUtf8 ("Ошибка!");
        QString text  = QString::fromUtf8 ("Не удалось запустить программу редактирования шаблона отчёта") +
//                                         QString ("\n") + filename +
                                           QString ("\n") + programm_full_name +
                                           QString ("\n") + template_edit_process.errorString ();
//                                         QString ("\n") + template_edit_process.errorString () +
//                                         QString ("\n") + command_line;

        QMessageBox :: critical (0, title, text);
    }

}
// Обработка кнопки тест Word
void ReportParamsDialog_v3::on_btnTestWord_clicked()
{
    QString strTmp= ui->edtMSWord->text();
    if (strTmp.length()==0)
     QMessageBox::warning (this,
                           "Ошибка ",
                           "Выберите файл шаблона WORD\n кнопка ...",
                           QMessageBox::Ok);

    else   MkMakeTest(2);
}

void ReportParamsDialog_v3::on_btnLogoImagePathSelect_clicked()
{

}
// Выдача в pdf
void ReportParamsDialog_v3::on_btnStorePdf_clicked()
{

    //ui->edtReportFileName->text ()
///////    qDebug()<<"ReportFileName "<< ReportFileName <<"ReportsDir "  << ReportsDir;
    MkMakeTest(0,true);
}
// Сохранение отчёта Excel в хранилище
void ReportParamsDialog_v3::on_btnStoreExcel_clicked()
{
    QString strTmp= ui->edtMSExcel->text();
    if (strTmp.length()==0)
     QMessageBox::warning (this,
                           "Ошибка ",
                           "Выберите файл шаблона Excel\n кнопка ...",
                            QMessageBox::Ok);
    else
     MkMakeTest(1,true);

}
// Сохранение отчёта Word в хранилище
void ReportParamsDialog_v3::on_btnStoreWord_clicked()
{
    QString strTmp= ui->edtMSWord->text();
    if (strTmp.length()==0)
     QMessageBox::warning (this,
                           "Ошибка ",
                           "Выберите файл шаблона WORD\n кнопка ...",
                            QMessageBox::Ok);
     else
        MkMakeTest(2,true);

}
