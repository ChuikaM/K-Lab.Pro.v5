#include "dlg_experimentshear.h"
#include "ui_dlg_experimentshear.h"

#include "dlg_metadataprs3_sigma3question.h"
#include "dlg_experimentdataprepareconfig.h"
#include "dlg_experiment_scaleparams.h"

#include <QFileDialog>
#include <QProgressDialog>

#define DBG_PRINT false

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
DialogExperimentShear :: DialogExperimentShear (QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DialogExperimentShear)
{
    ui->setupUi(this);

    setWindowTitle ("Данные эксперимента");

    pMainObject = 0;
    DataSourceType_ID = TDBTableExperimentMetaData_Common::dstStub;
    FileInDBName = "";
    Mode = modeStub;
    pExperimentData = 0;

    PrevSigma = -1.0;

    QObject :: connect (ui->cmbSourceType, SIGNAL(currentIndexChanged(int)), this, SLOT(SlotDataSourceSelected()));
//  QObject :: connect (ui->edtLiga_SourceFile  , SIGNAL(textChanged(QString)), this, SLOT(SlotLigaSourceFileChanged   ()));
//  QObject :: connect (ui->edtGeoTek_SourceFile, SIGNAL(textChanged(QString)), this, SLOT(SlotGeoTekSourceFileChanged ()));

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

    ui->wgtPlotShear->clearGraphs ();
    if (ui->wgtPlotShear->graphCount() > graphidxMAIN    ) ui->wgtPlotShear->graph (graphidxMAIN    )->clearData ();
    else                                                   ui->wgtPlotShear->addGraph ();
    if (ui->wgtPlotShear->graphCount() > graphidxPREPARED) ui->wgtPlotShear->graph (graphidxPREPARED)->clearData ();
    else                                                   ui->wgtPlotShear->addGraph ();
    if (ui->wgtPlotShear->graphCount() > graphidxFIRST_H ) ui->wgtPlotShear->graph (graphidxFIRST_H )->clearData ();
    else                                                   ui->wgtPlotShear->addGraph ();
    if (ui->wgtPlotShear->graphCount() > graphidxFIRST_V ) ui->wgtPlotShear->graph (graphidxFIRST_V )->clearData ();
    else                                                   ui->wgtPlotShear->addGraph ();
    if (ui->wgtPlotShear->graphCount() > graphidxLAST_H  ) ui->wgtPlotShear->graph (graphidxLAST_H  )->clearData ();
    else                                                   ui->wgtPlotShear->addGraph ();
    if (ui->wgtPlotShear->graphCount() > graphidxLAST_V  ) ui->wgtPlotShear->graph (graphidxLAST_V  )->clearData ();
    else                                                   ui->wgtPlotShear->addGraph ();

    pCurveMain = new QCPCurve (ui->wgtPlotShear->xAxis, ui->wgtPlotShear->yAxis);
    pCurvePrep = new QCPCurve (ui->wgtPlotShear->xAxis, ui->wgtPlotShear->yAxis);
    ui->wgtPlotShear->addPlottable (pCurveMain);
    ui->wgtPlotShear->addPlottable (pCurvePrep);

    QObject :: connect (ui->wgtPlotShear, SIGNAL(mousePress(QMouseEvent*)), this, SLOT(SlotMouseClick(QMouseEvent*)));
    pGraphTracer = new QCPItemTracer (ui->wgtPlotShear);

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


    ShowPanel_ExperimentData ();
    ui->btnExperimentDataPanel->setVisible (false);    // !!!ATT!!! возможность скрытия/показа панели данных эксперимента временно отключена (спрятана соответствующая кнопка)

    // предварительный выбор типа эксперимента "одноплоскостной срез"
//  ui->tabExperimentType->setCurrentIndex (1);
    on_tabExperimentType_currentChanged (1);

//  ui->btnPrepareFix1 ->setVisible (false);
//  ui->btnPrepareCombo->setVisible (false);

//  QMetaObject :: invokeMethod (this, "SlotAdjustSize"    , Qt::QueuedConnection);
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
DialogExperimentShear::~DialogExperimentShear()
{
    delete ui;
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentShear :: SetMainObject (TDataManager *argpMainObject)
{
    pMainObject = argpMainObject;
    if (pMainObject == 0) return;

    pExperimentData = new TExperimentData_Shear (0);
    pExperimentData->SetFileArchieveDirName (pMainObject->GetFileArchieveDirPath());

    // заполнение combobox выбора типа источника данных
    FillDataSourceCombobox ();
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentShear :: SetData (TDBTableExperimentMetaData_Shear *pRec)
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

//  int nn_kn_kd_idx = pRec->NN_KD - 1;
//  if ((nn_kn_kd_idx >= 0) && (nn_kn_kd_idx < 3)) ui->cmbNN_KN_KD->setCurrentIndex (nn_kn_kd_idx);
    ui->cmbNN_KN_KD->setCurrentText (pRec->NN_KD.GetValueStringRus());
//  ui->spnSigma3->setValue (pRec->SIGMA);
    ui->spnSigmaShearVertical->setValue (pRec->SIGMA);
    PrevSigma = pRec->SIGMA;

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


    // обработка случая, когда передаются данные по эксперименту одноплоскостного среза
    // Признаком того, что данные относятся к эксперименту среза является слово "SHEAR"
    // Находящееся в параметре DATASOURCE_SETTINGS04
    // При этом через параметр DATASOURCE_SETTINGS05 передаётся величина Sigma вертикальная
/*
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
    if (true)
    {
//      ui->spnSigmaShearVertical->setValue (pRec->CDATA.DATASOURCE_SETTINGS05.toDouble ());
        ui->spnSigmaShearVertical->setValue (pRec->SIGMA);
//      ui->tabExperimentType->setCurrentIndex (1);
        on_tabExperimentType_currentChanged (1);
    }

    return;
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentShear :: GetData (TDBTableExperimentMetaData_Shear *pRec)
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
        /// Для источников данных типа "Файл выгрузки ПВН":
        /// DATASOURCE_SETTINGS02 - имя исходного файла выгрузки, из
        ///                         которого производился импорт в программу
        pRec->CDATA.DATASOURCE_SETTINGS02 = ui->edtLiga_SourceFile->text ();
    }


//  pRec->NN_KN_KD = ui->cmbNN_KN_KD->currentIndex () + 1;
//  pRec->SIGMA3   = ui->spnSigma3->value ();
//  pRec->NN_KD   = ui->cmbNN_KN_KD->currentIndex () + 1;
    pRec->NN_KD.SetValueString (ui->cmbNN_KN_KD->currentText ());
//  pRec->SIGMA   = ui->spnSigma3->value ();
    pRec->SIGMA   = ui->spnSigmaShearVertical->value ();

    pRec->CDATA.OBRAZEC_DATA.BEGIN_SIZE_H    = CommonSampleHeight_mm   / 1000.0;
    pRec->CDATA.OBRAZEC_DATA.BEGIN_SIZE_DIAM = CommonSampleDiameter_mm / 1000.0;
/*
    // обработка случая, когда передаются данные по эксперименту одноплоскостного среза
    // Признаком того, что данные относятся к эксперименту среза является слово "SHEAR"
    // Находящееся в параметре DATASOURCE_SETTINGS04
    // При этом через параметр DATASOURCE_SETTINGS05 передаётся величина Sigma вертикальная
    if (ui->tabExperimentType->currentIndex() == 1)
    {
        pRec->CDATA.DATASOURCE_SETTINGS04 = "SHEAR";
        pRec->CDATA.DATASOURCE_SETTINGS05 = QString::number (ui->spnSigmaShearVertical->value());
    }
*/
    return;
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentShear :: SetModeImport ()
{
//  ImportMode = true;
    Mode = modeImport;
    SetEditable (true );
    SetMainTitle   ("Импорт данных эксперимента одноплоскостного среза");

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
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentShear :: SetModeEdit ()
{
    Mode = modeEdit;
    SetEditable (true );
    SetMainTitle   ("Редактирование параметров эксперимента одноплоскостного среза");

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
    ui->btnPrepareAutoCalc   ->setVisible (true && Allowed_PrepareButton_AutoCalc   );
    ui->btnPrepareUndoAll    ->setVisible (true && Allowed_PrepareButton_UndoAll    );
//  ui->btnPrepareDebug      ->setVisible (true );
    ui->btnPrepareCombo      ->setVisible (true && Allowed_PrepareButton_Combo      );
    ui->btnPrepareScale      ->setVisible (true && Allowed_PrepareButton_Scale      );

    ui->lblPrepareToolsTitle ->setVisible (true );

    ui->chkDebugDataToFile->setVisible (true && Allowed_ChkDebugDataToFile          );

    ui->btnCancel->setVisible (true );
    ui->btnOk    ->setVisible (true );
    ui->btnClose ->setVisible (false);


//  ui->btnPrepareFix1 ->setVisible (false);
//  ui->btnPrepareCombo->setVisible (false);

    ui->btnExperimentDataPrepareConfig->setVisible (true && Allowed_BtnExperimentDataPrepareConfig);
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentShear :: SetModeView ()
{
    Mode = modeView;
    SetEditable (false);
    SetMainTitle   ("Просмотр параметров эксперимента одноплоскостного среза");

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

    ui->btnCancel->setVisible (false);
    ui->btnOk    ->setVisible (false);
    ui->btnClose ->setVisible (true );

    ui->btnExperimentDataPrepareConfig->setVisible (false);
}

/*==================================================================*/
/*                         private methods                          */
/*==================================================================*/



/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentShear :: SetMainTitle (QString s)
{
    ui->lblMainTitle->setText (s);
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentShear :: SetEditable (bool editable)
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
void DialogExperimentShear :: DataSourceParamsSetEditMode (bool EditMode)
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
void DialogExperimentShear :: FillDataSourceCombobox ()
{
    pMainObject->GetListsOfDataSourceTypes_ByExperimentID (TDataManager::exptypeSHEAR, DataSourceType_IDList, DataSourceType_TextList);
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
void DialogExperimentShear :: FileInDBSetVisible (bool Visible)
{
    ui->lblTitleFileInDB->setVisible (Visible);
    ui->lblFileInDB     ->setVisible (Visible);
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentShear :: SlotDataSourceSelected ()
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
bool DialogExperimentShear :: OpenSourceFile_Liga   (QString FileName)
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

    // распознавание значения sigma, действовавшего в
    // процессе проведения эксперимента
    double sigma_vert = pExperimentData->GetShearSigmaVertical_kPa ();
    if (!TVoidValueWork::HasValue(sigma_vert)) sigma_vert = 0.0;
//  ui->spnSigma3->setValue (sigma_vert);
    ui->spnSigmaShearVertical->setValue (sigma_vert);
    PrevSigma = sigma_vert;


    // установка считанных данных для представления в виде таблицы и графика
    SetOriginalExperimentData (pExperimentData->GetData());

    return true ;
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
bool DialogExperimentShear :: OpenSourceFile_GeoTek (QString FileName)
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
/*  // нормальный вариант - трёхосное сжатие
    if (ui->tabExperimentType->currentIndex() != 1)
    {
        // распознавание значения sigma, действовавшего в
        // процессе проведения эксперимента
        double sigma = pExperimentData->GetCTCSigma3_kPa ();
        if (!TVoidValueWork::HasValue(sigma3)) sigma3 = 0.0;
        ui->spnSigma3->setValue (sigma3);
        PrevSigma3 = sigma3;

    }
    else // вариант для эксперимента одноплоскостного среза
    {
        // распознавание значения вертикальной нагрузки,
        // действовавшей в процессе проведения эксперимента
        double sigma_vert = pExperimentData->GetShearSigmaVertical_kPa ();
        if (!TVoidValueWork::HasValue(sigma_vert)) sigma_vert = 0.0;
        ui->spnSigmaShearVertical->setValue (sigma_vert);
    }
*/
    if (true)// вариант для эксперимента одноплоскостного среза
    {
        // распознавание значения вертикальной нагрузки,
        // действовавшей в процессе проведения эксперимента
        double sigma_vert = pExperimentData->GetShearSigmaVertical_kPa ();
        if (!TVoidValueWork::HasValue(sigma_vert)) sigma_vert = 0.0;
        ui->spnSigmaShearVertical->setValue (sigma_vert);
        PrevSigma = sigma_vert;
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
void DialogExperimentShear :: on_btnLiga_SourceFile_clicked ()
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
void DialogExperimentShear :: on_btnGeoTek_SourceFile_clicked ()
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
bool DialogExperimentShear :: SaveImportedExperimentDataToArchieveFile ()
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
bool DialogExperimentShear :: SaveEditedExperimentDataToArchieveFile ()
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
void DialogExperimentShear :: SetOriginalExperimentData (QVector <DataPoint_DirectShear> *pData)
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
/*
        Xoriginal.append (OriginalData.GetData()->at(i).Epsylon1    );
        Yoriginal.append (OriginalData.GetData()->at(i).Deviator_kPa);
        Xprepared.append (PreparedData.GetData()->at(i).Epsylon1    );
        Yprepared.append (PreparedData.GetData()->at(i).Deviator_kPa);
*/
        Xoriginal.append (OriginalData.GetData()->at(i).ShearDeform_mm   );
        Yoriginal.append (OriginalData.GetData()->at(i).ShearPressure_kPa);
        Xprepared.append (PreparedData.GetData()->at(i).ShearDeform_mm   );
        Yprepared.append (PreparedData.GetData()->at(i).ShearPressure_kPa);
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
void DialogExperimentShear :: GetPreparedExperimentData (QVector <DataPoint_DirectShear> *pData)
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
void DialogExperimentShear :: ShowPanel_ExperimentData ()
{
    ui->grpExperimentDataPanel->setVisible (true );
    ui->btnExperimentDataPanel->setText ("Скрыть данные эксперимента");
}
/*------------------------------------------------------------------*/
void DialogExperimentShear :: HidePanel_ExperimentData ()
{
    ui->grpExperimentDataPanel->setVisible (false);
    ui->btnExperimentDataPanel->setText ("Показать данные эксперимента");
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentShear :: SlotPaintRefresh ()
{
/*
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
*/
    TableWidgetFill ();


    // отрисовка графика для эксперимента "одноплоскостной срез"


//  ui->wgtPlotShear->xAxis->setLabel ("Вертикальное напряжение Ϭ, кПа");
    ui->wgtPlotShear->xAxis->setLabel ("Деформация l, мм");
    ui->wgtPlotShear->yAxis->setLabel ("Касательное напряжение τ, кПа" );
    ui->wgtPlotShear->replot ();

    ui->wgtPlotShear->graph (graphidxMAIN)->clearData ();
    ui->wgtPlotShear->graph (graphidxMAIN)->setData (Xoriginal, Yoriginal);
    ui->wgtPlotShear->graph (graphidxMAIN)->setPen (QPen(Qt::lightGray));
    // !!!ATT!!! вариант отрисовки точками
    ui->wgtPlotShear->graph (graphidxMAIN)->setLineStyle (QCPGraph::lsNone);
    ui->wgtPlotShear->graph (graphidxMAIN)->setScatterStyle (QCPScatterStyle(QCPScatterStyle::ssCircle, QPen(Qt::lightGray, 0.5), QBrush(Qt::lightGray), 0.5));
//  ui->wgtPlotShear->graph (graphidxMAIN)->setPen (QPen(QColor(120, 120, 120), 2));
    // !!!ATT!!! вариант отрисовки curve
    pCurveMain->clearData ();
    pCurveMain->setData (Xoriginal, Yoriginal);
    pCurveMain->setPen (QPen(Qt::lightGray));

    Xprepared.clear ();    Xprepared.squeeze ();
    Yprepared.clear ();    Yprepared.squeeze ();
    for (int i=0; i<PreparedData.GetData()->size(); i++)
    {
        Xprepared.append (PreparedData.GetData()->at(i).ShearDeform_mm);
        Yprepared.append (PreparedData.GetData()->at(i).ShearPressure_kPa);
    }

    CalcPlotLimits ();
    ui->wgtPlotShear->xAxis->setRange (Xmin, Xmax);
    ui->wgtPlotShear->yAxis->setRange (Ymin, Ymax);

    ui->wgtPlotShear->graph (graphidxPREPARED)->clearData ();
    ui->wgtPlotShear->graph (graphidxPREPARED)->setData (Xprepared, Yprepared);
    ui->wgtPlotShear->graph (graphidxPREPARED)->setPen (QPen(Qt::red));
    // !!!ATT!!! вариант отрисовки точками
    ui->wgtPlotShear->graph (graphidxPREPARED)->setLineStyle (QCPGraph::lsNone);
    ui->wgtPlotShear->graph (graphidxPREPARED)->setScatterStyle (QCPScatterStyle(QCPScatterStyle::ssCircle, QPen(Qt::red, 0.5), QBrush(Qt::white), 0.5));
//  ui->wgtPlotShear->graph (graphidxPREPARED)->setPen (QPen(QColor(120, 120, 120), 2));
    // !!!ATT!!! вариант отрисовки curve
    pCurvePrep->clearData ();
    pCurvePrep->setData (Xprepared, Yprepared);
    pCurvePrep->setPen (QPen(Qt::red));

    ui->wgtPlotShear->replot ();


}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentShear :: CalcPlotLimits ()
{
    // Расчёт границ графика для эксперимента трёхосного сжатия

    Xmin = 0.0;
    Xmax = 0.0;
    Ymin = 0.0;
    Ymax = 0.0;
/*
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
*/
    // Расчёт границ графика для эксперимента одноплоскостного среза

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
void DialogExperimentShear :: TableWidgetFill ()
{
    int row_idx = 0;
    int col_idx = 0;

    QTableWidget *pTable = ui->tableWidget;

    /* -- создание столбцов в таблице -- */

    const int COLUMNS_COUNT = DataPoint_DirectShear::columnsCOUNT;

    pTable->setColumnCount (COLUMNS_COUNT);

    {
        QString val;
//      QTableWidgetItem *p_items [DataPoint_DirectShear::columnsCOUNT];
        QTableWidgetItem *p_items [COLUMNS_COUNT];

        // заполнение столбца "Время измерения в минутах"
        col_idx = DataPoint_DirectShear::colidxTIME;
        p_items[col_idx] = new QTableWidgetItem (QString("Время (мин)"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "Высота образца в мм"
        col_idx = DataPoint_DirectShear::colidxSAMPLE_HEIGHT;
        p_items[col_idx] = new QTableWidgetItem (QString("h обр. мм"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "Диаметр образца в мм"
        col_idx = DataPoint_DirectShear::colidxSAMPLE_DIAMETER;
        p_items[col_idx] = new QTableWidgetItem (QString("D обр. мм"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "Горизонтальная деформация в мм"
        col_idx = DataPoint_DirectShear::colidxSHEAR_DEFORMATION;
        p_items[col_idx] = new QTableWidgetItem (QString("l мм"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "Касательное напряжение в кПа"
        col_idx = DataPoint_DirectShear::colidxSHEAR_PRESS;
        p_items[col_idx] = new QTableWidgetItem (QString("τ кПа"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);
    }


    /* -- заполнение tableWidget-а подготовленными данными -- */

    pTable->setRowCount (0);


    for (int i=0; i<PreparedData.GetData()->size (); i++)
    {
        QString val;
//      QTableWidgetItem *p_items [DataPoint_DirectShear::columnsCOUNT];
        QTableWidgetItem *p_items [COLUMNS_COUNT];

        // добавляем строчку
        pTable->insertRow (row_idx);

        DataPoint_DirectShear data_point = PreparedData.GetData()->at (row_idx);

        // заполнение столбца "Время измерения в минутах"
        val = QString::number (data_point.TimeSec / 60.0);
        col_idx = DataPoint_DirectShear::colidxTIME;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);

        // заполнение столбца "Высота образца в мм"
        val = QString::number (data_point.SampleHeight_mm);
        col_idx = DataPoint_DirectShear::colidxSAMPLE_HEIGHT;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);

        // заполнение столбца "Диаметр образца в мм"
        val = QString::number (data_point.SampleDiameter_mm);
        col_idx = DataPoint_DirectShear::colidxSAMPLE_DIAMETER;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);


        // заполнение заголовка столбца "Горизонтальная деформация в мм"
        val = QString::number (data_point.ShearDeform_mm);
        col_idx = DataPoint_DirectShear::colidxSHEAR_DEFORMATION;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "Касательное напряжение в кПа"
        val = QString::number (data_point.ShearPressure_kPa);
        col_idx = DataPoint_DirectShear::colidxSHEAR_PRESS;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);

        row_idx ++ ;
    }

}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentShear :: SlotShowSelectedPoints ()
{
    QVector <double> x_first_h;
    QVector <double> y_first_h;
    QVector <double> x_first_v;
    QVector <double> y_first_v;
    QVector <double> x_last_h ;
    QVector <double> y_last_h ;
    QVector <double> x_last_v ;
    QVector <double> y_last_v ;

// то же для одноплоскостного среза
    // предварительная очистка отображения выделенных точек
    if (ui->wgtPlotShear->graphCount() > graphidxFIRST_H) ui->wgtPlotShear->graph (graphidxFIRST_H)->clearData ();
    if (ui->wgtPlotShear->graphCount() > graphidxFIRST_V) ui->wgtPlotShear->graph (graphidxFIRST_V)->clearData ();
    if (ui->wgtPlotShear->graphCount() > graphidxLAST_H ) ui->wgtPlotShear->graph (graphidxLAST_H )->clearData ();
    if (ui->wgtPlotShear->graphCount() > graphidxLAST_V ) ui->wgtPlotShear->graph (graphidxLAST_V )->clearData ();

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

            ui->wgtPlotShear->graph (graphidxFIRST_H)->setData (x_first_h, y_first_h);
            ui->wgtPlotShear->graph (graphidxFIRST_H)->setPen (QPen(Qt::cyan));
            ui->wgtPlotShear->graph (graphidxFIRST_V)->setData (x_first_v, y_first_v);
            ui->wgtPlotShear->graph (graphidxFIRST_V)->setPen (QPen(Qt::cyan));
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

            ui->wgtPlotShear->graph (graphidxLAST_H )->setData (x_last_h, y_last_h);
            ui->wgtPlotShear->graph (graphidxLAST_H )->setPen (QPen(Qt::green));
            ui->wgtPlotShear->graph (graphidxLAST_V )->setData (x_last_v, y_last_v);
            ui->wgtPlotShear->graph (graphidxLAST_V )->setPen (QPen(Qt::green));
        }


        ui->wgtPlot->replot ();
// то же для одноплоскостного среза
        ui->wgtPlotShear->replot ();

        ui->tableWidget->setFocus ();
    }
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentShear :: SlotMouseClick (QMouseEvent *ev)
{
{

    double coord_xm, coord_ym;
    coord_xm = ui->wgtPlotShear->xAxis->pixelToCoord (ev->pos().x());
    coord_ym = ui->wgtPlotShear->yAxis->pixelToCoord (ev->pos().y());
//  qDebug() << "MOUSE: " << "X=" << coord_xm << "    " << "Y=" << coord_ym;
    double coord_xg, coord_yg;

//  pGraphTracer->setGraph (ui->wgtPlotShear->graph (graphidxMAIN));
    pGraphTracer->setGraph (ui->wgtPlotShear->graph (graphidxPREPARED));
    pGraphTracer->setStyle (QCPItemTracer :: tsNone);
    pGraphTracer->setGraphKey (coord_xm);
    pGraphTracer->updatePosition ();
    coord_xg = pGraphTracer->position->key ();
    coord_yg = pGraphTracer->position->value();
    ui->wgtPlotShear->replot ();

//  qDebug() << "GRAPH: " << "X=" << coord_xg << "    " << "Y=" << coord_yg;

    // поиск точки в массиве данных, которую выбрал пользователь
    int sel_idx = 0;
    while (sel_idx >= 0)
    {
        sel_idx = Xprepared.indexOf (coord_xg, sel_idx);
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
void DialogExperimentShear :: keyPressEvent   (QKeyEvent *event)
{
    if (event->modifiers() & Qt::ShiftModifier) ShiftPressed = true;

    QDialog :: keyPressEvent (event);
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentShear :: keyReleaseEvent (QKeyEvent *event)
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
void DialogExperimentShear :: SlotPrepDeletePointsLeft  ()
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
void DialogExperimentShear :: SlotPrepDeletePointsRight ()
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
void DialogExperimentShear :: SlotPrepDeletePointsInterval ()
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
void DialogExperimentShear :: SlotPrepMoveBeginToZero   ()
{
    PreparedData.Prepare_MoveBeginToZero ();

    // переотрисовка графиков
    SlotPaintRefresh ();
}
/*------------------------------------------------------------------*/
/* сглаживание выбросов на выбранном участке графика                */
/*------------------------------------------------------------------*/
void DialogExperimentShear :: SlotPrepSmooth            ()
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
void DialogExperimentShear :: SlotPrepScale             ()
{
    int param_idx; // индекс, указывающий, какой параметр будет масштабироваться
    double old_min_val;
    int    old_min_idx;
    double old_max_val;
    int    old_max_idx;
    DialogExperiment_ScaleParams::TDataSet params;

    // ----- выбор параметров масштабирования ----- //

    // заполнение текущих границ SHEAR_DEFORMATION
    param_idx = DataPoint_DirectShear::colidxSHEAR_DEFORMATION;
    PreparedData.GetParamMinValue (param_idx, old_min_val, old_min_idx);
    PreparedData.GetParamMaxValue (param_idx, old_max_val, old_max_idx);
    params.YMin.ValueCur = old_min_val;
    params.YMax.ValueCur = old_max_val;
    // заполнение текущих границ SHEAR_PRESS
    param_idx = DataPoint_DirectShear::colidxSHEAR_PRESS;
    PreparedData.GetParamMinValue (param_idx, old_min_val, old_min_idx);
    PreparedData.GetParamMaxValue (param_idx, old_max_val, old_max_idx);
    params.XMin.ValueCur = old_min_val;
    params.XMax.ValueCur = old_max_val;

    // вызов диалога выбора новых значений границ
    DialogExperiment_ScaleParams *p_dlg = new DialogExperiment_ScaleParams (this);
    p_dlg->SetData (params);
    p_dlg->SetAxisTitle ("Границы касательного напряжeния (кПа)", "Границы горизонтальной деформации (мм)");
    p_dlg->SetDecimals  (3, 2);
    p_dlg->SetMinValues (-1000.0, -1000.0);
    p_dlg->SetMaxValues (1.0e+10, 10000.0);
    p_dlg->SetIncrementSteps (1.0, 0.01);
    int dlg_result = p_dlg->exec ();
    if (dlg_result != QDialog::Accepted) return;

    p_dlg->GetData (params);

    // ----- масштабирование ----- //

    // масштабирование границ SHEAR_DEFORMATION
    param_idx = DataPoint_DirectShear::colidxSHEAR_DEFORMATION;
    if (params.YMin.SetNewFlag) PreparedData.Prepare_ScaleLowLimit  (param_idx, params.YMin.ValueNew);
    if (params.YMax.SetNewFlag) PreparedData.Prepare_ScaleHighLimit (param_idx, params.YMax.ValueNew);

    // масштабирование границ SHEAR_PRESS
    param_idx = DataPoint_DirectShear::colidxSHEAR_PRESS;
    if (params.XMin.SetNewFlag) PreparedData.Prepare_ScaleLowLimit  (param_idx, params.XMin.ValueNew);
    if (params.XMax.SetNewFlag) PreparedData.Prepare_ScaleHighLimit (param_idx, params.XMax.ValueNew);

    // ----- переотрисовка графиков ----- //

    SlotPaintRefresh ();
}
/*------------------------------------------------------------------*/
/* Расчёт отсутствующих параметров, там, где это возможно           */
/*------------------------------------------------------------------*/
void DialogExperimentShear :: SlotPrepAutoCalc ()
{
    PreparedData.Prepare_AutoCalc ();

    // переотрисовка графиков
    SlotPaintRefresh ();
}
/*------------------------------------------------------------------*/
/* Отмена всех несохранённых изменений                              */
/*------------------------------------------------------------------*/
void DialogExperimentShear :: SlotPrepUndoAll           ()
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
void DialogExperimentShear :: on_btnOk_clicked ()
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
void DialogExperimentShear :: on_btnCancel_clicked ()
{
    // На всякий случай очистка данных эксперимента
    if (pExperimentData != 0) pExperimentData->ClearData ();
    delete pExperimentData;
    pExperimentData = 0;

    reject ();
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentShear :: on_btnClose_clicked ()
{
    // На всякий случай очистка данных эксперимента
    if (pExperimentData != 0) pExperimentData->ClearData ();
    delete pExperimentData;
    pExperimentData = 0;

    accept ();
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentShear :: on_btnExperimentDataPanel_clicked ()
{
    if (ui->grpExperimentDataPanel->isVisible()) HidePanel_ExperimentData ();
    else                                         ShowPanel_ExperimentData ();
}
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/


void DialogExperimentShear :: on_spnSigma3_editingFinished ()
{
    static bool reenter_flag = false;

    // когда пользователь вручную изменил значение sigma, производится следующее:
    // - если установлен режим просмотра, то никакие изменения не допускаются
    // - если источник данных эксперимента ещё не был указан, то ничего не проис-
    //   ходит - значение применится при выборе источника данных (если источник
    //   сам не содержит sigma, как, например, Liga) или будет перезатёрто если
    //   внутри источника уже есть своё значение (как, например, GeoTek)
    // - если источник уже указан, то пользователю предлагается выбор:
    //   a) применить изменения sigma
    //   c) отменить изменение sigma
    double sigma = ui->spnSigmaShearVertical->value ();
    if (sigma == PrevSigma) return;

    // защита от повторного вызова данного метода
    if (reenter_flag) return;
    reenter_flag = true ;

    if (Mode == modeView)
    {
        ui->spnSigmaShearVertical->setValue (PrevSigma);
    }
    else if ((Mode == modeImport) || (Mode == modeEdit))
    {
        // в режиме импорта если данные уже считаны, то запрашиваем
        // пользователя о том, как их пересчитывать
        if (pExperimentData->GetData()->count() > 0)
        {
            int  sigma_change_dlg_result;
            QMessageBox msgBox;
            QString     wrn;

            /* запрос пользователю: закрыть текущую БД и продолжить открытие новой или оставить всё как есть */
            wrn = "Внимание!\nСчитанные данные содержат\nзначение Ϭ верт.";
            msgBox.setText (wrn);
            msgBox.setInformativeText ("Использовать считанное значение Ϭ вместо имеющегося?");
            msgBox.setStandardButtons (QMessageBox::Ok | QMessageBox::Cancel);
            msgBox.setIcon            (QMessageBox::Question);
            msgBox.setDefaultButton   (QMessageBox::Ok);
            sigma_change_dlg_result = msgBox.exec(); // собственно выполнение запроса пользователю
            if (sigma_change_dlg_result == QMessageBox::Ok)
            {
/*
                pExperimentData->SetCTCSigma3AndRecalcSigma1 (sigma);
                OriginalData.SetCTCSigma3AndRecalcSigma1 (sigma);
                PreparedData.SetCTCSigma3AndRecalcSigma1 (sigma);
*/
                PrevSigma = sigma;
                // переотрисовка графиков
                SlotPaintRefresh ();
                PrevSigma = sigma;
            }
            else
            {
                ui->spnSigmaShearVertical->setValue (PrevSigma);
            }
        }
        // если (в режиме импорта) данные ещё не считаны, то ничего не делаем,
        // просто запоминаем новое введённое значение sigma. Применится оно
        // при считывании
        else
        {
            PrevSigma = sigma;
        }
    }
    else
    {
        ui->spnSigmaShearVertical->setValue (PrevSigma);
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

typedef struct {double x; double y;} TXYPoint;
static QVector <TXYPoint> PointsForCalcDeviationsAboutLine;
//static bool CalcParamsByThetaForPoints (double Theta, QVector <TXYPoint> Points, double &RoMid, double &SumSqrDev);

static QVector <TXYPoint> ScaledPointsForCalcDeviationsAboutLine;

/*------------------------------------------------------------------*/
/* автоматическое удаление всевозможных выбросов, после чего        */
/* сдвиг графика для совмещения его начала и начала координат       */
/*------------------------------------------------------------------*/
void DialogExperimentShear :: SlotPrepCombo ()
{
    if (ui->chkDebugDataToFile->isChecked()) PreparedData.SetDebugFlag (true );
    else                                     PreparedData.SetDebugFlag (false);
    PreparedData.SetParentWidget (this);

    bool result = false;
//  result = PreparedData.Prepare_Combo001 ();
/*
    bool is_shear_experiment = (ui->tabExperimentType->currentIndex() == 1);

    if (!is_shear_experiment) result = PreparedData.Prepare_Combo001 ();    // normal prs3 experiment
    else                      result = PreparedData.Prepare_Combo002 ();    // shear       experiment
*/
    result = PreparedData.Prepare_Combo002 ();    // shear       experiment

    if (!result) SlotPrepUndoAll ();

    // переотрисовка графиков
    SlotPaintRefresh ();

    return;
}

/*==================================================================*/

void DialogExperimentShear :: on_tabExperimentType_currentChanged (int index)
{
    Q_UNUSED (index);
    // "одноплоскостной срез"
    ui->stkPlotPanel->setCurrentIndex (1);

}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void DialogExperimentShear :: on_btnExperimentDataPrepareConfig_clicked ()
{
    DialogExperimentDataPrepareConfig *p_dlg = new DialogExperimentDataPrepareConfig (this);
    p_dlg->exec ();
}

/*------------------------------------------------------------------*/
void DialogExperimentShear :: ShowHide_DebugModeWarning (QString AllowCode)
{
    ui->lblDEBUGMODEWARNING->setVisible (AllowCode == "A");
}
/*------------------------------------------------------------------*/
void DialogExperimentShear :: SetAllowToPrepareButtons (QString AllowCode)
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

        Allowed_ChkDebugDataToFile = false;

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


