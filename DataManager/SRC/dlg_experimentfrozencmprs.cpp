#include <QMessageBox>
#include <QFileDialog>

#include "zip.h"
#include "unzip.h"

//#include "dialogdataenter_done.h"
#include "DATAFILE.H"

#include "dlg_experimentfrozencmprs.h"
#include "ui_dlg_experimentfrozencmprs.h"

#include "dlg_metadataprs3_sigma3question.h"

#include "dlg_experiment_scaleparams.h"

#include <math.h>
#include <stdlib.h>
#include "math_methods.h"

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
DialogExperimentFrozenCmprs::DialogExperimentFrozenCmprs(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DialogExperimentFrozenCmprs)
{
    ui->setupUi(this);

    setWindowTitle ("Данные эксперимента");

    pMainObject = 0;
    DataSourceType_ID = TDBTableExperimentMetaData_Common::dstStub;
    FileInDBName = "";
    Mode = modeStub;
    pExperimentData = 0;

//  PrevSigma3 = -1.0;

    QObject :: connect (ui->cmbSourceType, SIGNAL(currentIndexChanged(int)), this, SLOT(SlotDataSourceSelected()));

    // определение видимости кнопок различных инструментов для удаления дефектов
    // графика в зависимости от настроек программы
    QString permissions = "0";

    QSettings settings(QDir(qApp->applicationDirPath()).filePath("options.ini"));
    if (settings.contains ("ExperimentDataPermissions"))
    {
        permissions = settings.value("ExperimentDataPermissions").toString();
    }
    else
    {
        settings.setValue ("ExperimentDataPermissions", permissions);
    }

    ShowHide_DebugModeWarning (permissions);
    SetAllowToPrepareButtons  (permissions);

    // -------------------------------------------------------------
    // действия, касающиеся отображения/редактирования
    // непосредственно данных эксперимента (в виде таблицы данных
    // и графика)
    // -------------------------------------------------------------
    OriginalData.ClearData ();
    PreparedData.ClearData ();
    PreparedDataUsed.clear ();

    Xoriginal_e_t.clear ();
    Yoriginal_e_t.clear ();
    Xprepared_e_t.clear ();
    Yprepared_e_t.clear ();

    Xoriginal_p_t.clear ();
    Yoriginal_p_t.clear ();
    Xprepared_p_t.clear ();
    Yprepared_p_t.clear ();

    Xoriginal_e_p.clear ();
    Yoriginal_e_p.clear ();
    Xprepared_e_p.clear ();
    Yprepared_e_p.clear ();

    ui->wgtPlot_e_t->clearGraphs ();
    if (ui->wgtPlot_e_t->graphCount() > graphidxMAIN    ) ui->wgtPlot_e_t->graph (graphidxMAIN    )->clearData ();
    else                                                  ui->wgtPlot_e_t->addGraph ();
    if (ui->wgtPlot_e_t->graphCount() > graphidxPREPARED) ui->wgtPlot_e_t->graph (graphidxPREPARED)->clearData ();
    else                                                  ui->wgtPlot_e_t->addGraph ();
    if (ui->wgtPlot_e_t->graphCount() > graphidxFIRST_H ) ui->wgtPlot_e_t->graph (graphidxFIRST_H )->clearData ();
    else                                                  ui->wgtPlot_e_t->addGraph ();
    if (ui->wgtPlot_e_t->graphCount() > graphidxFIRST_V ) ui->wgtPlot_e_t->graph (graphidxFIRST_V )->clearData ();
    else                                                  ui->wgtPlot_e_t->addGraph ();
    if (ui->wgtPlot_e_t->graphCount() > graphidxLAST_H  ) ui->wgtPlot_e_t->graph (graphidxLAST_H  )->clearData ();
    else                                                  ui->wgtPlot_e_t->addGraph ();
    if (ui->wgtPlot_e_t->graphCount() > graphidxLAST_V  ) ui->wgtPlot_e_t->graph (graphidxLAST_V  )->clearData ();
    else                                                  ui->wgtPlot_e_t->addGraph ();

    ui->wgtPlot_p_t->clearGraphs ();
    if (ui->wgtPlot_p_t->graphCount() > graphidxMAIN    ) ui->wgtPlot_p_t->graph (graphidxMAIN    )->clearData ();
    else                                                  ui->wgtPlot_p_t->addGraph ();
    if (ui->wgtPlot_p_t->graphCount() > graphidxPREPARED) ui->wgtPlot_p_t->graph (graphidxPREPARED)->clearData ();
    else                                                  ui->wgtPlot_p_t->addGraph ();
    if (ui->wgtPlot_p_t->graphCount() > graphidxFIRST_H ) ui->wgtPlot_p_t->graph (graphidxFIRST_H )->clearData ();
    else                                                  ui->wgtPlot_p_t->addGraph ();
    if (ui->wgtPlot_p_t->graphCount() > graphidxFIRST_V ) ui->wgtPlot_p_t->graph (graphidxFIRST_V )->clearData ();
    else                                                  ui->wgtPlot_p_t->addGraph ();
    if (ui->wgtPlot_p_t->graphCount() > graphidxLAST_H  ) ui->wgtPlot_p_t->graph (graphidxLAST_H  )->clearData ();
    else                                                  ui->wgtPlot_p_t->addGraph ();
    if (ui->wgtPlot_p_t->graphCount() > graphidxLAST_V  ) ui->wgtPlot_p_t->graph (graphidxLAST_V  )->clearData ();
    else                                                  ui->wgtPlot_p_t->addGraph ();

    ui->wgtPlot_e_p->clearGraphs ();
    if (ui->wgtPlot_e_p->graphCount() > graphidxMAIN    ) ui->wgtPlot_e_p->graph (graphidxMAIN    )->clearData ();
    else                                                  ui->wgtPlot_e_p->addGraph ();
    if (ui->wgtPlot_e_p->graphCount() > graphidxPREPARED) ui->wgtPlot_e_p->graph (graphidxPREPARED)->clearData ();
    else                                                  ui->wgtPlot_e_p->addGraph ();
    if (ui->wgtPlot_e_p->graphCount() > graphidxFIRST_H ) ui->wgtPlot_e_p->graph (graphidxFIRST_H )->clearData ();
    else                                                  ui->wgtPlot_e_p->addGraph ();
    if (ui->wgtPlot_e_p->graphCount() > graphidxFIRST_V ) ui->wgtPlot_e_p->graph (graphidxFIRST_V )->clearData ();
    else                                                  ui->wgtPlot_e_p->addGraph ();
    if (ui->wgtPlot_e_p->graphCount() > graphidxLAST_H  ) ui->wgtPlot_e_p->graph (graphidxLAST_H  )->clearData ();
    else                                                  ui->wgtPlot_e_p->addGraph ();
    if (ui->wgtPlot_e_p->graphCount() > graphidxLAST_V  ) ui->wgtPlot_e_p->graph (graphidxLAST_V  )->clearData ();
    else                                                  ui->wgtPlot_e_p->addGraph ();
    if (ui->wgtPlot_e_p->graphCount() > graphidxADD1_MAIN    ) ui->wgtPlot_e_p->graph (graphidxADD1_MAIN    )->clearData ();
    else                                                       ui->wgtPlot_e_p->addGraph ();
    if (ui->wgtPlot_e_p->graphCount() > graphidxADD1_PREPARED) ui->wgtPlot_e_p->graph (graphidxADD1_PREPARED)->clearData ();
    else                                                       ui->wgtPlot_e_p->addGraph ();

    pCurveMain_e_t = new QCPCurve (ui->wgtPlot_e_t->xAxis, ui->wgtPlot_e_t->yAxis);
    pCurvePrep_e_t = new QCPCurve (ui->wgtPlot_e_t->xAxis, ui->wgtPlot_e_t->yAxis);
    ui->wgtPlot_e_t->addPlottable (pCurveMain_e_t);
    ui->wgtPlot_e_t->addPlottable (pCurvePrep_e_t);
    pCurveMain_p_t = new QCPCurve (ui->wgtPlot_p_t->xAxis, ui->wgtPlot_p_t->yAxis);
    pCurvePrep_p_t = new QCPCurve (ui->wgtPlot_p_t->xAxis, ui->wgtPlot_p_t->yAxis);
    ui->wgtPlot_p_t->addPlottable (pCurveMain_p_t);
    ui->wgtPlot_p_t->addPlottable (pCurvePrep_p_t);
    pCurveMain_e_p = new QCPCurve (ui->wgtPlot_e_p->xAxis, ui->wgtPlot_e_p->yAxis);
    pCurvePrep_e_p = new QCPCurve (ui->wgtPlot_e_p->xAxis, ui->wgtPlot_e_p->yAxis);
    ui->wgtPlot_e_p->addPlottable (pCurveMain_e_p);
    ui->wgtPlot_e_p->addPlottable (pCurvePrep_e_p);

    pCurveADD1Main_e_p = new QCPCurve (ui->wgtPlot_e_p->xAxis, ui->wgtPlot_e_p->yAxis);
    pCurveADD1Prep_e_p = new QCPCurve (ui->wgtPlot_e_p->xAxis, ui->wgtPlot_e_p->yAxis);
    ui->wgtPlot_e_p->addPlottable (pCurveADD1Main_e_p);
    ui->wgtPlot_e_p->addPlottable (pCurveADD1Prep_e_p);

    QObject :: connect (ui->wgtPlot_e_t, SIGNAL(mousePress(QMouseEvent*)), this, SLOT(SlotMouseClick_e_t(QMouseEvent*)));
    QObject :: connect (ui->wgtPlot_p_t, SIGNAL(mousePress(QMouseEvent*)), this, SLOT(SlotMouseClick_p_t(QMouseEvent*)));
    QObject :: connect (ui->wgtPlot_e_p, SIGNAL(mousePress(QMouseEvent*)), this, SLOT(SlotMouseClick_e_p(QMouseEvent*)));
    pGraphTracer_e_t = new QCPItemTracer (ui->wgtPlot_e_t);
    pGraphTracer_p_t = new QCPItemTracer (ui->wgtPlot_p_t);
    pGraphTracer_e_p = new QCPItemTracer (ui->wgtPlot_e_p);
    ShiftPressed = false;


    QObject :: connect (ui->btnPrepareCutLeft    , SIGNAL (clicked()), this, SLOT (SlotPrepDeletePointsLeft    ()));
    QObject :: connect (ui->btnPrepareCutRight   , SIGNAL (clicked()), this, SLOT (SlotPrepDeletePointsRight   ()));
    QObject :: connect (ui->btnPrepareDelInterval, SIGNAL (clicked()), this, SLOT (SlotPrepDeletePointsInterval()));
    QObject :: connect (ui->btnPrepareMoveZero   , SIGNAL (clicked()), this, SLOT (SlotPrepMoveBeginToZero     ()));
    QObject :: connect (ui->btnPrepareSmooth     , SIGNAL (clicked()), this, SLOT (SlotPrepSmooth              ()));
    QObject :: connect (ui->btnPrepareAutoCalc   , SIGNAL (clicked()), this, SLOT (SlotPrepAutoCalc            ()));
    QObject :: connect (ui->btnPrepareUndoAll    , SIGNAL (clicked()), this, SLOT (SlotPrepUndoAll             ()));
    QObject :: connect (ui->btnPrepareCombo      , SIGNAL (clicked()), this, SLOT (SlotPrepCombo               ()));
    QObject :: connect (ui->btnPrepareScale      , SIGNAL (clicked()), this, SLOT (SlotPrepScale               ()));

    ShowPanel_ExperimentData ();
    ui->btnExperimentDataPanel->setVisible (false);    // !!!ATT!!! возможность скрытия/показа панели данных эксперимента временно отключена (спрятана соответствующая кнопка)

//  QMetaObject :: invokeMethod (this, "SlotAdjustSize"    , Qt::QueuedConnection);
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
DialogExperimentFrozenCmprs::~DialogExperimentFrozenCmprs()
{
    delete ui;
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentFrozenCmprs :: SetMainObject (TDataManager *argpMainObject)
{
    pMainObject = argpMainObject;
    if (pMainObject == 0) return;

    pExperimentData = new TExperimentData_Universal (0);

    pExperimentData->SetFileArchieveDirName (pMainObject->GetFileArchieveDirPath());

    // заполнение combobox выбора типа источника данных
    FillDataSourceCombobox ();
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentFrozenCmprs :: SetData (TDBTableExperimentMetaData_FrozenCmprs *pRec)
{
    QString id_str;
    QString id_obj_str;
    QString id_proba_str;
    QString id_skv_str;
    QString proba_deep;
    QString proba_natural_press;

    if (pMainObject == 0) return;

    // Первоначальная очистка данных эксперимента
    if (pExperimentData != 0) pExperimentData->ClearData ();

    // Общие данные
    id_str     = QString::number  (pRec->CDATA.ID);
    ui->lblID          ->setText  (id_str        );

    id_obj_str = QString::number  (pRec->CDATA.OBRAZEC_DATA.PROBA_DATA.SKVAZHINA_DATA.OBJECT_DATA.ID);
    ui->lblObjectID         ->setText (id_obj_str);
    ui->lblObjectName       ->setText (pRec->CDATA.OBRAZEC_DATA.PROBA_DATA.SKVAZHINA_DATA.OBJECT_DATA.NAME);
    ui->lblObjectDescription->setText (pRec->CDATA.OBRAZEC_DATA.PROBA_DATA.SKVAZHINA_DATA.OBJECT_DATA.DESCRIPTION);

    id_skv_str = QString::number  (pRec->CDATA.OBRAZEC_DATA.PROBA_DATA.SKVAZHINA_DATA.ID);
    ui->lblSkvazhinaID  ->setText (id_skv_str);
    ui->lblSkvazhinaName->setText (pRec->CDATA.OBRAZEC_DATA.PROBA_DATA.SKVAZHINA_DATA.NAME);

    id_proba_str = QString::number  (pRec->CDATA.OBRAZEC_DATA.PROBA_DATA.ID);
    ui->lblProbaID  ->setText (id_proba_str);
    ui->lblProbaName->setText (pRec->CDATA.OBRAZEC_DATA.PROBA_DATA.PROBA_NAME);
    proba_deep = QString::number  (pRec->CDATA.OBRAZEC_DATA.PROBA_DATA.DEEP);
    ui->lblProbaDeep->setText (proba_deep);
    proba_natural_press = QString::number  (pRec->CDATA.OBRAZEC_DATA.PROBA_DATA.NATURAL_PRESSURE);
    ui->lblProbaNaturalPress->setText (proba_natural_press);

    CommonSampleHeight_mm   = pRec->CDATA.OBRAZEC_DATA.BEGIN_SIZE_H    * 1000.0;
    CommonSampleDiameter_mm = pRec->CDATA.OBRAZEC_DATA.BEGIN_SIZE_DIAM * 1000.0;

    // Данные описателя эксперимента
    ui->edtExperimentDate->setDateTime (pRec->CDATA.DATE       );
    ui->edtGruntState    ->setText     (pRec->CDATA.GRUNT_STATE);
    ui->edtEquipment     ->setText     (pRec->CDATA.EQUIPMENT  );
    ui->edtDescription   ->setText     (pRec->CDATA.DESCRIPTION);

    ///< @todo !!!ATT!!! перевести с констант индексов выбранных элементов combobox-ов на enum
//  int press_type_idx = pRec->PRESS_TYPE; // - 1;
//  if ((press_type_idx > 0) && (press_type_idx <= 2)) ui->cmbPRESS_TYPE->setCurrentIndex (press_type_idx - 1);
//  else                                               ui->cmbPRESS_TYPE->setCurrentIndex (-1);
//  int dren_type_idx = pRec->DREN_TYPE; // - 1;
//  if ((dren_type_idx >= 0) && (dren_type_idx < 3)) ui->cmbDREN_TYPE->setCurrentIndex (dren_type_idx);
    ui->spnBeta->setValue (pRec->BETA);
//  PrevSigma3 = pRec->BETA;
    ui->chkThawing->setChecked (pRec->IS_THAWING);
    ui->edtTemperature->setText (pRec->Temperature);

    if (pMainObject == 0) return;

    // Отображение поля "файл с данными в БД"
    /// DATASOURCE_SETTINGS01 - имя файла в хранилище программы
    QFileInfo file_info (pRec->CDATA.DATASOURCE_SETTINGS01);
    FileInDBName = file_info.fileName ();
    ui->lblFileInDB->setText (FileInDBName);

    // Отображение поля "тип источника данных"
    if (Mode != modeImport)
    {
        int cmb_data_source_idx = ui->cmbSourceType->findData (pRec->CDATA.DATASOURCE_TYPE);
        if (cmb_data_source_idx >= 0) ui->cmbSourceType->setCurrentIndex (cmb_data_source_idx);
        else                          ui->cmbSourceType->setCurrentIndex (-1);
    }
    SlotDataSourceSelected ();

    // Отображение дополнительных сведений по источнику данных
    // Смысл этих сведений зависит от типа источника данных,
    // соответственно, различным будет и отображение этих
    // параметров

    /// Для источников данных типа "Файл выгрузки ГеоТек":
    /// DATASOURCE_SETTINGS02 - имя исходного файла выгрузки, из
    ///                         которого производился импорт в программу
    if (pRec->CDATA.DATASOURCE_TYPE == TDBTableExperimentMetaData_Common :: dstGEOTEK_FILE)
    {
        ui->edtGeoTek_SourceFile  ->setText (pRec->CDATA.DATASOURCE_SETTINGS02);
//      ui->lblGeoTek_SourceFile  ->setText (pRec->CDATA.DATASOURCE_SETTINGS02);
        ui->edtGeoTek_SourceFile_2->setText (pRec->CDATA.DATASOURCE_SETTINGS02);
    }

    else if (pRec->CDATA.DATASOURCE_TYPE == TDBTableExperimentMetaData_Common :: dstLIGA_FILE)
    {
        ui->edtLiga_SourceFile  ->setText (pRec->CDATA.DATASOURCE_SETTINGS02);
//      ui->lblLiga_SourceFile  ->setText (pRec->CDATA.DATASOURCE_SETTINGS02);
        ui->edtLiga_SourceFile_2->setText (pRec->CDATA.DATASOURCE_SETTINGS02);
    }

    /// Для источников данных типа "Файл csv"
    /// DATASOURCE_SETTINGS01 - имя файла в хранилище программы
    /// DATASOURCE_SETTINGS02 - имя исходного файла выгрузки, из
    ///                         которого производился импорт в программу
    /// DATASOURCE_SETTINGS03 - название описателя формата (имя xml-файла
    ///                         или секции в едином xml-файле, где содержатся
    ///                         все параметры формата, позволяющие извлечь
    ///                         данные из файла-источника данных)
    /// DATASOURCE_SETTINGS04 - строка, в которой записаны условия использования
    ///                         строк файла-источника данных (вида
    ///                         "ALL", "Start;BOF;Stop;1250;Filter;5;CTC")
    else if (pRec->CDATA.DATASOURCE_TYPE == TDBTableExperimentMetaData_Common :: dstCSV_FILE)
    {
    }

    // Если диалог находится в состоянии просмотра или редактирования существующих данных эксперимента,
    // то производится открытие этих данных (считывание из архивного файла в файловом хранилище базы данных)
    if ((Mode == modeEdit) || (Mode == modeView))
    {
        // берётся zip-файл с данными из архива программы,
        // разархивируется во временный файл. Из временного
        // файла считываются данные эксперимента
        // и передаются в диалог данных эксперимента для просмотра

        // считываем имя файла в архиве
        QString zipfilename = ui->lblFileInDB->text ();

        pExperimentData->ReadFromArchiveFile (zipfilename);
        if (pExperimentData->IsError())
        {
            QMessageBox :: warning (pMainObject->GetpCommonParentWidget(), "Ошибка!", pExperimentData->GetErrorString());
            pExperimentData->ClearData ();
            return;
        }

        // установка считанных данных для представления в виде таблицы и графика
        SetOriginalExperimentData (pExperimentData->GetData());
    }

    return;
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentFrozenCmprs :: GetData (TDBTableExperimentMetaData_FrozenCmprs *pRec)
{

    // Данные описателя эксперимента
    pRec->CDATA.DATE = ui->edtExperimentDate->dateTime ();
    pRec->CDATA.GRUNT_STATE = ui->edtGruntState ->text ();
    pRec->CDATA.EQUIPMENT   = ui->edtEquipment  ->text ();
    pRec->CDATA.DESCRIPTION = ui->edtDescription->text ();

    pRec->CDATA.DATASOURCE_TYPE = DataSourceType_ID;

    /// DATASOURCE_SETTINGS01 - имя файла в хранилище программы
    pRec->CDATA.DATASOURCE_SETTINGS01 = FileInDBName;

    if (0);
    else if (DataSourceType_ID == TDBTableExperimentMetaData_Common::dstGEOTEK_FILE)
    {
        /// Для источников данных типа "Файл выгрузки ГеоТек":
        /// DATASOURCE_SETTINGS02 - имя исходного файла выгрузки, из
        ///                         которого производился импорт в программу
        pRec->CDATA.DATASOURCE_SETTINGS02 = ui->edtGeoTek_SourceFile->text ();
    }
    else if (DataSourceType_ID == TDBTableExperimentMetaData_Common::dstLIGA_FILE  )
    {
        /// Для источников данных типа "Файл выгрузки Лига":
        /// DATASOURCE_SETTINGS02 - имя исходного файла выгрузки, из
        ///                         которого производился импорт в программу
        pRec->CDATA.DATASOURCE_SETTINGS02 = ui->edtLiga_SourceFile->text ();
    }


    ///< @todo !!!ATT!!! перевести с констант индексов выбранных элементов combobox-ов на enum
//  pRec->DREN_TYPE   = ui->cmbNN_KN_KD->currentIndex () + 1;
//  pRec->DREN_TYPE   = ui->cmbDREN_TYPE->currentIndex ();
    pRec->BETA        = ui->spnBeta->value ();
    pRec->Temperature = ui->edtTemperature->text ();

//  if (ui->cmbPRESS_TYPE->currentIndex() >= 0) pRec->PRESS_TYPE = ui->cmbPRESS_TYPE->currentIndex () + 1;
//  else                                        pRec->PRESS_TYPE = 0;

    pRec->IS_THAWING = ui->chkThawing->isChecked ();

    pRec->CDATA.OBRAZEC_DATA.BEGIN_SIZE_H    = CommonSampleHeight_mm   / 1000.0;
    pRec->CDATA.OBRAZEC_DATA.BEGIN_SIZE_DIAM = CommonSampleDiameter_mm / 1000.0;

    return;
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentFrozenCmprs :: SetModeImport ()
{
//  ImportMode = true;
    Mode = modeImport;
    SetEditable (true );
    SetMainTitle   ("Импорт данных эксперимента компрессионного сжатия мерзл. грунтов");

    ui->grpDataSource->setEnabled (true);
    FileInDBSetVisible (false);
    DataSourceParamsSetEditMode (true);

    ui->cmbSourceType->setCurrentIndex (0);
    ui->cmbSourceType->setCurrentText  (ui->cmbSourceType->itemText(0));

    // -------------------------------------------------------------
    // действия, касающиеся отображения/редактирования
    // непосредственно данных эксперимента (в виде таблицы данных
    // и графика)
    // -------------------------------------------------------------
    ui->tableWidget->setEditTriggers (QAbstractItemView::NoEditTriggers);

    ui->btnPrepareCutLeft    ->setVisible (false);
    ui->btnPrepareCutRight   ->setVisible (false);
    ui->btnPrepareDelInterval->setVisible (false);
    ui->btnPrepareMoveZero   ->setVisible (false);
    ui->btnPrepareSmooth     ->setVisible (false);
    ui->btnPrepareAutoCalc   ->setVisible (false);
    ui->btnPrepareUndoAll    ->setVisible (false);
    ui->btnPrepareCombo      ->setVisible (false);
    ui->btnPrepareScale      ->setVisible (false);

    ui->lblPrepareToolsTitle ->setVisible (false);

    ui->btnCancel->setVisible (true );
    ui->btnOk    ->setVisible (true );
    ui->btnClose ->setVisible (false);
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentFrozenCmprs :: SetModeEdit ()
{
    Mode = modeEdit;
    SetEditable (true );
    SetMainTitle   ("Редактирование параметров эксперимента компрессионного сжатия мерзл. грунтов");

    // -------------------------------------------------------------
    // действия, касающиеся отображения/редактирования
    // непосредственно данных эксперимента (в виде таблицы данных
    // и графика)
    // -------------------------------------------------------------
    ui->tableWidget->setEditTriggers (QAbstractItemView::DoubleClicked);

    ui->btnPrepareCutLeft    ->setVisible (true && Allowed_PrepareButton_CutLeft    );
    ui->btnPrepareCutRight   ->setVisible (true && Allowed_PrepareButton_CutRight   );
    ui->btnPrepareDelInterval->setVisible (true && Allowed_PrepareButton_DelInterval);
    ui->btnPrepareMoveZero   ->setVisible (true && Allowed_PrepareButton_MoveZero   );
    ui->btnPrepareSmooth     ->setVisible (true && Allowed_PrepareButton_Smooth     );
    ui->btnPrepareAutoCalc   ->setVisible (true && Allowed_PrepareButton_AutoCalc   );
    ui->btnPrepareUndoAll    ->setVisible (true && Allowed_PrepareButton_UndoAll    );
    ui->btnPrepareCombo      ->setVisible (true && Allowed_PrepareButton_Combo      );
    ui->btnPrepareScale      ->setVisible (true && Allowed_PrepareButton_Scale      );

    ui->lblPrepareToolsTitle ->setVisible (true );

//  ui->chkDebugDataToFile->setVisible (true && Allowed_ChkDebugDataToFile);

//  ui->btnExperimentDataPrepareConfig->setVisible (true && Allowed_BtnExperimentDataPrepareConfig);

    ui->btnCancel->setVisible (true );
    ui->btnOk    ->setVisible (true );
    ui->btnClose ->setVisible (false);
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentFrozenCmprs :: SetModeView ()
{
    Mode = modeView;
    SetEditable (false);
    SetMainTitle   ("Просмотр параметров эксперимента компрессионного сжатия мерзл. грунтов");

    // -------------------------------------------------------------
    // действия, касающиеся отображения/редактирования
    // непосредственно данных эксперимента (в виде таблицы данных
    // и графика)
    // -------------------------------------------------------------
    ui->tableWidget->setEditTriggers (QAbstractItemView::NoEditTriggers);

    ui->btnPrepareCutLeft    ->setVisible (false);
    ui->btnPrepareCutRight   ->setVisible (false);
    ui->btnPrepareDelInterval->setVisible (false);
    ui->btnPrepareMoveZero   ->setVisible (false);
    ui->btnPrepareSmooth     ->setVisible (false);
    ui->btnPrepareAutoCalc   ->setVisible (false);
    ui->btnPrepareUndoAll    ->setVisible (false);
    ui->btnPrepareCombo      ->setVisible (false);
    ui->btnPrepareScale      ->setVisible (false);

    ui->lblPrepareToolsTitle ->setVisible (false);

    ui->btnCancel->setVisible (false);
    ui->btnOk    ->setVisible (false);
    ui->btnClose ->setVisible (true );
}



/*==================================================================*/
/*                         private methods                          */
/*==================================================================*/



/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentFrozenCmprs :: SetMainTitle (QString s)
{
    ui->lblMainTitle->setText (s);
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentFrozenCmprs :: SetEditable (bool editable)
{
    // Кнопки Ok/Cancel/Close
    ui->btnOk    ->setVisible ( editable);
    ui->btnCancel->setVisible ( editable);
    ui->btnClose ->setVisible (!editable);

     FileInDBSetVisible (true);

    // Данные эксперимента
    ui->grpCommonData    ->setEnabled (editable);
    ui->grpExperimentData->setEnabled (editable);
    ui->grpDataSource    ->setEnabled (false   );

    // Источники данных
    DataSourceParamsSetEditMode (false);

    return;
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/

// -------------------------------------------------------------
// методы (в том числе и слоты), касающиеся отображения/редак-
// тирования описателя эксперимента (metadata)
// -------------------------------------------------------------

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentFrozenCmprs :: DataSourceParamsSetEditMode (bool EditMode)
{
    // отображение параметров для источника данных "выгрузка с прибора ГеоТек"
    ui->lblGeoTek_Title1SourceFile->setVisible ( EditMode);
    ui->edtGeoTek_SourceFile      ->setVisible ( EditMode);
    ui->btnGeoTek_SourceFile      ->setVisible ( EditMode);

    ui->lblGeoTek_Title2SourceFile->setVisible (!EditMode);
//  ui->lblGeoTek_SourceFile      ->setVisible (!EditMode);
    ui->edtGeoTek_SourceFile_2    ->setVisible (!EditMode);

    // отображение параметров для источника данных "выгрузка с прибора Лига"
    ui->lblLiga_Title1SourceFile->setVisible ( EditMode);
    ui->edtLiga_SourceFile      ->setVisible ( EditMode);
    ui->btnLiga_SourceFile      ->setVisible ( EditMode);

    ui->lblLiga_Title2SourceFile->setVisible (!EditMode);
//  ui->lblLiga_SourceFile      ->setVisible (!EditMode);
    ui->edtLiga_SourceFile_2    ->setVisible (!EditMode);
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentFrozenCmprs :: FillDataSourceCombobox ()
{
    pMainObject->GetListsOfDataSourceTypes_ByExperimentID (TDataManager::exptypeFROZENCMPRS, DataSourceType_IDList, DataSourceType_TextList);
    ui->cmbSourceType->clear ();
    for (int i=0; i<DataSourceType_IDList.count(); i++)
    {
        ui->cmbSourceType->addItem (DataSourceType_TextList[i], DataSourceType_IDList[i]);
    }
    ui->cmbSourceType->setCurrentIndex (0);
    ui->cmbSourceType->setCurrentText  (ui->cmbSourceType->itemText(0));
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentFrozenCmprs :: FileInDBSetVisible (bool Visible)
{
    ui->lblTitleFileInDB->setVisible (Visible);
    ui->lblFileInDB     ->setVisible (Visible);
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentFrozenCmprs :: SlotDataSourceSelected ()
{
    DataSourceType_ID = ui->cmbSourceType->currentData().toInt ();

    if (DataSourceType_ID == TDBTableExperimentMetaData_Common::dstLIGA_FILE)
    {
        ui->stkDataSource->setCurrentIndex (0);
    }
    else if (DataSourceType_ID == TDBTableExperimentMetaData_Common::dstCOPY_FROM_TABLE)
    {
        ui->stkDataSource->setCurrentIndex (1);
    }
    else if (DataSourceType_ID == TDBTableExperimentMetaData_Common::dstGEOTEK_FILE)
    {
        ui->stkDataSource->setCurrentIndex (2);
    }
    else
    {
        ui->stkDataSource->setCurrentIndex (3);
    }
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
bool DialogExperimentFrozenCmprs :: OpenSourceFile_Liga   (QString FileName)
{
    // перед выборкой из файла Liga сначала задаются
    // высота и диаметр образца, так как в самом
    // файле эти данные не содержатся, а для расчёта
    // удельных деформаций они требуются
    pExperimentData->SetSampleHeight_mm   (CommonSampleHeight_mm  );
    pExperimentData->SetSampleDiameter_mm (CommonSampleDiameter_mm);

    // перед выборкой из файла Liga также задаётся
    // текущее значение признака оттаивания
    // если в файле будут данные, по которым можно
    // будет точно узнать было/не было оттаивание,
    // то этот признак после считывания будет высиавлен в соответствующее значение
    pExperimentData->SetFrozenCmprsIsThawing (ui->chkThawing->isChecked ());

    // при выборе нового файла с данными эксперимента,
    // производится попытка считывания этих данных.
    pExperimentData->ReadFromExtFile_Liga (FileName);
    if (pExperimentData->IsError())
    {
        QMessageBox :: warning (pMainObject->GetpCommonParentWidget(), "Ошибка!", pExperimentData->GetErrorString());
        return false;
    }

    ui->edtLiga_SourceFile->setText (FileName);

    // установка считанных данных для представления в виде таблицы и графика
    SetOriginalExperimentData (pExperimentData->GetData());

    // после выборки из файла Liga могло быть
    // обновлено текущее значение признака оттаивания
    ui->chkThawing->setChecked (pExperimentData->GetFrozenCmprsIsThawing ());

    return true ;
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
bool DialogExperimentFrozenCmprs :: OpenSourceFile_GeoTek (QString FileName)
{
    // перед выборкой из файла Liga сначала задаются
    // высота и диаметр образца, так как в самом
    // файле эти данные не содержатся, а для расчёта
    // удельных деформаций они требуются
    pExperimentData->SetSampleHeight_mm   (CommonSampleHeight_mm  );
    pExperimentData->SetSampleDiameter_mm (CommonSampleDiameter_mm);
    // при выборе нового файла с данными эксперимента,
    // производится попытка считывания этих данных.
    pExperimentData->ReadFromExtFile_GeoTek (FileName);
    if (pExperimentData->IsError())
    {
        QMessageBox :: warning (pMainObject->GetpCommonParentWidget(), "Ошибка!", pExperimentData->GetErrorString());
        return false;
    }

    ui->edtGeoTek_SourceFile->setText (FileName);

    // установка считанных данных для представления в виде таблицы и графика
    SetOriginalExperimentData (pExperimentData->GetData());

    return true ;
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentFrozenCmprs :: on_btnLiga_SourceFile_clicked ()
{
    if      (CommonSampleHeight_mm   < 1.0) {QMessageBox :: warning (pMainObject->GetpCommonParentWidget(), "Ошибка!", "Для импорта данных необходимо задать высоту  образца!"); return;}
    else if (CommonSampleDiameter_mm < 1.0) {QMessageBox :: warning (pMainObject->GetpCommonParentWidget(), "Ошибка!", "Для импорта данных необходимо задать диаметр образца!"); return;}

    // Выбор файла, содержащего данные эксперимента

    // каталог по умолчанию для поиска открываемого файла
    QString default_path_to_find_file = QDir::currentPath();
    QSettings settings(QDir(qApp->applicationDirPath()).filePath("options.ini"));
    if (settings.contains ("ExperimentDataFilePath"))
    {
        default_path_to_find_file = settings.value("ExperimentDataFilePath").toString();
    }

    QString filename = QFileDialog :: getOpenFileName
                       (
                           this,
                           QString::fromUtf8 ("Выберите файл, содержащий данные эксперимента"),
//                         QDir::currentPath (),
                           default_path_to_find_file,
                           "CSV (*.csv);;TXT (*.txt);;All files (*.*)"
                       );
    if ((filename == "") || (filename == 0) || (filename == QString())) return;

    // запоминаем каталог, в котором был открыт файл, как каталог по умолчанию для следующего открытия файла
    if (!filename.isEmpty ())
    {
        QFileInfo file_info (filename);
        default_path_to_find_file = file_info.absolutePath ();
        settings.setValue ("ExperimentDataFilePath", default_path_to_find_file);
    }

    OpenSourceFile_Liga (filename);
    return;
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentFrozenCmprs :: on_btnGeoTek_SourceFile_clicked ()
{
    // Выбор файла, содержащего данные эксперимента

    // каталог по умолчанию для поиска открываемого файла
    QString default_path_to_find_file = QDir::currentPath();
    QSettings settings(QDir(qApp->applicationDirPath()).filePath("options.ini"));
    if (settings.contains ("ExperimentDataFilePath"))
    {
        default_path_to_find_file = settings.value("ExperimentDataFilePath").toString();
    }

    QString filename = QFileDialog :: getOpenFileName
                       (
                           this,
                           QString::fromUtf8 ("Выберите файл, содержащий данные эксперимента"),
//                         QDir::currentPath (),
                           default_path_to_find_file,
                           "CSV (*.csv, *.log);;TXT (*.txt);;All files (*.*)"
                       );
    if ((filename == "") || (filename == 0) || (filename == QString())) return;

    // запоминаем каталог, в котором был открыт файл, как каталог по умолчанию для следующего открытия файла
    if (!filename.isEmpty ())
    {
        QFileInfo file_info (filename);
        default_path_to_find_file = file_info.absolutePath ();
        settings.setValue ("ExperimentDataFilePath", default_path_to_find_file);
    }

    OpenSourceFile_GeoTek (filename);
    return;
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/

// -------------------------------------------------------------
// методы (в том числе и слоты), касающиеся отображения/редак-
// тирования непосредственно данных эксперимента (в виде таблицы
// данных и графика)
// -------------------------------------------------------------


/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
bool DialogExperimentFrozenCmprs :: SaveImportedExperimentDataToArchieveFile ()
{
    if (pMainObject == 0) return false;

    if (Mode != modeImport) {return false;}

    // возможно, данные эксперимента редактировались, поэтому
    // считываем исправленные значения данных эксперимента
    GetPreparedExperimentData (pExperimentData->GetData());

    /* ----- Непосредственно импорт данных эксперимента ----- */

    if (DataSourceType_ID == TDBTableExperimentMetaData_Common::dstLIGA_FILE)
    {
        // проверка, что выбран файл-источник данных
        QString src_file = ui->edtLiga_SourceFile->text ();
        if ((src_file.isEmpty())) return false;

        // формируем имя архивного файла
        FileInDBName = pExperimentData->MakeNewArchiveFileName (src_file);
        if (pExperimentData->IsError())
        {
            QMessageBox :: warning (pMainObject->GetpCommonParentWidget(), "Ошибка!", pExperimentData->GetErrorString());
            return false;
        }

        // записываем данные эксперимента в архивный файл
        pExperimentData->WriteToArchiveFile (FileInDBName);
        if (pExperimentData->IsError())
        {
            QMessageBox :: warning (pMainObject->GetpCommonParentWidget(), "Ошибка!", pExperimentData->GetErrorString());
            return false;
        }

        return true ;
    }
    else if (DataSourceType_ID == TDBTableExperimentMetaData_Common::dstCOPY_FROM_TABLE)
    {
        QString src_file = "void";

        // формируем имя архивного файла
        FileInDBName = pExperimentData->MakeNewArchiveFileName (src_file);
        if (pExperimentData->IsError())
        {
            QMessageBox :: warning (pMainObject->GetpCommonParentWidget(), "Ошибка!", pExperimentData->GetErrorString());
            return false;
        }

        // записываем данные эксперимента в архивный файл
        pExperimentData->WriteToArchiveFile (FileInDBName);
        if (pExperimentData->IsError())
        {
            QMessageBox :: warning (pMainObject->GetpCommonParentWidget(), "Ошибка!", pExperimentData->GetErrorString());
            return false;
        }

        return true ;
    }
    else if (DataSourceType_ID == TDBTableExperimentMetaData_Common::dstGEOTEK_FILE)
    {
        // проверка, что выбран файл-источник данных
        QString src_file = ui->edtGeoTek_SourceFile->text ();
        if ((src_file.isEmpty())) return false;

        // формируем имя архивного файла
        FileInDBName = pExperimentData->MakeNewArchiveFileName (src_file);
        if (pExperimentData->IsError())
        {
            QMessageBox :: warning (pMainObject->GetpCommonParentWidget(), "Ошибка!", pExperimentData->GetErrorString());
            return false;
        }

        // записываем данные эксперимента в архивный файл
        pExperimentData->WriteToArchiveFile (FileInDBName);
        if (pExperimentData->IsError())
        {
            QMessageBox :: warning (pMainObject->GetpCommonParentWidget(), "Ошибка!", pExperimentData->GetErrorString());
            return false;
        }

        return true ;
    }
    else
    {
        return false;
    }

    return true ;
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
bool DialogExperimentFrozenCmprs :: SaveEditedExperimentDataToArchieveFile ()
{
    if (pMainObject == 0) return false;

    if (Mode != modeEdit) {return false;}

    // считываем исправленные значения данных эксперимента
    GetPreparedExperimentData (pExperimentData->GetData());
    // считываем имя файла в архиве
    QString zipfilename = ui->lblFileInDB->text ();
    // записываем данные эксперимента в архивный файл
    pExperimentData->WriteToArchiveFile (zipfilename);
    if (pExperimentData->IsError())
    {
        QMessageBox :: warning (pMainObject->GetpCommonParentWidget(), "Ошибка!", pExperimentData->GetErrorString());
        pExperimentData->ClearData ();
        return false;
    }

    return true ;
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
#ifdef __DELETED_FRAGMENT__
void DialogExperimentFrozenCmprs :: SetOriginalExperimentData (QVector <DataPoint_FrozenOedCompr> *pData)
#endif /*__DELETED_FRAGMENT__*/
void DialogExperimentFrozenCmprs :: SetOriginalExperimentData (QVector <DataPoint_Universal> *pData)
{
    OriginalData.ClearData ();
    PreparedData.ClearData ();
    PreparedDataUsed.clear ();

    Xoriginal_e_t.clear ();
    Yoriginal_e_t.clear ();
    Xprepared_e_t.clear ();
    Yprepared_e_t.clear ();

    Xoriginal_p_t.clear ();
    Yoriginal_p_t.clear ();
    Xprepared_p_t.clear ();
    Yprepared_p_t.clear ();

    Xoriginal_e_p.clear ();
    Yoriginal_e_p.clear ();
    Xprepared_e_p.clear ();
    Yprepared_e_p.clear ();

    for (int i=0; i<pData->count(); i++)
    {
        OriginalData.GetData()->append (pData->at (i));
        PreparedData.GetData()->append (pData->at (i));
        PreparedDataUsed.append (true);

        Xoriginal_e_t.append (OriginalData.GetData()->at(i).TimeSec / 60.0);
        Yoriginal_e_t.append (OriginalData.GetData()->at(i).Epsylon1);
        Xprepared_e_t.append (PreparedData.GetData()->at(i).TimeSec / 60.0);
        Yprepared_e_t.append (PreparedData.GetData()->at(i).Epsylon1);

        Xoriginal_p_t.append (OriginalData.GetData()->at(i).TimeSec / 60.0);
        Yoriginal_p_t.append (OriginalData.GetData()->at(i).VerticalPress_kPa);
        Xprepared_p_t.append (PreparedData.GetData()->at(i).TimeSec / 60.0);
        Yprepared_p_t.append (PreparedData.GetData()->at(i).VerticalPress_kPa);

        Xoriginal_e_p.append (OriginalData.GetData()->at(i).VerticalPress_kPa);
        Yoriginal_e_p.append (OriginalData.GetData()->at(i).Epsylon1);
        Xprepared_e_p.append (PreparedData.GetData()->at(i).VerticalPress_kPa);
        Yprepared_e_p.append (PreparedData.GetData()->at(i).Epsylon1);

    }
    SlotPaintRefresh ();
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
#ifdef __DELETED_FRAGMENT__
void DialogExperimentFrozenCmprs :: GetPreparedExperimentData (QVector <DataPoint_FrozenOedCompr> *pData)
#endif /*__DELETED_FRAGMENT__*/
void DialogExperimentFrozenCmprs :: GetPreparedExperimentData (QVector <DataPoint_Universal> *pData)
{
    pData->clear ();
    for (int i=0; i<PreparedData.GetData()->count(); i++)
    {
        if (PreparedDataUsed.at(i)) pData->append (PreparedData.GetData()->at (i));
    }
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentFrozenCmprs :: ShowPanel_ExperimentData ()
{
    ui->grpExperimentDataPanel->setVisible (true );
    ui->btnExperimentDataPanel->setText ("Скрыть данные эксперимента");
}
/*------------------------------------------------------------------*/
void DialogExperimentFrozenCmprs :: HidePanel_ExperimentData ()
{
    ui->grpExperimentDataPanel->setVisible (false);
    ui->btnExperimentDataPanel->setText ("Показать данные эксперимента");
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentFrozenCmprs :: SlotPaintRefresh ()
{
    // график Отн. вертикальная деформация ε от времени

    ui->wgtPlot_e_t->xAxis->setLabel ("Время (мин)");
//  ui->wgtPlot_e_t->yAxis->setLabel ("Вертикальная деформация ε (мм)" );
    ui->wgtPlot_e_t->yAxis->setLabel ("Отн. вертикальная деформация ε" );
    ui->wgtPlot_e_t->replot ();

    Xprepared_e_t.clear ();    Xprepared_e_t.squeeze ();
    Yprepared_e_t.clear ();    Yprepared_e_t.squeeze ();
    for (int i=0; i<PreparedData.GetData()->size(); i++)
    {
/*
        Xprepared.append (PreparedData.GetData()->at(i).Epsylon1    );
        Yprepared.append (PreparedData.GetData()->at(i).Deviator_kPa);
*/
        Xprepared_e_t.append (PreparedData.GetData()->at(i).TimeSec / 60.0        );
//      Yprepared_e_t.append (PreparedData.GetData()->at(i).VerticalDeformation_mm);
        Yprepared_e_t.append (PreparedData.GetData()->at(i).Epsylon1);
    }

    CalcPlotLimits_e_t ();
    ui->wgtPlot_e_t->xAxis->setRange (Xmin_e_t, Xmax_e_t);
    ui->wgtPlot_e_t->yAxis->setRange (Ymin_e_t, Ymax_e_t);

    ui->wgtPlot_e_t->graph (graphidxPREPARED)->clearData ();
    ui->wgtPlot_e_t->graph (graphidxPREPARED)->setData (Xprepared_e_t, Yprepared_e_t);
    ui->wgtPlot_e_t->graph (graphidxPREPARED)->setPen (QPen(Qt::red));

    ui->wgtPlot_e_t->graph (graphidxMAIN)->clearData ();
    ui->wgtPlot_e_t->graph (graphidxMAIN)->setData (Xoriginal_e_t, Yoriginal_e_t);
    ui->wgtPlot_e_t->graph (graphidxMAIN)->setPen (QPen(Qt::lightGray));

    // !!!ATT!!! вариант отрисовки точками
    ui->wgtPlot_e_t->graph (graphidxPREPARED)->setLineStyle (QCPGraph::lsNone);
    ui->wgtPlot_e_t->graph (graphidxPREPARED)->setScatterStyle (QCPScatterStyle(QCPScatterStyle::ssCircle, QPen(Qt::red, 0.5), QBrush(Qt::white), 0.5));
    ui->wgtPlot_e_t->graph (graphidxMAIN)->setLineStyle (QCPGraph::lsNone);
    ui->wgtPlot_e_t->graph (graphidxMAIN)->setScatterStyle (QCPScatterStyle(QCPScatterStyle::ssCircle, QPen(Qt::lightGray, 0.5), QBrush(Qt::lightGray), 0.5));
    // !!!ATT!!! вариант отрисовки curve
    pCurvePrep_e_t->clearData ();
    pCurvePrep_e_t->setData (Xprepared_e_t, Yprepared_e_t);
    pCurvePrep_e_t->setPen (QPen(Qt::red));
    pCurveMain_e_t->clearData ();
    pCurveMain_e_t->setData (Xoriginal_e_t, Yoriginal_e_t);
    pCurveMain_e_t->setPen (QPen(Qt::lightGray));

    ui->wgtPlot_e_t->replot ();

    // график Вертикальное давление p (кПа) от времени

    ui->wgtPlot_p_t->xAxis->setLabel ("Время (мин)");
//  ui->wgtPlot_p_t->yAxis->setLabel ("Вертикальная деформация ε (мм)" );
    ui->wgtPlot_p_t->yAxis->setLabel ("Вертикальное давление p (кПа)" );
    ui->wgtPlot_p_t->replot ();

    Xprepared_p_t.clear ();    Xprepared_p_t.squeeze ();
    Yprepared_p_t.clear ();    Yprepared_p_t.squeeze ();
    for (int i=0; i<PreparedData.GetData()->size(); i++)
    {
        Xprepared_p_t.append (PreparedData.GetData()->at(i).TimeSec / 60.0        );
        Yprepared_p_t.append (PreparedData.GetData()->at(i).VerticalPress_kPa     );
    }

    CalcPlotLimits_p_t ();
    ui->wgtPlot_p_t->xAxis->setRange (Xmin_p_t, Xmax_p_t);
    ui->wgtPlot_p_t->yAxis->setRange (Ymin_p_t, Ymax_p_t);

    ui->wgtPlot_p_t->graph (graphidxPREPARED)->clearData ();
    ui->wgtPlot_p_t->graph (graphidxPREPARED)->setData (Xprepared_p_t, Yprepared_p_t);
    ui->wgtPlot_p_t->graph (graphidxPREPARED)->setPen (QPen(Qt::red));

    ui->wgtPlot_p_t->graph (graphidxMAIN)->clearData ();
    ui->wgtPlot_p_t->graph (graphidxMAIN)->setData (Xoriginal_p_t, Yoriginal_p_t);
    ui->wgtPlot_p_t->graph (graphidxMAIN)->setPen (QPen(Qt::lightGray));

    // !!!ATT!!! вариант отрисовки точками
    ui->wgtPlot_p_t->graph (graphidxPREPARED)->setLineStyle (QCPGraph::lsNone);
    ui->wgtPlot_p_t->graph (graphidxPREPARED)->setScatterStyle (QCPScatterStyle(QCPScatterStyle::ssCircle, QPen(Qt::red, 0.5), QBrush(Qt::white), 0.5));
    ui->wgtPlot_p_t->graph (graphidxMAIN)->setLineStyle (QCPGraph::lsNone);
    ui->wgtPlot_p_t->graph (graphidxMAIN)->setScatterStyle (QCPScatterStyle(QCPScatterStyle::ssCircle, QPen(Qt::lightGray, 0.5), QBrush(Qt::lightGray), 0.5));
    // !!!ATT!!! вариант отрисовки curve
    pCurvePrep_p_t->clearData ();
    pCurvePrep_p_t->setData (Xprepared_p_t, Yprepared_p_t);
    pCurvePrep_p_t->setPen (QPen(Qt::red));
    pCurveMain_p_t->clearData ();
    pCurveMain_p_t->setData (Xoriginal_p_t, Yoriginal_p_t);
    pCurveMain_p_t->setPen (QPen(Qt::lightGray));

    ui->wgtPlot_p_t->replot ();


    // график Отн. вертикальная деформация ε от Вертикальное давление p (кПа)

    ui->wgtPlot_e_p->xAxis->setLabel ("Вертикальное давление p (кПа)" );
//  ui->wgtPlot_e_p->yAxis->setLabel ("Вертикальная деформация ε (мм)" );
    ui->wgtPlot_e_p->yAxis->setLabel ("Отн. вертикальная деформация ε" );
    ui->wgtPlot_e_p->replot ();

    Xprepared_e_p.clear ();    Xprepared_e_p.squeeze ();
    Yprepared_e_p.clear ();    Yprepared_e_p.squeeze ();
    for (int i=0; i<PreparedData.GetData()->size(); i++)
    {
        Xprepared_e_p.append (PreparedData.GetData()->at(i).VerticalPress_kPa);
        Yprepared_e_p.append (PreparedData.GetData()->at(i).Epsylon1         );
    }

    CalcPlotLimits_e_p ();
    ui->wgtPlot_e_p->xAxis->setRange (Xmin_e_p, Xmax_e_p);
    ui->wgtPlot_e_p->yAxis->setRange (Ymin_e_p, Ymax_e_p);

    ui->wgtPlot_e_p->graph (graphidxPREPARED)->clearData ();
    ui->wgtPlot_e_p->graph (graphidxPREPARED)->setData (Xprepared_e_p, Yprepared_e_p);
    ui->wgtPlot_e_p->graph (graphidxPREPARED)->setPen (QPen(Qt::red));
    // !!!ATT!!! вариант отрисовки точками
    ui->wgtPlot_e_p->graph (graphidxPREPARED)->setLineStyle (QCPGraph::lsNone);
    ui->wgtPlot_e_p->graph (graphidxPREPARED)->setScatterStyle (QCPScatterStyle(QCPScatterStyle::ssCircle, QPen(Qt::red, 0.5), QBrush(Qt::white), 0.5));

    // !!!ATT!!! вариант отрисовки curve
    pCurvePrep_e_p->clearData ();
    pCurvePrep_e_p->setData (Xprepared_e_p, Yprepared_e_p);
    pCurvePrep_e_p->setPen (QPen(Qt::red));


    ui->wgtPlot_e_p->graph (graphidxMAIN)->clearData ();
    ui->wgtPlot_e_p->graph (graphidxMAIN)->setData (Xoriginal_e_p, Yoriginal_e_p);
    ui->wgtPlot_e_p->graph (graphidxMAIN)->setPen (QPen(Qt::lightGray));
    // !!!ATT!!! вариант отрисовки точками
    ui->wgtPlot_e_p->graph (graphidxMAIN)->setLineStyle (QCPGraph::lsNone);
    ui->wgtPlot_e_p->graph (graphidxMAIN)->setScatterStyle (QCPScatterStyle(QCPScatterStyle::ssCircle, QPen(Qt::lightGray, 0.5), QBrush(Qt::lightGray), 0.5));

    // !!!ATT!!! вариант отрисовки curve
    pCurveMain_e_p->clearData ();
    pCurveMain_e_p->setData (Xoriginal_e_p, Yoriginal_e_p);
    pCurveMain_e_p->setPen (QPen(Qt::lightGray));

    ui->wgtPlot_e_p->replot ();


    QVector <double> add1_x_original_e_p;    add1_x_original_e_p.append (0.0);
    QVector <double> add1_y_original_e_p;    add1_y_original_e_p.append (0.0);
    QVector <double> add1_x_prepared_e_p;    add1_x_prepared_e_p.append (0.0);
    QVector <double> add1_y_prepared_e_p;    add1_y_prepared_e_p.append (0.0);
    int count = 0;
    int step_curr = 0;
    int step_next = 0;

    count = (Xprepared_e_p.count() <= Yprepared_e_p.count()) ? Xprepared_e_p.count() : Yprepared_e_p.count();
    for (int i=0; i<count; i++)
    {
        bool store_point = false;
        if (i >= (count-1)) store_point = true ;
        else
        {
            step_curr = PreparedData.GetData()->at(i  ).StepNo;
            step_next = PreparedData.GetData()->at(i+1).StepNo;
            if (step_next != step_curr) store_point = true ;
        }
        if (!store_point) continue;

        double x = Xprepared_e_p.at (i);
        double y = Yprepared_e_p.at (i);

        add1_x_prepared_e_p.append (x);
        add1_y_prepared_e_p.append (y);
    }

    count = (Xoriginal_e_p.count() <= Yoriginal_e_p.count()) ? Xoriginal_e_p.count() : Yoriginal_e_p.count();
    for (int i=0; i<count; i++)
    {
        bool store_point = false;
        if (i >= (count-1)) store_point = true ;
        else
        {
            step_curr = OriginalData.GetData()->at(i  ).StepNo;
            step_next = OriginalData.GetData()->at(i+1).StepNo;
            if (step_next != step_curr) store_point = true ;
        }
        if (!store_point) continue;

        double x = Xoriginal_e_p.at (i);
        double y = Yoriginal_e_p.at (i);

        add1_x_original_e_p.append (x);
        add1_y_original_e_p.append (y);
    }

    ui->wgtPlot_e_p->graph (graphidxADD1_PREPARED)->clearData ();
    ui->wgtPlot_e_p->graph (graphidxADD1_PREPARED)->setData (add1_x_prepared_e_p, add1_y_prepared_e_p);
    ui->wgtPlot_e_p->graph (graphidxADD1_PREPARED)->setPen (QPen(Qt::green));
    // !!!ATT!!! вариант отрисовки точками
    ui->wgtPlot_e_p->graph (graphidxADD1_PREPARED)->setLineStyle (QCPGraph::lsNone);
    ui->wgtPlot_e_p->graph (graphidxADD1_PREPARED)->setScatterStyle (QCPScatterStyle(QCPScatterStyle::ssCircle, QPen(Qt::green, 0.5), QBrush(Qt::white), 0.5));

    // !!!ATT!!! вариант отрисовки curve
    pCurveADD1Prep_e_p->clearData ();
    pCurveADD1Prep_e_p->setData (add1_x_prepared_e_p, add1_y_prepared_e_p);
    pCurveADD1Prep_e_p->setPen (QPen(Qt::green));


    ui->wgtPlot_e_p->graph (graphidxADD1_MAIN)->clearData ();
    ui->wgtPlot_e_p->graph (graphidxADD1_MAIN)->setData (add1_x_original_e_p, add1_y_original_e_p);
    ui->wgtPlot_e_p->graph (graphidxADD1_MAIN)->setPen (QPen(Qt::gray));
    // !!!ATT!!! вариант отрисовки точками
    ui->wgtPlot_e_p->graph (graphidxADD1_MAIN)->setLineStyle (QCPGraph::lsNone);
    ui->wgtPlot_e_p->graph (graphidxADD1_MAIN)->setScatterStyle (QCPScatterStyle(QCPScatterStyle::ssCircle, QPen(Qt::gray, 0.5), QBrush(Qt::gray), 0.5));

    // !!!ATT!!! вариант отрисовки curve
    pCurveADD1Main_e_p->clearData ();
    pCurveADD1Main_e_p->setData (add1_x_original_e_p, add1_y_original_e_p);
    pCurveADD1Main_e_p->setPen (QPen(Qt::lightGray));


    ui->wgtPlot_e_p->replot ();



    TableWidgetFill ();
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentFrozenCmprs :: CalcPlotLimits ()
{
    CalcPlotLimits_e_t ();
    CalcPlotLimits_p_t ();
    CalcPlotLimits_e_p ();
}
void DialogExperimentFrozenCmprs :: CalcPlotLimits_e_t ()
{
    Xmin_e_t = 0.0;
    Xmax_e_t = 0.0;
    Ymin_e_t = 0.0;
    Ymax_e_t = 0.0;

    for (int i=0; i<Xoriginal_e_t.size(); i++)
    {
        double curr_x = Xoriginal_e_t.at(i);
        if (std::isnan (curr_x)) continue;
        if (std::isinf (curr_x)) continue;
        if (curr_x < Xmin_e_t) Xmin_e_t = curr_x;
        if (curr_x > Xmax_e_t) Xmax_e_t = curr_x;
    }
    for (int i=0; i<Yoriginal_e_t.size(); i++)
    {
        double curr_y = Yoriginal_e_t.at(i);
        if (std::isnan (curr_y)) continue;
        if (std::isinf (curr_y)) continue;
        if (curr_y < Ymin_e_t) Ymin_e_t = curr_y;
        if (curr_y > Ymax_e_t) Ymax_e_t = curr_y;
    }

    for (int i=0; i<Xprepared_e_t.size(); i++)
    {
        double curr_x = Xprepared_e_t.at(i);
        if (std::isnan (curr_x)) continue;
        if (std::isinf (curr_x)) continue;
        if (curr_x < Xmin_e_t) Xmin_e_t = curr_x;
        if (curr_x > Xmax_e_t) Xmax_e_t = curr_x;
    }
    for (int i=0; i<Yprepared_e_t.size(); i++)
    {
        double curr_y = Yprepared_e_t.at(i);
        if (std::isnan (curr_y)) continue;
        if (std::isinf (curr_y)) continue;
        if (curr_y < Ymin_e_t) Ymin_e_t = curr_y;
        if (curr_y > Ymax_e_t) Ymax_e_t = curr_y;
    }

    Xmax_e_t = Xmax_e_t * 1.1;
    Ymax_e_t = Ymax_e_t * 1.1;

    return;
}
void DialogExperimentFrozenCmprs :: CalcPlotLimits_p_t ()
{
    Xmin_p_t = 0.0;
    Xmax_p_t = 0.0;
    Ymin_p_t = 0.0;
    Ymax_p_t = 0.0;

    for (int i=0; i<Xoriginal_p_t.size(); i++)
    {
        double curr_x = Xoriginal_p_t.at(i);
        if (std::isnan (curr_x)) continue;
        if (std::isinf (curr_x)) continue;
        if (curr_x < Xmin_p_t) Xmin_p_t = curr_x;
        if (curr_x > Xmax_p_t) Xmax_p_t = curr_x;
    }
    for (int i=0; i<Yoriginal_p_t.size(); i++)
    {
        double curr_y = Yoriginal_p_t.at(i);
        if (std::isnan (curr_y)) continue;
        if (std::isinf (curr_y)) continue;
        if (curr_y < Ymin_p_t) Ymin_p_t = curr_y;
        if (curr_y > Ymax_p_t) Ymax_p_t = curr_y;
    }

    for (int i=0; i<Xprepared_p_t.size(); i++)
    {
        double curr_x = Xprepared_p_t.at(i);
        if (std::isnan (curr_x)) continue;
        if (std::isinf (curr_x)) continue;
        if (curr_x < Xmin_p_t) Xmin_p_t = curr_x;
        if (curr_x > Xmax_p_t) Xmax_p_t = curr_x;
    }
    for (int i=0; i<Yprepared_p_t.size(); i++)
    {
        double curr_y = Yprepared_p_t.at(i);
        if (std::isnan (curr_y)) continue;
        if (std::isinf (curr_y)) continue;
        if (curr_y < Ymin_p_t) Ymin_p_t = curr_y;
        if (curr_y > Ymax_p_t) Ymax_p_t = curr_y;
    }

    Xmax_p_t = Xmax_p_t * 1.1;
    Ymax_p_t = Ymax_p_t * 1.1;

    return;
}
void DialogExperimentFrozenCmprs :: CalcPlotLimits_e_p ()
{
    Xmin_e_p = 0.0;
    Xmax_e_p = 0.0;
    Ymin_e_p = 0.0;
    Ymax_e_p = 0.0;

    for (int i=0; i<Xoriginal_e_p.size(); i++)
    {
        double curr_x = Xoriginal_e_p.at(i);
        if (std::isnan (curr_x)) continue;
        if (std::isinf (curr_x)) continue;
        if (curr_x < Xmin_e_p) Xmin_e_p = curr_x;
        if (curr_x > Xmax_e_p) Xmax_e_p = curr_x;
    }
    for (int i=0; i<Yoriginal_e_p.size(); i++)
    {
        double curr_y = Yoriginal_e_p.at(i);
        if (std::isnan (curr_y)) continue;
        if (std::isinf (curr_y)) continue;
        if (curr_y < Ymin_e_p) Ymin_e_p = curr_y;
        if (curr_y > Ymax_e_p) Ymax_e_p = curr_y;
    }

    for (int i=0; i<Xprepared_e_p.size(); i++)
    {
        double curr_x = Xprepared_e_p.at(i);
        if (std::isnan (curr_x)) continue;
        if (std::isinf (curr_x)) continue;
        if (curr_x < Xmin_e_p) Xmin_e_p = curr_x;
        if (curr_x > Xmax_e_p) Xmax_e_p = curr_x;
    }
    for (int i=0; i<Yprepared_e_p.size(); i++)
    {
        double curr_y = Yprepared_e_p.at(i);
        if (std::isnan (curr_y)) continue;
        if (std::isinf (curr_y)) continue;
        if (curr_y < Ymin_e_p) Ymin_e_p = curr_y;
        if (curr_y > Ymax_e_p) Ymax_e_p = curr_y;
    }

    Xmax_e_p = Xmax_e_p * 1.1;
    Ymax_e_p = Ymax_e_p * 1.1;

    return;
}
#ifdef __DELETED_FRAGMENT__
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentFrozenCmprs :: TableWidgetFill ()
{
    int row_idx = 0;
    int col_idx = 0;

    QTableWidget *pTable = ui->tableWidget;



    /* -- создание столбцов в таблице -- */

    pTable->setColumnCount (DataPoint_FrozenOedCompr::columnsCOUNT);

    /* -- формирование заголовков таблицы -- */

    {
        QString val;
        QTableWidgetItem *p_items [DataPoint_FrozenOedCompr::columnsCOUNT];

//      // заполнение заголовка столбца "Время измерения в секундах"
        // заполнение столбца "Время измерения в минутах"
        col_idx = DataPoint_FrozenOedCompr::colidxTIME;
//      p_items[col_idx] = new QTableWidgetItem (QString("Время"));
        p_items[col_idx] = new QTableWidgetItem (QString("Время (мин)"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);
/*
        // заполнение заголовка столбца "Action"
        col_idx = DataPoint_FrozenOedCompr::colidxACTION;
        p_items[col_idx] = new QTableWidgetItem (QString("Действие"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "признак Action_Changed"
        col_idx = DataPoint_FrozenOedCompr::colidxACTION_CHANGED;
        p_items[col_idx] = new QTableWidgetItem (QString("Смена действ."));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);
*/
        // заполнение заголовка столбца "Высота образца в мм"
        col_idx = DataPoint_FrozenOedCompr::colidxSAMPLE_HEIGHT;
        p_items[col_idx] = new QTableWidgetItem (QString("h обр. мм"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "Диаметр образца в мм"
        col_idx = DataPoint_FrozenOedCompr::colidxSAMPLE_DIAMETER;
        p_items[col_idx] = new QTableWidgetItem (QString("D обр. мм"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);
/*
        // заполнение заголовка столбца "Девиатор напряжения в кПа"
        col_idx = DataPoint_FrozenOedCompr::colidxDEVIATOR;
        p_items[col_idx] = new QTableWidgetItem (QString("Ϭ1-Ϭ3 кПа"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);
*/
        // заполнение заголовка столбца "Вертикальная деформация в мм"
        col_idx = DataPoint_FrozenOedCompr::colidxVERTICAL_DEFORMATION;
        p_items[col_idx] = new QTableWidgetItem (QString("Δh мм"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);
/*
        // заполнение заголовка столбца "CellPress в кПа"
        col_idx = DataPoint_FrozenOedCompr::colidxCELL_PRESS;
        p_items[col_idx] = new QTableWidgetItem (QString("Pкамер кПа"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "CellVolume в мм3"
        col_idx = DataPoint_FrozenOedCompr::colidxCELL_VOLUME;
        p_items[col_idx] = new QTableWidgetItem (QString("Vкамер мм3"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "Поровое давление в кПа"
        col_idx = DataPoint_FrozenOedCompr::colidxPORE_PRESS;
        p_items[col_idx] = new QTableWidgetItem (QString("Pпор кПа"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "PoreVolume в мм3"
        col_idx = DataPoint_FrozenOedCompr::colidxPORE_VOLUME;
        p_items[col_idx] = new QTableWidgetItem (QString("Vпор мм3"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);
*/
        // заполнение заголовка столбца "Вертикальное напряжение в кПа"
        col_idx = DataPoint_FrozenOedCompr::colidxVERTICAL_PRESS;
        p_items[col_idx] = new QTableWidgetItem (QString("Ϭ1 кПа"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);
/*
        // заполнение заголовка столбца "Trajectory"
        col_idx = DataPoint_FrozenOedCompr::colidxTRAJECTORY;
        p_items[col_idx] = new QTableWidgetItem (QString("Траектория"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);
*/
        // заполнение заголовка столбца "Относительная деформация"
        col_idx = DataPoint_FrozenOedCompr::colidxEPSYLON1;
        p_items[col_idx] = new QTableWidgetItem (QString("ε1"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "№ шага нагружения"
        col_idx = DataPoint_FrozenOedCompr::colidxSTEP_NO;
        p_items[col_idx] = new QTableWidgetItem (QString("Ступень"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);
    }


    /* -- заполнение tableWidget-а подготовленными данными -- */

    pTable->setRowCount (0);


    for (int i=0; i<PreparedData.GetData()->size (); i++)
    {
        QString val;
        QTableWidgetItem *p_items [DataPoint_FrozenOedCompr::columnsCOUNT];

        // добавляем строчку
        pTable->insertRow (row_idx);

        DataPoint_FrozenOedCompr data_point = PreparedData.GetData()->at (row_idx);

//      // заполнение столбца "Время измерения в секундах"
//      val = QString::number (data_point.TimeSec);
        // заполнение столбца "Время измерения в минутах"
        val = QString::number (data_point.TimeSec / 60.0);
        col_idx = DataPoint_FrozenOedCompr::colidxTIME;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);
/*
        // заполнение столбца "Action"
        val = data_point.ActionString ();
        col_idx = DataPoint_FrozenOedCompr::colidxACTION;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);

        // заполнение столбца "признак Action_Changed"
        val = data_point.Action_ChangedString ();
        col_idx = DataPoint_FrozenOedCompr::colidxACTION_CHANGED;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);
*/
        // заполнение столбца "Высота образца в мм"
        val = QString::number (data_point.SampleHeight_mm);
        col_idx = DataPoint_FrozenOedCompr::colidxSAMPLE_HEIGHT;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);

        // заполнение столбца "Диаметр образца в мм"
        val = QString::number (data_point.SampleDiameter_mm);
        col_idx = DataPoint_FrozenOedCompr::colidxSAMPLE_DIAMETER;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);
/*
        // заполнение столбца "Девиатор напряжения в кПа"
        val = QString::number (data_point.Deviator_kPa);
        col_idx = DataPoint_FrozenOedCompr::colidxDEVIATOR;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);
*/
        // заполнение столбца "Вертикальная деформация в мм"
        val = QString::number (data_point.VerticalDeformation_mm);
        col_idx = DataPoint_FrozenOedCompr::colidxVERTICAL_DEFORMATION;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);
/*
        // заполнение столбца "CellPress в кПа"
        val = QString::number (data_point.CellPress_kPa);
        col_idx = DataPoint_FrozenOedCompr::colidxCELL_PRESS;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);

        // заполнение столбца "CellVolume в мм3"
        val = QString::number (data_point.CellVolume_mm3);
        col_idx = DataPoint_FrozenOedCompr::colidxCELL_VOLUME;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);

        // заполнение столбца "Поровое давление в кПа"
        val = QString::number (data_point.PorePress_kPa);
        col_idx = DataPoint_FrozenOedCompr::colidxPORE_PRESS;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);

        // заполнение столбца "PoreVolume в мм3"
        val = QString::number (data_point.PoreVolume_mm3);
        col_idx = DataPoint_FrozenOedCompr::colidxPORE_VOLUME;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);
*/
        // заполнение столбца "Вертикальное напряжение в кПа"
        val = QString::number (data_point.VerticalPress_kPa);
        col_idx = DataPoint_FrozenOedCompr::colidxVERTICAL_PRESS;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);
/*
        // заполнение столбца "Trajectory"
        val = data_point.TrajectoryString ();
        col_idx = DataPoint_FrozenOedCompr::colidxTRAJECTORY;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);
*/
        // заполнение столбца "Относительная вертикальная деформация"
        val = QString::number (data_point.Epsylon1);
        col_idx = DataPoint_FrozenOedCompr::colidxEPSYLON1;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "№ шага нагружения"
//      val = QString::number (data_point.StepNo + 1);
        val = QString::number (data_point.StepNo);
        col_idx = DataPoint_FrozenOedCompr::colidxSTEP_NO;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);

        row_idx ++ ;
    }
}
#endif /*__DELETED_FRAGMENT__*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentFrozenCmprs :: TableWidgetFill ()
{
    int row_idx = 0;
    int col_idx = 0;

    QTableWidget *pTable = ui->tableWidget;



    /* -- создание столбцов в таблице -- */

    pTable->setColumnCount (DataPoint_Universal::columnsCOUNT);

    /* -- формирование заголовков таблицы -- */

    {
        QString val;
        QTableWidgetItem *p_items [DataPoint_Universal::columnsCOUNT];

//      // заполнение заголовка столбца "Время измерения в секундах"
        // заполнение столбца "Время измерения в минутах"
        col_idx = DataPoint_Universal::colidxTIME;
//      p_items[col_idx] = new QTableWidgetItem (QString("Время"));
        p_items[col_idx] = new QTableWidgetItem (QString("Время (мин)"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);
/*
        // заполнение заголовка столбца "Action"
        col_idx = DataPoint_Universal::colidxACTION;
        p_items[col_idx] = new QTableWidgetItem (QString("Действие"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "признак Action_Changed"
        col_idx = DataPoint_Universal::colidxACTION_CHANGED;
        p_items[col_idx] = new QTableWidgetItem (QString("Смена действ."));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);
*/
        // заполнение заголовка столбца "Высота образца в мм"
        col_idx = DataPoint_Universal::colidxSAMPLE_HEIGHT;
        p_items[col_idx] = new QTableWidgetItem (QString("h обр. мм"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "Диаметр образца в мм"
        col_idx = DataPoint_Universal::colidxSAMPLE_DIAMETER;
        p_items[col_idx] = new QTableWidgetItem (QString("D обр. мм"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);
/*
        // заполнение заголовка столбца "Девиатор напряжения в кПа"
        col_idx = DataPoint_Universal::colidxDEVIATOR;
        p_items[col_idx] = new QTableWidgetItem (QString("Ϭ1-Ϭ3 кПа"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);
*/
        // заполнение заголовка столбца "Вертикальная деформация в мм"
        col_idx = DataPoint_Universal::colidxVERTICAL_DEFORMATION;
        p_items[col_idx] = new QTableWidgetItem (QString("Δh мм"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);
/*
        // заполнение заголовка столбца "CellPress в кПа"
        col_idx = DataPoint_Universal::colidxCELL_PRESS;
        p_items[col_idx] = new QTableWidgetItem (QString("Pкамер кПа"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "CellVolume в мм3"
        col_idx = DataPoint_Universal::colidxCELL_VOLUME;
        p_items[col_idx] = new QTableWidgetItem (QString("Vкамер мм3"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "Поровое давление в кПа"
        col_idx = DataPoint_Universal::colidxPORE_PRESS;
        p_items[col_idx] = new QTableWidgetItem (QString("Pпор кПа"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "PoreVolume в мм3"
        col_idx = DataPoint_Universal::colidxPORE_VOLUME;
        p_items[col_idx] = new QTableWidgetItem (QString("Vпор мм3"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);
*/
        // заполнение заголовка столбца "Вертикальное напряжение в кПа"
        col_idx = DataPoint_Universal::colidxVERTICAL_PRESS;
        p_items[col_idx] = new QTableWidgetItem (QString("Ϭ1 кПа"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);
/*
        // заполнение заголовка столбца "Trajectory"
        col_idx = DataPoint_Universal::colidxTRAJECTORY;
        p_items[col_idx] = new QTableWidgetItem (QString("Траектория"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);
*/
        // заполнение заголовка столбца "Относительная деформация"
        col_idx = DataPoint_Universal::colidxEPSYLON1;
        p_items[col_idx] = new QTableWidgetItem (QString("ε1"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "№ шага нагружения"
        col_idx = DataPoint_Universal::colidxSTEP_NO;
        p_items[col_idx] = new QTableWidgetItem (QString("Ступень"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);
    }


    /* -- заполнение tableWidget-а подготовленными данными -- */

    pTable->setRowCount (0);


    for (int i=0; i<PreparedData.GetData()->size (); i++)
    {
        QString val;
        QTableWidgetItem *p_items [DataPoint_Universal::columnsCOUNT];

        // добавляем строчку
        pTable->insertRow (row_idx);

        DataPoint_Universal data_point = PreparedData.GetData()->at (row_idx);

//      // заполнение столбца "Время измерения в секундах"
//      val = QString::number (data_point.TimeSec);
        // заполнение столбца "Время измерения в минутах"
        val = QString::number (data_point.TimeSec / 60.0);
        col_idx = DataPoint_Universal::colidxTIME;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);
/*
        // заполнение столбца "Action"
        val = data_point.ActionString ();
        col_idx = DataPoint_Universal::colidxACTION;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);

        // заполнение столбца "признак Action_Changed"
        val = data_point.Action_ChangedString ();
        col_idx = DataPoint_Universal::colidxACTION_CHANGED;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);
*/
        // заполнение столбца "Высота образца в мм"
        val = QString::number (data_point.SampleHeight_mm);
        col_idx = DataPoint_Universal::colidxSAMPLE_HEIGHT;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);

        // заполнение столбца "Диаметр образца в мм"
        val = QString::number (data_point.SampleDiameter_mm);
        col_idx = DataPoint_Universal::colidxSAMPLE_DIAMETER;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);
/*
        // заполнение столбца "Девиатор напряжения в кПа"
        val = QString::number (data_point.Deviator_kPa);
        col_idx = DataPoint_Universal::colidxDEVIATOR;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);
*/
        // заполнение столбца "Вертикальная деформация в мм"
        val = QString::number (data_point.VerticalDeformation_mm);
        col_idx = DataPoint_Universal::colidxVERTICAL_DEFORMATION;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);
/*
        // заполнение столбца "CellPress в кПа"
        val = QString::number (data_point.CellPress_kPa);
        col_idx = DataPoint_Universal::colidxCELL_PRESS;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);

        // заполнение столбца "CellVolume в мм3"
        val = QString::number (data_point.CellVolume_mm3);
        col_idx = DataPoint_Universal::colidxCELL_VOLUME;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);

        // заполнение столбца "Поровое давление в кПа"
        val = QString::number (data_point.PorePress_kPa);
        col_idx = DataPoint_Universal::colidxPORE_PRESS;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);

        // заполнение столбца "PoreVolume в мм3"
        val = QString::number (data_point.PoreVolume_mm3);
        col_idx = DataPoint_Universal::colidxPORE_VOLUME;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);
*/
        // заполнение столбца "Вертикальное напряжение в кПа"
        val = QString::number (data_point.VerticalPress_kPa);
        col_idx = DataPoint_Universal::colidxVERTICAL_PRESS;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);
/*
        // заполнение столбца "Trajectory"
        val = data_point.TrajectoryString ();
        col_idx = DataPoint_Universal::colidxTRAJECTORY;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);
*/
        // заполнение столбца "Относительная вертикальная деформация"
        val = QString::number (data_point.Epsylon1);
        col_idx = DataPoint_Universal::colidxEPSYLON1;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "№ шага нагружения"
//      val = QString::number (data_point.StepNo + 1);
        val = QString::number (data_point.StepNo);
        col_idx = DataPoint_Universal::colidxSTEP_NO;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);

        row_idx ++ ;
    }
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentFrozenCmprs :: SlotShowSelectedPoints ()
{
    SlotShowSelectedPoints_e_t ();
    SlotShowSelectedPoints_p_t ();
    SlotShowSelectedPoints_e_p ();
}
void DialogExperimentFrozenCmprs :: SlotShowSelectedPoints_e_t ()
{
    QVector <double> x_first_h;
    QVector <double> y_first_h;
    QVector <double> x_first_v;
    QVector <double> y_first_v;
    QVector <double> x_last_h ;
    QVector <double> y_last_h ;
    QVector <double> x_last_v ;
    QVector <double> y_last_v ;

    // предварительная очистка отображения выделенных точек
    if (ui->wgtPlot_e_t->graphCount() > graphidxFIRST_H) ui->wgtPlot_e_t->graph (graphidxFIRST_H)->clearData ();
    if (ui->wgtPlot_e_t->graphCount() > graphidxFIRST_V) ui->wgtPlot_e_t->graph (graphidxFIRST_V)->clearData ();
    if (ui->wgtPlot_e_t->graphCount() > graphidxLAST_H ) ui->wgtPlot_e_t->graph (graphidxLAST_H )->clearData ();
    if (ui->wgtPlot_e_t->graphCount() > graphidxLAST_V ) ui->wgtPlot_e_t->graph (graphidxLAST_V )->clearData ();

    // если график пуст, то выделять на нём нечего
    if ((Xprepared_e_t.count() <= 0) || (Yprepared_e_t.count() <= 0)) return;

    // отрисовка линий, отмечающих выделенные точки графика подготовленных данных
    if (!ui->tableWidget->selectedItems().isEmpty ())
    {
        // -- первая выбранная точка (начало выбранного участка) --

        int sel_row_first = ui->tableWidget->selectedItems().first()->row ();

        if ((sel_row_first < Xprepared_e_t.count()) && (sel_row_first < Yprepared_e_t.count()))
        {
            // горизонтальная линия от оси Y до выбранной точки
            x_first_h.append (0.0);
            y_first_h.append (Yprepared_e_t[sel_row_first]);
            x_first_h.append (Xprepared_e_t[sel_row_first]);
            y_first_h.append (Yprepared_e_t[sel_row_first]);
            // вертикальная линия от оси X до выбранной точки
            x_first_v.append (Xprepared_e_t[sel_row_first]);
            y_first_v.append (Yprepared_e_t[sel_row_first]);
            x_first_v.append (Xprepared_e_t[sel_row_first]);
            y_first_v.append (0.0);

            ui->wgtPlot_e_t->graph (graphidxFIRST_H)->setData (x_first_h, y_first_h);
            ui->wgtPlot_e_t->graph (graphidxFIRST_H)->setPen (QPen(Qt::cyan));
            ui->wgtPlot_e_t->graph (graphidxFIRST_V)->setData (x_first_v, y_first_v);
            ui->wgtPlot_e_t->graph (graphidxFIRST_V)->setPen (QPen(Qt::cyan));
        }

        // -- вторая выбранная точка (окончание выбранного участка) --

        int sel_row_last  = ui->tableWidget->selectedItems().last ()->row ();

        if ((sel_row_last < Xprepared_e_t.count()) && (sel_row_last < Yprepared_e_t.count()) &&
            (sel_row_last != sel_row_first)                                                ) // если первая и последняя выбранные точки совпадают, то рисуется только первая
        {
            // горизонтальная линия от оси Y до выбранной точки
            x_last_h.append (0.0);
            y_last_h.append (Yprepared_e_t[sel_row_last]);
            x_last_h.append (Xprepared_e_t[sel_row_last]);
            y_last_h.append (Yprepared_e_t[sel_row_last]);
            // вертикальная линия от оси X до выбранной точки
            x_last_v.append (Xprepared_e_t[sel_row_last]);
            y_last_v.append (Yprepared_e_t[sel_row_last]);
            x_last_v.append (Xprepared_e_t[sel_row_last]);
            y_last_v.append (0.0);

            ui->wgtPlot_e_t->graph (graphidxLAST_H )->setData (x_last_h, y_last_h);
            ui->wgtPlot_e_t->graph (graphidxLAST_H )->setPen (QPen(Qt::green));
            ui->wgtPlot_e_t->graph (graphidxLAST_V )->setData (x_last_v, y_last_v);
            ui->wgtPlot_e_t->graph (graphidxLAST_V )->setPen (QPen(Qt::green));
        }

        ui->wgtPlot_e_t->replot ();
        ui->tableWidget->setFocus ();
    }
}
void DialogExperimentFrozenCmprs :: SlotShowSelectedPoints_p_t ()
{
    QVector <double> x_first_h;
    QVector <double> y_first_h;
    QVector <double> x_first_v;
    QVector <double> y_first_v;
    QVector <double> x_last_h ;
    QVector <double> y_last_h ;
    QVector <double> x_last_v ;
    QVector <double> y_last_v ;

    // предварительная очистка отображения выделенных точек
    if (ui->wgtPlot_p_t->graphCount() > graphidxFIRST_H) ui->wgtPlot_p_t->graph (graphidxFIRST_H)->clearData ();
    if (ui->wgtPlot_p_t->graphCount() > graphidxFIRST_V) ui->wgtPlot_p_t->graph (graphidxFIRST_V)->clearData ();
    if (ui->wgtPlot_p_t->graphCount() > graphidxLAST_H ) ui->wgtPlot_p_t->graph (graphidxLAST_H )->clearData ();
    if (ui->wgtPlot_p_t->graphCount() > graphidxLAST_V ) ui->wgtPlot_p_t->graph (graphidxLAST_V )->clearData ();

    // если график пуст, то выделять на нём нечего
    if ((Xprepared_p_t.count() <= 0) || (Yprepared_p_t.count() <= 0)) return;

    // отрисовка линий, отмечающих выделенные точки графика подготовленных данных
    if (!ui->tableWidget->selectedItems().isEmpty ())
    {
        // -- первая выбранная точка (начало выбранного участка) --

        int sel_row_first = ui->tableWidget->selectedItems().first()->row ();

        if ((sel_row_first < Xprepared_p_t.count()) && (sel_row_first < Yprepared_p_t.count()))
        {
            // горизонтальная линия от оси Y до выбранной точки
            x_first_h.append (0.0);
            y_first_h.append (Yprepared_p_t[sel_row_first]);
            x_first_h.append (Xprepared_p_t[sel_row_first]);
            y_first_h.append (Yprepared_p_t[sel_row_first]);
            // вертикальная линия от оси X до выбранной точки
            x_first_v.append (Xprepared_p_t[sel_row_first]);
            y_first_v.append (Yprepared_p_t[sel_row_first]);
            x_first_v.append (Xprepared_p_t[sel_row_first]);
            y_first_v.append (0.0);

            ui->wgtPlot_p_t->graph (graphidxFIRST_H)->setData (x_first_h, y_first_h);
            ui->wgtPlot_p_t->graph (graphidxFIRST_H)->setPen (QPen(Qt::cyan));
            ui->wgtPlot_p_t->graph (graphidxFIRST_V)->setData (x_first_v, y_first_v);
            ui->wgtPlot_p_t->graph (graphidxFIRST_V)->setPen (QPen(Qt::cyan));
        }

        // -- вторая выбранная точка (окончание выбранного участка) --

        int sel_row_last  = ui->tableWidget->selectedItems().last ()->row ();

        if ((sel_row_last < Xprepared_p_t.count()) && (sel_row_last < Yprepared_p_t.count()) &&
            (sel_row_last != sel_row_first)                                                ) // если первая и последняя выбранные точки совпадают, то рисуется только первая
        {
            // горизонтальная линия от оси Y до выбранной точки
            x_last_h.append (0.0);
            y_last_h.append (Yprepared_p_t[sel_row_last]);
            x_last_h.append (Xprepared_p_t[sel_row_last]);
            y_last_h.append (Yprepared_p_t[sel_row_last]);
            // вертикальная линия от оси X до выбранной точки
            x_last_v.append (Xprepared_p_t[sel_row_last]);
            y_last_v.append (Yprepared_p_t[sel_row_last]);
            x_last_v.append (Xprepared_p_t[sel_row_last]);
            y_last_v.append (0.0);

            ui->wgtPlot_p_t->graph (graphidxLAST_H )->setData (x_last_h, y_last_h);
            ui->wgtPlot_p_t->graph (graphidxLAST_H )->setPen (QPen(Qt::green));
            ui->wgtPlot_p_t->graph (graphidxLAST_V )->setData (x_last_v, y_last_v);
            ui->wgtPlot_p_t->graph (graphidxLAST_V )->setPen (QPen(Qt::green));
        }

        ui->wgtPlot_p_t->replot ();
        ui->tableWidget->setFocus ();
    }
}
void DialogExperimentFrozenCmprs :: SlotShowSelectedPoints_e_p ()
{
    QVector <double> x_first_h;
    QVector <double> y_first_h;
    QVector <double> x_first_v;
    QVector <double> y_first_v;
    QVector <double> x_last_h ;
    QVector <double> y_last_h ;
    QVector <double> x_last_v ;
    QVector <double> y_last_v ;

    // предварительная очистка отображения выделенных точек
    if (ui->wgtPlot_e_p->graphCount() > graphidxFIRST_H) ui->wgtPlot_e_p->graph (graphidxFIRST_H)->clearData ();
    if (ui->wgtPlot_e_p->graphCount() > graphidxFIRST_V) ui->wgtPlot_e_p->graph (graphidxFIRST_V)->clearData ();
    if (ui->wgtPlot_e_p->graphCount() > graphidxLAST_H ) ui->wgtPlot_e_p->graph (graphidxLAST_H )->clearData ();
    if (ui->wgtPlot_e_p->graphCount() > graphidxLAST_V ) ui->wgtPlot_e_p->graph (graphidxLAST_V )->clearData ();

    // если график пуст, то выделять на нём нечего
    if ((Xprepared_e_p.count() <= 0) || (Yprepared_e_p.count() <= 0)) return;

    // отрисовка линий, отмечающих выделенные точки графика подготовленных данных
    if (!ui->tableWidget->selectedItems().isEmpty ())
    {
        // -- первая выбранная точка (начало выбранного участка) --

        int sel_row_first = ui->tableWidget->selectedItems().first()->row ();

        if ((sel_row_first < Xprepared_e_p.count()) && (sel_row_first < Yprepared_e_p.count()))
        {
            // горизонтальная линия от оси Y до выбранной точки
            x_first_h.append (0.0);
            y_first_h.append (Yprepared_e_p[sel_row_first]);
            x_first_h.append (Xprepared_e_p[sel_row_first]);
            y_first_h.append (Yprepared_e_p[sel_row_first]);
            // вертикальная линия от оси X до выбранной точки
            x_first_v.append (Xprepared_e_p[sel_row_first]);
            y_first_v.append (Yprepared_e_p[sel_row_first]);
            x_first_v.append (Xprepared_e_p[sel_row_first]);
            y_first_v.append (0.0);

            ui->wgtPlot_e_p->graph (graphidxFIRST_H)->setData (x_first_h, y_first_h);
            ui->wgtPlot_e_p->graph (graphidxFIRST_H)->setPen (QPen(Qt::cyan));
            ui->wgtPlot_e_p->graph (graphidxFIRST_V)->setData (x_first_v, y_first_v);
            ui->wgtPlot_e_p->graph (graphidxFIRST_V)->setPen (QPen(Qt::cyan));
        }

        // -- вторая выбранная точка (окончание выбранного участка) --

        int sel_row_last  = ui->tableWidget->selectedItems().last ()->row ();

        if ((sel_row_last < Xprepared_e_p.count()) && (sel_row_last < Yprepared_e_p.count()) &&
            (sel_row_last != sel_row_first)                                                ) // если первая и последняя выбранные точки совпадают, то рисуется только первая
        {
            // горизонтальная линия от оси Y до выбранной точки
            x_last_h.append (0.0);
            y_last_h.append (Yprepared_e_p[sel_row_last]);
            x_last_h.append (Xprepared_e_p[sel_row_last]);
            y_last_h.append (Yprepared_e_p[sel_row_last]);
            // вертикальная линия от оси X до выбранной точки
            x_last_v.append (Xprepared_e_p[sel_row_last]);
            y_last_v.append (Yprepared_e_p[sel_row_last]);
            x_last_v.append (Xprepared_e_p[sel_row_last]);
            y_last_v.append (0.0);

            ui->wgtPlot_e_p->graph (graphidxLAST_H )->setData (x_last_h, y_last_h);
            ui->wgtPlot_e_p->graph (graphidxLAST_H )->setPen (QPen(Qt::green));
            ui->wgtPlot_e_p->graph (graphidxLAST_V )->setData (x_last_v, y_last_v);
            ui->wgtPlot_e_p->graph (graphidxLAST_V )->setPen (QPen(Qt::green));
        }

        ui->wgtPlot_e_p->replot ();
        ui->tableWidget->setFocus ();
    }
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentFrozenCmprs :: SlotMouseClick_e_t (QMouseEvent *ev) {SlotMouseClick (ev, "e_t");}
void DialogExperimentFrozenCmprs :: SlotMouseClick_p_t (QMouseEvent *ev) {SlotMouseClick (ev, "p_t");}
void DialogExperimentFrozenCmprs :: SlotMouseClick_e_p (QMouseEvent *ev) {SlotMouseClick (ev, "e_p");}

void DialogExperimentFrozenCmprs :: SlotMouseClick (QMouseEvent *ev, QString PlotName)
{
    QCustomPlot *p_plot;
    QCPItemTracer *p_tracer;
    QVector <double> *p_x_prep;
    QVector <double> *p_y_prep;

    if (0);
    else if (PlotName == "e_t") {p_plot = ui->wgtPlot_e_t; p_tracer = pGraphTracer_e_t; p_x_prep = &Xprepared_e_t; p_y_prep = &Yprepared_e_t;}
    else if (PlotName == "p_t") {p_plot = ui->wgtPlot_p_t; p_tracer = pGraphTracer_p_t; p_x_prep = &Xprepared_p_t; p_y_prep = &Yprepared_p_t;}
    else if (PlotName == "e_p") {p_plot = ui->wgtPlot_e_p; p_tracer = pGraphTracer_e_p; p_x_prep = &Xprepared_e_p; p_y_prep = &Yprepared_e_p;}
    else return;

    double coord_xm, coord_ym;
    coord_xm = p_plot->xAxis->pixelToCoord (ev->pos().x());
    coord_ym = p_plot->yAxis->pixelToCoord (ev->pos().y());
//  qDebug() << "MOUSE: " << "X=" << coord_xm << "    " << "Y=" << coord_ym;
    double coord_xg, coord_yg;

//  p_tracer->setGraph (ui->wgtPlot->graph (graphidxMAIN));
    p_tracer->setGraph (p_plot->graph (graphidxPREPARED));
    p_tracer->setStyle (QCPItemTracer :: tsNone);
    p_tracer->setGraphKey (coord_xm);
    p_tracer->updatePosition ();
    coord_xg = p_tracer->position->key ();
    coord_yg = p_tracer->position->value();
    p_plot->replot ();

//  qDebug() << "GRAPH: " << "X=" << coord_xg << "    " << "Y=" << coord_yg;

    // поиск точки в массиве данных, которую выбрал пользователь
    int sel_idx = 0;
    while (sel_idx >= 0)
    {
        sel_idx = p_x_prep->indexOf (coord_xg, sel_idx);
        if ((sel_idx < 0) || (sel_idx >= p_y_prep->count())) return;
        if (p_y_prep->at(sel_idx) == coord_yg) break;
        sel_idx ++ ;
    }

    // пометка точек как выделенных
    QObject :: disconnect (ui->tableWidget, SIGNAL (itemSelectionChanged()), this, SLOT (SlotShowSelectedPoints()));
    if (sel_idx >= 0)
    {
        if (!ShiftPressed)
        {
            ui->tableWidget->selectionModel()->clear ();
            ui->tableWidget->selectRow (sel_idx);
        }
        else
        {
            if (!ui->tableWidget->selectedItems().isEmpty ())
            {
                int last_column = ui->tableWidget->columnCount () - 1;
                int sel_idx_prev = ui->tableWidget->selectedItems().first()->row ();
                if (sel_idx_prev > sel_idx)
                {
                    QTableWidgetSelectionRange range (sel_idx, 0, sel_idx_prev, last_column);
                    ui->tableWidget->selectionModel()->clear ();
                    ui->tableWidget->setRangeSelected (range, true);
                }
                else
                {
                    QTableWidgetSelectionRange range (sel_idx_prev, 0, sel_idx, last_column);
                    ui->tableWidget->selectionModel()->clear ();
                    ui->tableWidget->setRangeSelected (range, true);
                }
            }
            else
            {
                ui->tableWidget->selectionModel()->clear ();
                ui->tableWidget->selectRow (sel_idx);
            }
        }
        SlotShowSelectedPoints ();
    }
    QObject :: connect (ui->tableWidget, SIGNAL (itemSelectionChanged()), this, SLOT (SlotShowSelectedPoints()));
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentFrozenCmprs :: keyPressEvent   (QKeyEvent *event)
{
    if (event->modifiers() & Qt::ShiftModifier) ShiftPressed = true;

    QDialog :: keyPressEvent (event);
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentFrozenCmprs :: keyReleaseEvent (QKeyEvent *event)
{
    if (!(event->modifiers() & Qt::ShiftModifier)) ShiftPressed = false;

    QDialog :: keyReleaseEvent (event);
}


/*==================================================================*/
/*                Методы подготовки (правки) данных                 */
/*==================================================================*/


/*------------------------------------------------------------------*/
/* удаление всех точек левее выбранной                              */
/*------------------------------------------------------------------*/
void DialogExperimentFrozenCmprs :: SlotPrepDeletePointsLeft  ()
{
    // если ни одна точка не выбрана - выход
    if (ui->tableWidget->selectedItems().isEmpty ()) return;

    // нашли первую выбранную точку
    int sel_row_first = ui->tableWidget->selectedItems().first()->row ();

    int del_from = 0;
    int del_to   = sel_row_first;
    Q_UNUSED (del_from);

    PreparedData.Prepare_DeletePointsTo (/*del_from,*/ del_to);

    // переотрисовка графиков
    SlotPaintRefresh ();
}
/*------------------------------------------------------------------*/
/* удаление всех точек правее выбранной                             */
/*------------------------------------------------------------------*/
void DialogExperimentFrozenCmprs :: SlotPrepDeletePointsRight ()
{
    // если ни одна точка не выбрана - выход
    if (ui->tableWidget->selectedItems().isEmpty ()) return;

    // нашли последнюю выбранную точку
    int sel_row_last = ui->tableWidget->selectedItems().last()->row ();

    int del_from = sel_row_last;
    int del_to   = PreparedData.GetData()->count();
    Q_UNUSED (del_to);

    PreparedData.Prepare_DeletePointsFrom (del_from/*, del_to*/);

    // переотрисовка графиков
    SlotPaintRefresh ();
}
/*------------------------------------------------------------------*/
/* удаление всех точек выбранного интервала                         */
/*------------------------------------------------------------------*/
void DialogExperimentFrozenCmprs :: SlotPrepDeletePointsInterval ()
{
    // если ни одна точка не выбрана - выход
    if (ui->tableWidget->selectedItems().isEmpty ()) return;
    // нашли первую выбранную точку
    int sel_row_first = ui->tableWidget->selectedItems().first()->row ();
    // нашли последнюю выбранную точку
    int sel_row_last = ui->tableWidget->selectedItems().last()->row ();
    // если первая и последняя выбранные точки совпадают - выход
//  if (sel_row_first == sel_row_last) return;
    // если последний меньше первого - меняем местами
    if (sel_row_first > sel_row_last) {int tmp = sel_row_last; sel_row_last = sel_row_first; sel_row_first = tmp;}

    int del_from = sel_row_first;
    int del_to   = sel_row_last ;

    PreparedData.Prepare_DeletePointsFromTo (del_from, del_to);

    // переотрисовка графиков
    SlotPaintRefresh ();
}
/*------------------------------------------------------------------*/
/* сдвиг графика для совмещения его начала и начала координат       */
/*------------------------------------------------------------------*/
void DialogExperimentFrozenCmprs :: SlotPrepMoveBeginToZero   ()
{

    PreparedData.Prepare_MoveBeginToZero ();

    // переотрисовка графиков
    SlotPaintRefresh ();
}
/*------------------------------------------------------------------*/
/* сглаживание выбросов на выбранном участке графика                */
/*------------------------------------------------------------------*/
void DialogExperimentFrozenCmprs :: SlotPrepSmooth            ()
{
    // так как работа данного инструмента зависит от того,
    // к какой паре параметров оно будет применяться, сначала
    // определяем, какой график сейчас открыт
//  int cur_plot_page = ui->tabWidget->currentIndex ();

    // ----- определение выбранного участка ----- //

    // если ни одна точка не выбрана - выход
    if (ui->tableWidget->selectedItems().isEmpty ()) return;
    // нашли первую выбранную точку
    int sel_row_first = ui->tableWidget->selectedItems().first()->row ();
    // нашли последнюю выбранную точку
    int sel_row_last = ui->tableWidget->selectedItems().last()->row ();
    // если первая и последняя выбранные точки совпадают - выход
    if (sel_row_first == sel_row_last) return;
    // если последний меньше первого - меняем местами
    if (sel_row_first > sel_row_last) {int tmp = sel_row_last; sel_row_last = sel_row_first; sel_row_first = tmp;}

    PreparedData.Prepare_SmoothInterval (sel_row_first, sel_row_last);

    // ----- переотрисовка графиков ----- //

    SlotPaintRefresh ();
}
/*------------------------------------------------------------------*/
/* Расчёт отсутствующих параметров, там, где это возможно           */
/*------------------------------------------------------------------*/
void DialogExperimentFrozenCmprs :: SlotPrepAutoCalc ()
{
    // если нет обрабатываемых данных - выход
//  if (PreparedData.count() <= 0) return;
    if (PreparedData.GetData()->count() <= 0) return;

    PreparedData.Prepare_AutoCalc ();

    // переотрисовка графиков
    SlotPaintRefresh ();
}
/*------------------------------------------------------------------*/
/* Отмена всех несохранённых изменений                              */
/*------------------------------------------------------------------*/
void DialogExperimentFrozenCmprs :: SlotPrepUndoAll           ()
{
    // очистка рабочих данных
//  PreparedData.clear ();
    PreparedData.ClearData ();
    PreparedDataUsed.clear ();
    // копирование из исходных данных в рабочие
    for (int i=0; i<OriginalData.GetData()->count(); i++)
    {
        PreparedData.GetData()->append (OriginalData.GetData()->at(i));
        PreparedDataUsed.append (true );
    }

    // переотрисовка графиков
    SlotPaintRefresh ();
}
/*------------------------------------------------------------------*/
/* автоматическое удаление всевозможных выбросов, после чего        */
/* сдвиг графика для совмещения его начала и начала координат       */
/*------------------------------------------------------------------*/
void DialogExperimentFrozenCmprs :: SlotPrepCombo ()
{
    PreparedData.SetParentWidget (this);

    bool result = false;
    result = PreparedData.Prepare_Combo001 ();

    if (!result) SlotPrepUndoAll ();

    // переотрисовка графиков
    SlotPaintRefresh ();

return;

}
/*------------------------------------------------------------------*/
/* масштабирование графика в соответствии с выбранными параметрами  */
/*------------------------------------------------------------------*/
void DialogExperimentFrozenCmprs :: SlotPrepScale             ()
{
    int param_idx; // индекс, указывающий, какой параметр будет масштабироваться
    double old_min_val;
    int    old_min_idx;
    double old_max_val;
    int    old_max_idx;
    DialogExperiment_ScaleParams::TDataSet params;

    // ----- выбор параметров масштабирования ----- //

    // заполнение текущих границ Epsylon1
    param_idx = DataPoint_Universal::colidxEPSYLON1;
    PreparedData.GetParamMinValue (param_idx, old_min_val, old_min_idx);
    PreparedData.GetParamMaxValue (param_idx, old_max_val, old_max_idx);
    params.YMin.ValueCur = old_min_val;
    params.YMax.ValueCur = old_max_val;
    // заполнение текущих границ VERTICAL_PRESS
    param_idx = DataPoint_Universal::colidxVERTICAL_PRESS;
    PreparedData.GetParamMinValue (param_idx, old_min_val, old_min_idx);
    PreparedData.GetParamMaxValue (param_idx, old_max_val, old_max_idx);
    params.XMin.ValueCur = old_min_val;
    params.XMax.ValueCur = old_max_val;

    // вызов диалога выбора новых значений границ
    DialogExperiment_ScaleParams *p_dlg = new DialogExperiment_ScaleParams (this);
    p_dlg->SetData (params);
    p_dlg->SetAxisTitle ("Границы напряжения (кПа)", "Границы отн. деформ. (д. е.)");
    p_dlg->SetDecimals  (1, 3);
    p_dlg->SetMinValues (-1000.0, -1.0);
    p_dlg->SetMaxValues (1.0e+10, 10.0);
    p_dlg->SetIncrementSteps (10.0, 0.01);
    int dlg_result = p_dlg->exec ();
    if (dlg_result != QDialog::Accepted) return;

    p_dlg->GetData (params);

//  double new_limit = old_min_val + (old_max_val - old_min_val) * 0.1;

    // ----- масштабирование ----- //

//  PreparedData.Prepare_ScaleLowLimit (param_idx, new_limit);

    // масштабирование границ Epsylon1
    param_idx = DataPoint_Universal::colidxEPSYLON1;
    if (params.YMin.SetNewFlag) PreparedData.Prepare_ScaleLowLimit  (param_idx, params.YMin.ValueNew);
    if (params.YMax.SetNewFlag) PreparedData.Prepare_ScaleHighLimit (param_idx, params.YMax.ValueNew);

    // масштабирование границ Deviator
    param_idx = DataPoint_Universal::colidxVERTICAL_PRESS;
    if (params.XMin.SetNewFlag) PreparedData.Prepare_ScaleLowLimit  (param_idx, params.XMin.ValueNew);
    if (params.XMax.SetNewFlag) PreparedData.Prepare_ScaleHighLimit (param_idx, params.XMax.ValueNew);


    // ----- переотрисовка графиков ----- //

    SlotPaintRefresh ();
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*
void DialogExperimentFrozenCmprs :: PrepCTCSetSigma3AndRecalcDeviator (double Sigma3)
{
    // если нет обрабатываемых данных - выход
    if (PreparedData.count() <= 0) return;

    // ----- расчёт вертикальных напряжений по ----- //
    // ----- девиатору и боковому давлению     ----- //

    for (int i=0; i<PreparedData.count(); i++)
    {
        if (PreparedData[i].Data.Trajectory == DataPoint_TriaxialCompression::trjCTC)
        {

            PreparedData[i].Data.Deviator_kPa = PreparedData[i].Data.VerticalPress_kPa = + PreparedData[i].Data.VerticalPress_kPa;
        }
    }

    // переотрисовка графиков
    SlotPaintRefresh ();
}
void DialogExperimentPrs3 :: PrepCTCSetSigma3AndRecalcSigma1   (double Sigma3)
{
}
*/
/*------------------------------------------------------------------*/



/*==================================================================*/
/*          Отработка кнопок Ok, Cancel, Close, Apply etc.          */
/*==================================================================*/

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentFrozenCmprs :: on_btnOk_clicked ()
{
    bool data_save_result = false;

    if      (Mode == modeImport) data_save_result = SaveImportedExperimentDataToArchieveFile ();
    else if (Mode == modeEdit  ) data_save_result = SaveEditedExperimentDataToArchieveFile   ();
    if (!data_save_result) return;

    // На всякий случай очистка данных эксперимента
    if (pExperimentData != 0) pExperimentData->ClearData ();
    delete pExperimentData;
    pExperimentData = 0;

    accept ();
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentFrozenCmprs :: on_btnCancel_clicked ()
{
    // На всякий случай очистка данных эксперимента
    if (pExperimentData != 0) pExperimentData->ClearData ();
    delete pExperimentData;
    pExperimentData = 0;

    reject ();
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentFrozenCmprs :: on_btnClose_clicked ()
{
    // На всякий случай очистка данных эксперимента
    if (pExperimentData != 0) pExperimentData->ClearData ();
    delete pExperimentData;
    pExperimentData = 0;

    accept ();
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentFrozenCmprs :: on_btnExperimentDataPanel_clicked ()
{
    if (ui->grpExperimentDataPanel->isVisible()) HidePanel_ExperimentData ();
    else                                         ShowPanel_ExperimentData ();
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/


void DialogExperimentFrozenCmprs :: on_spnSigma3_editingFinished ()
{

    return;
}


#include "dlg_exp_fromtable_cmprs.h"
void DialogExperimentFrozenCmprs::on_pushButton_clicked()
{
#ifdef __DELETED_FRAGMENT__

Временно исключено, чтобы быстрее добавить новый тип эксперимента.
Когда потребуется добавить для нового типа импорт данных из таблицы
(например, Excel), нужно будет сделать диалог Dialog_ExpFromTable_XXXX
и раскомментировать эту функцию

    Dialog_ExpFromTable_FrozenCmprs *p_dlg = new Dialog_ExpFromTable_FrozenCmprs (this);
    int dlg_result;
    dlg_result = p_dlg->exec ();
    if (dlg_result != QDialog::Accepted) return;

    QVector <DataPoint_FrozenOedCompr> points_list;
    p_dlg->GetPointsList (points_list);

    // перед выборкой из файла Liga сначала задаются
    // высота и диаметр образца, так как в самом
    // файле эти данные не содержатся, а для расчёта
    // удельных деформаций они требуются
    pExperimentData->SetSampleHeight_mm   (CommonSampleHeight_mm  );
    pExperimentData->SetSampleDiameter_mm (CommonSampleDiameter_mm);
    // при выборе нового файла с данными эксперимента,
    // производится попытка считывания этих данных.
    pExperimentData->ReadFromPointsList (points_list);
    if (pExperimentData->IsError())
    {
        QMessageBox :: warning (pMainObject->GetpCommonParentWidget(), "Ошибка!", pExperimentData->GetErrorString());
//      return false;
        return;
    }

    // установка считанных данных для представления в виде таблицы и графика
    SetOriginalExperimentData (pExperimentData->GetData());

//  return true ;
#endif /*__DELETED_FRAGMENT__*/
    return;
}

/*------------------------------------------------------------------*/
void DialogExperimentFrozenCmprs :: ShowHide_DebugModeWarning (QString AllowCode)
{
    ui->lblDEBUGMODEWARNING->setVisible (AllowCode == "A");
}
/*------------------------------------------------------------------*/
void DialogExperimentFrozenCmprs :: SetAllowToPrepareButtons (QString AllowCode)
{
    if (AllowCode == "A")
    {
        Allowed_PrepareButton_CutLeft     = true ;
        Allowed_PrepareButton_CutRight    = true ;
        Allowed_PrepareButton_DelInterval = true ;
        Allowed_PrepareButton_MoveZero    = true ;
        Allowed_PrepareButton_Smooth      = true ;
//      Allowed_PrepareButton_AutoCalc    = true ;
        Allowed_PrepareButton_AutoCalc    = false;    // этот инструмент решено пока не использовать
        Allowed_PrepareButton_Combo       = true ;
        Allowed_PrepareButton_UndoAll     = true ;
        Allowed_PrepareButton_Scale       = true ;

        Allowed_ChkDebugDataToFile = false;

        Allowed_BtnExperimentDataPrepareConfig = false;
    }
    else if (AllowCode == "B")
    {
        Allowed_PrepareButton_CutLeft     = false;
        Allowed_PrepareButton_CutRight    = false;
        Allowed_PrepareButton_DelInterval = false;
        Allowed_PrepareButton_MoveZero    = false;
        Allowed_PrepareButton_Smooth      = false;
        Allowed_PrepareButton_AutoCalc    = false;
        Allowed_PrepareButton_Combo       = true ;
        Allowed_PrepareButton_UndoAll     = true ;
        Allowed_PrepareButton_Scale       = false;

        Allowed_ChkDebugDataToFile        = false;

        Allowed_BtnExperimentDataPrepareConfig = false;
    }
    else
    {
        Allowed_PrepareButton_CutLeft     = false;
        Allowed_PrepareButton_CutRight    = true ;
        Allowed_PrepareButton_DelInterval = false;
        Allowed_PrepareButton_MoveZero    = false;
        Allowed_PrepareButton_Smooth      = false;
        Allowed_PrepareButton_AutoCalc    = false;
        Allowed_PrepareButton_Combo       = true ;
        Allowed_PrepareButton_UndoAll     = true ;
        Allowed_PrepareButton_Scale       = false;

        Allowed_ChkDebugDataToFile        = false;

        Allowed_BtnExperimentDataPrepareConfig = false;
    }

}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
