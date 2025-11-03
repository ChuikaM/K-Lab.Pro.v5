#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include "version.h"
#include <QDir>
#include <QDialog>
#include <QSettings>
#include <QFileDialog>
#include <QTextBrowser>
#include <QDesktopWidget>

#include "datatablestruct.h"
#include "dlg_experimentproperties.h"


MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow),
    pHelpBrowser(0)
{
    ui->setupUi(this);

    // Set title for main window
    setWindowTitle (VER_FILE_DESCRIPTION_STR);
//  setWindowIcon  (QIcon (":/PICS/bitmask20.png"));

    // Messages in the status bar
    pStatusLabelPermanent = new QLabel (this);
    this->statusBar ()->addPermanentWidget (pStatusLabelPermanent);
    pStatusLabelPermanent->setText ("ver. " VER_FILE_VERSION_STR);

    pStatusLabel1 = new QLabel (this);
    pStatusLabel2 = new QLabel (this);
    this->statusBar()->addWidget (pStatusLabel1);
    this->statusBar()->addWidget (pStatusLabel2);
    pStatusLabel1->setText ("");
    pStatusLabel2->setText ("");

    pExperimentData = new TExperimentData_Universal ();
    ClearLoadedData ();

    ui->tableWidget->setEditTriggers (QAbstractItemView::NoEditTriggers);

    TableWidgetFill ();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow :: ClearLoadedData ()
{
    pExperimentData->ClearData ();
/*
    CommonSampleHeight_mm   = 76.0;
    CommonSampleDiameter_mm = 38.0;
    Sigma3_kPa = 100.0;
*/
    DataLoadedFlag_CTC   = false;
    DataLoadedFlag_NoCTC = false;

    pStatusLabel1->setText ("");
    pStatusLabel2->setText ("");
}


void MainWindow::on_actionExit_triggered()
{
    close ();
}

void MainWindow::on_actionAbout_triggered()
{
    QMessageBox :: about (this, "About",
                          VER_PRODUCTNAME_STR
                          "\n" VER_FILE_DESCRIPTION_STR
                          "\n" "Version: " VER_FILE_VERSION_STR
                          "\n" "Build date: " __DATE__ ", " __TIME__
                          "\n" VER_COPYRIGHT_STR
                          "\n" );
}

void MainWindow::on_actionOpen_triggered()
{
    // # Выбор файла, содержащего данные эксперимента

    #define LIGA_FILES   "Liga (*.csv)"
    #define GEOTEK_FILES "GeoTek Test files (*.csv *.log)"
    #define CSV_FILES    "CSV (*.csv)"
    #define TXT_FILES    "Text files (*.txt)"
    #define ANY_FILES    "Any files (*)"

    // каталог по умолчанию для поиска открываемого файла

    /* Пример работы с QFileDialog, позволяющий отслеживать выбранный тип, взят из                                   */
    /* https://coredump.su/questions/3175128/how-do-i-find-out-which-suffix-user-has-chosen-when-using-a-qfiledialog */

    QString selectedFilter;

    // каталог по умолчанию для поиска открываемого файла
    QString default_path_to_find_file = QDir::currentPath();
    QString setting_key = "ExperimentDataFilePath";
    QSettings settings(QDir(qApp->applicationDirPath()).filePath("options.ini"));
    if (settings.contains (setting_key))
    {
        default_path_to_find_file = settings.value(setting_key).toString();
    }

    QString filename = QFileDialog :: getOpenFileName
                       (
                           this,
                           QString::fromUtf8 ("Выберите файл, содержащий данные эксперимента"),
//                         QDir::currentPath (),
                           default_path_to_find_file,
                           LIGA_FILES   ";;"
//                         GEOTEK_FILES ";;"
                           GEOTEK_FILES    ,
//                         CSV_FILES    ";;"
//                         TXT_FILES    ";;"
//                         ANY_FILES       ,
                           &selectedFilter
                       );

    if ((filename == "") || (filename == 0) || (filename == QString())) return;

    // запоминаем каталог, в котором был открыт файл, как каталог по умолчанию для следующего открытия файла
    if (!filename.isEmpty ())
    {
        QFileInfo file_info (filename);
        default_path_to_find_file = file_info.absolutePath ();
        settings.setValue (setting_key, default_path_to_find_file);
    }
    else return;


//  TExperimentData_Prs3 experiment_prs3_data;
//  experiment_prs3_data.ClearData ();

    if (0);
    else if (selectedFilter == GEOTEK_FILES)
    {
        QMessageBox :: information (this,
                                    QString::fromUtf8("Сообщение"),
                                    QString::fromUtf8(GEOTEK_FILES));

        OpenSourceFile_GeoTek (filename);

        pStatusLabel1->setText (filename);
        pStatusLabel2->setText (selectedFilter);
    }
    else if (selectedFilter == LIGA_FILES)
    {
        QMessageBox :: information (this,
                                    QString::fromUtf8("Сообщение"),
                                    QString::fromUtf8(LIGA_FILES));

        OpenSourceFile_LIGA  (filename);

        pStatusLabel1->setText (filename);
        pStatusLabel2->setText (selectedFilter);
    }
    else if (selectedFilter == CSV_FILES)
    {
        QMessageBox :: information (this,
                                    QString::fromUtf8("Сообщение"),
                                    QString::fromUtf8(CSV_FILES));
        return;
    }
    else if (selectedFilter == TXT_FILES)
    {
        QMessageBox :: information (this,
                                    QString::fromUtf8("Сообщение"),
                                    QString::fromUtf8(TXT_FILES));
    }
    else
    {
        QMessageBox :: information (this,
                                    QString::fromUtf8("Сообщение"),
                                    QString::fromUtf8(ANY_FILES));
        return;
    }

    return;
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
bool MainWindow :: OpenSourceFile_GeoTek (QString FileName)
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
        if      (pExperimentData->GetSampleHeight_mm   () < 1.0) {QMessageBox :: warning (this, "Ошибка!", "Для импорта данных необходимо задать высоту  образца!"); return false;}
        else if (pExperimentData->GetSampleDiameter_mm () < 1.0) {QMessageBox :: warning (this, "Ошибка!", "Для импорта данных необходимо задать диаметр образца!"); return false;}

//      pExperimentData->SetSampleHeight_mm   (CommonSampleHeight_mm  );
//      pExperimentData->SetSampleDiameter_mm (CommonSampleDiameter_mm);
    }

    // при выборе нового файла с данными эксперимента,
    // производится попытка считывания этих данных.
    pExperimentData->ReadFromExtFile_GeoTek (FileName);
    if (pExperimentData->IsError())
    {
        QMessageBox :: warning (this, "Ошибка!", pExperimentData->GetErrorString());
        return false;
    }

    TableWidgetFill ();

    return true ;
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
bool MainWindow :: OpenSourceFile_LIGA  (QString FileName)
{
    // перед выборкой из файла Liga сначала задаются
    // высота и диаметр образца, так как в самом
    // файле эти данные не содержатся, а для расчёта
    // удельных деформаций они требуются
//  pExperimentData->SetSampleHeight_mm   (CommonSampleHeight_mm  );
//  pExperimentData->SetSampleDiameter_mm (CommonSampleDiameter_mm);

    // при выборе нового файла с данными эксперимента,
    // производится попытка считывания этих данных.
    pExperimentData->ReadFromExtFile_Liga (FileName);
    if (pExperimentData->IsError())
    {
        QMessageBox :: warning (this, "Ошибка!", pExperimentData->GetErrorString());
        return false;
    }

    // распознавание значения sigma3, действовавшего в
    // процессе проведения эксперимента
    double sigma3 = pExperimentData->GetCTCSigma3_kPa ();
    if (!TVoidValueWork::HasValue(sigma3)) sigma3 = 0.0;
//  ui->spnSigma3->setValue (sigma3);
//  PrevSigma3 = sigma3;

    TableWidgetFill ();

    return true ;
}

/*------------------------------------------------------------------*/
/*------------------------------------------------------------------*/
void MainWindow :: on_actionSave_triggered()
{
    // # Тестовая печать - сохранение данных эксперимента в чистом текстовом виде

    // ## Выбор имени файла для записи результатов

    // каталог по умолчанию для поиска открываемого файла
    QString default_path_to_find_file = QDir::currentPath();
    QString setting_key_string = "TestDataFilePath";
    QSettings settings(QDir(qApp->applicationDirPath()).filePath("options.ini"));
    if (settings.contains (setting_key_string))
    {
        default_path_to_find_file = settings.value(setting_key_string).toString();
    }

    QString filename = QFileDialog :: getSaveFileName
                       (
                           this,
                           QString::fromUtf8 ("Выберите файл, для записи тестовых данных"),
//                         QDir::currentPath (),
                           default_path_to_find_file,
                           "XML (*.xml);;CSV (*.csv);;CSV (*.log);;TXT (*.txt);;All files (*.*)"
                       );
    if ((filename == "") || (filename == 0) || (filename == QString())) return;

    // запоминаем каталог, в котором был открыт файл, как каталог по умолчанию для следующего открытия файла
    if (!filename.isEmpty ())
    {
        QFileInfo file_info (filename);
        default_path_to_find_file = file_info.absolutePath ();
        settings.setValue (setting_key_string, default_path_to_find_file);
    }

    // Запись в файл результатов

//  pExperimentData->WriteDataToFileWithInternalFormat  (filename);
    pExperimentData->WriteDataToFileWithFormatGeoTekXML (filename);

    return;

}

/*------------------------------------------------------------------*/
void MainWindow :: TableWidgetFill ()
{
    int row_idx = 0;
    int col_idx = 0;

    QTableWidget *pTable = ui->tableWidget;


    // # нормальный вариант - трёхосное сжатие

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

        // заполнение заголовка столбца "Девиатор напряжения в кПа"
        col_idx = DataPoint_Universal::colidxDEVIATOR;
        p_items[col_idx] = new QTableWidgetItem (QString("Ϭ1-Ϭ3 кПа"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "Вертикальная деформация в мм"
        col_idx = DataPoint_Universal::colidxVERTICAL_DEFORMATION;
        p_items[col_idx] = new QTableWidgetItem (QString("Δh мм"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "CellPress в кПа"
        col_idx = DataPoint_Universal::colidxCELL_PRESS;
        p_items[col_idx] = new QTableWidgetItem (QString("Ϭ3 кПа"));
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

        // заполнение заголовка столбца "Вертикальное напряжение в кПа"
        col_idx = DataPoint_Universal::colidxVERTICAL_PRESS;
        p_items[col_idx] = new QTableWidgetItem (QString("Ϭ1 кПа"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "Относительная вертикальная деформация"
        col_idx = DataPoint_Universal::colidxEPSYLON1;
        p_items[col_idx] = new QTableWidgetItem (QString("ε1"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "Относительная объёмная деформация"
        col_idx = DataPoint_Universal::colidxEPSYLONV;
        p_items[col_idx] = new QTableWidgetItem (QString("εV"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "Trajectory"
        col_idx = DataPoint_Universal::colidxTRAJECTORY;
        p_items[col_idx] = new QTableWidgetItem (QString("Этап"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "Action"
        col_idx = DataPoint_Universal::colidxACTION;
        p_items[col_idx] = new QTableWidgetItem (QString("Действие"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "Action_Changed"
        col_idx = DataPoint_Universal::colidxACTION_CHANGED;
        p_items[col_idx] = new QTableWidgetItem (QString("Смена действ."));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "Mode"
        col_idx = DataPoint_Universal::colidxMODE;
        p_items[col_idx] = new QTableWidgetItem (QString("Режим (ПВН)"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "StepNo"
        col_idx = DataPoint_Universal::colidxSTEP_NO;
        p_items[col_idx] = new QTableWidgetItem (QString("№ шага (ПВН)"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "SHEAR_DEFORMATION"
        col_idx = DataPoint_Universal::colidxSHEAR_DEFORMATION;
        p_items[col_idx] = new QTableWidgetItem (QString("Δl сдвиг мм"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "SHEAR_PRESS"
        col_idx = DataPoint_Universal::colidxSHEAR_PRESS;
        p_items[col_idx] = new QTableWidgetItem (QString("Ϭ сдвиг кПа"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "TarDeformation_mm"
        col_idx = DataPoint_Universal::colidxTAR_DEFORMATION;
        p_items[col_idx] = new QTableWidgetItem (QString("тар. деформ мм"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "Stage"
        col_idx = DataPoint_Universal::colidxSTAGE;
        p_items[col_idx] = new QTableWidgetItem (QString("Стадия"));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "FiltrationType"
        col_idx = DataPoint_Universal::colidxFILTRATION_TYPE;
        p_items[col_idx] = new QTableWidgetItem (QString("тип фильтр."));
        pTable->setHorizontalHeaderItem (col_idx, p_items[col_idx]);
    }


    /* -- заполнение tableWidget-а подготовленными данными -- */

    pTable->setRowCount (0);


    for (int i=0; i<pExperimentData->GetData()->size (); i++)
    {
        QString val;
        QTableWidgetItem *p_items [DataPoint_Universal::columnsCOUNT];

        // добавляем строчку
        pTable->insertRow (row_idx);

        DataPoint_Universal data_point = pExperimentData->GetData()->at (row_idx);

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

        // заполнение столбца "Девиатор напряжения в кПа"
        val = QString::number (data_point.Deviator_kPa);
        col_idx = DataPoint_Universal::colidxDEVIATOR;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);

        // заполнение столбца "Вертикальная деформация в мм"
        val = QString::number (data_point.VerticalDeformation_mm);
        col_idx = DataPoint_Universal::colidxVERTICAL_DEFORMATION;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);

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
        col_idx = DataPoint_TriaxialCompression::colidxPORE_PRESS;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);

        // заполнение столбца "PoreVolume в мм3"
        val = QString::number (data_point.PoreVolume_mm3);
        col_idx = DataPoint_Universal::colidxPORE_VOLUME;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);

        // заполнение столбца "Вертикальное напряжение в кПа"
        val = QString::number (data_point.VerticalPress_kPa);
        col_idx = DataPoint_Universal::colidxVERTICAL_PRESS;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);

        // заполнение столбца "Относительная вертикальная деформация"
        val = QString::number (data_point.Epsylon1);
        col_idx = DataPoint_Universal::colidxEPSYLON1;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);

        // заполнение столбца "Относительная объёмная деформация"
        val = QString::number (data_point.EpsylonV);
        col_idx = DataPoint_Universal::colidxEPSYLONV;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);

        // заполнение столбца "Trajectory"
        val = data_point.TrajectoryString ();
        col_idx = DataPoint_Universal::colidxTRAJECTORY;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);

        // заполнение столбца "Action"
        val = data_point.ActionString ();
        col_idx = DataPoint_Universal::colidxACTION;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);

        // заполнение столбца "Action_Changed"
        val = data_point.Action_ChangedString ();
        col_idx = DataPoint_Universal::colidxACTION_CHANGED;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "Mode"
        val = data_point.ModeString ();
        col_idx = DataPoint_Universal::colidxMODE;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "StepNo"
        val = QString::number (data_point.StepNo);
        col_idx = DataPoint_Universal::colidxSTEP_NO;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "SHEAR_DEFORMATION"
        val = QString::number (data_point.ShearDeformation_mm);
        col_idx = DataPoint_Universal::colidxSHEAR_DEFORMATION;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "SHEAR_PRESS"
        val = QString::number (data_point.ShearPress_kPa);
        col_idx = DataPoint_Universal::colidxSHEAR_PRESS;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "TarDeformation_mm"
        val = QString::number (data_point.TarDeformation_mm);
        col_idx = DataPoint_Universal::colidxTAR_DEFORMATION;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "Stage"
        val = data_point.StageString ();
        col_idx = DataPoint_Universal::colidxSTAGE;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);

        // заполнение заголовка столбца "FiltrationType"
        val = QString::number (data_point.FiltrationType);
        col_idx = DataPoint_Universal::colidxFILTRATION_TYPE;
        p_items[col_idx] = new QTableWidgetItem (val);
        pTable->setItem (row_idx, col_idx, p_items[col_idx]);

        row_idx ++ ;
    }


}

/*------------------------------------------------------------------*/

void MainWindow::on_actionProperties_triggered()
{
    double height      = pExperimentData->GetSampleHeight_mm   ();
    double diameter    = pExperimentData->GetSampleDiameter_mm ();
    double prs3_sigma3 = pExperimentData->GetCTCSigma3_kPa     ();
    int    cmprs_filtr = pExperimentData->GetFiltrationType    ();

    DialogExperimentProperties *p_dlg = new DialogExperimentProperties (this);
    p_dlg->SetSpecimenSizes   (height, diameter);
    p_dlg->SetPRS3Properties  (prs3_sigma3);
    p_dlg->SetCMPRSProperties (cmprs_filtr);

    int dlg_result = p_dlg->exec ();

    if (dlg_result == QDialog::Accepted)
    {
        p_dlg->GetSpecimenSizes  (height, diameter);
        pExperimentData->SetSampleHeight_mm   (height  );
        pExperimentData->SetSampleDiameter_mm (diameter);

        p_dlg->GetPRS3Properties (prs3_sigma3);
//  Закомментировано, потому что сейчас данные по sigma3 читаются прямо из файла,
//  но, может быть, ещё возникнут случаи, когда это понадобится
//  При этом потребуется разобраться с пересчётом Deviator и Sigma1 если по ним
//  уже введены данные
//      pExperimentData->SetCTCSigma3AndRecalcSigma1 (prs3_sigma3);

        p_dlg->GetCMPRSProperties (cmprs_filtr);
        pExperimentData->SetFiltrationType (cmprs_filtr);
    }
}

/*------------------------------------------------------------------*/

void MainWindow::on_actionClose_triggered()
{
    pExperimentData->ClearData ();
    TableWidgetFill ();
}

/*------------------------------------------------------------------*/
void MainWindow::on_actionHelp_Content_triggered()
{
    // !!!ATT!!! исходный текст взят из проекта PSN contour

    if (pHelpBrowser == 0)
    {
        pHelpBrowser = new QTextBrowser();
        QRect rect = qApp->desktop()->geometry();
        rect.setWidth (rect.width()*2/3);
        rect.setHeight (rect.height()*2/3);
        rect.translate (this->geometry().topLeft() + QPoint(40,40));
        pHelpBrowser->setGeometry(rect);
    }

    QDir appDir (qApp->applicationDirPath());
    appDir.cd ("DOC");
    pHelpBrowser->setSource(QUrl("file:///" + appDir.filePath("index.html")));
    pHelpBrowser->show();
}
/*------------------------------------------------------------------*/
