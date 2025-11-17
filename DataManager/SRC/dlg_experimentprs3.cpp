#include <QMessageBox>
#include <QFileDialog>
#include <QProgressDialog>

#include "zip.h"
#include "unzip.h"

//#include "dialogdataenter_done.h"
#include "DATAFILE.H"
#include "dlg_experimentprs3.h"
//#include "ui_dialogexperimentprs3.h"
#include "ui_dlg_experimentprs3.h"
#include "dlg_metadataprs3_sigma3question.h"
#include "dlg_experimentdataprepareconfig.h"
#include "dlg_experiment_scaleparams.h"

#include <math.h>
#include <stdlib.h>
#include "math_methods.h"


#define DBG_PRINT false

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
DialogExperimentPrs3 :: DialogExperimentPrs3 (QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DialogExperimentPrs3)
{
    ui->setupUi(this);

    setWindowTitle ("Данные эксперимента");

//  setAttribute (Qt::WA_DeleteOnClose);

    pMainObject = 0;
    DataSourceType_ID = TDBTableExperimentMetaData_Common::dstStub;
    FileInDBName = "";
    Mode = modeStub;
    pExperimentData = 0;

    PrevSigma3 = -1.0;

    QObject :: connect (ui->cmbSourceType, SIGNAL(currentIndexChanged(int)), this, SLOT(SlotDataSourceSelected()));
//  QObject :: connect (ui->edtLiga_SourceFile  , SIGNAL(textChanged(QString)), this, SLOT(SlotLigaSourceFileChanged   ()));
//  QObject :: connect (ui->edtGeoTek_SourceFile, SIGNAL(textChanged(QString)), this, SLOT(SlotGeoTekSourceFileChanged ()));

    // определение видимости кнопок различных инструментов для удаления дефектов
    // графика в зависимости от настроек программы
    QString permissions = "0";

    QSettings settings(QDir(qApp->applicationDirPath()).filePath("options.ini"));
    QString str=QDir(qApp->applicationDirPath()).filePath("options.ini");
    if (settings.contains ("ExperimentDataPermissions"))
    {
        permissions = settings.value("ExperimentDataPermissions").toString();

    }
    else
    {
        settings.setValue ("ExperimentDataPermissions", permissions);
    }

    if(settings.contains ("ChkShowButtonsStatus"))
    {
        bool hasPermission = settings.value("ChkShowButtonsStatus").toBool();
        permissions = hasPermission ? "S" : "B";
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
//----    PreparedDataUsed.clear ();

    Xoriginal.clear ();
    Yoriginal.clear ();
    Xprepared.clear ();
    Yprepared.clear ();

    // предварительная подготовка графиков

    ui->wgtPlot->clearGraphs ();
    if (ui->wgtPlot->graphCount() > graphidxMAIN    ) ui->wgtPlot->graph (graphidxMAIN    )->clearData ();
    else                                              ui->wgtPlot->addGraph ();
    if (ui->wgtPlot->graphCount() > graphidxPREPARED) ui->wgtPlot->graph (graphidxPREPARED)->clearData ();
    else                                              ui->wgtPlot->addGraph ();
    if (ui->wgtPlot->graphCount() > graphidxFIRST_H ) ui->wgtPlot->graph (graphidxFIRST_H )->clearData ();
    else                                              ui->wgtPlot->addGraph ();
    if (ui->wgtPlot->graphCount() > graphidxFIRST_V ) ui->wgtPlot->graph (graphidxFIRST_V )->clearData ();
    else                                              ui->wgtPlot->addGraph ();
    if (ui->wgtPlot->graphCount() > graphidxLAST_H  ) ui->wgtPlot->graph (graphidxLAST_H  )->clearData ();
    else                                              ui->wgtPlot->addGraph ();
    if (ui->wgtPlot->graphCount() > graphidxLAST_V  ) ui->wgtPlot->graph (graphidxLAST_V  )->clearData ();
    else                                              ui->wgtPlot->addGraph ();

    pCurveMain = new QCPCurve (ui->wgtPlot->xAxis, ui->wgtPlot->yAxis);
    pCurvePrep = new QCPCurve (ui->wgtPlot->xAxis, ui->wgtPlot->yAxis);
    ui->wgtPlot->addPlottable (pCurveMain);
    ui->wgtPlot->addPlottable (pCurvePrep);

    QObject :: connect (ui->wgtPlot, SIGNAL(mousePress(QMouseEvent*)), this, SLOT(SlotMouseClick(QMouseEvent*)));
    pGraphTracer = new QCPItemTracer (ui->wgtPlot);
/*
    pCurveMain_Shear = new QCPCurve (ui->wgtPlotShear->xAxis, ui->wgtPlotShear->yAxis);
    pCurvePrep_Shear = new QCPCurve (ui->wgtPlotShear->xAxis, ui->wgtPlotShear->yAxis);
    ui->wgtPlotShear->addPlottable (pCurveMain_Shear);
    ui->wgtPlotShear->addPlottable (pCurvePrep_Shear);

    QObject :: connect (ui->wgtPlotShear, SIGNAL(mousePress(QMouseEvent*)), this, SLOT(SlotMouseClick(QMouseEvent*)));
    pGraphTracer_Shear = new QCPItemTracer (ui->wgtPlotShear);
*/
    ShiftPressed = false;

    // всякие кнопки (не БОЛЬШИЕ ЯДЕРНЫЕ КНОПКИ, а так, ерунда разная)

    QObject :: connect (ui->btnPrepareCutLeft    , SIGNAL (clicked()), this, SLOT (SlotPrepDeletePointsLeft    ()));
    QObject :: connect (ui->btnPrepareCutRight   , SIGNAL (clicked()), this, SLOT (SlotPrepDeletePointsRight   ()));
    QObject :: connect (ui->btnPrepareDelInterval, SIGNAL (clicked()), this, SLOT (SlotPrepDeletePointsInterval()));
    QObject :: connect (ui->btnPrepareMoveZero   , SIGNAL (clicked()), this, SLOT (SlotPrepMoveBeginToZero     ()));
    QObject :: connect (ui->btnPrepareSmooth     , SIGNAL (clicked()), this, SLOT (SlotPrepSmooth              ()));
//  QObject :: connect (ui->btnPrepareFix1       , SIGNAL (clicked()), this, SLOT (SlotPrepComboFix1           ()));
    QObject :: connect (ui->btnPrepareAutoCalc   , SIGNAL (clicked()), this, SLOT (SlotPrepAutoCalc            ()));
    QObject :: connect (ui->btnPrepareUndoAll    , SIGNAL (clicked()), this, SLOT (SlotPrepUndoAll             ()));
//  QObject :: connect (ui->btnPrepareDebug      , SIGNAL (clicked()), this, SLOT (SlotPrepDebug               ()));
//  QObject :: connect (ui->btnPrepareCombo      , SIGNAL (clicked()), this, SLOT (SlotPrepDebug               ()));
    QObject :: connect (ui->btnPrepareCombo      , SIGNAL (clicked()), this, SLOT (SlotPrepCombo               ()));
    QObject :: connect (ui->btnPrepareScale      , SIGNAL (clicked()), this, SLOT (SlotPrepScale               ()));

    QObject :: connect (ui->btnSaveCSV      , SIGNAL (clicked()), this, SLOT (MkSaveFileCsv               ()));

    ShowPanel_ExperimentData ();
    ui->btnExperimentDataPanel->setVisible (false);    // !!!ATT!!! возможность скрытия/показа панели данных эксперимента временно отключена (спрятана соответствующая кнопка)

    // "трёхосное сжатие"
    ui->stkPlotPanel->setCurrentIndex (0);
    TableWidgetFill ();
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
DialogExperimentPrs3 :: ~DialogExperimentPrs3 ()
{
    delete ui;
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentPrs3 :: SetMainObject (TDataManager *argpMainObject)
{
    pMainObject = argpMainObject;
    if (pMainObject == 0) return;

    pExperimentData = new TExperimentData_Prs3 (0);
    pExperimentData->SetFileArchieveDirName (pMainObject->GetFileArchieveDirPath());

    // заполнение combobox выбора типа источника данных
    FillDataSourceCombobox ();
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentPrs3 :: SetData (TDBTableExperimentMetaData_Prs3 *pRec)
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

//  int nn_kn_kd_idx = pRec->NN_KN_KD - 1;
//  if ((nn_kn_kd_idx >= 0) && (nn_kn_kd_idx < 3)) ui->cmbNN_KN_KD->setCurrentIndex (nn_kn_kd_idx);
    ui->cmbNN_KN_KD->setCurrentText (pRec->NN_KN_KD.GetValueStringRus());
    ui->spnSigma3->setValue (pRec->SIGMA3);
    PrevSigma3 = pRec->SIGMA3;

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

/*
    // обработка случая, когда передаются данные по эксперименту одноплоскостного среза
    // Признаком того, что данные относятся к эксперименту среза является слово "SHEAR"
    // Находящееся в параметре DATASOURCE_SETTINGS04
    // При этом через параметр DATASOURCE_SETTINGS05 передаётся величина Sigma вертикальная
    if (pRec->CDATA.DATASOURCE_SETTINGS04 == "SHEAR")
    {
        ui->spnSigmaShearVertical->setValue (pRec->CDATA.DATASOURCE_SETTINGS05.toDouble ());
        ui->tabExperimentType->setCurrentIndex (1);
    }
    else if (pRec->CDATA.OBRAZEC_DATA.EXPERIMENT_TYPE == 2)
    {
        ui->spnSigmaShearVertical->setValue (pRec->CDATA.DATASOURCE_SETTINGS05.toDouble ());
        ui->tabExperimentType->setCurrentIndex (1);
    }
*/
    return;
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentPrs3 :: GetData (TDBTableExperimentMetaData_Prs3 *pRec)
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
///        qDebug()<< "sdasdasd"<<   ui->edtGeoTek_SourceFile->text ();
        pRec->CDATA.DATASOURCE_SETTINGS02 = ui->edtGeoTek_SourceFile->text ();
    }
    else if (DataSourceType_ID == TDBTableExperimentMetaData_Common::dstLIGA_FILE  )
    {
        /// Для источников данных типа "Файл выгрузки ПВН":
        /// DATASOURCE_SETTINGS02 - имя исходного файла выгрузки, из
        ///                         которого производился импорт в программу
        pRec->CDATA.DATASOURCE_SETTINGS02 = ui->edtLiga_SourceFile->text ();
    }


//  pRec->NN_KN_KD = ui->cmbNN_KN_KD->currentIndex () + 1;
    pRec->NN_KN_KD.SetValueString (ui->cmbNN_KN_KD->currentText ());
    pRec->SIGMA3   = ui->spnSigma3->value ();

    pRec->CDATA.OBRAZEC_DATA.BEGIN_SIZE_H    = CommonSampleHeight_mm   / 1000.0;
    pRec->CDATA.OBRAZEC_DATA.BEGIN_SIZE_DIAM = CommonSampleDiameter_mm / 1000.0;

    return;
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentPrs3 :: SetModeImport ()
{
//  ImportMode = true;
    Mode = modeImport;
    SetEditable (true );
    SetMainTitle   ("Импорт данных эксперимента трёхосного сжатия");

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
//  ui->btnPrepareFix1       ->setVisible (false);
    ui->btnPrepareAutoCalc   ->setVisible (false);
    ui->btnPrepareUndoAll    ->setVisible (false);
//  ui->btnPrepareDebug      ->setVisible (false);
    ui->btnPrepareCombo      ->setVisible (false);
    ui->btnPrepareScale      ->setVisible (false);

    ui->lblPrepareToolsTitle ->setVisible (false);

    ui->chkDebugDataToFile->setVisible (false);

    ui->btnCancel->setVisible (true );
    ui->btnOk    ->setVisible (true );
    ui->btnClose ->setVisible (false);

    ui->btnExperimentDataPrepareConfig->setVisible (false);
// MK 09.01.2024 - делаем кнопку сохранить невидимой
    ui->btnSaveCSV->setVisible (false);

}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentPrs3 :: SetModeEdit ()
{
    Mode = modeEdit;
    SetEditable (true );
    SetMainTitle   ("Редактирование параметров эксперимента трёхосного сжатия");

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
//  ui->btnPrepareFix1       ->setVisible (true );
    ui->btnPrepareAutoCalc   ->setVisible (false && Allowed_PrepareButton_AutoCalc   );
    ui->btnPrepareUndoAll    ->setVisible (true && Allowed_PrepareButton_UndoAll    );
//  ui->btnPrepareDebug      ->setVisible (true );
    ui->btnPrepareCombo      ->setVisible (true && Allowed_PrepareButton_Combo      );
    ui->btnPrepareScale      ->setVisible (true && Allowed_PrepareButton_Scale      );

    ui->lblPrepareToolsTitle ->setVisible (true );

    ui->chkDebugDataToFile->setVisible (true && Allowed_ChkDebugDataToFile);

    ui->btnCancel->setVisible (true );
    ui->btnOk    ->setVisible (true );
    ui->btnClose ->setVisible (false);


//  ui->btnPrepareFix1 ->setVisible (false);
//  ui->btnPrepareCombo->setVisible (false);

    ui->btnExperimentDataPrepareConfig->setVisible (true && Allowed_BtnExperimentDataPrepareConfig);
// MK 09.01.2024 - делаем кнопку сохранить видимой
     ui->btnSaveCSV->setVisible (true);

}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentPrs3 :: SetModeView ()
{
    Mode = modeView;
    SetEditable (false);
    SetMainTitle   ("Просмотр параметров эксперимента трёхосного сжатия");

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
//  ui->btnPrepareFix1       ->setVisible (false);
    ui->btnPrepareAutoCalc   ->setVisible (false);
    ui->btnPrepareUndoAll    ->setVisible (false);
//  ui->btnPrepareDebug      ->setVisible (false);
    ui->btnPrepareCombo      ->setVisible (false);
    ui->btnPrepareScale      ->setVisible (false);

    ui->lblPrepareToolsTitle ->setVisible (true);

    ui->chkDebugDataToFile->setVisible (true);

    ui->btnCancel->setVisible (true);
    ui->btnOk    ->setVisible (true);
    ui->btnClose ->setVisible (false );

    ui->btnExperimentDataPrepareConfig->setVisible (false);
    // MK 09.01.2024 - делаем кнопку сохранить невидимой
        ui->btnSaveCSV->setVisible (false);

}



/*==================================================================*/
/*                         private methods                          */
/*==================================================================*/



/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentPrs3 :: SetMainTitle (QString s)
{
    ui->lblMainTitle->setText (s);
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentPrs3 :: SetEditable (bool editable)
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
void DialogExperimentPrs3 :: DataSourceParamsSetEditMode (bool EditMode)
{
    // отображение параметров для источника данных "выгрузка с прибора ГеоТек"
    ui->lblGeoTek_Title1SourceFile->setVisible ( EditMode);
    ui->edtGeoTek_SourceFile      ->setVisible ( EditMode);
    ui->btnGeoTek_SourceFile      ->setVisible ( EditMode);

    ui->lblGeoTek_Title2SourceFile->setVisible (!EditMode);
//  ui->lblGeoTek_SourceFile      ->setVisible (!EditMode);
    ui->edtGeoTek_SourceFile_2    ->setVisible (!EditMode);

    // отображение параметров для источника данных "выгрузка с прибора ПВН"
    ui->lblLiga_Title1SourceFile->setVisible ( EditMode);
    ui->edtLiga_SourceFile      ->setVisible ( EditMode);
    ui->btnLiga_SourceFile      ->setVisible ( EditMode);

    ui->lblLiga_Title2SourceFile->setVisible (!EditMode);
//  ui->lblLiga_SourceFile      ->setVisible (!EditMode);
    ui->edtLiga_SourceFile_2    ->setVisible (!EditMode);
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentPrs3 :: FillDataSourceCombobox ()
{
    pMainObject->GetListsOfDataSourceTypes_ByExperimentID (TDataManager::exptypePRS3, DataSourceType_IDList, DataSourceType_TextList);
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
void DialogExperimentPrs3 :: FileInDBSetVisible (bool Visible)
{
    ui->lblTitleFileInDB->setVisible (Visible);
    ui->lblFileInDB     ->setVisible (Visible);
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentPrs3 :: SlotDataSourceSelected ()
{
    DataSourceType_ID = ui->cmbSourceType->currentData().toInt ();

    if (DataSourceType_ID == TDBTableExperimentMetaData_Common::dstLIGA_FILE)
    {
        ui->stkDataSource->setCurrentIndex (0);
    }
    else if (DataSourceType_ID == TDBTableExperimentMetaData_Common::dstGEOTEK_FILE)
    {
        ui->stkDataSource->setCurrentIndex (1);
    }
    else
    {
        ui->stkDataSource->setCurrentIndex (2);
    }
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
bool DialogExperimentPrs3 :: OpenSourceFile_Liga   (QString FileName)
{
    // перед выборкой из файла Liga сначала задаются
    // высота и диаметр образца, так как в самом
    // файле эти данные не содержатся, а для расчёта
    // удельных деформаций они требуются
    pExperimentData->SetSampleHeight_mm   (CommonSampleHeight_mm  );
    pExperimentData->SetSampleDiameter_mm (CommonSampleDiameter_mm);
    // при выборе нового файла с данными эксперимента,
    // производится попытка считывания этих данных.
    pExperimentData->ReadFromExtFile_Liga (FileName);
    if (pExperimentData->IsError())
    {
        QMessageBox :: warning (pMainObject->GetpCommonParentWidget(), "Ошибка!", pExperimentData->GetErrorString());
        return false;
    }

    ui->edtLiga_SourceFile->setText (FileName);

/*  !!!ATT!!! старый вариант, рассчитанный на то, что в
              выгрузке LIGA не содержится значение Sigma3
    pExperimentData->SetCTCSigma3AndRecalcSigma1 (ui->spnSigma3->value ());
    PrevSigma3 = ui->spnSigma3->value (); // на всякий случай
*/
    // распознавание значения sigma3, действовавшего в
    // процессе проведения эксперимента
    double sigma3 = pExperimentData->GetCTCSigma3_kPa ();
    if (!TVoidValueWork::HasValue(sigma3)) sigma3 = 0.0;
    ui->spnSigma3->setValue (sigma3);
    PrevSigma3 = sigma3;


    // установка считанных данных для представления в виде таблицы и графика
    SetOriginalExperimentData (pExperimentData->GetData());

    return true ;
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
bool DialogExperimentPrs3 :: OpenSourceFile_GeoTek (QString FileName)
{
    // Перед началом считывания данных из файла необходимо убедиться, что
    // у нас будут данные по геометрии образца (высоте и диаметру)
    // Эти данные могут содержаться внутри файла ГеоТек, но могут и
    // отсутствовать там.
    // Поэтому сначала проверяем, есть ли данные о размерах образца
    // в файле.
    // Если данных файле нет, то смотрим, заданы ли эти значения
    // в структуре данных образца
    // Если есть, то испольуем их, если нет - выводим ошибку.
    if (!pExperimentData->GeoTekFile_HasHeightAndDiameter (FileName))
    {
        if      (CommonSampleHeight_mm   < 1.0) {QMessageBox :: warning (pMainObject->GetpCommonParentWidget(), "Ошибка!", "Для импорта данных необходимо задать высоту  образца!"); return false;}
        else if (CommonSampleDiameter_mm < 1.0) {QMessageBox :: warning (pMainObject->GetpCommonParentWidget(), "Ошибка!", "Для импорта данных необходимо задать диаметр образца!"); return false;}

        pExperimentData->SetSampleHeight_mm   (CommonSampleHeight_mm  );
        pExperimentData->SetSampleDiameter_mm (CommonSampleDiameter_mm);
    }

    // при выборе нового файла с данными эксперимента,
    // производится попытка считывания этих данных.
    pExperimentData->ReadFromExtFile_GeoTek (FileName);
    if (pExperimentData->IsError())
    {
        QMessageBox :: warning (pMainObject->GetpCommonParentWidget(), "Ошибка!", pExperimentData->GetErrorString());
        return false;
    }

    ui->edtGeoTek_SourceFile->setText (FileName);
/*
    // распознавание значения sigma3, действовавшего в
    // процессе проведения эксперимента
    double sigma3 = pExperimentData->GetCTCSigma3_kPa ();
    if (!TVoidValueWork::HasValue(sigma3)) sigma3 = 0.0;
    ui->spnSigma3->setValue (sigma3);
    PrevSigma3 = sigma3;
*/
    if (true)
    {
        // распознавание значения sigma3, действовавшего в
        // процессе проведения эксперимента
        double sigma3 = pExperimentData->GetCTCSigma3_kPa ();
        if (!TVoidValueWork::HasValue(sigma3)) sigma3 = 0.0;
        ui->spnSigma3->setValue (sigma3);
        PrevSigma3 = sigma3;
    }

    // так как файл ГеоТек содержит в себе размеры образца, то
    // после его считывания мы можем установить считанные
    // значения диаметра и высоты образца, если до этого
    // они не были известны
    double height   = pExperimentData->GetSampleHeight_mm   ();
    double diameter = pExperimentData->GetSampleDiameter_mm ();
    if ( (!TVoidValueWork::HasValue(CommonSampleHeight_mm  ) || (CommonSampleHeight_mm   < 1.0)) &&  // если сейчас высота образца не задана и
         (!TVoidValueWork::HasValue(CommonSampleDiameter_mm) || (CommonSampleDiameter_mm < 1.0)) &&  // если диаметр образца сейчас тоже не задан, а
         (height > 1.0) && (diameter > 1.0)                                                          // новые размеры успешно получены
       )
    {
        // записываем считанные данные высоты и диаметра образца
        CommonSampleHeight_mm   = height  ;
        CommonSampleDiameter_mm = diameter;
    }

    // установка считанных данных для представления в виде таблицы и графика
    SetOriginalExperimentData (pExperimentData->GetData());

    return true ;
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentPrs3 :: on_btnLiga_SourceFile_clicked ()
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
void DialogExperimentPrs3 :: on_btnGeoTek_SourceFile_clicked ()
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
bool DialogExperimentPrs3 :: SaveImportedExperimentDataToArchieveFile ()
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
bool DialogExperimentPrs3 :: SaveEditedExperimentDataToArchieveFile ()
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
void DialogExperimentPrs3 :: SetOriginalExperimentData (QVector <DataPoint_TriaxialCompression> *pData)
{
    int i_max = pData->count() - 1;

    OriginalData.ClearData ();
    PreparedData.ClearData ();
//----    PreparedDataUsed.clear ();

    for (int i=0; i<=i_max; i++)
    {
        OriginalData.GetData()->append (pData->at (i));
        PreparedData.GetData()->append (pData->at (i));
//----        PreparedDataUsed.append (true);
    }

    // Заполнение массивов исходных данных для эксперимента трёхосного сжатия

    Xoriginal.clear ();
    Yoriginal.clear ();
    Xprepared.clear ();
    Yprepared.clear ();

    for (int i=0; i<=i_max; i++)
    {
        Xoriginal.append (OriginalData.GetData()->at(i).Epsylon1    );
        Yoriginal.append (OriginalData.GetData()->at(i).Deviator_kPa);
        Xprepared.append (PreparedData.GetData()->at(i).Epsylon1    );
        Yprepared.append (PreparedData.GetData()->at(i).Deviator_kPa);
    }

    // Заполнение массивов исходных данных для эксперимента одноплоскостного среза
/*
    Xoriginal_Shear.clear ();
    Yoriginal_Shear.clear ();
    Xprepared_Shear.clear ();
    Yprepared_Shear.clear ();

    for (int i=0; i<=i_max; i++)
    {
        Xoriginal_Shear.append (OriginalData.GetData()->at(i).ShearDeform_mm   );
        Yoriginal_Shear.append (OriginalData.GetData()->at(i).ShearPressure_kPa);
        Xprepared_Shear.append (PreparedData.GetData()->at(i).ShearDeform_mm   );
        Yprepared_Shear.append (PreparedData.GetData()->at(i).ShearPressure_kPa);
    }
*/


    SlotPaintRefresh ();
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentPrs3 :: GetPreparedExperimentData (QVector <DataPoint_TriaxialCompression> *pData)
{
    pData->clear ();
    for (int i=0; i<PreparedData.GetData()->count(); i++)
    {
//----        if (PreparedDataUsed.at(i)) pData->append (PreparedData.GetData()->at (i));
        pData->append (PreparedData.GetData()->at (i));
    }
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentPrs3 :: ShowPanel_ExperimentData ()
{
    ui->grpExperimentDataPanel->setVisible (true );
    ui->btnExperimentDataPanel->setText ("Скрыть данные эксперимента");
}
/*------------------------------------------------------------------*/
void DialogExperimentPrs3 :: HidePanel_ExperimentData ()
{
    ui->grpExperimentDataPanel->setVisible (false);
    ui->btnExperimentDataPanel->setText ("Показать данные эксперимента");
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentPrs3 :: SlotPaintRefresh ()
{
    ui->wgtPlot->xAxis->setLabel ("Отн. вертикальная деформация ε1");
    ui->wgtPlot->yAxis->setLabel ("Девиатор напряжений Ϭ1-Ϭ3, кПа" );
    ui->wgtPlot->replot ();

    ui->wgtPlot->graph (graphidxMAIN)->clearData ();
    ui->wgtPlot->graph (graphidxMAIN)->setData (Xoriginal, Yoriginal);
    ui->wgtPlot->graph (graphidxMAIN)->setPen (QPen(Qt::lightGray));
    // !!!ATT!!! вариант отрисовки точками
    ui->wgtPlot->graph (graphidxMAIN)->setLineStyle (QCPGraph::lsNone);
    ui->wgtPlot->graph (graphidxMAIN)->setScatterStyle (QCPScatterStyle(QCPScatterStyle::ssCircle, QPen(Qt::lightGray, 0.5), QBrush(Qt::lightGray), 0.5));
//  ui->wgtPlot->graph (graphidxMAIN)->setPen (QPen(QColor(120, 120, 120), 2));
    // !!!ATT!!! вариант отрисовки curve
    pCurveMain->clearData ();
    pCurveMain->setData (Xoriginal, Yoriginal);
    pCurveMain->setPen (QPen(Qt::lightGray));

    Xprepared.clear ();    Xprepared.squeeze ();
    Yprepared.clear ();    Yprepared.squeeze ();
    for (int i=0; i<PreparedData.GetData()->size(); i++)
    {
        Xprepared.append (PreparedData.GetData()->at(i).Epsylon1    );
        Yprepared.append (PreparedData.GetData()->at(i).Deviator_kPa);
    }

    CalcPlotLimits ();
    ui->wgtPlot->xAxis->setRange (Xmin, Xmax);
    ui->wgtPlot->yAxis->setRange (Ymin, Ymax);

    ui->wgtPlot->graph (graphidxPREPARED)->clearData ();
    ui->wgtPlot->graph (graphidxPREPARED)->setData (Xprepared, Yprepared);
    ui->wgtPlot->graph (graphidxPREPARED)->setPen (QPen(Qt::red));
    // !!!ATT!!! вариант отрисовки точками
    ui->wgtPlot->graph (graphidxPREPARED)->setLineStyle (QCPGraph::lsNone);
    ui->wgtPlot->graph (graphidxPREPARED)->setScatterStyle (QCPScatterStyle(QCPScatterStyle::ssCircle, QPen(Qt::red, 0.5), QBrush(Qt::white), 0.5));
//  ui->wgtPlot->graph (graphidxPREPARED)->setPen (QPen(QColor(120, 120, 120), 2));
    // !!!ATT!!! вариант отрисовки curve
    pCurvePrep->clearData ();
    pCurvePrep->setData (Xprepared, Yprepared);
    pCurvePrep->setPen (QPen(Qt::red));

    ui->wgtPlot->replot ();

    TableWidgetFill ();
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentPrs3 :: CalcPlotLimits ()
{
    // Расчёт границ графика для эксперимента трёхосного сжатия

    Xmin = 0.0;
    Xmax = 0.0;
    Ymin = 0.0;
    Ymax = 0.0;

    for (int i=0; i<Xoriginal.size(); i++)
    {
        double curr_x = Xoriginal.at(i);
        if (std::isnan (curr_x)) continue;
        if (std::isinf (curr_x)) continue;
        if (curr_x < Xmin) Xmin = curr_x;
        if (curr_x > Xmax) Xmax = curr_x;
    }
    for (int i=0; i<Yoriginal.size(); i++)
    {
        double curr_y = Yoriginal.at(i);
        if (std::isnan (curr_y)) continue;
        if (std::isinf (curr_y)) continue;
        if (curr_y < Ymin) Ymin = curr_y;
        if (curr_y > Ymax) Ymax = curr_y;
    }

    for (int i=0; i<Xprepared.size(); i++)
    {
        double curr_x = Xprepared.at(i);
        if (std::isnan (curr_x)) continue;
        if (std::isinf (curr_x)) continue;
        if (curr_x < Xmin) Xmin = curr_x;
        if (curr_x > Xmax) Xmax = curr_x;
    }
    for (int i=0; i<Yprepared.size(); i++)
    {
        double curr_y = Yprepared.at(i);
        if (std::isnan (curr_y)) continue;
        if (std::isinf (curr_y)) continue;
        if (curr_y < Ymin) Ymin = curr_y;
        if (curr_y > Ymax) Ymax = curr_y;
    }

    Xmax = Xmax * 1.1;
    Ymax = Ymax * 1.1;

    return;
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentPrs3 :: TableWidgetFill ()
{
    int row_idx = 0;
    int col_idx = 0;

    QTableWidget *pTable = ui->tableWidget;


// нормальный вариант - трёхосное сжатие
/*
if (ui->tabExperimentType->currentIndex() != 1)
*/
{



    /* -- создание столбцов в таблице -- */

    pTable->setColumnCount (DataPoint_TriaxialCompression::columnsCOUNT);

    /* -- формирование заголовков таблицы -- */

    {
        QString val;
        QTableWidgetItem *p_items [DataPoint_TriaxialCompression::columnsCOUNT];

//      // заполнение заголовка столбца "Время измерения в секундах"
        // заполнение столбца "Время измерения в минутах"
        col_idx = DataPoint_TriaxialCompression::colidxTIME;
//      p_items[col_idx] = new QTableWidgetItem (QString("Время"));
        p_items[col_idx] = new QTableWidgetItem (QString("Время (мин)"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);
/*
        // заполнение заголовка столбца "Action"
        col_idx = DataPoint_TriaxialCompression::colidxACTION;
        p_items[col_idx] = new QTableWidgetItem (QString("Действие"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "признак Action_Changed"
        col_idx = DataPoint_TriaxialCompression::colidxACTION_CHANGED;
        p_items[col_idx] = new QTableWidgetItem (QString("Смена действ."));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);
*/
        // заполнение заголовка столбца "Высота образца в мм"
        col_idx = DataPoint_TriaxialCompression::colidxSAMPLE_HEIGHT;
        p_items[col_idx] = new QTableWidgetItem (QString("h обр. мм"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "Диаметр образца в мм"
        col_idx = DataPoint_TriaxialCompression::colidxSAMPLE_DIAMETER;
        p_items[col_idx] = new QTableWidgetItem (QString("D обр. мм"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "Девиатор напряжения в кПа"
        col_idx = DataPoint_TriaxialCompression::colidxDEVIATOR;
        p_items[col_idx] = new QTableWidgetItem (QString("Ϭ1-Ϭ3 кПа"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "Вертикальная деформация в мм"
        col_idx = DataPoint_TriaxialCompression::colidxVERTICAL_DEFORMATION;
        p_items[col_idx] = new QTableWidgetItem (QString("Δh мм"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "CellPress в кПа"
        col_idx = DataPoint_TriaxialCompression::colidxCELL_PRESS;
        p_items[col_idx] = new QTableWidgetItem (QString("Ϭ3 кПа"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "CellVolume в мм3"
        col_idx = DataPoint_TriaxialCompression::colidxCELL_VOLUME;
        p_items[col_idx] = new QTableWidgetItem (QString("Vкамер мм3"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "Поровое давление в кПа"
        col_idx = DataPoint_TriaxialCompression::colidxPORE_PRESS;
        p_items[col_idx] = new QTableWidgetItem (QString("Pпор кПа"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "PoreVolume в мм3"
        col_idx = DataPoint_TriaxialCompression::colidxPORE_VOLUME;
        p_items[col_idx] = new QTableWidgetItem (QString("Vпор мм3"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "Вертикальное напряжение в кПа"
        col_idx = DataPoint_TriaxialCompression::colidxVERTICAL_PRESS;
        p_items[col_idx] = new QTableWidgetItem (QString("Ϭ1 кПа"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "Относительная вертикальная деформация"
        col_idx = DataPoint_TriaxialCompression::colidxEPSYLON1;
        p_items[col_idx] = new QTableWidgetItem (QString("ε1"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "Относительная объёмная деформация"
        col_idx = DataPoint_TriaxialCompression::colidxEPSYLONV;
        p_items[col_idx] = new QTableWidgetItem (QString("εV"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "Trajectory"
        col_idx = DataPoint_TriaxialCompression::colidxTRAJECTORY;
        p_items[col_idx] = new QTableWidgetItem (QString("Этап"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "Action"
        col_idx = DataPoint_TriaxialCompression::colidxACTION;
        p_items[col_idx] = new QTableWidgetItem (QString("Действие"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "Action_Changed"
        col_idx = DataPoint_TriaxialCompression::colidxACTION_CHANGED;
        p_items[col_idx] = new QTableWidgetItem (QString("Смена действ."));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);
    }


    /* -- заполнение tableWidget-а подготовленными данными -- */

    pTable->setRowCount (0);


    for (int i=0; i<PreparedData.GetData()->size (); i++)
    {
        QString val;
        QTableWidgetItem *p_items [DataPoint_TriaxialCompression::columnsCOUNT];

        // добавляем строчку
        pTable->insertRow (row_idx);

        DataPoint_TriaxialCompression data_point = PreparedData.GetData()->at (row_idx);

//      // заполнение столбца "Время измерения в секундах"
//      val = QString::number (data_point.TimeSec);
        // заполнение столбца "Время измерения в минутах"
        val = QString::number (data_point.TimeSec / 60.0);
        col_idx = DataPoint_TriaxialCompression::colidxTIME;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);
/*
        // заполнение столбца "Action"
        val = data_point.ActionString ();
        col_idx = DataPoint_TriaxialCompression::colidxACTION;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);

        // заполнение столбца "признак Action_Changed"
        val = data_point.Action_ChangedString ();
        col_idx = DataPoint_TriaxialCompression::colidxACTION_CHANGED;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);
*/
        // заполнение столбца "Высота образца в мм"
        val = QString::number (data_point.SampleHeight_mm);
        col_idx = DataPoint_TriaxialCompression::colidxSAMPLE_HEIGHT;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);

        // заполнение столбца "Диаметр образца в мм"
        val = QString::number (data_point.SampleDiameter_mm);
        col_idx = DataPoint_TriaxialCompression::colidxSAMPLE_DIAMETER;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);

        // заполнение столбца "Девиатор напряжения в кПа"
        val = QString::number (data_point.Deviator_kPa);
        col_idx = DataPoint_TriaxialCompression::colidxDEVIATOR;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);

        // заполнение столбца "Вертикальная деформация в мм"
        val = QString::number (data_point.VerticalDeformation_mm);
        col_idx = DataPoint_TriaxialCompression::colidxVERTICAL_DEFORMATION;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);

        // заполнение столбца "CellPress в кПа"
        val = QString::number (data_point.CellPress_kPa);
        col_idx = DataPoint_TriaxialCompression::colidxCELL_PRESS;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);

        // заполнение столбца "CellVolume в мм3"
        val = QString::number (data_point.CellVolume_mm3);
        col_idx = DataPoint_TriaxialCompression::colidxCELL_VOLUME;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);

        // заполнение столбца "Поровое давление в кПа"
        val = QString::number (data_point.PorePress_kPa);
        col_idx = DataPoint_TriaxialCompression::colidxPORE_PRESS;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);

        // заполнение столбца "PoreVolume в мм3"
        val = QString::number (data_point.PoreVolume_mm3);
        col_idx = DataPoint_TriaxialCompression::colidxPORE_VOLUME;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);

        // заполнение столбца "Вертикальное напряжение в кПа"
        val = QString::number (data_point.VerticalPress_kPa);
        col_idx = DataPoint_TriaxialCompression::colidxVERTICAL_PRESS;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);

        // заполнение столбца "Относительная вертикальная деформация"
        val = QString::number (data_point.Epsylon1);
        col_idx = DataPoint_TriaxialCompression::colidxEPSYLON1;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);

        // заполнение столбца "Относительная объёмная деформация"
        val = QString::number (data_point.EpsylonV);
        col_idx = DataPoint_TriaxialCompression::colidxEPSYLONV;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);

        // заполнение столбца "Trajectory"
        val = data_point.TrajectoryString ();
        col_idx = DataPoint_TriaxialCompression::colidxTRAJECTORY;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);

        // заполнение столбца "Action"
        val = data_point.ActionString ();
        col_idx = DataPoint_TriaxialCompression::colidxACTION;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);

        // заполнение столбца "Action_Changed"
        val = data_point.Action_ChangedString ();
        col_idx = DataPoint_TriaxialCompression::colidxACTION_CHANGED;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);

        row_idx ++ ;
    }


}
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentPrs3 :: SlotShowSelectedPoints ()
{
    QVector <double> x_first_h;
    QVector <double> y_first_h;
    QVector <double> x_first_v;
    QVector <double> y_first_v;
    QVector <double> x_last_h ;
    QVector <double> y_last_h ;
    QVector <double> x_last_v ;
    QVector <double> y_last_v ;
/*
    if (ui->wgtPlot->graphCount() > graphidxFIRST_H) ui->wgtPlot->graph (graphidxFIRST_H)->clearData ();
    else                                             ui->wgtPlot->addGraph ();
    if (ui->wgtPlot->graphCount() > graphidxFIRST_V) ui->wgtPlot->graph (graphidxFIRST_V)->clearData ();
    else                                             ui->wgtPlot->addGraph ();
    if (ui->wgtPlot->graphCount() > graphidxLAST_H ) ui->wgtPlot->graph (graphidxLAST_H )->clearData ();
    else                                             ui->wgtPlot->addGraph ();
    if (ui->wgtPlot->graphCount() > graphidxLAST_V ) ui->wgtPlot->graph (graphidxLAST_V )->clearData ();
    else                                             ui->wgtPlot->addGraph ();
*/
    // предварительная очистка отображения выделенных точек
    if (ui->wgtPlot->graphCount() > graphidxFIRST_H) ui->wgtPlot->graph (graphidxFIRST_H)->clearData ();
    if (ui->wgtPlot->graphCount() > graphidxFIRST_V) ui->wgtPlot->graph (graphidxFIRST_V)->clearData ();
    if (ui->wgtPlot->graphCount() > graphidxLAST_H ) ui->wgtPlot->graph (graphidxLAST_H )->clearData ();
    if (ui->wgtPlot->graphCount() > graphidxLAST_V ) ui->wgtPlot->graph (graphidxLAST_V )->clearData ();

    // если график пуст, то выделять на нём нечего
    if ((Xprepared.count() <= 0) || (Yprepared.count() <= 0)) return;

    // отрисовка линий, отмечающих выделенные точки графика подготовленных данных
    if (!ui->tableWidget->selectedItems().isEmpty ())
    {
        // -- первая выбранная точка (начало выбранного участка) --

        int sel_row_first = ui->tableWidget->selectedItems().first()->row ();

        if ((sel_row_first < Xprepared.count()) && (sel_row_first < Yprepared.count()))
        {
            x_first_h.clear ();
            y_first_h.clear ();
            x_first_v.clear ();
            y_first_v.clear ();

            // горизонтальная линия от оси Y до выбранной точки
            x_first_h.append (0.0);
            y_first_h.append (Yprepared[sel_row_first]);
            x_first_h.append (Xprepared[sel_row_first]);
            y_first_h.append (Yprepared[sel_row_first]);
            // вертикальная линия от оси X до выбранной точки
            x_first_v.append (Xprepared[sel_row_first]);
            y_first_v.append (Yprepared[sel_row_first]);
            x_first_v.append (Xprepared[sel_row_first]);
            y_first_v.append (0.0);

            ui->wgtPlot->graph (graphidxFIRST_H)->setData (x_first_h, y_first_h);
            ui->wgtPlot->graph (graphidxFIRST_H)->setPen (QPen(Qt::cyan));
            ui->wgtPlot->graph (graphidxFIRST_V)->setData (x_first_v, y_first_v);
            ui->wgtPlot->graph (graphidxFIRST_V)->setPen (QPen(Qt::cyan));
        }

        // -- вторая выбранная точка (окончание выбранного участка) --

        int sel_row_last  = ui->tableWidget->selectedItems().last ()->row ();

        if ((sel_row_last < Xprepared.count()) && (sel_row_last < Yprepared.count()) &&
            (sel_row_last != sel_row_first)                                           ) // если первая и последняя выбранные точки совпадают, то рисуется только первая
        {
            x_last_h.clear ();
            y_last_h.clear ();
            x_last_v.clear ();
            y_last_v.clear ();

            // горизонтальная линия от оси Y до выбранной точки
            x_last_h.append (0.0);
            y_last_h.append (Yprepared[sel_row_last]);
            x_last_h.append (Xprepared[sel_row_last]);
            y_last_h.append (Yprepared[sel_row_last]);
            // вертикальная линия от оси X до выбранной точки
            x_last_v.append (Xprepared[sel_row_last]);
            y_last_v.append (Yprepared[sel_row_last]);
            x_last_v.append (Xprepared[sel_row_last]);
            y_last_v.append (0.0);

            ui->wgtPlot->graph (graphidxLAST_H )->setData (x_last_h, y_last_h);
            ui->wgtPlot->graph (graphidxLAST_H )->setPen (QPen(Qt::green));
            ui->wgtPlot->graph (graphidxLAST_V )->setData (x_last_v, y_last_v);
            ui->wgtPlot->graph (graphidxLAST_V )->setPen (QPen(Qt::green));
        }

        ui->wgtPlot->replot ();
// то же для одноплоскостного среза
//      ui->wgtPlotShear->replot ();

        ui->tableWidget->setFocus ();
    }
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentPrs3 :: SlotMouseClick (QMouseEvent *ev)
{

// нормальный вариант - трёхосное сжатие
{


    double coord_xm, coord_ym;
    coord_xm = ui->wgtPlot->xAxis->pixelToCoord (ev->pos().x());
    coord_ym = ui->wgtPlot->yAxis->pixelToCoord (ev->pos().y());
//  qDebug() << "MOUSE: " << "X=" << coord_xm << "    " << "Y=" << coord_ym;
    double coord_xg, coord_yg;

//  pGraphTracer->setGraph (ui->wgtPlot->graph (graphidxMAIN));
    pGraphTracer->setGraph (ui->wgtPlot->graph (graphidxPREPARED));
    pGraphTracer->setStyle (QCPItemTracer :: tsNone);
    pGraphTracer->setGraphKey (coord_xm);
    pGraphTracer->updatePosition ();
    coord_xg = pGraphTracer->position->key ();
    coord_yg = pGraphTracer->position->value();
    ui->wgtPlot->replot ();

//  qDebug() << "GRAPH: " << "X=" << coord_xg << "    " << "Y=" << coord_yg;

    // поиск точки в массиве данных, которую выбрал пользователь
    int sel_idx = 0;
    while (sel_idx >= 0)
    {
        sel_idx = Xprepared.indexOf (coord_xg, sel_idx);
        if ((sel_idx < 0) || (sel_idx >= Yprepared.count())) return;
        if (Yprepared.at(sel_idx) == coord_yg) break;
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
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentPrs3 :: keyPressEvent   (QKeyEvent *event)
{
    if (event->modifiers() & Qt::ShiftModifier) ShiftPressed = true;

    QDialog :: keyPressEvent (event);
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentPrs3 :: keyReleaseEvent (QKeyEvent *event)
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
void DialogExperimentPrs3 :: SlotPrepDeletePointsLeft  ()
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
void DialogExperimentPrs3 :: SlotPrepDeletePointsRight ()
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
void DialogExperimentPrs3 :: SlotPrepDeletePointsInterval ()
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
void DialogExperimentPrs3 :: SlotPrepMoveBeginToZero   ()
{
    PreparedData.Prepare_MoveBeginToZero ();

    // переотрисовка графиков
    SlotPaintRefresh ();
}
/*------------------------------------------------------------------*/
/* сглаживание выбросов на выбранном участке графика                */
/*------------------------------------------------------------------*/
void DialogExperimentPrs3 :: SlotPrepSmooth            ()
{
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
/* масштабирование графика в соответствии с выбранными параметрами  */
/*------------------------------------------------------------------*/
void DialogExperimentPrs3 :: SlotPrepScale             ()
{
    int param_idx; // индекс, указывающий, какой параметр будет масштабироваться
    double old_min_val;
    int    old_min_idx;
    double old_max_val;
    int    old_max_idx;
    DialogExperiment_ScaleParams::TDataSet params;

    // ----- выбор параметров масштабирования ----- //

    // заполнение текущих границ Epsylon1
    param_idx = DataPoint_TriaxialCompression::colidxEPSYLON1;
    PreparedData.GetParamMinValue (param_idx, old_min_val, old_min_idx);
    PreparedData.GetParamMaxValue (param_idx, old_max_val, old_max_idx);
    params.YMin.ValueCur = old_min_val;
    params.YMax.ValueCur = old_max_val;
    // заполнение текущих границ Deviator
    param_idx = DataPoint_TriaxialCompression::colidxDEVIATOR;
    PreparedData.GetParamMinValue (param_idx, old_min_val, old_min_idx);
    PreparedData.GetParamMaxValue (param_idx, old_max_val, old_max_idx);
    params.XMin.ValueCur = old_min_val;
    params.XMax.ValueCur = old_max_val;

    // вызов диалога выбора новых значений границ
    DialogExperiment_ScaleParams *p_dlg = new DialogExperiment_ScaleParams (this);
    p_dlg->SetData (params);
    p_dlg->SetAxisTitle ("Границы девиатора напряжений (кПа)", "Границы отн. деформации (д.e.)");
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
    param_idx = DataPoint_TriaxialCompression::colidxEPSYLON1;
    if (params.YMin.SetNewFlag) PreparedData.Prepare_ScaleLowLimit  (param_idx, params.YMin.ValueNew);
    if (params.YMax.SetNewFlag) PreparedData.Prepare_ScaleHighLimit (param_idx, params.YMax.ValueNew);

    // масштабирование границ Deviator
    param_idx = DataPoint_TriaxialCompression::colidxDEVIATOR;
    if (params.XMin.SetNewFlag) PreparedData.Prepare_ScaleLowLimit  (param_idx, params.XMin.ValueNew);
    if (params.XMax.SetNewFlag) PreparedData.Prepare_ScaleHighLimit (param_idx, params.XMax.ValueNew);

    // ----- переотрисовка графиков ----- //

    SlotPaintRefresh ();
}
#include <stdio.h>

/*------------------------------------------------------------------*/
/* Расчёт отсутствующих параметров, там, где это возможно           */
/*------------------------------------------------------------------*/
void DialogExperimentPrs3 :: SlotPrepAutoCalc ()
{
    PreparedData.Prepare_AutoCalc ();

    // переотрисовка графиков
    SlotPaintRefresh ();
}
/*------------------------------------------------------------------*/
/* Отмена всех несохранённых изменений                              */
/*------------------------------------------------------------------*/
void DialogExperimentPrs3 :: SlotPrepUndoAll           ()
{
    // очистка рабочих данных
//  PreparedData.clear ();
    PreparedData.ClearData ();
//----    PreparedDataUsed.clear ();
    // копирование из исходных данных в рабочие
    for (int i=0; i<OriginalData.GetData()->count(); i++)
    {
/*
        TPrepareDataPoint dp;
//      dp.Data = OriginalData[i];
        dp.Data = OriginalData.GetData()->at(i);
        dp.Used = true;
        PreparedData.append (dp);
*/
        PreparedData.GetData()->append (OriginalData.GetData()->at(i));
//----        PreparedDataUsed.append (true );
    }

    // переотрисовка графиков
    SlotPaintRefresh ();
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/

/*==================================================================*/
/*          Отработка кнопок Ok, Cancel, Close, Apply etc.          */
/*==================================================================*/

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentPrs3 :: on_btnOk_clicked ()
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
void DialogExperimentPrs3 :: on_btnCancel_clicked ()
{
    // На всякий случай очистка данных эксперимента
    if (pExperimentData != 0) pExperimentData->ClearData ();
    delete pExperimentData;
    pExperimentData = 0;

    reject ();
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentPrs3 :: on_btnClose_clicked ()
{
    // На всякий случай очистка данных эксперимента
    if (pExperimentData != 0) pExperimentData->ClearData ();
    delete pExperimentData;
    pExperimentData = 0;

    accept ();
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentPrs3 :: on_btnExperimentDataPanel_clicked ()
{
    if (ui->grpExperimentDataPanel->isVisible()) HidePanel_ExperimentData ();
    else                                         ShowPanel_ExperimentData ();
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/


void DialogExperimentPrs3 :: on_spnSigma3_editingFinished ()
{
    static bool reenter_flag = false;

    // когда пользователь вручную изменил значение sigma3, производится следующее:
    // - если установлен режим просмотра, то никакие изменения не допускаются
    // - если источник данных эксперимента ещё не был указан, то ничего не проис-
    //   ходит - значение применится при выборе источника данных (если источник
    //   сам не содержит sigma3, как, например, Liga) или будет перезатёрто если
    //   внутри источника уже есть своё значение (как, например, GeoTek)
    // - если источник уже указан, то пользователю предлагается выбор:
    //   a) применить изменения sigma3 и пересчитать в данных эксперимента все значения sigma1
    //   b) применить изменения sigma3 и пересчитать в данных эксперимента все значения девиатора
    //   c) отменить изменение sigma3
    double sigma3 = ui->spnSigma3->value ();
    if (sigma3 == PrevSigma3) return;

    // защита от повторного вызова данного метода
    if (reenter_flag) return;
    reenter_flag = true ;

    if (Mode == modeView)
    {
        ui->spnSigma3->setValue (PrevSigma3);
    }
    else if ((Mode == modeImport) || (Mode == modeEdit))
    {
        // в режиме импорта если данные уже считаны, то запрашиваем
        // пользователя о том, как их пересчитывать
        if (pExperimentData->GetData()->count() > 0)
        {
            DialogMetaDataPrs3_Sigma3Question *p_dlg = new DialogMetaDataPrs3_Sigma3Question (this);
            p_dlg->exec ();
            if (p_dlg->GetChoice() == DialogMetaDataPrs3_Sigma3Question::choiceCANCEL)
            {
                ui->spnSigma3->setValue (PrevSigma3);
            }
            else if (p_dlg->GetChoice() == DialogMetaDataPrs3_Sigma3Question::choiceRECALC_DEVIATOR)
            {
//              pMainObject->ShowMsg ("Выбран пересчёт девиатора");
                pExperimentData->SetCTCSigma3AndRecalcDeviator (sigma3);
                OriginalData.SetCTCSigma3AndRecalcDeviator (sigma3);
                PreparedData.SetCTCSigma3AndRecalcDeviator (sigma3);
                PrevSigma3 = sigma3;
                // переотрисовка графиков
                SlotPaintRefresh ();
            }
            else if (p_dlg->GetChoice() == DialogMetaDataPrs3_Sigma3Question::choiceRECALC_SIGMA1)
            {
//              pMainObject->ShowMsg ("Выбран пересчёт sigma1");
                pExperimentData->SetCTCSigma3AndRecalcSigma1 (sigma3);
                OriginalData.SetCTCSigma3AndRecalcSigma1 (sigma3);
                PreparedData.SetCTCSigma3AndRecalcSigma1 (sigma3);
                PrevSigma3 = sigma3;
                // переотрисовка графиков
                SlotPaintRefresh ();
                PrevSigma3 = sigma3;
            }
        }
        // если (в режиме импорта) данные ещё не считаны, то ничего не делаем,
        // просто запоминаем новое введённое значение sigma3. Применится оно
        // при считывании
        else
        {
            PrevSigma3 = sigma3;
        }
    }
    else
    {
        ui->spnSigma3->setValue (PrevSigma3);
    }

    reenter_flag = false;

    return;
}


/*==================================================================*/
/* Метод SlotPrepareCombo, а также все спомогательные данные и      */
/* функции, используемые для автоматического удаления всевозможных  */
/* выбросов и сдвига графика к началу координат                     */
/*==================================================================*/

#define PREP_COMBO_LIN_APPROX_K_R_MIN 0.2
#define PREP_COMBO_LIN_APPROX_K_R_MAX 0.8

#define PREP_COMBO_MINIMAL_POINTS_COUNT             100
#define PREP_COMBO_MINIMAL_POINTS_FOR_LOCAL_APPROX   50
#define PREP_COMBO_FIRST_INTERVALS_COUNT             50
#define PREP_COMBO_MINIMAL_INTERVALS_COUNT         (PREP_COMBO_MINIMAL_POINTS_COUNT / PREP_COMBO_MINIMAL_POINTS_FOR_LOCAL_APPROX)

//#define PREP_POLYNOM_POWER 3
/*
#define PREP_COMBO_INTERVAL_TUNE_N1_QUANT  0.85
#define PREP_COMBO_INTERVAL_TUNE_N2_LIMIT  0.20
#define PREP_COMBO_INTERVAL_TUNE_N3_WYBROS 0.25
*/
#define PREP_COMBO_INTERVAL_TUNE_K1_LIMIT  1.2
#define PREP_COMBO_INTERVAL_TUNE_K2_QUANT  0.85

#define PREP_COMBO_SIGNED_INTERVALS_DIAPAPASON_COEF 0.02
#define PREP_COMBO_DIVIDE_INTERVAL_MIN_SIZE 20

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/* cmp_interval_XXX - функции сравнения двух интервалов по разным   */
/*                    параметрам. Они используются для сортировки   */
/*                    (упорядочивания) интервалов                   */
/*------------------------------------------------------------------*/
static int cmp_interval_dev (const void * a, const void * b)
{
//  return (*(double*)a - *(double*)b);
    one_interval_data *p_a = (one_interval_data *) a;
    one_interval_data *p_b = (one_interval_data *) b;

    if (p_a->max_dev <  p_b->max_dev ) return -1;
    if (p_a->max_dev == p_b->max_dev ) return  0;
    if (p_a->max_dev >  p_b->max_dev ) return  1;

    return 0;
}

static int cmp_interval_order (const void * a, const void * b)
{
//  return (*(double*)a - *(double*)b);
    one_interval_data *p_a = (one_interval_data *) a;
    one_interval_data *p_b = (one_interval_data *) b;

    if (p_a->begin <  p_b->begin ) return -1;
    if (p_a->begin == p_b->begin ) return  0;
    if (p_a->begin >  p_b->begin ) return  1;

    return 0;
}

typedef struct {double x; double y;} TXYPoint;
static QVector <TXYPoint> PointsForCalcDeviationsAboutLine;
//static bool CalcParamsByThetaForPoints (double Theta, QVector <TXYPoint> Points, double &RoMid, double &SumSqrDev);

static QVector <TXYPoint> ScaledPointsForCalcDeviationsAboutLine;

/*------------------------------------------------------------------*/
/* автоматическое удаление всевозможных выбросов, после чего        */
/* сдвиг графика для совмещения его начала и начала координат       */
/*------------------------------------------------------------------*/
void DialogExperimentPrs3 :: SlotPrepCombo ()
{
    if (ui->chkDebugDataToFile->isChecked()) PreparedData.SetDebugFlag (true );
    else                                     PreparedData.SetDebugFlag (false);
    PreparedData.SetParentWidget (this);

    bool result = false;
    result = PreparedData.Prepare_Combo001 ();
    if (!result) SlotPrepUndoAll ();

    // переотрисовка графиков
    SlotPaintRefresh ();

return;

//  SlotPrepMoveBeginToZero ();

    /* ----- ЭТАП 2 ----- */

    /* ----- Определение наличия "выбросов", начального участка под-  ----- */
    /* ----- водки, не относящегося к эксперименту, а также определе- ----- */
    /* ----- ние и устранение других дефектов на основе кусочной      ----- */
    /* ----- аппроксимации графика. То есть, график делится на интер- ----- */
    /* ----- валы, эти интервалы аппроксимируются и далее сравнивают- ----- */
    /* ----- ся исходные и аппроксимированные значения, делаются      ----- */
    /* ----- выводы о наличии дефектов, дефекты по возможности устра- ----- */
    /* ----- няются.                                                  ----- */
    /* ----- Интервалы, на которые разбивается график, первоначально  ----- */
    /* ----- имеют стандартный размер, но в процессе обработки они    ----- */
    /* ----- могут быть дополнительно разделены, чтобы точно выде-    ----- */
    /* ----- лить участки графика с различными дефектами.             ----- */

    enum
    {
        etap2_step_0 = 0,
        etap2_step_1 = 1,
        etap2_step_2 = 2,
        etap2_step_3 = 3,
        etap2_step_4 = 4,
        etap2_step_5 = 5,
        etap2_step_6 = 6,

        etap2_step_stub = -1
    };
    int  etap2_step = etap2_step_0;

    bool etap2_break_error = false;

    int last_idx = PreparedData.GetData()->count() - 1;

    const int MINIMAL_INTERVALS_COUNT         = PREP_COMBO_MINIMAL_INTERVALS_COUNT        ;
    const int MINIMAL_POINTS_FOR_LOCAL_APPROX = PREP_COMBO_MINIMAL_POINTS_FOR_LOCAL_APPROX;
    const int FIRST_INTERVALS_COUNT           = PREP_COMBO_FIRST_INTERVALS_COUNT          ;
    const int MINIMAL_POINTS_COUNT = MINIMAL_INTERVALS_COUNT *
                                     MINIMAL_POINTS_FOR_LOCAL_APPROX;
    QVector <one_interval_data> approx_intervals;
    int intervals_count = 0;

    if (PreparedData.GetData()->count() < MINIMAL_POINTS_COUNT) etap2_break_error = true ;

    QVector <double> approximated_point_vector ;    // массив аппроксимированных точек графика
    QVector <double> approximated_deriv_vector ;    // массив 1-ых производных по аппроксимированному графику
    QVector <double> approximated_deriv2_vector;    // массив 2-ых производных по аппроксимированному графику

    QVector <double> approx_deviation_vector;       // массив отклонений аппроксимированных значений от исходных

    // dev_limit - граница отклонения аппроксимированного отклонения от
    //             реального. Если максимальное отклонение на интервале
    //             выше dev_limit, то интервал содержит дефекты
    double dev_limit;

    // первоначально заполняем массив аппроксимированных точек
    // исходными данными графика, а массивы производных - нулями
    // массив отклонений также предварительно заполняем нулями
    approximated_point_vector .clear ();    approximated_point_vector .squeeze ();
    approximated_deriv_vector .clear ();    approximated_deriv_vector .squeeze ();
    approximated_deriv2_vector.clear ();    approximated_deriv2_vector.squeeze ();
    approx_deviation_vector   .clear ();    approx_deviation_vector   .squeeze ();
    for (int i=0; i<=last_idx; i++)
    {
        approximated_point_vector .append (PreparedData.GetData()->at(i).Deviator_kPa);
        approximated_deriv_vector .append (0.0);
        approximated_deriv2_vector.append (0.0);
        approx_deviation_vector   .append (0.0);
    }

    TMathMethods math_methods;

    // если критических ошибок не было, переходим к первому шагу
    if (!etap2_break_error) etap2_step = etap2_step_1;


    /* Шаг 1: Первоначальное разбиение исходного графика на интервалы */
    /*        стандартного размера.                                   */
    if (etap2_step == etap2_step_1)
    {
        approx_intervals.clear ();

        int  curr_interval_begin_idx = 0;
        int  curr_interval_end_idx   = 0;
        int  last_idx  = PreparedData.GetData()->count() - 1;
        bool exit_flag = false;

        while (!exit_flag)
        {
            // конец текущего интервала - это его начало плюс стандартная длина
            curr_interval_end_idx = curr_interval_begin_idx + FIRST_INTERVALS_COUNT;
            // проверяем, не дошли ли мы ещё до конца данных
            if (curr_interval_end_idx >= last_idx)
            {
                // если конец данных достигнут, то
                curr_interval_end_idx = last_idx; // ограничиваем интервал
                exit_flag = true;                 // признак завершения цикла
            }
            else if (curr_interval_end_idx >= (last_idx - MINIMAL_POINTS_FOR_LOCAL_APPROX))
            {
                // если конец данных ещё не достигнут, но мы к нему уже
                // приблизились настолько, что достаточного места для следующего
                // интервала уже не остаётся, то
                curr_interval_end_idx = last_idx; // продляем интервал до конца
                exit_flag = true;                 // признак завершения цикла
            }
            else
            {
                // если до конца данных ещё далеко, то
                // спокойно создаём текущий интервал с имеющимися границами
            }

            // собственно создание интервала
            one_interval_data curr_interval;
            curr_interval.begin = curr_interval_begin_idx;
            curr_interval.end   = curr_interval_end_idx  ;
            approx_intervals.append (curr_interval);

            // переход к следующему интервалу
            curr_interval_begin_idx = curr_interval_end_idx + 1;

            // дополнительная защита: если число интервалов уже
            // дошло до число всех точек графика - тут явно что-то не так
            if (approx_intervals.count() >= last_idx) {exit_flag = true; etap2_break_error = true;}
        }

        // если критических ошибок не возникло, то переходим к следующему шагу
        if (!etap2_break_error) etap2_step = etap2_step_2;

    } // конец шага 1 - разбиения исходного графика на интервалы

    /* Шаг 2: Аппроксимация точек графика (c использованием интервалов) */
    /*        Расчёт отклонений аппроксимированных значений от исходных. */
    /*        Определение на каждом интервале максимальных отклонений    */
    /*        аппроксимированных значений от реальных                    */
    if (etap2_step == etap2_step_2)
    {
        // цикл по всем интервалам на графике
        intervals_count = approx_intervals.count() - 1;

        for (int j=0; j<=intervals_count; j++)
        {
            if (approx_intervals[j].deleted) continue;

            int i_begin = approx_intervals[j].begin;
            int i_end   = approx_intervals[j].end;

            if ((i_begin < 0) || (i_begin >= last_idx)) continue;
            if ((i_end   < 0) || (i_end   >= last_idx)) continue;
            if (i_begin > (i_end - MINIMAL_POINTS_FOR_LOCAL_APPROX)) continue;

            // чтобы можно было проводить аппрокимацию по значениям точек
            // интервала, записываем все эти значения в рабочий массив

            int n = i_end - i_begin + 1;
            double x_approx [n];
            double y_approx [n];
            int k = 0;

            for (int i=i_begin; i<=i_end; i++)
            {
                if (k< 0) continue;
                if (k>=n) continue;
                x_approx [k] = PreparedData.GetData()->at(i).TimeSec;
                y_approx [k] = PreparedData.GetData()->at(i).Deviator_kPa;
                k++;
            }

            // цикл по всем точкам графика внутри интервала и собственно
            // аппроксимация значений в точках по точкам интервала
            // здесь же вычисляются отклонения аппроксимированных точек
            // от исходных и находится максимальное отклонение на интервале
            double max_dev = 0.0;
            for (int i=i_begin; i<=i_end; i++)
            {
                math_methods.PolynomApproximation (n, (double *)x_approx, (double *)y_approx, POLYNOM_POWER, (double *)PolynomCoef);
                // заполняем массив аппроксимированных точек графика и массивы производных
                approximated_point_vector  [i] = Polynom           (PreparedData.GetData()->at(i).TimeSec);
                approximated_deriv_vector  [i] = PolynomDeriv      (PreparedData.GetData()->at(i).TimeSec);
                approximated_deriv2_vector [i] = PolynomDerivDeriv (PreparedData.GetData()->at(i).TimeSec);
                // запоминание найденных параметров аппроксимирующего полинома в описателе интервала
                for (int k=0; k<=POLYNOM_POWER; k++) approx_intervals[j].polynom_coef [k] = PolynomCoef [k];
                // заносим в массив значения отклонений
                approx_deviation_vector [i] = approximated_point_vector [i] - PreparedData.GetData()->at(i).Deviator_kPa;
                // обновление значения максимального отклонения на интервале
                double dev = approx_deviation_vector [i];
                if (dev < 0) dev = -dev;
                if (dev > max_dev) max_dev = dev;
            }
            // запись значения максимального отклонения в структуру данных текущего интервала
            approx_intervals[j].max_dev = max_dev;

        } // конец цикла по интервалам

        // если критических ошибок не возникло, то переходим к следующему шагу
        if (!etap2_break_error) etap2_step = etap2_step_3;


    } // конец шага 2 - аппроксимации точек графика и расчёта отклонений

    /* Шаг 3: Поиск интервалов (при текущем разбиении), на которых       */
    /*        отклонения аппроксимированных значений от исходных слишком */
    /*        значительны. Это такие интервалы, где максимальное откло-  */
    /*        нение более чем в K1 раз (например, в 1.2 раза) больше чем */
    /*        у K2 (например, у 80%) других интервалов, имеющих меньшие  */
    /*        отклонения.                                                */
    if (etap2_step == etap2_step_3)
    {
        // последовательность работы на этом шаге:
        // - отсортировываем интервалы по возрастанию максимального отклонения
        // - отбираем первые K2 интервалов (например, 80%) - они считаются
        //   нормальными
        // - Находим максимальное отклонение у отобранных нормальных интервалов.
        //   Так как интервалы отсортированы, то это будет отклонение у
        //   последнего из уже отобранных нормальных интервалов.
        // - Умножаем данное максимальное отклонение на K! (например, 1.2).
        //   Это будет граница. Те из оставшихся интервалов, у которых
        //   отклонение меньше границы - тоже будут нормальными, а те, у кого
        //   больше - дефектными. Но это - для отсортированного списка интервалов,
        //   а мы дальше будем работать с исходным, поэтому просто запоминаем
        //   границу.
        // - Проходим по всему исходному списку иньервалов и там где отклонение
        //   ниже границы ставим - "нормальный", где выше - "дефектный"

        const double k1_limit  = PREP_COMBO_INTERVAL_TUNE_K1_LIMIT;
        const double k2_quant  = PREP_COMBO_INTERVAL_TUNE_K2_QUANT;

        intervals_count = approx_intervals.count ();

        // - отсортировываем интервалы по возрастанию максимального отклонения
        one_interval_data intervals_sorted_by_dev [intervals_count];
        for (int i=0; i<intervals_count; i++)
        {
            intervals_sorted_by_dev [i] = approx_intervals[i];
        }
        qsort (intervals_sorted_by_dev, intervals_count, sizeof(one_interval_data), cmp_interval_dev);

        // - отбираем первые K2 интервалов (например, 80%) - они считаются
        //   нормальными
        int i_n1 = intervals_count * k2_quant - 1;

        // - Находим максимальное отклонение у отобранных нормальных интервалов.
        //   Так как интервалы отсортированы, то это будет отклонение у
        //   последнего из уже отобранных нормальных интервалов.
        //   quant - квантиль доли n1_quant, она же максимальное отклонение у отобранных интервалов
        double quant = (intervals_sorted_by_dev[i_n1].max_dev + intervals_sorted_by_dev[i_n1+1].max_dev) / 2.0;

        // - Умножаем данное максимальное отклонение на K! (например, 1.2).
        //   Это будет граница.
        //   dev_limit - граница нормальности отклонения
//      double dev_limit = quant * k1_limit;
        dev_limit = quant * k1_limit;

        // - Проходим по всему исходному списку иньервалов и там где отклонение
        //   ниже границы ставим - "нормальный", где выше - "дефектный"
        for (int i=0; i<intervals_count; i++)
        {
            if (approx_intervals[i].max_dev > dev_limit) approx_intervals[i].wybros = true ;
            else                                         approx_intervals[i].wybros = false;
        }

        // если критических ошибок не возникло, то переходим к следующему шагу
        if (!etap2_break_error) etap2_step = etap2_step_4;

    } // конец шага 3 - определения интервалов, имеющих дефекты


    /* Шаг 4: Разбиение интервалов, имеющих дефекты на более мелкие, что */
    /*        даст возможность более точно выявить места нахождения де-  */
    /*        фектов.                                                    */
    if (etap2_step == etap2_step_4)
    {
        // проход по всем интервалам, имеющим выбросы и разбиение на более мелкие
        for (int i=0; i<intervals_count; i++)
        {
            if (approx_intervals[i].wybros)
            {
                approx_intervals[i].deleted = true ;

                QVector <one_interval_data> sub_intervals;
                DivideInterval (approx_intervals[i].begin, approx_intervals[i].end, sub_intervals, dev_limit);
                for (int j=0; j<sub_intervals.count(); j++) approx_intervals.append (sub_intervals[j]);
            }
        }

        // упорядочивание массива интервалов после деления интервалов, имевших выбросы
        intervals_count = approx_intervals.count ();
        one_interval_data intervals_sorted_by_order [intervals_count];
        for (int i=0; i<intervals_count; i++) intervals_sorted_by_order [i] = approx_intervals [i];
        qsort (intervals_sorted_by_order, intervals_count, sizeof(one_interval_data), cmp_interval_order);
        approx_intervals.clear ();
        approx_intervals.squeeze ();
        for (int i=0; i<intervals_count; i++) if (!intervals_sorted_by_order [i].deleted) approx_intervals.append (intervals_sorted_by_order [i]);
        intervals_count = approx_intervals.count ();


        // повторная аппроксимация графика после нового разбиения по интервалам
        // цикл по всем интервалам на графике
        for (int j=0; j<=intervals_count; j++)
        {
            if (approx_intervals[j].deleted) continue;

            int i_begin = approx_intervals[j].begin;
            int i_end   = approx_intervals[j].end;

            if ((i_begin < 0) || (i_begin >= last_idx)) continue;
            if ((i_end   < 0) || (i_end   >= last_idx)) continue;
            if (i_begin > (i_end - MINIMAL_POINTS_FOR_LOCAL_APPROX)) continue;

            // чтобы можно было проводить аппрокимацию по значениям точек
            // интервала, записываем все эти значения в рабочий массив

            int n = i_end - i_begin + 1;
            double x_approx [n];
            double y_approx [n];
            int k = 0;

            for (int i=i_begin; i<=i_end; i++)
            {
                if (k< 0) continue;
                if (k>=n) continue;
                x_approx [k] = PreparedData.GetData()->at(i).TimeSec;
                y_approx [k] = PreparedData.GetData()->at(i).Deviator_kPa;
                k++;
            }

            // цикл по всем точкам графика внутри интервала и собственно
            // аппроксимация значений в точках по точкам интервала
            // здесь же вычисляются отклонения аппроксимированных точек
            // от исходных и находится максимальное отклонение на интервале
            double max_dev = 0.0;
            for (int i=i_begin; i<=i_end; i++)
            {
                math_methods.PolynomApproximation (n, (double *)x_approx, (double *)y_approx, POLYNOM_POWER, (double *)PolynomCoef);
                // заполняем массив аппроксимированных точек графика и массивы производных
                approximated_point_vector  [i] = Polynom           (PreparedData.GetData()->at(i).TimeSec);
                approximated_deriv_vector  [i] = PolynomDeriv      (PreparedData.GetData()->at(i).TimeSec);
                approximated_deriv2_vector [i] = PolynomDerivDeriv (PreparedData.GetData()->at(i).TimeSec);
                // запоминание найденных параметров аппроксимирующего полинома в описателе интервала
                for (int k=0; k<=POLYNOM_POWER; k++) approx_intervals[j].polynom_coef [k] = PolynomCoef [k];
                // заносим в массив значения отклонений
                approx_deviation_vector [i] = approximated_point_vector [i] - PreparedData.GetData()->at(i).Deviator_kPa;
                // обновление значения максимального отклонения на интервале
                double dev = approx_deviation_vector [i];
                if (dev < 0) dev = -dev;
                if (dev > max_dev) max_dev = dev;
            }
            // запись значения максимального отклонения в структуру данных текущего интервала
            approx_intervals[j].max_dev = max_dev;

        } // конец цикла по интервалам


        // отладочный вывод текущих значений в файл
//      if (0) // если нужна отладочная выгрузка, то заменить 0 на 1
        if (ui->chkDebugDataToFile->isChecked())
        {
            QString qfilename = QFileDialog :: getSaveFileName
                               (
                                   this,
                                   QString::fromUtf8 ("Выберите файл для сохранения отладочных данных (после этапа 2, шага 4)"),
                                   QDir::currentPath (),
                                   "CSV (*.csv);;TXT (*.txt);;All files (*.*)"
                               );

            char filename [1024];
            FILE *fp;

            strcpy (filename, qfilename.toLocal8Bit().constData());

            fp = fopen (filename, "wt");
            if (fp != NULL)
            {
                double intervals_label = 0.0; // переменная, просто для того, чтобы отображать на графиках границы интервалов
                double label_value = 0.0;
                for (int i=0; i<last_idx; i++) if (PreparedData.GetData()->at(i).Deviator_kPa > label_value) label_value = PreparedData.GetData()->at(i).Deviator_kPa;

                // печать 1-ой строки с заголовками столбцов
                fprintf (fp, "%s",
                             "\"No\"\t"        // No
                             "\"X\"\t"         // X
                             "\"Y\"\t"         // Y real
                             "\"Yapprox\"\t"   // Y approximated
                             "\"Intervals\"\t" // Intervals label
                             "\"Stub\"\n"      // just stub
                         );

                // печать строк данных
                for (int i=0; i<PreparedData.GetData()->count(); i++)
                {
                    intervals_label = label_value;
                    for (int j=0; j<approx_intervals.count(); j++)
                    {
                        if (i == approx_intervals.at(j).begin) {intervals_label = 0.0; break;}
                        if (i == approx_intervals.at(j).begin) {intervals_label = 0.0; break;}
                    }

                    fprintf (fp, "%d\t"        // No
                                 "%f\t"        // X
                                 "%f\t"        // Y real
                                 "%f\t"        // Y approximated
                                 "%f\t"        // Intervals label
                                 "%f\n"        // just stub
                                 ,
                                 i+1,                                       // No
                                 PreparedData.GetData()->at(i).TimeSec,     // X
                                 PreparedData.GetData()->at(i).Deviator_kPa,// Y real
                                 approximated_point_vector.at(i),           // Y approximated
                                 intervals_label,                           // Intervals label
                                 777.77                                     // just stub
                             );
                }
                fclose (fp);
            }

        } // окончание отладочного вывода текущих значений


        // если критических ошибок не возникло, то переходим к следующему шагу
        if (!etap2_break_error) etap2_step = etap2_step_5;

    } // конец шага 4 - разбиения дефектных интервалов для локализации дефектов

    /* Шаг 5: Удаление начального незначащего уачстка графика (данных,   */
    /*        относящихся к подводке штока, то есть, не являющихся, на   */
    /*        самом деле, данными эксперимента). Отсеиваются интервалы   */
    /*        от первого и далее пока не появится интервал, на котором   */
    /*        изменение по Y будет заметно больше 0.                     */
    if (etap2_step == etap2_step_5)
    {
        int first_signed_point = 0;

        // расчёт диапазона значений координат исходного графика
        double x_min = PreparedData.GetData()->at(0).TimeSec     ;
        double x_max = PreparedData.GetData()->at(0).TimeSec     ;
        double y_min = PreparedData.GetData()->at(0).Deviator_kPa;
        double y_max = PreparedData.GetData()->at(0).Deviator_kPa;
        double diapazon_x = 0.0;
        double diapazon_y = 0.0;
        for (int i=0; i<PreparedData.GetData()->count(); i++)
        {
            double x = PreparedData.GetData()->at(i).TimeSec     ;
            double y = PreparedData.GetData()->at(i).Deviator_kPa;
            if (x < x_min) x_min = x;
            if (x > x_max) x_max = x;
            if (y < y_min) y_min = y;
            if (y > y_max) y_max = y;
        }
        diapazon_x = x_max - x_min;
        diapazon_y = y_max - y_min;
        if (diapazon_x < 1.0e-5) etap2_break_error = true;
        if (diapazon_y < 1.0e-5) etap2_break_error = true;

        if (!etap2_break_error)
        {
            double xy_coef;
            xy_coef = diapazon_y / diapazon_x;

            // проход по интервалам, начиная с первого, и поиск первого,
            // диапазон ординат на котором превысит 0.05 диапазона ординат
            // всего графика. Такой интервал и будет 1-ым значащим интервалом
            for (int i=0; i<intervals_count; i++)
            {
                if (approx_intervals.at(i).deleted) continue;

                double x_begin_point_of_interval = PreparedData.GetData()->at(approx_intervals[i].begin).TimeSec     ;
                double x_end_point_of_interval   = PreparedData.GetData()->at(approx_intervals[i].end  ).Deviator_kPa;
                double y_begin_point_of_interval = approximated_point_vector.at(approx_intervals[i].begin);
                double y_end_point_of_interval   = approximated_point_vector.at(approx_intervals[i].end  );
                double delta_x = x_end_point_of_interval - x_begin_point_of_interval;
                double delta_y = y_end_point_of_interval - y_begin_point_of_interval;
//              double delta_y = y_end_point_of_interval - y_min;                        // вместо dy интервала анализируем абсолютную высоту на его конце
//              if (delta_y > diapazon_y * PREP_COMBO_SIGNED_INTERVALS_DIAPAPASON_COEF)
                Q_UNUSED (delta_x);
//              Q_UNUSED (delta_y);
                Q_UNUSED (xy_coef);
                double minimal_delta_y = diapazon_y * PREP_COMBO_SIGNED_INTERVALS_DIAPAPASON_COEF;
                if (minimal_delta_y < dev_limit) minimal_delta_y = dev_limit;
                if (delta_y > minimal_delta_y)
                {
//                  if ((delta_y / delta_x) < (xy_coef * 0.1))
                    {
                        first_signed_point = approx_intervals[i].begin;
                        break;
                    }
                }
            }

            // удаление интервалов, которые оказались незначащами
/*          if (first_signed_point > 0) IntervalPrepare_Delete (0, first_signed_point); */
            if (first_signed_point > 0) PreparedData.Prepare_DeletePointsFromTo (0, first_signed_point);
        }



        // отладочный вывод текущих значений в файл
//      if (0) // если нужна отладочная выгрузка, то заменить 0 на 1
        if (ui->chkDebugDataToFile->isChecked())
        {
            QString qfilename = QFileDialog :: getSaveFileName
                               (
                                   this,
                                   QString::fromUtf8 ("Выберите файл для сохранения отладочных данных (после этапа 2, шага 5)"),
                                   QDir::currentPath (),
                                   "CSV (*.csv);;TXT (*.txt);;All files (*.*)"
                               );

            char filename [1024];
            FILE *fp;

            strcpy (filename, qfilename.toLocal8Bit().constData());

            fp = fopen (filename, "wt");
            if (fp != NULL)
            {
                // печать 1-ой строки с заголовками столбцов
                fprintf (fp, "%s",
                             "\"No\"\t"        // No
                             "\"X\"\t"         // X
                             "\"Y\"\t"         // Y real
                             "\"Stub\"\n"      // just stub
                         );

                // печать строк данных
                for (int i=0; i<PreparedData.GetData()->count(); i++)
                {
                    fprintf (fp, "%d\t"        // No
                                 "%f\t"        // X
                                 "%f\t"        // Y real
                                 "%f\n"        // just stub
                                 ,
                                 i+1,                                       // No
                                 PreparedData.GetData()->at(i).TimeSec,     // X
                                 PreparedData.GetData()->at(i).Deviator_kPa,// Y real
                                 777.77                                     // just stub
                             );
                }
                fclose (fp);
            }

        } // окончание отладочного вывода текущих значений




        // если критических ошибок не возникло, то переходим к следующему шагу
        if (!etap2_break_error) etap2_step = etap2_step_6;

    } // конец шага 5 - разбиения дефектных интервалов для локализации дефектов


    /* ----- ЭТАП 3 ----- */

    /* ----- Смещение графика так, чтобы он начинался в точке [0:0] ----- */
    SlotPrepMoveBeginToZero ();

    // переотрисовка графиков
    SlotPaintRefresh ();
}

void DialogExperimentPrs3 :: DivideInterval (int IntervalBegin, int IntervalEnd, QVector <one_interval_data> &SubIntervals, double BoundaryValue)
{
//  const int MINIMAL_SIZE_OF_SUBINTERVAL = 20;
    const int MINIMAL_SIZE_OF_SUBINTERVAL = PREP_COMBO_DIVIDE_INTERVAL_MIN_SIZE;

    if (IntervalBegin <  0                              ) return;
    if (IntervalEnd   <  0                              ) return;
    if (IntervalBegin >= PreparedData.GetData()->count()) return;
    if (IntervalEnd   >= PreparedData.GetData()->count()) return;

    // ===== деление исходного интервала на 2 подинтервала ===== //

    int n = IntervalEnd - IntervalBegin + 1;
    int begin;
    int end  ;
    one_interval_data si;
    int n2;

    // ----- первая половина интервала ----- //
    begin = IntervalBegin;
    end   = begin + n / 2;

    n2 = end - begin + 1;

    si.begin = begin;
    si.end   = end  ;
    si.wybros = false;

//  if (n2 < MINIMAL_SIZE_OF_SUBINTERVAL)
    if (false)
    {
//      one_interval_data si;
//      si.begin = begin;
//      si.end   = end  ;
        si.wybros = true;
        SubIntervals.append (si);
    }
    else
    {
        double x_r [n2];
        double y_r [n2];

        // проверка подинтервала на наличие выброса
        // для этого:
        // сначала аппрокимируем интервал полиномом
        for (int j=0; j<n2; j++)
        {
            if ((begin+j) >= PreparedData.GetData()->count()) {n2 = j; end = begin+j-1; break;}
            x_r [j] = PreparedData.GetData()->at(begin+j).TimeSec;
            y_r [j] = PreparedData.GetData()->at(begin+j).Deviator_kPa;
        }
        TMathMethods math_methods;
        math_methods.PolynomApproximation (n2, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)PolynomCoef);
        for (int k=0; k<=POLYNOM_POWER; k++) si.polynom_coef [k] = PolynomCoef [k];
        // далее находим максимальное отклонение от полинома на интервале
        double dev_reference = 0.0;
        for (int j=0; j<n2; j++)
        {
            double dev = Polynom (x_r[j]) - y_r[j];
            if (dev < 0) dev = -dev;
            if (dev > dev_reference) dev_reference = dev;
        }
        // сравниваем значение отклонения с пороговым
        if (n2 < MINIMAL_SIZE_OF_SUBINTERVAL)
        {
            si.wybros = true;
            SubIntervals.append (si);
        }
        else if (dev_reference > BoundaryValue)
        {
            // если выброс на данном подинтервале есть, то делим и его
            DivideInterval (begin, end, SubIntervals, BoundaryValue);
        }
        else
        {
            // иначе, если на получившемся подинтервале нет, выбросов, то добавляем его к общему списку интервалов
            SubIntervals.append (si);
        }
    }

    // ----- вторая половина интервала ----- //
    begin = end + 1;
    end   = IntervalEnd;

    n2 = end - begin + 1;

    si.begin = begin;
    si.end   = end  ;
    si.wybros = false;

//  if (n2 < MINIMAL_SIZE_OF_SUBINTERVAL)
    if (false)
    {
//      one_interval_data si;
//      si.begin = begin;
//      si.end   = end  ;
        si.wybros = true;
        SubIntervals.append (si);
    }
    else
    {
        double x_r [n2];
        double y_r [n2];

        // проверка подинтервала на наличие выброса
        // для этого:
        // сначала аппрокимируем интервал полиномом
        for (int j=0; j<n2; j++)
        {
            if ((begin+j) >= PreparedData.GetData()->count()) {n2 = j; end = begin+j-1; break;}
            x_r [j] = PreparedData.GetData()->at(begin+j).TimeSec;
            y_r [j] = PreparedData.GetData()->at(begin+j).Deviator_kPa;
        }
        TMathMethods math_methods;
        math_methods.PolynomApproximation (n2, (double *)x_r, (double *)y_r, POLYNOM_POWER, (double *)PolynomCoef);
        for (int k=0; k<=POLYNOM_POWER; k++) si.polynom_coef [k] = PolynomCoef [k];
        // далее находим максимальное отклонение от полинома на интервале
        double dev_reference = 0.0;
        for (int j=0; j<n2; j++)
        {
            double dev = Polynom (x_r[j]) - y_r[j];
            if (dev < 0) dev = -dev;
            if (dev > dev_reference) dev_reference = dev;
        }
        // сравниваем значение отклонения с пороговым
        if (n2 < MINIMAL_SIZE_OF_SUBINTERVAL)
        {
            si.wybros = true;
            SubIntervals.append (si);
        }
        else if (dev_reference > BoundaryValue)
        {
            // если выброс на данном подинтервале есть, то делим и его
            DivideInterval (begin, end, SubIntervals, BoundaryValue);
        }
        else
        {
            // иначе, если на получившемся подинтервале нет, выбросов, то добавляем его к общему списку интервалов
            SubIntervals.append (si);
        }
    }

}

/* разделение набора исходных данных на интервалы из прямых отрезков */
void DialogExperimentPrs3 :: ApproximateAllByLinearIntervals (QVector <one_interval_data> &intervals, double MaxDeviationLimit)
{
    /* инициализация алгоритма */
    int n = PreparedData.GetData()->count ();
    int begin = 0;
    int end = 0;
    int end_prev = 0;

    const int INTERVAL_MIN_SIZE       = 50;
    const int INTERVAL_EXTENSION_STEP =  5;

    Q_UNUSED (INTERVAL_EXTENSION_STEP);
/*
    double fi_min = -90.0; // min угол наклона прямого отрезка (в градусах)
    double fi_max =  90.0; // мах угол наклона прямого отрезка (в градусах)
    double theta_min = (fi_min + 90.0) / 180.0 * 3.14159265354; // min угол наклона нормали к прямому отрезку (в радианах)
    double theta_max = (fi_max + 90.0) / 180.0 * 3.14159265354; // max угол наклона нормали к прямому отрезку (в радианах)

    theta_min = -90.0 / 180.0 * 3.14159265354;
    theta_max =  90.0 / 180.0 * 3.14159265354;
*/
    // первоначальная очистка перечня интервалов
    intervals.clear ();
    intervals.squeeze ();
/*
    TMathMethods math_methods;
    math_methods.SetRangeX (theta_min, theta_max);
    math_methods.SetFuncY  (CalcDeviationsAboutLine);
*/
    /* цикл разделения исходных данных на интервалы */
    while (begin < n)
    {
        // начальная установка минимальной длины для текущего интервала
        // 2-ой вариант выбора длин интервалов
        end = n-1;
        end_prev = end;

        double theta   = 0.0;
        double ro      = 0.0;
        double dev_max = 0.0;
        double coef_a, coef_b;

        // цикл подбора максимальной длины интервала, при
        // которой аппроксимация прямым отрезком ещё допустима
        while (1)
        {
            if (end >= n) end = n - 1;

            // поиск наилучшего приближения прямым отрезком
            // к точкам интервала текущей длины
            PointsForCalcDeviationsAboutLine.clear ();
            for (int i=begin; i<=end; i++)
            {
                TXYPoint xy;
                xy.x = PreparedData.GetData()->at(i).TimeSec;
                xy.y = PreparedData.GetData()->at(i).Deviator_kPa;
                PointsForCalcDeviationsAboutLine.append (xy);
            }
            double tmp;
            Q_UNUSED (tmp);

//          math_methods.MaxYByX (theta, tmp);
//          CalcParamsByThetaForPoints (theta, PointsForCalcDeviationsAboutLine, ro, tmp);
            ApproximateOneIntervalByLine (theta, ro, coef_a, coef_b);

//          qDebug () << "coef_a = " << coef_a << ", coef_b = " << coef_b;

            // расчёт максимального отклонения точек интервала от
            // аппроксимирующего отрезка
            for (int i=begin; i<=end; i++)
            {
                double x = PreparedData.GetData()->at(i).TimeSec;
                double y = PreparedData.GetData()->at(i).Deviator_kPa;

//              double y_approx = (-1 * cos (theta) / sin (theta) * x) + (ro / sin (theta));
//              double y_approx = LinearFromThetaAndRo (x, theta, ro);
                double y_approx = x * coef_a + coef_b;
                double dev_cur = y_approx - y;
                if (dev_cur < 0.0) dev_cur = - dev_cur;
                if (dev_cur > dev_max) dev_max = dev_cur;
            }
//          qDebug () << "dev_max = " << dev_max << ", MaxDeviationLimit = " << MaxDeviationLimit;

//          qDebug () << "end_prev = " << end_prev << ", n = " << n;

            // 2-ой вариант выбора длин интервалов

            // проводим сравнение максимального отклонения с допустимой границей
            if (dev_max > MaxDeviationLimit)
            {
//              qDebug () << "** end_prev ** 3";
                // если отклонения аппроксимирующей прямой слишком велики, то
                // уменьшаем длину интервала вдвое
                end_prev = end;
                end = (begin + end) / 2;
                // при этом смотрим, какая получается длина интервала
                // если она слишком мала, то устанавливаем минимально
                // возможную длину интервала
                int end_of_min_size = begin + INTERVAL_MIN_SIZE - 1;
                if (end < end_of_min_size) end = end_of_min_size;
                // если же оказалось, что интервал и до этого имел
                // минимально возможную длину, то выходим из цикла
                // подбора длины текущего интервала
                if (end >= end_prev) break;
                // иначе продолжаем цикл подбора длины интервала
                ;
            }
            else
            {
//              qDebug () << "** end_prev ** 4";
                // если отклонения аппроксимирующей прямой достаточно малы, то
                // увеличиваем длину интервала на половину расстояния между
                // текущим его концом и следующим
                end = (end + end_prev) / 2;
                // проверяем, не
                // если она слишком мала, то устанавливаем минимально
                // возможную длину интервала
                int end_of_min_size = begin + INTERVAL_MIN_SIZE - 1;
                if (end < end_of_min_size) end = end_of_min_size;
                // если при этом интервал выходит за границы данных, то
                // устанавливаем конец данных в качестве границы интервала
                if (end > (n-1)) end = n - 1;
                // если в итоге оказывается, что новый конец интервала
                // отличается от предыдущего максимум на 1 точку, то
                // считаем, что длина подобрана уже достаточно точно
                // выходим из цикла подбора длины текущего интервала
                int delta_end = end - end_prev;
                int delta_end_max = 1; // максимум на 1 точку
                if ((delta_end <= delta_end_max) && (delta_end >= (-delta_end_max))) {end = end_prev; break;}
                // иначе продолжаем цикл подбора длины интервала
                end_prev = end;
            }
        }

        // сохранение данных интервала в списке интервалов
        one_interval_data curr_interval;
        curr_interval.begin = begin;
        curr_interval.end   = end  ;
        curr_interval.max_dev = dev_max;
//      curr_interval.polynom_coef [0] = theta;
//      curr_interval.polynom_coef [1] = ro   ;
        curr_interval.polynom_coef [0] = coef_a;
        curr_interval.polynom_coef [1] = coef_b;
        intervals.append (curr_interval);

        // переходим к следующему интервалу
        begin = end + 1;
    }

}


/*------------------------------------------------------------------*/
static double SquareDistance (double theta, double r)
{
    int n;
    n = ScaledPointsForCalcDeviationsAboutLine.size ();

    double delta2 = 0.0;

    for (int i=0; i<n; i++)
    {
        double x, y;
        double r_curr;
        double delta;

        x = ScaledPointsForCalcDeviationsAboutLine[i].x;
        y = ScaledPointsForCalcDeviationsAboutLine[i].y;
        r_curr = (x*cos(theta)) + (y*sin(theta));
        delta = r - r_curr;    // разница между реальным и аппроксимированным радиусами

        delta2 = delta2 + delta * delta;   /* сумма квадратов разниц */
    }

    return -delta2; /* возвращается минус сумма квадратов, так как нам надо найти её минимум, а используем для этого алгоритм максимизации */
}

static double CurrentCoefTheta;

static double SquareDistanceWithCurrentTheta (double r)
{
    double theta = CurrentCoefTheta;
    return SquareDistance (theta, r);
}
/*------------------------------------------------------------------*/
/* Аппроксимация прямым отрезком одного участка данных, заданного   */
/* через глобальный массив PointsForCalcDeviationsAboutLine         */
/* Аппроксимация производится в виде поиска оптимальных коэффициен- */
/* тов Theta и R в представлении прямой уравнением:                 */
/* x * cos(Theta) + y * sin(Theta) = R                              */
/*------------------------------------------------------------------*/
bool DialogExperimentPrs3 :: ApproximateOneIntervalByLine (double &Theta, double &R, double &CoefA, double &CoefB)
{
//  qDebug () << "VVVVVVVVVVVVVVVVVVVVVVVVVVVVVV ----- ApproximateOneIntervalByLine ----- VVVVVVVVVVVVVVVVVVVVVVVVVVVV";

    // Принцип проведения аппроксимирующей прямой:
    // 0 - Задаётся максимальный и минимальный возможные углы наклона
    //     нормали к прямой (коэффициент Theta). Выбирается текущий
    //     рассматриваемый диапазон углов, его границами становятся
    //     максимальный и минималный возможные углы.
    //     Ширина диапазона равна разнице между максимальным и
    //     минимальным углами.
    // 1 - Текущий рассматриваемый диапазон разбивается на n интерва-
    //     лов.
    // 2 - Для каждого интервала берётся его угол и ищется наилучшее
    //     смещение (коэффициент R). Наилучшее, это такое, при котором
    //     сумма квадратов расстояний от точек до прямой с заданным
    //     углом минимальна.
    // 3 - Находим тот угол, при котором результат оказался самым
    //     наилучшим.
    // 4 - Если ширина текущего рассматриваемого диапазона достаточно
    //     мала, то коэффициентом Theta искомой прямой считаем найденный
    //     наилучший угол, а коэффициентом R - то смещение, которое
    //     соответствует наилучшему результату. Конец поиска.
    //     Если же диапазон углов недостаточно мал, то поиск продол-
    //     жается (переход к следующему пункту).
    // 5 - Уменьшаем ширину текущего диапазона углов и выбираем его
    //     новые границы. Для этого берём найденный наилучший угол
    //     и откладываем от него в обе стороны по половине новой
    //     ширины диапазона. После чего повторяем все действия начиная
    //     с пункта 1.


    // экземпляр класса для мат. методов, будет использоваться для поиска
    // наилучших значений коэф-та R при фиксированных Theta
    TMathMethods m;
    // поиск границ возможных значений коэф-та R. Учитывая специфику
    // расчёта, можно принять, что максимально возможное
    // смещение (коэффициент R) будет равно максимальному расстоянию
    // от центра координат до точки из набора данных.
    // Минимальное возможное смещение должно
    // быть 0 по физическому смыслу, но, учитывая, что экспериментальные
    // данные могут иметь различные отклонения, принимаем минимально
    // возможное смещение равным максимально возможному, но с минусом
/*
    double r_max = 0.0;
    for (int i=0; i<PointsForCalcDeviationsAboutLine.count(); i++)
    {
        double x = PointsForCalcDeviationsAboutLine[i].x;
        double y = PointsForCalcDeviationsAboutLine[i].y;
        double r = sqrt (x*x + y*y);
        if (r > r_max) r_max = r;
    }
    m.SetRangeX ((-r_max), r_max);
*/
    // вариант с масштабированием входных данных к диапазону [0:1][0:1]
    double x_min = PointsForCalcDeviationsAboutLine[0].x;
    double y_min = PointsForCalcDeviationsAboutLine[0].y;
    double x_max = PointsForCalcDeviationsAboutLine[0].x;
    double y_max = PointsForCalcDeviationsAboutLine[0].y;
    for (int i=0; i<PointsForCalcDeviationsAboutLine.count(); i++)
    {
        double x = PointsForCalcDeviationsAboutLine[i].x;
        double y = PointsForCalcDeviationsAboutLine[i].y;
        if (x < x_min) x_min = x;
        if (x > x_max) x_max = x;
        if (y < y_min) y_min = y;
        if (y > y_max) y_max = y;
    }
    if (x_max == x_min) x_max = x_min + 0.1;
    if (y_max == y_min) y_max = y_min + 0.1;
    ScaledPointsForCalcDeviationsAboutLine.clear ();
//  qDebug () << "Before scaling: x_min=" << x_min << ", x_max=" << x_max << ", y_min=" << y_min << "y_max=" << y_max;
    for (int i=0; i<PointsForCalcDeviationsAboutLine.count(); i++)
    {
        double x = PointsForCalcDeviationsAboutLine[i].x;
        double y = PointsForCalcDeviationsAboutLine[i].y;
        TXYPoint scaled;
        scaled.x = (x - x_min) / (x_max - x_min);
        scaled.y = (y - y_min) / (y_max - y_min);
        ScaledPointsForCalcDeviationsAboutLine.append (scaled);
//      qDebug () << "SCALED: i=" << i << ", x=" << scaled.x << ", y=" << scaled.y << " NO SCALED: x=" << x << ", y=" << y;
    }
    m.SetRangeX (-1.5, 1.5);

    // установка функции, которая будет максимизироваться
    m.SetFuncY (SquareDistanceWithCurrentTheta);


    // 0 - Задаётся максимальный и минимальный возможные углы наклона
    //     нормали к прямой (коэффициент Theta). Выбирается текущий
    //     рассматриваемый диапазон углов, его границами становятся
    //     максимальный и минималный возможные углы.
    //     Ширина диапазона равна разнице между максимальным и
    //     минимальным углами.
    double theta_max = (180.0 - 0.1) / 180.0 * 3.14159265354; // соответствует наклону прямой >  88 градусов
    double theta_min = (  0.0 + 0.1) / 180.0 * 3.14159265354; // соответствует наклону прямой < -88 градусов

    double theta_0 = theta_min;
    double theta_k = theta_max;

    bool exit_flag = false;
    while (!exit_flag)
    {
//      qDebug () << "---------- 1 -------------";

        double diap_theta = theta_k - theta_0;

//      qDebug () << "---------- 2 -------------";
        // 1 - Текущий рассматриваемый диапазон разбивается на n интерва-
        //     лов.
        int    n = 20;
        double delta_theta = diap_theta / n;

//      qDebug () << "---------- 3 -------------";
        // 2 - Для каждого интервала берётся его угол и ищется наилучшее
        //     смещение (коэффициент R). Наилучшее, это такое, при котором
        //     сумма квадратов расстояний от точек до прямой с заданным
        //     углом минимальна.
        double theta_array [n+5];  // выделяется n+5 элементов, чтобы точно хватило
        double r_array     [n+5];  // выделяется n+5 элементов, чтобы точно хватило
        double res_array   [n+5];  // выделяется n+5 элементов, чтобы точно хватило
        for (int i=0; i<(n+5); i++) {theta_array[i] = -1.0; r_array[i] = -1.0; res_array[i] = -1e8;}
//      qDebug () << "---------- 4 -------------";

        int j = 0;
        double theta_curr = theta_0;

//      qDebug () << "---------- 5 -------------" << " theta_0 = " << theta_0 << ", theta_k = " << theta_k;
        while (theta_curr <= theta_k)
        {
            CurrentCoefTheta = theta_curr;
            m.MaxYByX (r_array[j], res_array[j], 1.0e-2, 1.0e-2, 200);
//          qDebug () << "---------- 6 -------------" << ", theta[" << j << "] = " << theta_curr << ", r[" << j << "] = " << r_array[j] << ", res[" << j << "] = " << res_array [j];
            theta_array [j] = theta_curr;

//          qDebug () << "---------- 7 -------------";
            if (theta_curr == theta_k) break;
            theta_curr = theta_curr + delta_theta;
            if (theta_curr > theta_k) theta_curr = theta_k;
            j ++ ;

            if (j >= (n+5)) break;
        }
//      qDebug () << "---------- 8 -------------";

        // 3 - Находим тот угол, при котором результат оказался самым
        //     наилучшим.
        double theta_best = theta_array [0];
        double   res_best = res_array   [0];
        int        i_best =              0 ;
        for (int i = 1; i<j; i++)
        {
            if (res_array[i] > res_best)
            {
                theta_best = theta_array [i];
                res_best   = res_array   [i];
                i_best     =              i ;
            }
        }
//      qDebug () << "---------- 9 -------------";
        Theta = theta_best;
        R     = r_array [i_best];
//      qDebug () << "BEST: i_best=" << i_best << ", theta_best=" << theta_best << ", res_best=" << res_best << ", r_array [" << i_best << "]=" << r_array [i_best];
//      qDebug () << "BEST: theta_0=" << theta_0 << ", theta_k=" << theta_k << ", theta=" << Theta << ", R=" << R;

        double x_diapason = x_max - x_min;
        double y_diapason = y_max - y_min;
        double sin_theta = sin (Theta);

        double sin_theta_min = 1.0e-11;
        if ((sin_theta < sin_theta_min) && (sin_theta > -sin_theta_min)) sin_theta = sin_theta_min;

//     qDebug () << "Before calc CaefA & CoefB: x_min=" << x_min << ", x_max=" << x_max << ", y_min=" << y_min << "y_max=" << y_max;
//     qDebug () << "x_diapason=" << x_diapason << ", y_diapason" << y_diapason << ", sin_theta" << sin_theta;

        CoefA = (y_diapason / x_diapason) * (-1 * cos (Theta) / sin_theta);
        CoefB = y_min + y_diapason * R / sin_theta - CoefA * x_min;

//      qDebug () << "---------- 10 -------------" << " CaefA=" << CoefA << ", CoefB=" << CoefB;

        // 4 - Если ширина текущего рассматриваемого диапазона достаточно
        //     мала, то коэффициентом Theta искомой прямой считаем найденный
        //     наилучший угол, а коэффициентом R - то смещение, которое
        //     соответствует наилучшему результату. Конец поиска.
        //     Если же диапазон углов недостаточно мал, то поиск продол-
        //     жается (переход к следующему пункту).
        if (diap_theta < 1.0e-2) break;
//      qDebug () << "---------- 11 -------------";

        // 5 - Уменьшаем ширину текущего диапазона углов и выбираем его
        //     новые границы. Для этого берём найденный наилучший угол
        //     и откладываем от него в обе стороны по половине новой
        //     ширины диапазона. После чего повторяем все действия начиная
        //     с пункта 1.
        diap_theta = diap_theta / 1.5;
        theta_0 = theta_best - diap_theta / 2.0;
        theta_k = theta_best + diap_theta / 2.0;
        if (theta_k > theta_max) {theta_k = theta_max; theta_0 = theta_k - diap_theta;}
        if (theta_0 < theta_min) {theta_0 = theta_min; theta_k = theta_0 + diap_theta;}
        if (theta_k > theta_max) {theta_k = theta_max;}
        if (theta_0 < theta_min) {theta_0 = theta_min;}
//      qDebug () << "---------- 12 -------------";
    }

//  qDebug () << "^^^^^^^^^^^^^^^^^^^^^^^^^ ----- ApproximateOneIntervalByLine ----- ^^^^^^^^^^^^^^^^^^^^^^^^^";
    return true;
}

/*------------------------------------------------------------------*/
double DialogExperimentPrs3 :: Polynom (double x)
{
    int m = POLYNOM_POWER;
    double x_pow = 1.0;
    double y     = 0.0;
    double a     = 0.0;

    for (int j=0; j<=m; j++)
    {
        a     = PolynomCoef [j];
        y     = y + a * x_pow;
        x_pow = x_pow * x;
    }
    return y;
}
/*------------------------------------------------------------------*/
/* Функция, вычисляющая производную полинома */
double DialogExperimentPrs3 :: PolynomDeriv (double x)
{
    int n = POLYNOM_POWER;
    double x_pow = 1.0;
    double y     = 0.0;
    double a     = 0.0;

    for (int i=1; i<=n; i++)
    {
        a     = PolynomCoef [i];
        y     = y + a * i * x_pow;
        x_pow = x_pow * x;
    }

    return y;
}

/*------------------------------------------------------------------*/
/* Функция, вычисляющая вторую производную полинома */
double DialogExperimentPrs3 :: PolynomDerivDeriv (double x)
{
    int n = POLYNOM_POWER;
    double x_pow = 1.0;
    double y     = 0.0;
    double a     = 0.0;

    for (int i=2; i<=n; i++)
    {
        a     = PolynomCoef [i];
        y     = y + a * i * (i-1) * x_pow;
        x_pow = x_pow * x;
    }

    return y;
}

/*------------------------------------------------------------------*/
/* Функция, вычисляющая производную полинома */
double DialogExperimentPrs3 :: LinearFromThetaAndRo (double x, double Theta, double Ro)
{
    double y = 0.0;
    double sin_theta = sin (Theta);

    if ((sin_theta < 1.0e-6) && (sin_theta > -1.0e-6)) sin_theta = 1.0e-6;
    y = (-1 * cos(Theta) / sin_theta * x) + (Ro / sin_theta);

    return y;
}

/*==================================================================*/

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentPrs3 :: on_btnExperimentDataPrepareConfig_clicked ()
{
    DialogExperimentDataPrepareConfig *p_dlg = new DialogExperimentDataPrepareConfig (this);
    p_dlg->exec ();
}

/*------------------------------------------------------------------*/
void DialogExperimentPrs3 :: ShowHide_DebugModeWarning (QString AllowCode)
{
    ui->lblDEBUGMODEWARNING->setVisible (AllowCode == "A");
}
/*------------------------------------------------------------------*/
void DialogExperimentPrs3 :: SetAllowToPrepareButtons (QString AllowCode)
{
    if (AllowCode == "A" || AllowCode == "S")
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
//MK26.12.23 убираем чекбокс
        Allowed_ChkDebugDataToFile = false;
////        Allowed_ChkDebugDataToFile = true;

       Allowed_BtnExperimentDataPrepareConfig = true ;
//      Allowed_BtnExperimentDataPrepareConfig = false;
    }
    else if (AllowCode == "B" || AllowCode == "0")
    {
        Allowed_PrepareButton_CutLeft     = false;
        Allowed_PrepareButton_CutRight    = true ; // Решено оставить по умолчанию
        Allowed_PrepareButton_DelInterval = false;
        Allowed_PrepareButton_MoveZero    = false;
        Allowed_PrepareButton_Smooth      = false;
        Allowed_PrepareButton_AutoCalc    = false;
        Allowed_PrepareButton_Combo       = true ;
        Allowed_PrepareButton_UndoAll     = true ;
        Allowed_PrepareButton_Scale       = false;

        Allowed_ChkDebugDataToFile        = false;

        Allowed_BtnExperimentDataPrepareConfig = true ;
//      Allowed_BtnExperimentDataPrepareConfig = false;
    }
    else
    {
        Allowed_PrepareButton_CutLeft     = false;
        Allowed_PrepareButton_CutRight    = false;
        Allowed_PrepareButton_DelInterval = false;
        Allowed_PrepareButton_MoveZero    = false;
        Allowed_PrepareButton_Smooth      = false;
        Allowed_PrepareButton_AutoCalc    = false;
        Allowed_PrepareButton_Combo       = false;
        Allowed_PrepareButton_UndoAll     = false;
        Allowed_PrepareButton_Scale       = false;

        Allowed_ChkDebugDataToFile        = false;

        Allowed_BtnExperimentDataPrepareConfig = true ;
//      Allowed_BtnExperimentDataPrepareConfig = false;
    }

}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
// MK 28.12.23
// Сохранение файла в csv-формате
////void DialogExperimentPrs3 :: MkSaveFileCsv(TDBTableExperimentMetaData_Prs3& rec)
void DialogExperimentPrs3 :: MkSaveFileCsv()
{
#if 0
     QString str= ui->edtLiga_SourceFile->text ();
//     qDebug()<<"edtGeoTek_SourceFile_2 ________________" << str << ui->edtLiga_SourceFile->text ();



     for (int i=str.length()-1;0<i;i--)
     {
         if (str[i]=='.')
         {
             str.remove(i,str.length()-i);
             break;
         }
     }

     std::string str1 = str.toStdString(); // чтобы использовать substr

     for (uint i=str1.length()-1;0<i;i--)
     {
         if ((str1[i]=='/') || (str1[i]=='\\')   )
         {
             str1=str1.substr(i+1,str1.length()-i);
             break;
         }
     }

    str=QString::fromStdString(str1);
#endif

    QDateTime date = QDateTime::currentDateTime();
    QString formattedTime = date.toString("dd_MM_yyyy_hh_mm_ss_");
 /////   QString filename="MK_"+formattedTime+str+".csv";
    QString filename="MK_"+formattedTime+".csv";

    QString DitPath=qApp->applicationDirPath();
    filename=DitPath+"/"+filename;

   if (ui->tableWidget->rowCount()==0) {
       QMessageBox::information(this,"Нет данных","Увы...");
       return;
   }
//    OriginalData.WriteDataToFileWithInternalFormat(filename);
///    OriginalData.MkWriteDataToFileLigaFormat(filename);
    PreparedData.MkWriteDataToFileLigaFormat(filename);
}
